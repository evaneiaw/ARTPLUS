# F-021 — DocumentWarp.dll (Warp) — extração estática Ghidra

- Módulo: `DocumentWarp.dll`
- Versão de referência: **24.03.10017**
- Binário: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll`
- Tamanho: 950.192 B
- SHA-256: `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3`
- Projeto Ghidra: `tools/ghidra_projects/DocumentWarp_v240` (import + análise padrão em 2026-12-01; JDK 25 / Ghidra 12.2)
- Export bruto: `tools/ghidra_analysis/DocumentWarp_v240/` (`functions.csv`, `symbols.csv`, `strings.csv`, `decompiled/`, `decompiled_core/`, `decompiled_targets/`, `anchors.txt`)
- Evidência: `rag/evidence/F-021/ghidra/`

> A triagem de 2026-11-19 (`DocumentWarp_AUTO_TRIAGE.md`, 932.392 B, SHA-256 `e6e84e01…`) refere-se a **outro build** e não foi reutilizada.

## Identidade do binário

| Campo | Valor |
|---|---|
| Image base | `0x180000000` |
| SizeOfImage | `0xEA000` |
| Subsistema | Windows GUI (2) |
| DllCharacteristics | `0x160` (DLL dinâmica, NX, no SEH) |
| Compilador (DIE) | MSVC 19.38.33134 — VS 2022 17.8, Runtime C/C++ dinâmico |
| Assinatura | Authenticode PKCS#7 presente |
| Funções analisadas | 2.327 |
| Símbolos | 23.130 |
| Strings definidas | 1.240 |

### Seções

| Seção | VA | VSize | RawPtr | RawSize |
|---|---|---|---|---|
| `.text` | `0x00001000` | `0x00095F9B` | `0x00000400` | `0x00096000` |
| `.rdata` | `0x00097000` | `0x0003815E` | `0x00096400` | `0x00038200` |
| `.data` | `0x000D0000` | `0x0000FF60` | `0x000CE600` | `0x0000E000` |
| `.pdata` | `0x000E0000` | `0x00006BF4` | `0x000DC600` | `0x00006C00` |
| `.rsrc` | `0x000E7000` | `0x000001E0` | `0x000E3200` | `0x00000200` |
| `.reloc` | `0x000E8000` | `0x00001EC8` | `0x000E3400` | `0x00002000` |

Não há sinal de packer/ofuscação: `.text` com entropia normal, `.reloc` intacto, RTTI completo.

## RTTI / classes observadas

`DocumentWarp::WarpModule`, `WarpLayer` (props `DocumentWarp.WarpLayer`, nome de camada `Warp Layer`),
`DocumentWarp::GridInfoResources`, `GridObject`, `WarpedArt`, `WarpGrid`, `Grid`, `GridInfo`,
`GridNode`, `WarpOptions`, `WarpInfo`, `ActionError`, `ComplexConicalLabelParameters`,
`ComplexConicalLabelDebugProperties`, `ComplexConicalWarpGridProperties`, `ConicalLabelParameters`,
e os writers anônimos `WarpGridWriter` e `WarpedArtWriter`.

## Funções → endereço → ID → arquivo

| # | Função | Endereço | ID | Arquivo | Confiança |
|---|---|---|---|---|---|
| 1 | `DocumentWarp::WarpObjects` | `0x18006D960` | `GHIDRA-DocumentWarp-0x18006D960` | `DocumentWarp__0x18006D960.md` | alta |
| 2 | `DocumentWarp::ReleaseWarpedArt` | `0x18006C780` | `GHIDRA-DocumentWarp-0x18006C780` | `DocumentWarp__0x18006C780.md` | alta |
| 3 | `DocumentWarp::WarpedArt::WarpedArt(GridInfo, Transformation, WarpInfo)` | `0x18006F1E0` | `GHIDRA-DocumentWarp-0x18006F1E0` | `DocumentWarp__0x18006F1E0.md` | alta |
| 4 | `DocumentWarp::RegenerateGridObject` | `0x1800657D0` | `GHIDRA-DocumentWarp-0x1800657D0` | `DocumentWarp__0x1800657D0.md` | alta |
| 5 | `DocumentWarp::CreateGridObjectFromWarpGrid` | `0x180029B70` | `GHIDRA-DocumentWarp-0x180029B70` | `DocumentWarp__0x180029B70.md` | alta |
| 6 | `DocumentWarp::PlaceGrid` | `0x18005EAD0` | `GHIDRA-DocumentWarp-0x18005EAD0` | `DocumentWarp__0x18005EAD0.md` | alta |
| 7 | `DocumentWarp::CreateGridFromFile` | `0x180028960` | `GHIDRA-DocumentWarp-0x180028960` | `DocumentWarp__0x180028960.md` | média |
| 8 | `DocumentWarp::SetWarpGrid` | `0x18003A8F0` | `GHIDRA-DocumentWarp-0x18003A8F0` | `DocumentWarp__0x18003A8F0.md` | alta |
| 9 | `GetWarpGridFromParameters` (impl. complexo-conical — `FitGridOnOriginalPaths`, `CreateCompoundsForCreateWarpGrid`, `DistanceBetweenSamplePoints`) | `0x1800219A0` | `GHIDRA-DocumentWarp-0x1800219A0` | `DocumentWarp__0x1800219A0.md` | alta |
| 10 | `GetWarpGridFromParameters(ComplexConicalLabelParameters const&, …)` | `0x180029A20` | `GHIDRA-DocumentWarp-0x180029A20` | `DocumentWarp__0x180029A20.md` | alta |
| 11 | `GetWarpGridFromParameters(ConicalLabelParameters const&)` | `0x180029A40` | `GHIDRA-DocumentWarp-0x180029A40` | `DocumentWarp__0x180029A40.md` | alta |
| 12 | Leitura de `WarpOptions`/parâmetros de warp (`FUN_18006b1f0`, nome não recuperado) | `0x18006B1F0` | `GHIDRA-DocumentWarp-0x18006B1F0` | `DocumentWarp__0x18006B1F0.md` | média |
| 13 | `DocumentWarp::Grid::Grid(Grid::Key)` | `0x180038C50` | `GHIDRA-DocumentWarp-0x180038C50` | `DocumentWarp__0x180038C50.md` | alta |
| 14 | `DocumentWarp::GridNode` (ctor cópia/move, nó de 0xC0) | `0x18000B1E0` | `GHIDRA-DocumentWarp-0x18000B1E0` | `DocumentWarp__0x18000B1E0.md` | alta |
| 15 | `DocumentWarp::GridInfoResources` (lookup de propriedade) | `0x180062450` | `GHIDRA-DocumentWarp-0x180062450` | `DocumentWarp__0x180062450.md` | média |
| 16 | `WarpGridWriter` tag `Esko_WarpGrid` (vftable `0x1800A1B48` +0x08) | `0x18005F620` | `GHIDRA-DocumentWarp-0x18005F620` | `DocumentWarp__0x18005F620.md` | média |
| 17 | `WarpedArtWriter` tag `Esko_WarpedArt` (vftable `0x1800A2670` +0x08) | `0x180064A90` | `GHIDRA-DocumentWarp-0x180064A90` | `DocumentWarp__0x180064A90.md` | média |
| 18 | `DocumentWarp::GetOrCreateWarpLayer` | `0x180054AA0` | `GHIDRA-DocumentWarp-0x180054AA0` | `DocumentWarp__0x180054AA0.md` | alta |
| 19 | `DocumentWarp::IsWarpLayer` | `0x180054DB0` | `GHIDRA-DocumentWarp-0x180054DB0` | `DocumentWarp__0x180054DB0.md` | alta |
| 20 | `DocumentWarp::WarpModule::WarpModule` (registro de factories/writers) | `0x18007A3A0` | `GHIDRA-DocumentWarp-0x18007A3A0` | `DocumentWarp__0x18007A3A0.md` | média |

Índice de IDs: `rag/evidence/F-021/ghidra/ids.txt`.

## Dados de projeto recuperados

### Grade (`DocumentWarp::Grid` / `GridNode`)

- `GridNode` = **0xC0 bytes**: 1 `PointBase<Milli>` obrigatório (24 B) + **4 pontos opcionais**
  (flags em `+0x40`, `+0x68`, `+0x90`, `+0xB8`; dados em `+0x20`, `+0x48`, `+0x70`, `+0x98`).
- Indexação provada em `Grid::GetGridNodeAt` (`0x180039990`):
  `node = *(Grid+0x10) + (row * *(Grid+0x08) + col) * 0xC0`.
  Ou seja `Grid+0x08` = *stride* de linha (nº de colunas) e `Grid+0x10` = vetor de nós.
- `Grid` zera 0x00–0x68 no construtor (`0x180038C50`); `+0x28` é um par de flags;
  `+0x30..0x68` guardam os `shared_ptr` de contorno origem/destino (`Grid::GetBoundaryCompound`).

### Parâmetros de warp (literalmente nomeados no binário)

`WarpOptions`/parâmetros lidos em `0x18006B1F0` com defaults observados:

| Chave | Offset | Default |
|---|---|---|
| `WarpObjects` | `+0x00` | (de `%APPDATA%`; senão 0) |
| `WarpEpsilonDistance` | `+0x08` | `1e-3` (`0x3F50624DD2F1A9FC`) |
| `WarpSampleDistance` | `+0x10` | (sem default explícito na função) |
| `MinimumImageResolution` | `+0x28` | `300.0` (`0x4072C00000000000`) |
| `CreateCompoundFromWarpGrid` | `+0x30` (byte) | bool |
| `ExecuteInMultipleThreads` | `+0x31` (byte) | bool |

`DocumentWarp::WarpOptions::WarpOptions` (`0x180069430`) inicializa `{300.0, 2, 0}` (0x18 B);
é um recorte do conjunto acima — **inferência**, não há tipo completo recuperado.

### Serialização

| Elemento | Onde |
|---|---|
| `Esko_WarpGrid` | tag do `WarpGridWriter` (`0x18005F620`), vftable `0x1800A1B48`, registrado em `WarpModule` |
| `Esko_WarpedArt` | tag do `WarpedArtWriter` (`0x180064A90`), vftable `0x1800A2670`, registrado em `WarpModule` |
| `DocumentWarp::GridInfoResources` | propriedade de documento (`0x180062450`) |
| `Artpro Warp File V1.0` | formato de arquivo de grade lido por `CreateGridFromFile`/`PlaceGrid` |

### Fluxo de aplicação do warp

`WarpObjects` (`0x18006D960`) → `LayerVisitor` (seleção) → `0x18006B1F0` (opções) →
`0x18006CC80`/`0x18006CB70` (coleta) → `0x18006AB40` (monta grade + transformação) →
`0x180056A70` (aplica nos objetos com `CloneStrategy`) → `0x180073760` (gera `WarpGrid`) →
`WarpedArt::ctor` (grupo `0x1FE`, 0x3D0 B) → `0x180074780` (finaliza) →
`DocumentEdit::InsertObjectOnTop`/`Group::AddOnTop`.
`ReleaseWarpedArt` (`0x18006C780`) desfaz com grupo auxiliar `0x1FF` e `DocumentEdit::Delete`.

## Blocks e limites desta passada

- Nenhum comando de UI foi localizado **dentro** de `DocumentWarp.dll`: o DLL é módulo de
  documento (não há resource de menu/dialog além de `.rsrc` de 0x1E0 B) e a superfície de
  comando (Action/menu) vive em outro módulo. Não foi possível, nesta passada, provar
  qual binário hospeda a UI de Warp — **pendente**, não é ausência comprovada.
- `FitGridOnOriginalPaths`, `CreateCompoundsForCreateWarpGrid` e `DistanceBetweenSamplePoints`
  aparecem como **rótulos de instrumentação** dentro de `0x1800219A0`; não existem como funções
  exportadas distintas neste build.
- `CreateCompoundFromWarpGrid` também aparece como **chave de opção** em `0x18006B1F0`, além de
  nome usado em `WarpGrid`/`YAGL`.
- Funções `FUN_*` tiveram papel inferido por campos, literais e vizinhança de chamadas;
  estão marcadas como inferência no cabeçalho de cada arquivo.
