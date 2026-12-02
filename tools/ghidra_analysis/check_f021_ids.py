# -*- coding: utf-8 -*-
"""Verifica, com a logica do proprio gate, que cada ID de F-021 resolve para
um arquivo de evidencia valido (modulo/versao/funcao/confianca)."""
import importlib.util
import os
import sys

REPO = r"H:\Desktop\ArtPlus"
spec = importlib.util.spec_from_file_location("gate", os.path.join(REPO, "scripts", "gate.py"))
gate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gate)

ids_path = os.path.join(REPO, "rag", "evidence", "F-021", "ghidra", "ids.txt")
ids = [l.strip() for l in open(ids_path, encoding="utf-8") if l.strip()]
fid_dir = os.path.join(REPO, "rag", "evidence", "F-021")

bad = 0
for i, fid in enumerate(ids, 1):
    path = gate.find_evidence_file(fid, fid_dir)
    if not path:
        print("FAIL %-38s nao resolve" % fid)
        bad += 1
        continue
    errs = gate.evidence_file_errors(path)
    if errs:
        print("FAIL %-38s %s" % (fid, "; ".join(errs)))
        bad += 1
    else:
        print("ok   %-38s %s" % (fid, os.path.relpath(path, REPO)))

print("total=%d falhas=%d" % (len(ids), bad))
sys.exit(1 if bad else 0)
