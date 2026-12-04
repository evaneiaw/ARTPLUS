#!/usr/bin/env python3
"""Painel visual em tempo real do pipeline /auto do ArtPlus.

Le logs/auto/pipeline-state.json (gravado pelo /auto) e regenera
docs/status/pipeline.html. Luzes: verde=concluido, amarelo=executando,
vermelho=pendente/falhou. Mostra tambem todas as features F-### com o
estado comprovado derivado de FEATURE_MATRIX.csv / INVENTORY.md.

Uso:
    python scripts/pipeline_status.py --text
    python scripts/pipeline_status.py --json
    python scripts/pipeline_status.py --html
    python scripts/pipeline_status.py --watch 2
    python scripts/pipeline_status.py --open
    python scripts/pipeline_status.py --begin F-014
    python scripts/pipeline_status.py --advance F-014 rea
    python scripts/pipeline_status.py --done F-014 rea --note "triagem ok"
    python scripts/pipeline_status.py --fail F-014 rea --note "gate falhou"
    python scripts/pipeline_status.py --finish F-014
    python scripts/pipeline_status.py --idle
    python scripts/pipeline_status.py --list-features
"""
from __future__ import annotations

import argparse
import csv
import html
import json
import os
import re
import sys
import time
import webbrowser
from datetime import datetime
from pathlib import Path

# Motor autoritativo. O painel apenas le e delega transicoes reais.
import pipeline_engine as engine

STAGES = [
    {"id": "gate_zero", "label": "Pre-voo + HALT + gate zero", "agent": "orquestrador",
     "desc": "Arvore canonica, HALT/BLOQUEIOS, check_version, gate --inventory"},
    {"id": "rea", "label": "Triagem (rea)", "agent": "rea",
     "desc": "PE, imports/exports, strings, RTTI, dependencias"},
    {"id": "ghidra", "label": "Analise estatica (ghidra)", "agent": "ghidra",
     "desc": "Decompilacao, xrefs, vtables/RTTI, estruturas"},
    {"id": "comportamento", "label": "Captura (comportamento)", "agent": "comportamento",
     "desc": "CAP-* da v24.03.10017 (GUI real)"},
    {"id": "documentacao", "label": "Spec (documentacao)", "agent": "documentacao",
     "desc": "F-### com 8 secoes + evidencia rastreavel"},
    {"id": "arquitetura", "label": "ADR (arquitetura)", "agent": "arquitetura",
     "desc": "Mapa funcao->classe, contrato UI/logica, decisao"},
    {"id": "implementacao", "label": "Codigo (implementacao)", "agent": "implementacao",
     "desc": "src/** compilando em Release (MSVCRT)"},
    {"id": "testes", "label": "Testes (testes)", "agent": "testes",
     "desc": "teste citando F-### passando (ctest)"},
    {"id": "auditor", "label": "Auditoria (auditor)", "agent": "auditor",
     "desc": "laudo com comando + saida + token de gate"},
    {"id": "conclusao", "label": "Conclusao (estado)", "agent": "orquestrador",
     "desc": "INVENTORY/ROADMAP/STATUS/CHECKPOINT + dossier"},
]
STAGE_BY_ID = {s["id"]: s for s in STAGES}

# Cores / rotulos por estado de etapa
LIGHT = {
    "done":    ("#3fb950", "FEITO",       "G"),
    "running": ("#d29922", "EM EXECUCAO", "Y"),
    "failed":  ("#f85149", "FALHOU",      "R"),
    "pending": ("#484f58", "PENDENTE",    "R"),
    "blocked": ("#f85149", "BLOQUEADO",   "R"),
    "stale":   ("#8b949e", "STALE",       "R"),
}

# Cores / rotulos por estado comprovado de feature
FEATURE_LIGHT = {
    "auditado":            ("#3fb950", "AUDITADO",  "Todos os gates verdes + laudo aprovado"),
    "testado":             ("#d29922", "TESTADO",   "Testes aprovados, auditoria pendente"),
    "implementado":        ("#b5a642", "IMPLEMENTADO", "Codigo compilando, testes em andamento"),
    "arquitetado":         ("#569cd6", "ARQUITETADO", "ADR definida, codigo em planejamento"),
    "spec":                ("#ce9178", "SPEC",      "Spec escrita, aguardando evidencia"),
    "comportamento":       ("#d4a017", "COMPORTAMENTO", "CAP-* capturado na v24"),
    "analisado":           ("#72b464", "ANALISADO", "Analise estatica concluida"),
    "triado":              ("#72b464", "TRIADO",    "Triagem estatica concluida"),
    "bloqueado":           ("#f85149", "BLOQUEADO", "Bloqueio ativo (BLO-xxx)"),
    "fora-do-escopo-v24":  ("#f85149", "FORA DO ESCOPO v24", "Nao existe na v24.03.10017"),
    "pending":             ("#484f58", "PENDENTE",  "Sem registro comprovado"),
}

# Mapeia o estado da feature para quantas das 10 etapas do pipeline estao 'done'.
# As 10 etapas sao: pre-voo+gate, triagem, analise estatica, captura, spec,
# adr, codigo, testes, auditoria, conclusao.
STAGE_DONE_MAP = {
    "auditado":            10,
    "testado":             8,
    "implementado":        6,
    "arquitetado":         5,
    "spec":                4,
    "comportamento":       3,
    "analisado":           2,
    "triado":              1,
    "bloqueado":           0,
    "fora-do-escopo-v24":  0,
    "pending":             0,
}

STATE_ORDER = ["auditado", "testado", "implementado", "arquitetado", "spec",
               "comportamento", "analisado", "triado", "bloqueado",
               "fora-do-escopo-v24", "pending"]


def now_iso() -> str:
    return datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def root_of(arg_root: str | None) -> Path:
    if arg_root:
        return Path(arg_root).resolve()
    return Path(__file__).resolve().parents[1]


def state_path(root: Path) -> Path:
    # Estado autoritativo unico: o motor. O arquivo legado pipeline-state.json
    # e preservado apenas como historico e nunca recebe escrita do painel.
    return root / "logs" / "auto" / "pipeline-engine-state.json"


def html_path(root: Path) -> Path:
    return root / "docs" / "status" / "pipeline.html"


def pid_path(root: Path) -> Path:
    return root / "logs" / "auto" / "pipeline-watch.pid"


def _atomic_write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_text(text, encoding="utf-8")
    os.replace(tmp, path)


def _empty_state() -> dict:
    return {
        "feature": None,
        "status": "idle",
        "stages": [{"id": s["id"], "status": "pending", "detail": "", "updated_at": None}
                   for s in STAGES],
        "log": [],
        "started_at": None,
        "updated_at": None,
    }


def _display_from_engine(data: dict) -> dict:
    """Converte o estado autoritativo do motor para a visao de painel.

    O motor (pipeline_engine.py) e a unica fonte de verdade. O painel apenas
    deriva luzes de etapas a partir de `stage`, `status` e `history`.
    """
    st = _empty_state()
    for key, value in data.items():
        if key != "stages":
            st[key] = value
    st["stages"] = _derive_stages(data)
    st["log"] = [
        {
            "time": h.get("time"),
            "message": _history_message(h),
        }
        for h in (data.get("history") or [])[-60:]
        if isinstance(h, dict)
    ]
    st["started_at"] = data.get("dispatched_at")
    st["updated_at"] = data.get("updated_at")
    return st


def _history_message(event: dict) -> str:
    action = event.get("action", "?")
    if action == "dispatch":
        return (f"dispatch {event.get('feature', '?')}@{event.get('stage', '?')} "
                f"-> @{event.get('agent', '?')} tentativa {event.get('attempt', '?')}")
    if action == "acknowledge":
        return f"ack recebido ({event.get('session_id', '?')})"
    if action == "complete":
        return "gate aprovado; etapa concluida"
    if action == "fail":
        return f"falha [{event.get('error_class', '?')}]: {event.get('error_message', '')}"
    if action == "block":
        return f"bloqueio {event.get('block_id', '?')}: {event.get('reason', '')}"
    if action == "watchdog_timeout":
        return f"watchdog: inatividade {event.get('inactive_min', '?')} min"
    return action


def _derive_stages(data: dict) -> list:
    """Deriva o estado das etapas a partir do historico REAL do motor."""
    rows = {s["id"]: {"id": s["id"], "status": "pending", "detail": "", "updated_at": None}
            for s in STAGES}
    current = data.get("stage")
    status = data.get("status", "pending")

    for h in (data.get("history") or []):
        if not isinstance(h, dict):
            continue
        sid = h.get("stage") or current
        if sid not in rows:
            continue
        action = h.get("action")
        row = rows[sid]
        if action in ("complete",):
            row["status"] = "done"
        elif action in ("dispatch", "acknowledge", "heartbeat", "advance"):
            if row["status"] != "done":
                row["status"] = "running"
        elif action == "fail":
            row["status"] = "failed"
            row["detail"] = str(h.get("error_message", ""))[:240]
        elif action == "block":
            row["status"] = "blocked"
            row["detail"] = f"{h.get('block_id', '')}: {h.get('reason', '')}"[:240]
        elif action == "watchdog_timeout":
            if row["status"] not in ("done",):
                row["status"] = "blocked"
        row["updated_at"] = h.get("time")

    status_map = {
        "completed": "done", "running": "running", "dispatched": "running",
        "acknowledged": "running", "failed": "failed", "blocked": "blocked",
        "stale": "blocked", "needs_reconciliation": "blocked", "pending": "pending",
        "idle": "pending",
    }
    if current in rows:
        mapped = status_map.get(status, "pending")
        row = rows[current]
        if mapped == "done" or row["status"] != "done":
            row["status"] = mapped
    return [rows[s["id"]] for s in STAGES]


def load_state(root: Path) -> dict:
    engine_path = root / "logs" / "auto" / "pipeline-engine-state.json"
    legacy_path = root / "logs" / "auto" / "pipeline-state.json"

    # Unica fonte de verdade: estado do motor.
    if engine_path.is_file():
        try:
            data = json.loads(engine_path.read_text(encoding="utf-8"))
            if not isinstance(data, dict):
                raise ValueError("estado do motor nao e objeto JSON")
            return _display_from_engine(data)
        except (OSError, json.JSONDecodeError, ValueError) as e:
            # Corrompido NUNCA cai silenciosamente para o legado.
            print(f"[pipeline_status] ERRO: pipeline-engine-state.json corrompido ou ilegivel: {e}")
            st = _empty_state()
            st["status"] = "needs_reconciliation"
            st["error_class"] = "invalid_state"
            st["error_message"] = "pipeline-engine-state.json corrompido, requer reconciliacao manual"
            return st

    # Legado e apenas historico/visualizacao, nunca autoridade de transicao.
    if legacy_path.is_file():
        try:
            data = json.loads(legacy_path.read_text(encoding="utf-8"))
            if isinstance(data, dict):
                st = _empty_state()
                st.update(data)
                _ensure_stages(st)
                st["legacy_source"] = True
                print("[pipeline_status] AVISO: usando pipeline-state.json legado apenas para visualizacao; "
                      "nao e autoridade de estado.")
                return st
        except (OSError, json.JSONDecodeError):
            pass

    return _empty_state()


def _ensure_stages(state: dict) -> None:
    current = {s.get("id"): s for s in state.get("stages", []) if isinstance(s, dict)}
    merged = []
    for meta in STAGES:
        row = current.get(meta["id"], {})
        merged.append({
            "id": meta["id"],
            "status": row.get("status", "pending"),
            "detail": row.get("detail", "") or "",
            "updated_at": row.get("updated_at"),
        })
    state["stages"] = merged


def save_state(root: Path, state: dict) -> None:
    """DEPRECADO: o painel nao grava estado (fonte unica autoritativa = motor).

    Qualquer chamada aqui e um erro de desenho: o estado exibido e derivado do
    motor em logs/auto/pipeline-engine-state.json; escrever aqui duplicaria
    transicoes. Existe apenas para nao quebrar importacoes antigas.
    """
    print("[pipeline_status] AVISO: save_state() descontinuado; o painel e "
          "somente leitura. Use scripts/pipeline_engine.py para transicoes.")


def append_log(state: dict, msg: str) -> None:
    state.setdefault("log", []).append({"time": now_iso(), "message": msg})
    state["log"] = state["log"][-60:]


def set_stage(state: dict, sid: str, status: str, note: str | None = None) -> bool:
    if sid not in STAGE_BY_ID:
        return False
    for s in state["stages"]:
        if s["id"] == sid:
            s["status"] = status
            if note is not None:
                s["detail"] = note
            s["updated_at"] = now_iso()
            return True
    return False


def build_status(root: Path) -> dict:
    state = load_state(root)
    stages = state.get("stages", [])
    done = sum(1 for s in stages if s.get("status") == "done")
    total = len(stages)
    running = [s["id"] for s in stages if s.get("status") == "running"]
    failed = [s["id"] for s in stages if s.get("status") == "failed"]
    percent = (100.0 * done / total) if total else 0.0
    return {
        "generated_at": now_iso(),
        "root": root.as_posix(),
        "state": state,
        "progress": {"done": done, "total": total, "percent": percent,
                     "running": running, "failed": failed},
    }


# --------------------------------------------------------------------------- #
# Estado comprovado das features
# --------------------------------------------------------------------------- #

def _norm_state(raw: str) -> str:
    s = (raw or "").strip().lower()
    s = re.sub(r"\(.*?\)", "", s).replace("*", "").strip()
    aliases = {
        "auditado": "auditado", "testado": "testado", "implementado": "implementado",
        "arquitetado": "arquitetado", "spec": "spec", "comportamento": "comportamento",
        "analisado": "analisado", "triado": "triado", "bloqueado": "bloqueado",
        "fora-do-escopo-v24": "fora-do-escopo-v24", "fora do escopo v24": "fora-do-escopo-v24",
    }
    for key in aliases:
        if key in s:
            # "bloqueado (BLO-008)" -> bloqueado; "auditado" -> auditado
            return aliases[key]
    return "pending"


def _fid_from(text: str) -> str | None:
    m = re.search(r"F-\d{3}[a-z]?", text)
    return m.group(0) if m else None


def derive_features(root: Path) -> list[dict]:
    """Le FEATURE_MATRIX.csv e INVENTORY.md e devolve estado por F-###.
    Inclui tambem detalhes do manifest (evidencia, binario, sha256, bloqueios),
    ADR, arquivos de auditoria e spec para alimentar a visualizacao detalhada."""
    found: dict[str, str] = {}
    notes: dict[str, str] = {}
    pending: dict[str, str] = {}
    next_action: dict[str, str] = {}

    # FEATURE_MATRIX.csv -> coluna Status
    fm = root / "FEATURE_MATRIX.csv"
    if fm.is_file():
        try:
            with open(fm, "r", encoding="utf-8", newline="") as f:
                for row in csv.DictReader(f):
                    label = row.get("Feature", "") or ""
                    fid = _fid_from(label)
                    if not fid:
                        continue
                    st = _norm_state(row.get("Status", ""))
                    if fid not in found or STATE_ORDER.index(st) < STATE_ORDER.index(found[fid]):
                        found[fid] = st
                    if row.get("Notes"):
                        notes[fid] = row["Notes"][:240]
        except Exception:
            pass

    # INVENTORY.md -> coluna "Estado comprovado" da tabela de cobertura
    inv = root / "docs" / "reverse-engineering" / "INVENTORY.md"
    if inv.is_file():
        inside = False
        for line in inv.read_text(encoding="utf-8").splitlines():
            if line.startswith("| # | Feature"):
                inside = True
                continue
            if inside:
                if not line.strip().startswith("|"):
                    if line.strip() == "":
                        continue
                    inside = False
                    continue
                cells = [c.strip() for c in line.strip().strip("|").split("|")]
                if len(cells) < 4:
                    continue
                fid = _fid_from(cells[1])
                if not fid:
                    continue
                st = _norm_state(cells[3])
                if fid not in found or STATE_ORDER.index(st) < STATE_ORDER.index(found[fid]):
                    found[fid] = st
                if len(cells) > 4 and cells[4]:
                    pending[fid] = cells[4][:240]
                if len(cells) > 5 and cells[5]:
                    next_action[fid] = cells[5][:240]
                    notes[fid] = cells[5][:240]

    # Descobre features adicionais referenciadas em docs/features/
    feat_dir = root / "docs" / "features"
    if feat_dir.is_dir():
        for p in feat_dir.glob("F-*.md"):
            fid = _fid_from(p.name)
            if fid and fid not in found:
                found[fid] = "spec"

    # Inclui a feature atual do /auto
    live = None
    try:
        live = load_state(root).get("feature")
    except Exception:
        pass

    # Diretorios para ADR / auditoria / spec
    adr_dir = root / "docs" / "decisions"
    audit_dir = root / "docs" / "audit"

    result = []
    for fid in sorted(found, key=lambda x: (int(re.search(r"\d+", x).group()), x)):
        st = found[fid]
        color, label, detail = FEATURE_LIGHT.get(st, FEATURE_LIGHT["pending"])
        if fid == live:
            detail = "EM EXECUCAO AGORA no pipeline /auto"
        # manifest (rag/evidence/F-###/manifest.json)
        man = {}
        man_path = root / "rag" / "evidence" / fid / "manifest.json"
        if man_path.is_file():
            try:
                man = json.loads(man_path.read_text(encoding="utf-8"))
            except Exception:
                man = {}
        # spec path
        spec_path = root / "docs" / "features" / (fid + ".md")
        # ADR que cita a feature
        adr_path = None
        if adr_dir.is_dir():
            for p in sorted(adr_dir.glob("*.md")):
                try:
                    if fid in p.read_text(encoding="utf-8"):
                        adr_path = p.name
                        break
                except Exception:
                    pass
        # arquivos de auditoria
        audit_files = []
        if audit_dir.is_dir():
            for p in sorted(audit_dir.glob(f"{fid}-audit*.md")):
                audit_files.append(p.name)
        entry = {
            "id": fid,
            "state": st,
            "light": color,
            "label": label,
            "detail": detail,
            "note": notes.get(fid, pending.get(fid, "")),
            "pending": pending.get(fid, ""),
            "next_action": next_action.get(fid, ""),
            "binario": man.get("binario", ""),
            "sha256": man.get("sha256", ""),
            "estatico": man.get("estatico", []) or [],
            "comportamental": man.get("comportamental", []) or [],
            "bloqueios": man.get("bloqueios", []) or [],
            "adr": adr_path,
            "audit_files": audit_files,
            "spec": spec_path.name if spec_path.is_file() else None,
            "live": fid == live,
            "stage_done": STAGE_DONE_MAP.get(st, 0),
        }
        result.append(entry)
    return result


# --------------------------------------------------------------------------- #
# Renderizacao
# --------------------------------------------------------------------------- #

def render_text(status: dict) -> str:
    state = status["state"]
    prog = status["progress"]
    feature = state.get("feature") or "(nenhum)"
    overall = state.get("status", "idle")
    out = [
        "=" * 78,
        "  ArtPlus - pipeline /auto em tempo real",
        f"  atualizado {status['generated_at']}",
        "=" * 78,
        f"  feature: {feature}   estado geral: {overall}",
        f"  progresso: {prog['done']}/{prog['total']} ({prog['percent']:.0f}%)",
        "",
    ]
    for s in state.get("stages", []):
        meta = STAGE_BY_ID.get(s["id"], {})
        label = meta.get("label", s["id"])
        st = s.get("status", "pending")
        letter = LIGHT.get(st, LIGHT["pending"])[2]
        detail = (s.get("detail") or "")[:55]
        out.append(f"  [{letter}] {label:<34} {st:<9} {detail}")
    if state.get("log"):
        out.append("")
        out.append("  log recente:")
        for e in state["log"][-6:]:
            out.append(f"    {e['time']}  {e['message']}")
    out.append("=" * 78)
    return "\n".join(out)


def render_html(status: dict, features: list[dict] | None = None) -> str:
    """Renderiza o painel HTML. Clicar num card F-### troca o conteudo do painel
    pela visao detalhada daquela feature (sem modal, sem janela)."""
    state = status["state"]
    prog = status["progress"]
    feature = state.get("feature") or "(nenhum)"
    overall = state.get("status", "idle")
    overall_color = {"running": "#d29922", "done": "#3fb950", "failed": "#f85149",
                     "idle": "#8b949e"}.get(overall, "#8b949e")
    overall_txt = {"running": "EM EXECUCAO", "done": "CONCLUIDO", "failed": "FALHOU",
                   "idle": "OCIOSO"}.get(overall, overall.upper())

    # Etapas do /auto
    stage_rows = []
    for s in state.get("stages", []):
        meta = STAGE_BY_ID.get(s["id"], {})
        st = s.get("status", "pending")
        color, txt, _ = LIGHT.get(st, LIGHT["pending"])
        pulse = " pulse" if st == "running" else ""
        detail = html.escape(s.get("detail") or "")
        extra = f'<div class="detail">{detail}</div>' if detail else ""
        stage_rows.append(f"""
        <div class="stage">
          <div class="light{pulse}" style="background:{color};box-shadow:0 0 12px {color}"></div>
          <div class="info">
            <div class="label">{html.escape(meta.get("label", s["id"]))}</div>
            <div class="agent">@{html.escape(meta.get("agent", ""))}</div>
            <div class="desc">{html.escape(meta.get("desc", ""))}</div>
            {extra}
          </div>
          <div class="badge" style="color:{color};border-color:{color}">{txt}</div>
        </div>""")
    stages_html = "\n".join(stage_rows) if stage_rows else '<div class="empty">sem etapas</div>'

    # Todas as features (botoes no topo)
    feature_rows = []
    for f in (features or []):
        fid = f["id"]
        light = f["light"]
        st = f["state"]
        note = html.escape(f.get("note", "") or f.get("detail", ""))
        live = ' live' if fid == feature else ''
        feature_rows.append(f"""
        <div class="feature{live}" style="border-left-color:{light};cursor:pointer"
             data-fid="{fid}" data-state="{st}" data-note="{note}" data-light="{light}"
             onclick="selectFeature('{fid}')">
          <div class="fhead"><span class="fid">{html.escape(fid)}</span>
            <span class="flabel" style="color:{light}">{html.escape(f["label"])}</span></div>
          <div class="fnote">{note}</div>
        </div>""")
    features_html = "\n".join(feature_rows) if feature_rows else '<div class="empty">sem features</div>'

    # JSON embutido para o JS usar (detalhes de cada feature)
    features_json = json.dumps(features or [], ensure_ascii=False).replace("</", "<\\/")

    # Log recente
    log_lines = ""
    for e in (state.get("log") or [])[-12:]:
        log_lines += (f"<div class='logline'><span class='t'>{html.escape(e['time'])}</span> "
                      f"{html.escape(e['message'])}</div>\n")
    if not log_lines:
        log_lines = "<div class='logline dim'>sem eventos ainda</div>"

    filled = int(round(prog["percent"]))
    running_txt = ", ".join(prog["running"]) or "-"
    failed_txt = ", ".join(prog["failed"]) or "nenhuma"

    css = """
  :root { --bg:#0d1117; --card:#161b22; --line:#30363d; --fg:#e6edf3;
           --dim:#8b949e; --acc:#58a6ff; --ok:#3fb950; --warn:#d29922; --bad:#f85149; }
  * { box-sizing:border-box; }
  body { margin:0; padding:24px; background:var(--bg); color:var(--fg);
          font:14px/1.5 "Cascadia Mono", Consolas, ui-monospace, monospace; }
  h1 { font-size:20px; margin:0 0 4px; }
  h2 { font-size:12px; margin:18px 0 8px; color:var(--dim); text-transform:uppercase;
        letter-spacing:1px; }
  .sub { color:var(--dim); font-size:12px; margin-bottom:18px; }
  .top { display:flex; gap:16px; flex-wrap:wrap; margin-bottom:14px; }
  .card { background:var(--card); border:1px solid var(--line); border-radius:10px;
           padding:14px 16px; flex:1; min-width:160px; }
  .card .k { color:var(--dim); font-size:11px; text-transform:uppercase; letter-spacing:1px; }
  .card .v { font-size:24px; font-weight:600; margin-top:6px; }
  .card .n { color:var(--dim); font-size:11px; margin-top:4px; }
  .bar { height:14px; background:#21262d; border:1px solid var(--line);
          border-radius:8px; overflow:hidden; margin:10px 0 4px; }
  .bar > i { display:block; height:100%; width:__FILLED__%;
              background:linear-gradient(90deg,#1f6feb,var(--ok)); transition:width .4s ease; }
  .legend { display:flex; gap:16px; flex-wrap:wrap; margin:8px 0 18px;
             color:var(--dim); font-size:11px; }
  .legend span { display:flex; align-items:center; gap:6px; }
  .dot { width:10px; height:10px; border-radius:50%; display:inline-block; }
  .stages { display:flex; flex-direction:column; gap:10px; }
  .stage { display:flex; align-items:center; gap:14px; background:var(--card);
            border:1px solid var(--line); border-radius:10px; padding:12px 14px; }
  .light { width:16px; height:16px; border-radius:50%; flex-shrink:0; }
  .pulse { animation:pulse 1.2s ease-in-out infinite; }
  @keyframes pulse { 0%,100% { transform:scale(1); opacity:1 }
                      50% { transform:scale(1.35); opacity:.7 } }
  .info { flex:1; min-width:0; }
  .label { font-weight:600; }
  .agent { color:var(--acc); font-size:11px; }
  .desc { color:var(--dim); font-size:11px; }
  .detail { color:var(--warn); font-size:11px; margin-top:4px; }
  .badge { font-size:11px; font-weight:600; padding:4px 8px; border:1px solid;
            border-radius:6px; white-space:nowrap; }
  .grid { display:grid; grid-template-columns:repeat(auto-fill,minmax(190px,1fr)); gap:10px; }
  .feature { background:var(--card); border:1px solid var(--line); border-left:4px solid;
              border-radius:8px; padding:10px 12px; cursor:pointer; }
  .feature.live { outline:2px solid var(--warn); }
  .feature.selected { outline:2px solid var(--acc); }
  .fhead { display:flex; justify-content:space-between; align-items:center; gap:8px; }
  .fid { font-weight:700; }
  .flabel { font-size:10px; font-weight:700; letter-spacing:.5px; }
  .fnote { color:var(--dim); font-size:10px; margin-top:6px; line-height:1.35; }
  .logbox { background:var(--card); border:1px solid var(--line); border-radius:10px;
             padding:12px 14px; max-height:200px; overflow:auto; }
  .logline { font-size:11px; margin:2px 0; }
  .logline .t { color:var(--dim); margin-right:8px; }
  .logline.dim { color:var(--dim); font-style:italic; }
  footer { color:var(--dim); font-size:11px; margin-top:18px; }
  .empty { color:var(--dim); font-style:italic; padding:12px; }
  .detail-panel { background:var(--card); border:1px solid var(--line); border-radius:12px;
                  padding:16px; margin-top:14px; }
  .detail-head { display:flex; justify-content:space-between; align-items:center; gap:12px;
                 margin-bottom:10px; flex-wrap:wrap; }
  .detail-title { font-size:22px; font-weight:700; margin:0; }
  .detail-state { font-size:12px; font-weight:700; padding:4px 10px; border-radius:8px; border:1px solid; }
  .detail-back { background:none; border:1px solid var(--line); color:var(--fg); padding:6px 12px;
                 border-radius:8px; cursor:pointer; font:inherit; }
  .detail-back:hover { border-color:var(--acc); color:var(--acc); }
  .detail-grid { display:grid; grid-template-columns:repeat(auto-fill,minmax(260px,1fr)); gap:10px; margin-top:10px; }
  .detail-k { color:var(--dim); font-size:11px; }
  .detail-k b { color:var(--fg); display:block; font-size:12px; margin-top:2px; word-break:break-word; }
  .detail-h2 { font-size:11px; margin:14px 0 6px; color:var(--dim); text-transform:uppercase; letter-spacing:1px; }
  .detail-list { font-size:12px; margin:4px 0; word-break:break-word; }
"""

    js = """
var FEATURES = __FEATURES_JSON__;
function esc(s) {
  return String(s == null ? '' : s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;');
}
var ORIGINAL_TOP = null;
function captureOriginalTop() {
  if (ORIGINAL_TOP) return;
  var stages = [];
  document.querySelectorAll('.stage').forEach(function(s) {
    var light = s.querySelector('.light');
    var badge = s.querySelector('.badge');
    stages.push({
      lightBg: light ? light.style.background : '',
      lightShadow: light ? light.style.boxShadow : '',
      badgeColor: badge ? badge.style.color : '',
      badgeBorder: badge ? badge.style.borderColor : '',
      badgeText: badge ? badge.textContent : ''
    });
  });
  var subBs = document.querySelectorAll('.sub b');
  ORIGINAL_TOP = {
    featureText: (document.querySelector('.card .v') || {}).textContent || '',
    subFeature: subBs.length > 1 ? subBs[1].textContent : '',
    subLiveFeature: subBs.length > 0 ? subBs[0].textContent : '',
    progressDone: document.querySelectorAll('.card .v')[1] ? document.querySelectorAll('.card .v')[1].textContent : '',
    progressPercent: (document.querySelectorAll('.card .n')[1] || {}).textContent || '',
    barWidth: (document.querySelector('.bar > i') || {}).style.width || '',
    stages: stages
  };
}
function stageDoneFor(fid) {
  for (var i = 0; i < FEATURES.length; i++) {
    if (FEATURES[i].id === fid) return (FEATURES[i].stage_done || 0);
  }
  return 0;
}
function updateTopPanel(fid) {
  captureOriginalTop();
  var f = null;
  for (var i = 0; i < FEATURES.length; i++) {
    if (FEATURES[i].id === fid) { f = FEATURES[i]; break; }
  }
  if (!f) return;
  var done = f.stage_done || 0;
  var total = 10;
  var pct = Math.round((done / total) * 100);
  var cards = document.querySelectorAll('.card');
  if (cards[0]) {
    var v0 = cards[0].querySelector('.v'); if (v0) v0.textContent = fid;
    var n0 = cards[0].querySelector('.n'); if (n0) n0.textContent = 'estado geral: ' + (f.label || '');
  }
  if (cards[1]) {
    var v1 = cards[1].querySelector('.v'); if (v1) v1.textContent = done + '/' + total;
    var n1 = cards[1].querySelector('.n'); if (n1) n1.textContent = pct + '% das etapas concluidas';
  }
  var bar = document.querySelector('.bar > i');
  if (bar) bar.style.width = pct + '%';
  if (cards[2]) {
    var v2 = cards[2].querySelector('.v'); if (v2) v2.textContent = (f.label || '');
    var n2 = cards[2].querySelector('.n'); if (n2) n2.textContent = 'estado: ' + (f.state || '');
  }
  var subBs = document.querySelectorAll('.sub b');
  if (subBs.length > 0) subBs[0].textContent = fid;
  if (subBs.length > 1) { subBs[1].textContent = (f.label || ''); subBs[1].style.color = f.light || '#8b949e'; }
  var stages = document.querySelectorAll('.stage');
  stages.forEach(function(s, idx) {
    var light = s.querySelector('.light');
    var badge = s.querySelector('.badge');
    var isDone = idx < done;
    var color = isDone ? '#3fb950' : '#484f58';
    if (light) { light.style.background = color; light.style.boxShadow = '0 0 12px ' + color; light.classList.remove('pulse'); }
    if (badge) { badge.style.color = color; badge.style.borderColor = color; badge.textContent = isDone ? 'FEITO' : 'PENDENTE'; }
  });
}
function restoreTopPanel() {
  if (!ORIGINAL_TOP) return;
  var cards = document.querySelectorAll('.card');
  if (cards[0]) {
    var v0 = cards[0].querySelector('.v'); if (v0) v0.textContent = ORIGINAL_TOP.featureText;
    var n0 = cards[0].querySelector('.n'); if (n0) n0.textContent = 'estado geral: ' + ORIGINAL_TOP.subFeature;
  }
  var subBs = document.querySelectorAll('.sub b');
  if (subBs.length > 0) subBs[0].textContent = ORIGINAL_TOP.subLiveFeature;
  if (subBs.length > 1) { subBs[1].textContent = ORIGINAL_TOP.subFeature; subBs[1].style.color = ''; }
  if (cards[1]) {
    var v1 = cards[1].querySelector('.v'); if (v1) v1.textContent = ORIGINAL_TOP.progressDone;
    var n1 = cards[1].querySelector('.n'); if (n1) n1.textContent = ORIGINAL_TOP.progressPercent;
  }
  var bar = document.querySelector('.bar > i');
  if (bar) bar.style.width = ORIGINAL_TOP.barWidth;
  var stages = document.querySelectorAll('.stage');
  stages.forEach(function(s, idx) {
    var light = s.querySelector('.light');
    var badge = s.querySelector('.badge');
    var orig = ORIGINAL_TOP.stages[idx];
    if (orig && light) { light.style.background = orig.lightBg; light.style.boxShadow = orig.lightShadow; }
    if (orig && badge) { badge.style.color = orig.badgeColor; badge.style.borderColor = orig.badgeBorder; badge.textContent = orig.badgeText; }
  });
}
var SELECTED_FID = null;
function selectFeature(fid) { setDetailFid(fid); }
function setDetailFid(fid) {
  var f = null;
  for (var i = 0; i < FEATURES.length; i++) {
    if (FEATURES[i].id === fid) { f = FEATURES[i]; break; }
  }
  if (!f) return;
  SELECTED_FID = fid;
  document.querySelectorAll('.feature').forEach(function(el) {
    el.classList.toggle('selected', el.getAttribute('data-fid') === fid);
  });
  updateTopPanel(fid);
}
function closeFeatureDetail() {
  document.querySelectorAll('.feature').forEach(function(el) { el.classList.remove('selected'); });
  restoreTopPanel();
  SELECTED_FID = null;
}
document.addEventListener('keydown', function(e) {
  if (e.key === 'Escape') closeFeatureDetail();
});
setInterval(function() {
  if (SELECTED_FID) return;   // nao recarrega enquanto uma feature esta selecionada
  location.reload();
}, 2000);
"""

    template = """<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ArtPlus - pipeline /auto (tempo real)</title>
<style>__CSS__</style>
<script>__JS__</script>
</head>
<body>
  <h1>ArtPlus &mdash; pipeline /auto (tempo real)</h1>
  <div class="sub">ArtPro+ v24.03.10017 &middot; atualizado __GENERATED__
    &middot; auto-refresh 2s &middot; feature <b>__FEATURE__</b> &middot;
    estado <b style="color:__OVERALL_COLOR__">__OVERALL_TXT__</b></div>

  <h2>Todas as features F-### (estado comprovado)</h2>
  <div class="grid">
__FEATURES__
  </div>

  <div class="top">
    <div class="card"><div class="k">Feature</div>
      <div class="v" style="font-size:18px">__FEATURE__</div>
      <div class="n">estado geral: __OVERALL_TXT__</div></div>
    <div class="card"><div class="k">Progresso</div>
      <div class="v">__DONE__/__TOTAL__</div>
      <div class="n">__PERCENT__% das etapas concluidas</div></div>
    <div class="card"><div class="k">Em execucao</div>
      <div class="v" style="font-size:14px">__RUNNING__</div>
      <div class="n">falhas: __FAILED__</div></div>
  </div>

  <div class="bar"><i></i></div>
  <div class="legend">
    <span><span class="dot" style="background:#3fb950"></span> verde = ja fez</span>
    <span><span class="dot" style="background:#d29922"></span> amarelo = acontecendo agora</span>
    <span><span class="dot" style="background:#f85149"></span> vermelho = ainda nao fez / falhou</span>
  </div>

  <h2>Etapas do /auto</h2>
  <div class="stages">
__STAGES__
  </div>

  <h2>Log recente</h2>
  <div class="logbox">
__LOGS__
  </div>

  <footer>fonte: logs/auto/pipeline-engine-state.json (motor autoritativo) &middot; painel: scripts/pipeline_status.py</footer>
</body>
</html>
"""

    return (template.replace("__CSS__", css.replace("__FILLED__", str(filled)))
                    .replace("__JS__", js.replace("__FEATURES_JSON__", features_json))
                    .replace("__GENERATED__", html.escape(status["generated_at"]))
                    .replace("__FEATURE__", html.escape(feature))
                    .replace("__OVERALL_COLOR__", overall_color)
                    .replace("__OVERALL_TXT__", html.escape(overall_txt))
                    .replace("__DONE__", str(prog["done"]))
                    .replace("__TOTAL__", str(prog["total"]))
                    .replace("__PERCENT__", f"{prog['percent']:.0f}")
                    .replace("__RUNNING__", html.escape(running_txt))
                    .replace("__FAILED__", html.escape(failed_txt))
                    .replace("__STAGES__", stages_html)
                    .replace("__FEATURES__", features_html)
                    .replace("__LOGS__", log_lines))


def write_html(status: dict, root: Path, features: list[dict] | None = None) -> Path:
    path = html_path(root)
    _atomic_write(path, render_html(status, features))
    return path


def write_json(status: dict, root: Path) -> Path:
    p = root / "logs" / "auto" / "status.json"
    _atomic_write(p, json.dumps(status, ensure_ascii=False, indent=2) + "\n")
    return p


# --------------------------------------------------------------------------- #
# Comandos
# --------------------------------------------------------------------------- #

def cmd_begin(root: Path, feature: str) -> int:
    """Reinicia o motor autoritativo para uma feature (reset real, nao simulacao)."""
    st = engine.load_engine_state(root)
    st.update({
        "version": 1, "feature": feature, "stage": "gate_zero", "status": "pending",
        "agent": None, "session_id": None, "attempt": 0,
        "dispatched_at": None, "acknowledged_at": None, "last_heartbeat": None,
        "completed_at": None, "gate_command": None, "exit_code": None,
        "log_path": None, "artifacts": [], "error_class": None, "error_message": None,
        "history": [],
    })
    engine.save_engine_state(root, st)
    write_html(build_status(root), root, derive_features(root))
    print(f"[pipeline] motor resetado para {feature}")
    return 0


def cmd_stage(root: Path, feature: str, stage: str, new_status: str, note: str | None) -> int:
    if stage not in STAGE_BY_ID:
        print(f"[pipeline] ETAPA INVALIDA: {stage} (use: {', '.join(STAGE_BY_ID)})")
        return 2
    if new_status == "running":
        # Transicao real de despacho via motor.
        rc = engine.cmd_dispatch(root, feature, stage, STAGE_BY_ID[stage]["agent"])
    elif new_status == "failed":
        # Transicao real de falha via motor.
        rc = engine.cmd_fail(root, "gate_failed", note or "falha registrada manualmente")
    elif new_status == "done":
        # NAO simula conclusao: exige fluxo do motor (gate aprovado).
        print("[pipeline] recusado: 'done' e' descontinuado; conclusao exige gate aprovado.")
        return 2
    else:
        rc = 2
    write_html(build_status(root), root, derive_features(root))
    return rc


def cmd_finish(root: Path, feature: str) -> int:
    """Nao simula conclusao; exige que o motor reporte status='completed'."""
    st = engine.load_engine_state(root)
    if st.get("status") != "completed":
        print(f"[pipeline] recusado: conclusao exige status 'completed' do motor (gate aprovado). status={st.get('status')}")
        return 2
    write_html(build_status(root), root, derive_features(root))
    print(f"[pipeline] concluido: {feature}")
    return 0


def cmd_idle(root: Path) -> int:
    """Reset autoritativo do motor para idle (real state reset)."""
    st = engine.load_engine_state(root)
    st.update({"feature": None, "stage": None, "status": "idle", "agent": None,
               "session_id": None, "attempt": 0, "history": []})
    engine.save_engine_state(root, st)
    write_html(build_status(root), root, derive_features(root))
    print("[pipeline] motor resetado (idle)")
    return 0


def cmd_watch(root: Path, interval: float) -> int:
    pid_path(root).parent.mkdir(parents=True, exist_ok=True)
    pid_path(root).write_text(str(os.getpid()), encoding="utf-8")
    print(f"[pipeline] watch iniciado (pid {os.getpid()}, {interval}s). Ctrl+C para parar.")
    try:
        while True:
            st = build_status(root)
            write_json(st, root)
            write_html(st, root, derive_features(root))
            time.sleep(max(0.5, interval))
    except KeyboardInterrupt:
        pass
    finally:
        try:
            pid_path(root).unlink()
        except OSError:
            pass
    return 0


def cmd_open(root: Path) -> int:
    """Abre o HTML no navegador padrao do sistema."""
    path = html_path(root)
    if not path.is_file():
        write_html(build_status(root), root, derive_features(root))
    url = path.resolve().as_uri()
    try:
        webbrowser.open(url)
        print(f"[pipeline] aberto: {url}")
    except Exception as exc:
        print(f"[pipeline] falha ao abrir navegador: {exc}")
        print(f"[pipeline] abra manualmente: {path}")
    return 0


def cmd_list_features(root: Path) -> int:
    features = derive_features(root)
    for f in features:
        print(f"  {f['id']:>8}  {f['label']:<20} {f['light']}  {f['detail']}")
    print(f"[pipeline] {len(features)} features")
    return 0


def cmd_once(root: Path) -> int:
    """Gera o HTML uma única vez e sai (modo default)."""
    status = build_status(root)
    features = derive_features(root)
    write_html(status, root, features)
    print(f"[pipeline] HTML gerado: {html_path(root).relative_to(root).as_posix()}")
    return 0


def main() -> int:
    p = argparse.ArgumentParser(description="Painel do pipeline /auto em tempo real")
    p.add_argument("--root", default=None)
    p.add_argument("--text", action="store_true")
    p.add_argument("--json", action="store_true")
    p.add_argument("--html", action="store_true")
    # --watch agora limita o numero de atualizacoes (padrão: 0 = so gera uma vez)
    p.add_argument("--watch", type=int, default=0, metavar="MAX_ATUALIZACOES",
                   help="Atualiza HTML ate N vezes (padrão: 0 = uma unica geracao).")
    p.add_argument("--open", action="store_true", help="abre o HTML no navegador")
    p.add_argument("--begin", metavar="F-###")
    p.add_argument("--advance", nargs=2, metavar=("F-###", "ETAPA"))
    p.add_argument("--done", nargs=2, metavar=("F-###", "ETAPA"))
    p.add_argument("--fail", nargs=2, metavar=("F-###", "ETAPA"))
    p.add_argument("--finish", metavar="F-###")
    p.add_argument("--idle", action="store_true")
    p.add_argument("--list-features", action="store_true")
    p.add_argument("--note", default=None)
    args = p.parse_args()

    root = root_of(args.root)
    (root / "logs" / "auto").mkdir(parents=True, exist_ok=True)
    (root / "docs" / "status").mkdir(parents=True, exist_ok=True)

    if args.begin:
        return cmd_begin(root, args.begin)
    if args.advance:
        return cmd_stage(root, args.advance[0], args.advance[1], "running", args.note)
    if args.done:
        return cmd_stage(root, args.done[0], args.done[1], "done", args.note)
    if args.fail:
        return cmd_stage(root, args.fail[0], args.fail[1], "failed", args.note)
    if args.finish:
        return cmd_finish(root, args.finish)
    if args.idle:
        return cmd_idle(root)
    if args.list_features:
        return cmd_list_features(root)
    if args.open:
        return cmd_open(root)

    # Modo --watch: atualiza N vezes e para (nao fique eternamente)
    if args.watch and args.watch > 0:
        try:
            for i in range(args.watch):
                status = build_status(root)
                features = derive_features(root)
                write_html(status, root, features)
                if i < args.watch - 1:
                    time.sleep(2)  # 2s entre atualizacoes
            print(f"[pipeline] {args.watch} atualizacoes concluidas")
        except KeyboardInterrupt:
            print("[pipeline] interrompido")
        return 0

    # Modo default: gera HTML uma vez e sai
    status = build_status(root)
    features = derive_features(root)
    if args.html:
        pth = write_html(status, root, features)
        print(f"pipeline: {pth.relative_to(root).as_posix()}")
    if args.json:
        pth = write_json(status, root)
        print(pth.read_text(encoding="utf-8"))
    if args.text or not (args.json or args.html):
        print(render_text(status))
    return 0


if __name__ == "__main__":
    sys.exit(main())
