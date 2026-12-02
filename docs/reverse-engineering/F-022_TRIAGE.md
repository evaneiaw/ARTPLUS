# F-022 — Ink Eater Areas

Bootstrap de engenharia reversa da funcionalidade **Ink Eater Areas** do ArtPro+ v24.03.10017.

| Item | Valor |
|---|---|
| Módulo principal | `DocumentInkEater.dll` |
| SHA-256 | `F6CD6B7D14AB26195E8B2627E76AD091EEC54752B5373755BFFCDCB42F2E162F` |
| Tamanho | 103 856 bytes |
| Versão de referência | 24.03.10017 |
| Evidência REA | [`rag/evidence/F-022/rea/DocumentInkEater_v240_TRIAGE.md`](../../rag/evidence/F-022/rea/DocumentInkEater_v240_TRIAGE.md) |
| Manifest | [`rag/evidence/F-022/manifest.json`](../../rag/evidence/F-022/manifest.json) |
| Fontes brutas | `rag/sources/DocumentInkEater_v240.{diec.json,strings.raw.txt,strings.txt}` |
| UI no clone | `src/ui/main_window.cpp` — `Prepress > Ink Eater Areas` (desabilitado) |

## Resumo medido

- PE32+ x64, MSVC 19.38.33134, CRT dinâmico, 6 seções, 249 `RUNTIME_FUNCTION` em `.pdata`, Authenticode Esko (Sectigo, 2024-03-12).
- **2 exports**: `DocumentInkEater::GetInkEaterArea` (`0x180003530`) e `DocumentInkEater::GetInkEaterPaint` (`0x18000BCA0`).
- **189 imports** em 17 DLLs (Document 76, YAGL 18, DocumentLayout 14, DocumentScanConverter 10, DocumentStructuralDesign 6, DocumentMarks 3, DocumentEdit 3, runtime 91).
- **1 importador**: `NDLModelLocal.dll` (`CreateInkEaterAreaAction`, `ApplyInkEaterPaintAction`, `InkEaterImpl`).
- Nenhuma string de UI, nenhuma classe RTTI `InkEater` — é camada de cálculo, não de interface.

## Alvos prioritários para o Ghidra

1. `0x180003530` `GetInkEaterArea` — reconstruir `AreaOptions`.
2. `0x18000BCA0` `GetInkEaterPaint` — reconstruir `PaintOptions` e o `bool` sem nome.
3. `StationCompoundGetter::CollectGridStationCompounds` (namespace anônimo `?A0x9e634229`) — visitor da área de estação.
4. `ApplyInkEaterPaintAction::VisitContent` e `InkEaterImpl::CreateInkEaterArea` em `NDLModelLocal.dll`.

## Lacunas abertas

Layout/defaults/unidades de `AreaOptions`/`PaintOptions`; semântica do `bool`; rótulo e estado habilitado do menu (comportamento); presets `Strategy`/`Range`.
