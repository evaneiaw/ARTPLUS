# DocumentEdit.dll — Índice de funções (F-012)

- **Binário (referência v24.03.10017)**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **SHA-256**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Tamanho**: 1557936 bytes
- **Versão de referência**: 24.03.10017
- **Data da análise**: 2026-11-26
- **Fonte de evidência**: REA MCP (`open_binary` + `analyze_function`/`procedure_pseudo_code`) sobre o binário v240; provider Ghidra 12.2 (REA session). Evidências individuais em `rag/evidence/F-012/ghidra/`.

## Cobertura

| Grupo | IDs GHIDRA | Observação |
|---|---|---|
| Z-order / Restructure | `GHIDRA-DocumentEdit-0x1800b6630`, `GHIDRA-DocumentEdit-0x18000f780`, `GHIDRA-DocumentEdit-0x18000f9f0`, `GHIDRA-DocumentEdit-0x1800b7310`, `GHIDRA-DocumentEdit-0x1800b75b0` | Base RestructureAction + 4 ações de ordenação |
| Stroke / Path | `GHIDRA-DocumentEdit-0x1800c2940`, `GHIDRA-DocumentEdit-0x1800c5880` | StrokableAction e StrokePropertiesAction |
| Expander | `GHIDRA-DocumentEdit-0x180038f00` | Inserção de objeto clonado na expansão |
| Change collector | `GHIDRA-DocumentEdit-0x1800132d0` | Registro de mudança de objeto/FormPaint |
| Export gravura | `GHIDRA-DocumentEdit-0x180041d20` | Pipeline ExportGravureTIFF |

## Funções analisadas

### Z-order / Restructure

| ID | Endereço | Nome | Confiança | Descrição curta | Evidência |
|---|---|---|---:|---|---|
| `GHIDRA-DocumentEdit-0x1800b6630` | `0x1800b6630` | `DocumentEdit::RestructureAction::DoActionSelf` | alta | Itera objetos coletados, invalida/restaura transformação, chama hook virtual de reestruturação por objeto e notifica DynamicObjectController (extracted/parent changed). | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800b6630.md` |
| `GHIDRA-DocumentEdit-0x18000f780` | `0x18000f780` | `DocumentEdit::BringForwardAction::DoRestructureActionSelf` | alta | Move objeto uma posição para frente: testa elegibilidade via callback, `ExtractFromParent` + `InsertAfter` no irmão anterior. | `rag/evidence/F-012/ghidra/DocumentEdit__0x18000f780.md` |
| `GHIDRA-DocumentEdit-0x18000f9f0` | `0x18000f9f0` | `DocumentEdit::BringToFrontAction::DoRestructureActionSelf` | alta | Move objeto para topo do container imediato (Group ou Content raiz) via `AddOnTop`. | `rag/evidence/F-012/ghidra/DocumentEdit__0x18000f9f0.md` |
| `GHIDRA-DocumentEdit-0x1800b7310` | `0x1800b7310` | `DocumentEdit::SendBackwardAction::DoRestructureActionSelf` | alta | Move objeto uma posição para trás: callback de elegibilidade, `ExtractFromParent` + `InsertBefore` no irmão seguinte. | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800b7310.md` |
| `GHIDRA-DocumentEdit-0x1800b75b0` | `0x1800b75b0` | `DocumentEdit::SendToBackAction::DoRestructureActionSelf` | alta | Move objeto para fundo do container imediato; insere antes do primeiro child ou usa `AddOnTop` em container vazio. | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800b75b0.md` |

### Stroke / Path

| ID | Endereço | Nome | Confiança | Descrição curta | Evidência |
|---|---|---|---:|---|---|
| `GHIDRA-DocumentEdit-0x1800c2940` | `0x1800c2940` | `DocumentEdit::StrokableAction::DoActionSelf` | alta | Valida strokables/rejeitados, reporta/lança `StrokableError`, aplica hook `DoStrokableActionSelf` e invalida com `WhatFlags`. | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800c2940.md` |
| `GHIDRA-DocumentEdit-0x1800c5880` | `0x1800c5880` | `DocumentEdit::StrokePropertiesAction::DoStrokableActionSelf` | alta | Aplica width/join/cap/miter/dash/paint em strokable; suporta modo escala proporcional por `GetMeanScaleFactor`. | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800c5880.md` |

### Expander

| ID | Endereço | Nome | Confiança | Descrição curta | Evidência |
|---|---|---|---:|---|---|
| `GHIDRA-DocumentEdit-0x180038f00` | `0x180038f00` | `DocumentEdit::Expander::InsertClonedObject` | alta | Insere objeto clonado no topo do Content raiz ou do Group atual da pilha de expansão. | `rag/evidence/F-012/ghidra/DocumentEdit__0x180038f00.md` |

### Change collector / erros

| ID | Endereço | Nome | Confiança | Descrição curta | Evidência |
|---|---|---|---:|---|---|
| `GHIDRA-DocumentEdit-0x1800132d0` | `0x1800132d0` | `DocumentEdit::ChangeCollectorExtension::RecordObjectChange` | alta | Resolve FormPaint→Content no ContentTracker e acumula `ObjectWhatFlags` por objeto no mapa interno da extensão. | `rag/evidence/F-012/ghidra/DocumentEdit__0x1800132d0.md` |

### Export gravura

| ID | Endereço | Nome | Confiança | Descrição curta | Evidência |
|---|---|---|---:|---|---|
| `GHIDRA-DocumentEdit-0x180041d20` | `0x180041d20` | `DocumentEdit::ExportGravureTIFF` | média | Pipeline de exportação gravura/TIFF: ambiente ArtSc, coleta/raster/resample, escrita de strips TIFF, progresso e propriedades exportadas. | `rag/evidence/F-012/ghidra/DocumentEdit__0x180041d20.md` |

## Limitações

- Análise focada em 10 funções-alvo de alto sinal (triagem apontou 625 exports). Não cobre toda a superfície de DocumentEdit.
- Endereços/nomes obtidos via REA+Ghidra provider no binário v240; não houve import próprio concluído em projeto Ghidra dedicado nesta execução (uma importação headless foi iniciada em background para `ArtProPlus_DocumentEdit_v240`, mas a evidência aqui reportada usa REA com SHA-256 confirmado).
- `ExportGravureTIFF` é grande e com value-flow truncado; evidência é de média confiança no detalhe interno.
- Sem evidência comportamental GUI (fora do escopo desta tarefa).
- Sem `manifest.json` (por instrução do despacho).
