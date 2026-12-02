# F-021 — Warp (`DocumentWarp.dll`), índice de triagem

Feature: **F-021 — Warp** (bootstrap estático iniciado em 2026-12-01).
Versão de referência: **24.03.10017**.

| Item | Valor |
|---|---|
| Binário | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| Tamanho | 950 192 bytes |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |
| Evidência | `rag/evidence/F-021/rea/DocumentWarp_v240_TRIAGE.md` |
| Manifest | `rag/evidence/F-021/manifest.json` |
| Brutos | `rag/sources/DocumentWarp_v240.diec.json`, `.strings.raw.txt`, `.strings.txt`, `.exports.txt` |

## Resumo de uma linha

`DocumentWarp.dll` é o **motor de warp** do ArtPro+ 24.03 (PE64/MSVC 19.38, assinado Esko): 176 exports C++ nomeados (`WarpObjects`, `CreateGridFromFile`, `CreateGridObjectFromWarpGrid`, `PlaceGrid`, `GetOrCreateWarpLayer`, `WarpModule`), 853 imports em 25 DLLs (todas Esko/CRT/boost — **nenhum Qt**), e nenhum recurso de UI.

## Mapa rápido

- **Ciclo mínimo**: `WarpObjects` `0x18006d960` → `WarpedArt::WarpedArt` `0x18006f1e0`; entrada por `CreateGridFromFile` `0x180028960` / `CreateGridObjectFromWarpGrid` `0x180029b70` / `PlaceGrid` `0x18005ead0`.
- **Warp layer**: `GetOrCreateWarpLayer` `0x180054aa0`, `IsWarpLayer` `0x180054db0`, `FlattenLayers` `0x180055600`, `ReleaseWarpedArt` `0x18006c780`.
- **Grid**: `Grid::Grid(Key)` `0x180038c50`, `GridFactory` (`0x18003bcd0`, `Smooth` `0x18003e4b0`), `Grid::GetBoundaryCompound` `0x180039850`.
- **Parâmetros/tolerâncias**: chaves de opções em `strings.txt` L242-251 (`WarpSampleDistance`, `WarpEpsilonDistance`, `ClipOnBoundary`, `RasterizeResolution`, `NoiseForShadings`, `MinimumImageResolution`, `SleeveMode`, `CreateCompoundFromWarpGrid`, `ExecuteInMultipleThreads`) e config `Warp.cfg` L179-184 (`FitGridOnOriginalPaths`, `DistanceBetweenSamplePoints`, `UseSmoothenedPaths`, `UseOvershootPaths`, `CreateCompoundsForCreateWarpGrid`). **Valores/defaults são desconhecidos** — não implementar por nome.

## Divergência registrada

A triagem automática de **2026-11-19** (`DocumentWarp_AUTO_TRIAGE.md`) descreve **outro arquivo**: 932 392 B, SHA `e6e84e01…`, MSVC 19.41/VS 17.11. Não é o binário instalado hoje e **não deve ser usada como evidência** da v24.03.10017 medida aqui.

## Pendências (dono)

| Pendência | Dono |
|---|---|
| Decompilar P1→P5 e emitir `GHIDRA-DocumentWarp-*` | `ghidra` |
| Medir UI `Warp` na v24.03.10017 (toolbar + `Prepress > Warp`) | `comportamento` |
| Descobrir qual módulo importa `WarpObjects` (UI ↔ motor) | `rea` (próxima passada, `scan_binary.py`) |
