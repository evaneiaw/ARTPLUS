# F-020 — DocumentDimensions.dll (Ghidra 12.2, v24.03.10017)

Índice das funções extraídas estaticamente do módulo `DocumentDimensions.dll` da instalação de
referência **v24.03.10017** (`C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`).

- Binário: `DocumentDimensions.dll`, 194.992 bytes
- SHA-256: `C3B59A54DB18513934619ACC4EA732694A6A6504C1238A104CBB370B11F01DFB`
- Projeto Ghidra: `tools/ghidra_projects/DocumentDimensions_v240` (criado nesta sessão)
- Evidência: `rag/evidence/F-020/ghidra/` (um `.md` por função + `ids.txt`)
- Export bruto do projeto: `rag/evidence/F-020/ghidra/_raw/DocumentDimensions/`
  (`info.txt`, `sections.csv`, `functions.csv`, `exports.csv`, `externals.csv`, `rtti.csv`,
  `strings.csv`, `string_xrefs.csv`)

## Identidade (fatos medidos)

| Item | Valor |
|---|---|
| Formato | PE64, Microsoft Visual C/C++ 19.38.33134 (VS 2022 17.8), linker 14.38.33134 |
| Image base | `0x180000000` |
| Máquina de análise | x86:LE:64:default, compilador `windows` |
| Seções | `.text` 0x110000 B, `.rdata` 0x10000 B, `.data` 0x2000 B, `.pdata` 0x2000 B, `.rsrc` 0x1000 B, `.reloc` 0x1000 B |
| Funções identificadas | 826 |
| Símbolos | 4.522 |
| Entradas de export | 214 (~70 nomes desmangalados de `DocumentDimensions`/`ArtDoc`) |
| Strings definidas | 503 (110 com xref a partir de palavras-chave do domínio) |
| Símbolos RTTI/vftable/classe | 487 (RTTI Found=true) |

> Observação de triagem: `scripts/inspect_pe.py` reporta seções com `RawPtr/RawSize` absurdos para
> este arquivo (ex.: `.text` RawSize 0x12D2400). O cabeçalho real lido pelo Ghidra e pelo DIE
> (`PE64`, 194.992 B, análise concluída sem erro) mostra as seções da tabela acima. Não há sinal de
> packer/criptografia (DIE: `Microsoft Linker` + `Authenticode`, entropia normal, `.text`
> executável com 23.251 instruções). Divergência registrada, não bloqueante.

## Modelo de classes observado (nomes demangalados do export table)

Namespace real: **`DocumentDimensions`**. Classes públicas exportadas:

- `DocumentDimensions::Box` — objeto de conteúdo (vftable `0x18001e418` /
  `0x18001e480`), construído por `Box(PrivateKey, BoxProperties)`, clonável, visitável
  (`Accept`/`Clone`), expõe `GetBoxProperties`.
- `DocumentDimensions::Box::Factory` — construtor/gerador do objeto: acumula parâmetros
  (`SetDimension`, `SetBoxOrigin`, `SetArrowHead`, `SetPrecision`, `SetUnit`,
  `SetRepresentationRectangle`, `SetRowHeights`, `SetColumnWidths`, margens e
  `*ClearDistance`, `SetLineStyle/LineWidth`, `SetFont/FontSize`, `SetSeparationName`,
  `SetRemoveZeros`, `SetDoMark*Side`) e produz o conteúdo em `GetResult()`.
- `DocumentDimensions::DimensionsModule` — módulo registrável (`Create`, `GetName`,
  `kModuleID` em `0x18001e550`), nome devolvido: `"Dimensions module"`.
- `DocumentDimensions::RowsAndColumnsCorrectedError` — erro de correção de linhas/colunas
  (usado em `GetResult`).
- `ArtDoc::Visitor<DocumentDimensions::Box>` / `ConstVisitor<...>` — visitantes do objeto.

Assinaturas de geração evidenciadas (mangled, export table):

- `AddDimensionArrow(PointBase const&, PointBase const&, CoordinateBase const&, CoordinateBase const&, bool, string const&)`
- `AddGridLine(PointBase const&, PointBase const&)`
- `GetDistanceString(CoordinateBase const&, bool) -> string`
- `GetResult() -> unique_ptr<Box>`

Unidades: todas as coordenadas usam `YAGL::MilliPointCoordinateSystem` (milímetros);
a formatação de texto usa `Localization::Unit` (`SetUnit`), `Localization::Quantity`,
`Localization::MillimeterUnit` e `Localization::GetString`.

## Funções com evidência (28)

| Função | Endereço | ID | Arquivo | Confiança |
|---|---|---|---|---|
| `Box::Factory::GetResult` (gerador do objeto) | `0x18000b630` | `GHIDRA-DocumentDimensions-0x18000b630` | `DocumentDimensions__0x18000b630.md` | alta |
| `Box::Factory::GetDistanceString` (texto/precisão/unidade) | `0x18000b3c0` | `GHIDRA-DocumentDimensions-0x18000b3c0` | `DocumentDimensions__0x18000b3c0.md` | alta |
| `Box::Factory::AddDimensionArrow` (linha de extensão + setas + texto) | `0x18000af10` | `GHIDRA-DocumentDimensions-0x18000af10` | `DocumentDimensions__0x18000af10.md` | alta |
| `Box::Factory::AddGridLine` (linha de grade como `Path`) | `0x18000b0d0` | `GHIDRA-DocumentDimensions-0x18000b0d0` | `DocumentDimensions__0x18000b0d0.md` | alta |
| `Box::Factory::Factory` (ctor; defaults vêm de `BoxProperties`) | `0x18000a6d0` | `GHIDRA-DocumentDimensions-0x18000a6d0` | `DocumentDimensions__0x18000a6d0.md` | alta |
| `Box::Box` (ctor público `PrivateKey` + `BoxProperties`) | `0x18000a390` | `GHIDRA-DocumentDimensions-0x18000a390` | `DocumentDimensions__0x18000a390.md` | alta |
| `Box::Box` (ctor de clone) | `0x18000a290` | `GHIDRA-DocumentDimensions-0x18000a290` | `DocumentDimensions__0x18000a290.md` | media |
| `Box::~Box` | `0x18000a820` | `GHIDRA-DocumentDimensions-0x18000a820` | `DocumentDimensions__0x18000a820.md` | media |
| `Box::Clone` | `0x18000b360` | `GHIDRA-DocumentDimensions-0x18000b360` | `DocumentDimensions__0x18000b360.md` | media |
| `Box::Accept` (visitor) | `0x18000adb0` | `GHIDRA-DocumentDimensions-0x18000adb0` | `DocumentDimensions__0x18000adb0.md` | media |
| `Box::GetBoxProperties` | `0x18000b3b0` | `GHIDRA-DocumentDimensions-0x18000b3b0` | `DocumentDimensions__0x18000b3b0.md` | alta |
| `Factory::SetDimension` | `0x18000d3d0` | `GHIDRA-DocumentDimensions-0x18000d3d0` | `DocumentDimensions__0x18000d3d0.md` | alta |
| `Factory::SetBoxOrigin` | `0x18000d370` | `GHIDRA-DocumentDimensions-0x18000d370` | `DocumentDimensions__0x18000d370.md` | alta |
| `Factory::SetArrowHead` | `0x18000d340` | `GHIDRA-DocumentDimensions-0x18000d340` | `DocumentDimensions__0x18000d340.md` | alta |
| `Factory::SetPrecision` | `0x18000d540` | `GHIDRA-DocumentDimensions-0x18000d540` | `DocumentDimensions__0x18000d540.md` | alta |
| `Factory::SetUnit` | `0x18000d640` | `GHIDRA-DocumentDimensions-0x18000d640` | `DocumentDimensions__0x18000d640.md` | alta |
| `Factory::SetRepresentationRectangle` | `0x18000d560` | `GHIDRA-DocumentDimensions-0x18000d560` | `DocumentDimensions__0x18000d560.md` | alta |
| `Factory::SetRowHeights` | `0x18000d5b0` | `GHIDRA-DocumentDimensions-0x18000d5b0` | `DocumentDimensions__0x18000d5b0.md` | alta |
| `Factory::SetColumnWidths` | `0x18000d390` | `GHIDRA-DocumentDimensions-0x18000d390` | `DocumentDimensions__0x18000d390.md` | alta |
| `Factory::SetSeparationName` | `0x18000d5f0` | `GHIDRA-DocumentDimensions-0x18000d5f0` | `DocumentDimensions__0x18000d5f0.md` | alta |
| `Factory::SetFontSize` | `0x18000d4f0` | `GHIDRA-DocumentDimensions-0x18000d4f0` | `DocumentDimensions__0x18000d4f0.md` | alta |
| `DimensionsModule::Create` | `0x18000db60` | `GHIDRA-DocumentDimensions-0x18000db60` | `DocumentDimensions__0x18000db60.md` | alta |
| `DimensionsModule::DimensionsModule` | `0x18000d930` | `GHIDRA-DocumentDimensions-0x18000d930` | `DocumentDimensions__0x18000d930.md` | media |
| `DimensionsModule::GetName` | `0x18000dbd0` | `GHIDRA-DocumentDimensions-0x18000dbd0` | `DocumentDimensions__0x18000dbd0.md` | alta |
| `FUN_180011840` (leitor `dimension.bounds`) | `0x180011840` | `GHIDRA-DocumentDimensions-0x180011840` | `DocumentDimensions__0x180011840.md` | media |
| `FUN_180012620` (validador de `ArrowHead`) | `0x180012620` | `GHIDRA-DocumentDimensions-0x180012620` | `DocumentDimensions__0x180012620.md` | media |
| `FUN_180015460` (grupo `Dimensions and text`) | `0x180015460` | `GHIDRA-DocumentDimensions-0x180015460` | `DocumentDimensions__0x180015460.md` | media |
| `FUN_180016bf0` (escritor `id:dimension.bounds`) | `0x180016bf0` | `GHIDRA-DocumentDimensions-0x180016bf0` | `DocumentDimensions__0x180016bf0.md` | media |

## Contrato de dados medido (fatos, não inferência)

`Factory` (offsets absolutos no objeto, vistos no pseudocódigo):

| Offset | Campo | Evidência |
|---|---|---|
| `+0x00` | `ArtDoc::Document*` | escrita em `Factory::Factory` (`*(Document **)this = param_1`) |
| `+0x08` | `BoxProperties` (copiado) / `BoxOrigin` sobrescrito em `+0x08` | `FUN_1800047a0(this+8, BoxProperties)`; `SetBoxOrigin` grava `CONCAT44(..., param_1)` em `this+8` |
| `+0x60..+0x78` | `DimensionBase` (4 doubles = origem + extensão da caixa de dimensão) | `SetDimension` copia `param_1[0..0x20)` para `this+0x60` |
| `+0xa0` | `Localization::Unit` | `SetUnit` → `Localization::Unit::operator=(this+0xa0, ...)`; `GetDistanceString` lê `this+0xa0` |
| `+0xc0` | precisão (`unsigned __int64`, casas decimais) | `SetPrecision`: `*(__uint64 *)(this+0xc0) = param_1` |
| `+0xc8` | `ArrowHead` (enum) | `SetArrowHead`: `*(ArrowHead *)(this + 200) = param_1` |

`GetDistanceString` converte o valor em milímetros para a unidade escolhida antes de formatar:
`Quantity(mm * DAT_18001e530 / DAT_18001e540, MillimeterUnit())` e, quando o segundo argumento é
falso, usa `GetValueForUnit(this+0xa0)`; o texto sai por `Localization::GetString(...)` com a
string de locale `"English"` no corpo.

`GetResult` é o gerador: instancia um `Group` (0x370 B), chama `GetDistanceString` 12×, `AddGridLine`
6× e `AddDimensionArrow` 4× (xrefs medidos nas funções chamadas), adiciona os objetos com
`AddOnTop`, e usa `RowsAndColumnsCorrectedError` em caminho de exceção.

## Integração com marcas / outros módulos

- Grupo de conteúdo criado com o nome `"Dimensions and text"` (`FUN_180015460`), a partir de
  `StructuralDesignImportProfile::ImportProfile`, `LineTypeFilter`, `LayerAttributes` e
  `SeparationAttributes` (callees medidos). Isto é o elo com o perfil de importação de linhas
  usado pelo módulo de marcas/dimensões.
- Persistência própria do objeto: chave `dimension.bounds` (leitura em `FUN_180011840`, escrita em
  `FUN_180016bf0` como `id:dimension.bounds; `) e identificador de tipo `"Esko_DimensionObject"`
  (`0x18001e588`, referenciado por dados em `0x18001e578`).
- Consumo de `DocumentMarks` **não** aparece como import direto neste DLL: os símbolos externos
  usados são de `ArtDoc`/`ArtFont`/`ArtPaint`/`YAGL`/`Localization`. A ligação com marcas é pelo
  grupo/propriedades acima, não por chamada a `DocumentMarks.dll`.

## Comando de criação (inferência declarada)

`DimensionsModule::Create()` devolve `unique_ptr<ArtDoc::Module>` e é chamado apenas pela tabela
de export (nenhum xref interno); ou seja, quem instancia o módulo/registra o comando é o executável
hospedeiro (`ArtPro+.exe` / camada de `Document`). Dentro deste DLL **não existe** classe de
`Action`/`Command` exportada (busca por `Action|Command|Tool` em `functions.csv`: zero
ocorrências). O "comando de criar dimensão" vive fora do módulo; o que este DLL expõe é a fábrica
(`Box::Factory`) + o módulo registrável. Isso é inferência sustentada pela ausência de símbolos,
não uma afirmação de comportamento da UI.

## Lacunas desta passada

- `GetResult` tem ~3.000 linhas de pseudocódigo; foram registrados os fatos medidos (contagens de
  chamada, offsets, objetos criados), não a decodificação completa de cada ramo (ex.: ordem exata
  das linhas por lado `DoMark*Side`).
- `BoxProperties` (struct de defaults) não foi tipada campo a campo: é copiada por
  `FUN_1800047a0`, sem símbolo de membros. `SetRepresentationRectangle`/`SetRowHeights`/
  `SetColumnWidths` foram capturados; os setters de margem/`ClearDistance`/`LineStyle`/`LineWidth`/
  `RemoveZeros`/`DoMark*Side`/`Font` não foram decompilados individualmente (stubs de 16 B
  equivalentes aos capturados — pendência declarada).
- Enums `BoxOrigin`, `ArrowHead`, `LineStyle` aparecem só como tipo: os valores numéricos não foram
  extraídos.
