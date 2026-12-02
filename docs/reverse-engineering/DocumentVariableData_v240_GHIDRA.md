# DocumentVariableData.dll — análise Ghidra v24.03.10017 (F-016)

## Identidade do binário

| Campo | Valor |
|---|---|
| Módulo | `DocumentVariableData.dll` |
| Versão de referência | `24.03.10017` |
| Caminho | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentVariableData.dll` |
| Tamanho | 1.376.688 bytes |
| SHA-256 | `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC` |
| Image base | `0x180000000` (PE32+ x86-64) |
| Seções | `.text` 0x1000/0xCA000, `.rdata` 0xCB000/0x55000, `.data` 0x120000/0x24000, `.pdata` 0x144000/0xA000, `.rsrc` 0x14E000/0x1000, `.reloc` 0x14F000/0x4000 |
| Exports | 404 funções nomeadas (MSVC mangled, demangled no Ghidra) |
| Funções analisadas | 4.140 |
| Símbolos / datatypes | 33.066 / 958 |
| Classes RTTI (`.?AV…`) | 532 em `.rdata` (`rag/evidence/F-016/ghidra/rtti_classes.txt`) |
| Projeto Ghidra | `tools/ghidra_projects/DocumentVariableData_v240` (import novo, não reutiliza o snapshot de 2026-11-19) |

## Notas de leitura (inferência declarada)

- Não há classe exportada `Variable`. O modelo é `Object` → `AreaText` / `Barcode` / `PlacedArt` / `ExternalFile`, mais `Database`, `ChangeTracker`, `VariableDataModule`, `PDFVTExport`, `Template`.
- As strings `DocumentVariableData.Variable`, `.VariableFillColor`, `.VariableStrokeColor`, `.VariableColorSeparationInfo`, `VariableBased`, `VariableRules` funcionam como chaves de serialização/propriedade; não correspondem a símbolos exportados.
- Não há export de `StrokeColor`: cor é expressa por `variant<monostate, VariableSeparationName, ColorList<VariableColorPolicy>>` e um `PaintAttribute`.

## Funções com evidência

| Endereço | Função | ID | Arquivo | Confiança | O que faz |
|---|---|---|---|---|---|
| `0x18000BB80` | `ConstVisitor<DocumentVariableData::AreaText>` | `GHIDRA-DocumentVariableData-0x18000BB80` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000BB80.md` | media | ctor de `ConstVisitor<AreaText>` (visitor const sobre AreaText) |
| `0x18000BB90` | `ConstVisitor<DocumentVariableData::Object>` | `GHIDRA-DocumentVariableData-0x18000BB90` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000BB90.md` | media | ctor de `ConstVisitor<Object>` |
| `0x18000BBA0` | `Visitor<DocumentVariableData::AreaText>` | `GHIDRA-DocumentVariableData-0x18000BBA0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000BBA0.md` | media | ctor de `Visitor<AreaText>` |
| `0x18000BBB0` | `Visitor<DocumentVariableData::Object>` | `GHIDRA-DocumentVariableData-0x18000BBB0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000BBB0.md` | media | ctor de `Visitor<Object>` |
| `0x18000C7A0` | `AreaText` | `GHIDRA-DocumentVariableData-0x18000C7A0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000C7A0.md` | media | construtor `AreaText` (objeto de dados variaveis em texto de area) |
| `0x18000C990` | `AreaText` | `GHIDRA-DocumentVariableData-0x18000C990` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000C990.md` | media | construtor `AreaText` (variante de inicializacao) |
| `0x18000CE90` | `~ConstVisitor<DocumentVariableData::AreaText>` | `GHIDRA-DocumentVariableData-0x18000CE90` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000CE90.md` | media | destrutor de `ConstVisitor<AreaText>` |
| `0x18000CEA0` | `~ConstVisitor<DocumentVariableData::Object>` | `GHIDRA-DocumentVariableData-0x18000CEA0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000CEA0.md` | media | destrutor de `ConstVisitor<Object>` |
| `0x18000CEB0` | `~Visitor<DocumentVariableData::AreaText>` | `GHIDRA-DocumentVariableData-0x18000CEB0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000CEB0.md` | media | destrutor de `Visitor<AreaText>` |
| `0x18000CEC0` | `~Visitor<DocumentVariableData::Object>` | `GHIDRA-DocumentVariableData-0x18000CEC0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000CEC0.md` | media | destrutor de `Visitor<Object>` |
| `0x18000D660` | `~AreaText` | `GHIDRA-DocumentVariableData-0x18000D660` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000D660.md` | media | destrutor `AreaText` |
| `0x18000F3E0` | `GetColor` | `GHIDRA-DocumentVariableData-0x18000F3E0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000F3E0.md` | alta | `AreaText::GetColor(PaintAttribute)`: `variant<monostate, VariableSeparationName, ColorList<VariableColorPolicy>>` |
| `0x18000FC20` | `GetSourceBarcode` | `GHIDRA-DocumentVariableData-0x18000FC20` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000FC20.md` | media | `GetSourceBarcode()`: obtem o `BarCode` de origem do objeto de dados variaveis |
| `0x18000FCA0` | `GetVariableColor` | `GHIDRA-DocumentVariableData-0x18000FCA0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000FCA0.md` | media | `AreaText::GetVariableColor(PaintAttribute)`: cor da variavel como `optional<ColorList<VariableColorPolicy>>` |
| `0x18000FCC0` | `GetVariableSeparationName` | `GHIDRA-DocumentVariableData-0x18000FCC0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000FCC0.md` | media | `AreaText::GetVariableSeparationName()`: nome da separacao associada a variavel |
| `0x18000FCE0` | `GetVariableText` | `GHIDRA-DocumentVariableData-0x18000FCE0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18000FCE0.md` | alta | `AreaText::GetVariableText()`: le o `TextGroup` do source content e devolve o texto da variavel |
| `0x1800100F0` | `SetColor` | `GHIDRA-DocumentVariableData-0x1800100F0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800100F0.md` | alta | `AreaText::SetColor(PaintAttribute, variant)`: contraparte de `GetColor` |
| `0x180015900` | `AddAreaTextCheck` | `GHIDRA-DocumentVariableData-0x180015900` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180015900.md` | media | `AddAreaTextCheck(Content&, predicado, variante de check)`: registra verificacao de AreaText |
| `0x1800160F0` | `RemoveAreaTextCheck` | `GHIDRA-DocumentVariableData-0x1800160F0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800160F0.md` | media | `RemoveAreaTextCheck`: remove verificacao de AreaText |
| `0x1800163B0` | `SetVariableText` | `GHIDRA-DocumentVariableData-0x1800163B0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800163B0.md` | alta | `SetVariableText(Content&, predicado AreaText, texto)`: aplica texto da variavel aos AreaText que casam |
| `0x180019490` | `ConstVisitor<DocumentVariableData::Barcode>` | `GHIDRA-DocumentVariableData-0x180019490` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180019490.md` | media | ctor de `ConstVisitor<Barcode>` |
| `0x1800194A0` | `Visitor<DocumentVariableData::Barcode>` | `GHIDRA-DocumentVariableData-0x1800194A0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800194A0.md` | media | ctor de `Visitor<Barcode>` |
| `0x1800195A0` | `Barcode` | `GHIDRA-DocumentVariableData-0x1800195A0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800195A0.md` | media | construtor `Barcode` |
| `0x1800197A0` | `Barcode` | `GHIDRA-DocumentVariableData-0x1800197A0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800197A0.md` | media | construtor `Barcode` (variante de inicializacao) |
| `0x1800198E0` | `~ConstVisitor<DocumentVariableData::Barcode>` | `GHIDRA-DocumentVariableData-0x1800198E0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800198E0.md` | media | destrutor de `ConstVisitor<Barcode>` |
| `0x1800198F0` | `~Visitor<DocumentVariableData::Barcode>` | `GHIDRA-DocumentVariableData-0x1800198F0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800198F0.md` | media | destrutor de `Visitor<Barcode>` |
| `0x180019A40` | `~Barcode` | `GHIDRA-DocumentVariableData-0x180019A40` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180019A40.md` | media | destrutor `Barcode` |
| `0x18001BBA0` | `GetFillColor` | `GHIDRA-DocumentVariableData-0x18001BBA0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BBA0.md` | alta | `Barcode::GetFillColor()`: cor de preenchimento como variante (monostate / separacao / ColorList) |
| `0x18001BDC0` | `GetVariableCode` | `GHIDRA-DocumentVariableData-0x18001BDC0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BDC0.md` | media | `Barcode::GetVariableCode()`: codigo da variavel usado no barcode |
| `0x18001BDF0` | `GetVariableCompositeComponent` | `GHIDRA-DocumentVariableData-0x18001BDF0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BDF0.md` | media | `Barcode::GetVariableCompositeComponent()` |
| `0x18001BE20` | `GetVariableDecimalCode` | `GHIDRA-DocumentVariableData-0x18001BE20` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BE20.md` | media | `Barcode::GetVariableDecimalCode()` |
| `0x18001BE50` | `GetVariableSupplementalDigits` | `GHIDRA-DocumentVariableData-0x18001BE50` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BE50.md` | media | `Barcode::GetVariableSupplementalDigits()` |
| `0x18001BE90` | `RegenerateBarcode` | `GHIDRA-DocumentVariableData-0x18001BE90` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BE90.md` | media | `RegenerateBarcode()`: reconstroi o simbolo a partir do codigo/parametros |
| `0x18001BF00` | `SetFillColor` | `GHIDRA-DocumentVariableData-0x18001BF00` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BF00.md` | alta | `Barcode::SetFillColor(variant)`: contraparte de `GetFillColor` |
| `0x18001BF40` | `SetVariableCode` | `GHIDRA-DocumentVariableData-0x18001BF40` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BF40.md` | media | `Barcode::SetVariableCode()`: define o codigo da variavel |
| `0x18001BF60` | `SetVariableCompositeComponent` | `GHIDRA-DocumentVariableData-0x18001BF60` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BF60.md` | media | `Barcode::SetVariableCompositeComponent()` |
| `0x18001BF80` | `SetVariableDecimalCode` | `GHIDRA-DocumentVariableData-0x18001BF80` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BF80.md` | media | `Barcode::SetVariableDecimalCode()` |
| `0x18001BFA0` | `SetVariableSupplementalDigits` | `GHIDRA-DocumentVariableData-0x18001BFA0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BFA0.md` | media | `Barcode::SetVariableSupplementalDigits()` |
| `0x18001BFC0` | `ValidateBarcode` | `GHIDRA-DocumentVariableData-0x18001BFC0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18001BFC0.md` | media | `ValidateBarcode()`: valida codigo contra o simbologia/configuracao |
| `0x180020B20` | `AddBarcodeCheck` | `GHIDRA-DocumentVariableData-0x180020B20` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180020B20.md` | media | `AddBarcodeCheck(Content&, predicado, variante de check)`: registra verificacao de barcode |
| `0x1800213F0` | `RemoveBarcodeCheck` | `GHIDRA-DocumentVariableData-0x1800213F0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800213F0.md` | media | `RemoveBarcodeCheck`: remove verificacao de barcode |
| `0x180021570` | `SetFillColor` | `GHIDRA-DocumentVariableData-0x180021570` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180021570.md` | media | `SetFillColor(Barcode&, variant)` (funcao livre): aplica cor de preenchimento a um barcode |
| `0x1800218B0` | `SetVariableCode` | `GHIDRA-DocumentVariableData-0x1800218B0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800218B0.md` | media | `SetVariableCode(Content&)`: aplica codigo de variavel aos barcodes que casam |
| `0x1800244C0` | `ChangeTracker` | `GHIDRA-DocumentVariableData-0x1800244C0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x1800244C0.md` | media | construtor de `ChangeTracker` (estado de mudanca de registros do documento) |
| `0x180029730` | `GetChangeTracker` | `GHIDRA-DocumentVariableData-0x180029730` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180029730.md` | alta | `GetChangeTracker(Document&)`: acesso ao `ChangeTracker` do documento; strings `.ChangeTracker` / `DocumentVariableData.ChangeTracker` |
| `0x180033CC0` | `Database` | `GHIDRA-DocumentVariableData-0x180033CC0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180033CC0.md` | alta | construtor `Database` (Variable Data Database); define chaves `DatabaseType`, `DataFileName`, `VariableName`, `Separator`, `Encoding`, `UseHeaderFile`, `EmptyLines` |
| `0x180034E80` | `ExecuteChecks` | `GHIDRA-DocumentVariableData-0x180034E80` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180034E80.md` | media | `Database::ExecuteChecks` sobre um registro: valida campos e acumula `RecordError` |
| `0x180042480` | `GetColor` | `GHIDRA-DocumentVariableData-0x180042480` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180042480.md` | media | `ExternalFile::GetColor()`: cor da variavel para arquivo externo |
| `0x180043840` | `SetColor` | `GHIDRA-DocumentVariableData-0x180043840` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x180043840.md` | media | `ExternalFile::SetColor(variant)`: contraparte de `GetColor` |
| `0x18004B1D0` | `Create` | `GHIDRA-DocumentVariableData-0x18004B1D0` | `rag/evidence/F-016/ghidra/DocumentVariableData__0x18004B1D0.md` | alta | fabrica do modulo: aloca 0x30 B, constroi `VariableDataModule` e devolve `unique_ptr<ArtDoc::Module>` |

Total: 50 funções. IDs de manifest: `rag/evidence/F-016/ghidra/ids.txt`.
