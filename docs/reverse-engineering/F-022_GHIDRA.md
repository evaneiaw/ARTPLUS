# F-022 — DocumentInkEater.dll — analise Ghidra (v24.03.10017)

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentInkEater.dll`
**Tamanho:** 103.856 bytes
**SHA-256:** `F6CD6B7D14AB26195E8B2627E76AD091EEC54752B5373755BFFCDCB42F2E162F`
**Projeto Ghidra:** `tools/ghidra_projects/DocumentInkEater_v240` (Ghidra 12.2, JDK 25, analise padrao)
**Saida bruta:** `tools/ghidra_analysis/DocumentInkEater_v240_dec/`, `rag/ghidra/exports/DocumentInkEater.dll/`
**Evidencia:** `rag/evidence/F-022/ghidra/`

## Identidade do binario

| item | valor |
|---|---|
| Arquitetura | PE32+ x86-64 (`machine=0x8664`), 6 secoes |
| Image base | `0x180000000` |
| `.text` | VA `0x001000`, VSize `0x00D5FA` |
| `.rdata` | VA `0x00F000`, VSize `0x00753E` |
| `.data` | VA `0x017000`; `.pdata` VA `0x018000`; `.rsrc` VA `0x019000`; `.reloc` VA `0x01A000` |
| Mandato | `asInvoker` (manifest em `.rsrc`) |
| Funcoes recuperadas | 310 |
| Exports | **2** (`GetInkEaterArea`, `GetInkEaterPaint`) |
| Strings | 230 (todas de CRT/`asio`/RTTI/nomes de modulo — **nenhuma string de UI**) |
| Dependencias | `Document.dll`, `YAGL.dll`, `ArtProKernel`-side (`DocumentEdit`), `MSVCP140`, `VCRUNTIME140`, `WS2_32` |

## RTTI / classes

| classe | vftables | RTTI |
|---|---|---|
| `_anon_9E634229::StationCompoundGetter` | `0x18000fee8`, `0x180010028`, `0x180010048`, `0x180010068`, `0x180010088` (base + 4 bases tipadas) | `Type_Descriptor` @ `0x180017520`; descriptores @ `0x180010850`, `0x180010b20`..`0x180010b98` |
| lambda `StationCompoundGetter::CollectGridStationCompounds(Group const&, shared_ptr<Compound> const&)` | `0x180010218` | `Type_Descriptor` @ `0x180017660` |

Nao existe export de fabrica (`Create`) nem classe `InkEater`/`InkEaterModule` neste modulo:
a API publica e **duas funcoes livres** no namespace `DocumentInkEater`.

## Funcoes analisadas

| funcao | endereco | ID | arquivo | confianca |
|---|---|---|---|---|
| `DocumentInkEater::GetInkEaterArea` (export) | `0x180003530` | `GHIDRA-DocumentInkEater-0x180003530` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x180003530.md` | alta |
| `DocumentInkEater::GetInkEaterPaint` (export) | `0x18000bca0` | `GHIDRA-DocumentInkEater-0x18000bca0` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x18000bca0.md` | alta |
| wrapper `YAGL::Private::FrontMinusBack` | `0x180001b60` | `GHIDRA-DocumentInkEater-0x180001b60` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x180001b60.md` | alta |
| `StationCompoundGetter` — Station com `Spread`+`Intersect` | `0x180002be0` | `GHIDRA-DocumentInkEater-0x180002be0` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x180002be0.md` | alta |
| forma de `DocumentStructuralDesign::Station` (PrintSide/PageBox) | `0x1800039b0` | `GHIDRA-DocumentInkEater-0x1800039b0` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x1800039b0.md` | alta |
| construcao do gradiente com suavizacao de stops | `0x180009d10` | `GHIDRA-DocumentInkEater-0x180009d10` | `rag/evidence/F-022/ghidra/DocumentInkEater__0x180009d10.md` | media |

## Contrato observado (o que o clone precisa reproduzir)

### Area de ink eater

`GetInkEaterArea(pageContent, baseCompound, AreaOptions) -> shared_ptr<Compound>`:

1. percorre o `PageContent` com um visitor que herda de `ConstVisitorBase` +
   `ConstVisitor<Grid>`, `<StaticGrid>`, `<DynamicMark>`, `<StructuralDesign::Station>`;
2. converte cada estacao/grid em compound (mascara ou `PageBox` de instancia de formulario),
   opcionalmente expandido por `YAGL::Spread` com a distancia de `AreaOptions` e
   opcionalmente intersectado;
3. combina tudo com o compound base via `YAGL::Private::FrontMinusBack`;
4. se nada foi coletado, retorna `shared_ptr` nulo.

`AreaOptions` (32 bytes, offsets inferidos): `+0x00 int mode` (0=mascara de Station,
1=variante 3, 2=variante 0), `+0x08 YAGL::Join`, `+0x10 double distancia`,
`+0x18 bool` (variante de mascara antes do spread).

### Pintura de ink eater

`GetInkEaterPaint(content, layerFilter, flag, objectFilter, paths, PaintOptions)
-> shared_ptr<AxialShadingPaint>`:

1. retorna nulo se `paths` vazio ou se `PaintOptions` indicar menos de 2 elementos;
2. coleta duas listas paralelas por camada/objeto; se forem identicas, retorna nulo;
3. constroi o gradiente axial suavizando os stops (1/2/5 passadas; passo 5%/15%/40%);
4. aplica `DocumentEdit::ApplyPaintToRotatedBoundingBox`, girando 90 graus quando o eixo e vertical.

`PaintOptions` (offsets observados): `+0x28 int passMode` (1/2/5), `+0x2c int stepMode` (5/15/40%),
`+0x30 float limite de posicao`, `+0x34 float/bool normalizar`.

## Serializacao / visitor / UI

- **Serializacao:** nenhuma neste modulo (sem strings de schema, sem escrita de arquivo).
- **Visitor:** presente e central — `StationCompoundGetter` (RTTI confirmado acima).
- **UI:** nenhuma string de dialogo/mensagem; o modulo nao exibe nada (evidencia negativa na
  tabela completa de 230 strings).

## Nao coberto nesta sessao (limite de tempo)

- `FUN_18000c3c0` (montagem final do `AxialShadingPaint` com `Factory`/`SetPoints`/`SetFunction`),
  `FUN_18000a6f0` (coleta por camada, 7 args) e `FUN_18000b020` (14 KB) — decompilados em
  `tools/ghidra_analysis/DocumentInkEater_v240_dec/`, **sem** arquivo de evidencia dedicado.
- `FUN_180003480` (variantes de forma chamadas por `AreaOptions.mode`).
- Semantica de `YAGL::Private::FrontMinusBack` e de `YAGL::Spread` (vivem em `YAGL.dll`).
- Unidades (mm) nao confirmadas no binario: o sistema de coordenadas e
  `YAGL::MilliPointCoordinateSystem`, mas nao ha conversao visivel.

## Comando de reprodutibilidade

```powershell
$env:JAVA_HOME='C:\Program Files\Eclipse Adoptium\jdk-25.0.5.8-hotspot'
& 'H:\Desktop\ArtPlus\tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat' `
  'H:\Desktop\ArtPlus\tools\ghidra_projects' 'DocumentInkEater_v240' `
  -import 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentInkEater.dll' `
  -scriptPath 'H:\Desktop\ArtPlus\scripts\ghidra_scripts' -postScript ExportFunctions.java
```
