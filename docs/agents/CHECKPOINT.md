checkpoint_20261201_f023_fechada:
  - data: 2026-12-01 23:00
  - F-023 Placed Art: auditado; laudo r2 docs/audit/F-023-audit-20261201-r2.md APROVADO COM RESSALVAS (token 6A6709BB6FCCB0512C2262E275D36387C42E068C857543151EB185927646E86E, --stage audit rc0)
  - evidencia: 13 IDs GHIDRA-DocumentPlacedArt + CAP-20261201-11 (22 shots); codigo src/prepress/placed_art.h/.cpp (place PDF, clip por page box no canvas/export, unlink/embed, metadata, undo `Place PDF files`/`Unlink Placed Art`); File > Place File ligado; painel/dialogos ausentes (LEI MAXIMA); 16 slots; teste PlacedArtF023Tests 16 slots; F-023.test.json sha 31C5C9BD; build 20261201-222525 rc0
  - cascata reemitida: F-005 r6, F-010 r6, F-014 r7, F-015 r6, F-019 r3, F-020 r7; gate --inventory exit 0 (21 features, 18 auditadas)