import os

base = r"H:\Desktop\ArtPlus\rag\evidence\F-016\ghidra"
rows = [l.rstrip("\n").split("\t") for l in open(os.path.join(base, "index_rows.tsv"), encoding="utf-8") if l.strip()]

D = {
    "0x18004B1D0": "fabrica do modulo: aloca 0x30 B, constroi `VariableDataModule` e devolve `unique_ptr<ArtDoc::Module>`",
    "0x180033CC0": "construtor `Database` (Variable Data Database); define chaves `DatabaseType`, `DataFileName`, `VariableName`, `Separator`, `Encoding`, `UseHeaderFile`, `EmptyLines`",
    "0x180034E80": "`Database::ExecuteChecks` sobre um registro: valida campos e acumula `RecordError`",
    "0x180029730": "`GetChangeTracker(Document&)`: acesso ao `ChangeTracker` do documento; strings `.ChangeTracker` / `DocumentVariableData.ChangeTracker`",
    "0x1800244C0": "construtor de `ChangeTracker` (estado de mudanca de registros do documento)",
    "0x18000FCE0": "`AreaText::GetVariableText()`: le o `TextGroup` do source content e devolve o texto da variavel",
    "0x1800163B0": "`SetVariableText(Content&, predicado AreaText, texto)`: aplica texto da variavel aos AreaText que casam",
    "0x18000FCA0": "`AreaText::GetVariableColor(PaintAttribute)`: cor da variavel como `optional<ColorList<VariableColorPolicy>>`",
    "0x18000FCC0": "`AreaText::GetVariableSeparationName()`: nome da separacao associada a variavel",
    "0x18000F3E0": "`AreaText::GetColor(PaintAttribute)`: `variant<monostate, VariableSeparationName, ColorList<VariableColorPolicy>>`",
    "0x1800100F0": "`AreaText::SetColor(PaintAttribute, variant)`: contraparte de `GetColor`",
    "0x18001BBA0": "`Barcode::GetFillColor()`: cor de preenchimento como variante (monostate / separacao / ColorList)",
    "0x18001BF00": "`Barcode::SetFillColor(variant)`: contraparte de `GetFillColor`",
    "0x180021570": "`SetFillColor(Barcode&, variant)` (funcao livre): aplica cor de preenchimento a um barcode",
    "0x180042480": "`ExternalFile::GetColor()`: cor da variavel para arquivo externo",
    "0x180043840": "`ExternalFile::SetColor(variant)`: contraparte de `GetColor`",
    "0x18000FC20": "`GetSourceBarcode()`: obtem o `BarCode` de origem do objeto de dados variaveis",
    "0x18001BDC0": "`Barcode::GetVariableCode()`: codigo da variavel usado no barcode",
    "0x18001BF40": "`Barcode::SetVariableCode()`: define o codigo da variavel",
    "0x1800218B0": "`SetVariableCode(Content&)`: aplica codigo de variavel aos barcodes que casam",
    "0x18001BDF0": "`Barcode::GetVariableCompositeComponent()`",
    "0x18001BF60": "`Barcode::SetVariableCompositeComponent()`",
    "0x18001BE20": "`Barcode::GetVariableDecimalCode()`",
    "0x18001BF80": "`Barcode::SetVariableDecimalCode()`",
    "0x18001BE50": "`Barcode::GetVariableSupplementalDigits()`",
    "0x18001BFA0": "`Barcode::SetVariableSupplementalDigits()`",
    "0x18001BE90": "`RegenerateBarcode()`: reconstroi o simbolo a partir do codigo/parametros",
    "0x18001BFC0": "`ValidateBarcode()`: valida codigo contra o simbologia/configuracao",
    "0x180020B20": "`AddBarcodeCheck(Content&, predicado, variante de check)`: registra verificacao de barcode",
    "0x1800213F0": "`RemoveBarcodeCheck`: remove verificacao de barcode",
    "0x180015900": "`AddAreaTextCheck(Content&, predicado, variante de check)`: registra verificacao de AreaText",
    "0x1800160F0": "`RemoveAreaTextCheck`: remove verificacao de AreaText",
    "0x18000C7A0": "construtor `AreaText` (objeto de dados variaveis em texto de area)",
    "0x18000C990": "construtor `AreaText` (variante de inicializacao)",
    "0x18000D660": "destrutor `AreaText`",
    "0x1800195A0": "construtor `Barcode`",
    "0x1800197A0": "construtor `Barcode` (variante de inicializacao)",
    "0x180019A40": "destrutor `Barcode`",
    "0x18000BB80": "ctor de `ConstVisitor<AreaText>` (visitor const sobre AreaText)",
    "0x18000BB90": "ctor de `ConstVisitor<Object>`",
    "0x18000BBA0": "ctor de `Visitor<AreaText>`",
    "0x18000BBB0": "ctor de `Visitor<Object>`",
    "0x18000CE90": "destrutor de `ConstVisitor<AreaText>`",
    "0x18000CEA0": "destrutor de `ConstVisitor<Object>`",
    "0x18000CEB0": "destrutor de `Visitor<AreaText>`",
    "0x18000CEC0": "destrutor de `Visitor<Object>`",
    "0x180019490": "ctor de `ConstVisitor<Barcode>`",
    "0x1800194A0": "ctor de `Visitor<Barcode>`",
    "0x1800198E0": "destrutor de `ConstVisitor<Barcode>`",
    "0x1800198F0": "destrutor de `Visitor<Barcode>`",
}

lines = []
lines.append("# DocumentVariableData.dll — análise Ghidra v24.03.10017 (F-016)")
lines.append("")
lines.append("## Identidade do binário")
lines.append("")
lines.append("| Campo | Valor |")
lines.append("|---|---|")
lines.append("| Módulo | `DocumentVariableData.dll` |")
lines.append("| Versão de referência | `24.03.10017` |")
lines.append("| Caminho | `C:\\Esko\\bg_prog_artpro+_v240\\ArtPro+.app\\Contents\\Windows\\DocumentVariableData.dll` |")
lines.append("| Tamanho | 1.376.688 bytes |")
lines.append("| SHA-256 | `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC` |")
lines.append("| Image base | `0x180000000` (PE32+ x86-64) |")
lines.append("| Seções | `.text` 0x1000/0xCA000, `.rdata` 0xCB000/0x55000, `.data` 0x120000/0x24000, `.pdata` 0x144000/0xA000, `.rsrc` 0x14E000/0x1000, `.reloc` 0x14F000/0x4000 |")
lines.append("| Exports | 404 funções nomeadas (MSVC mangled, demangled no Ghidra) |")
lines.append("| Funções analisadas | 4.140 |")
lines.append("| Símbolos / datatypes | 33.066 / 958 |")
lines.append("| Classes RTTI (`.?AV…`) | 532 em `.rdata` (`rag/evidence/F-016/ghidra/rtti_classes.txt`) |")
lines.append("| Projeto Ghidra | `tools/ghidra_projects/DocumentVariableData_v240` (import novo, não reutiliza o snapshot de 2026-11-19) |")
lines.append("")
lines.append("## Notas de leitura (inferência declarada)")
lines.append("")
lines.append("- Não há classe exportada `Variable`. O modelo é `Object` → `AreaText` / `Barcode` / `PlacedArt` / `ExternalFile`, mais `Database`, `ChangeTracker`, `VariableDataModule`, `PDFVTExport`, `Template`.")
lines.append("- As strings `DocumentVariableData.Variable`, `.VariableFillColor`, `.VariableStrokeColor`, `.VariableColorSeparationInfo`, `VariableBased`, `VariableRules` funcionam como chaves de serialização/propriedade; não correspondem a símbolos exportados.")
lines.append("- Não há export de `StrokeColor`: cor é expressa por `variant<monostate, VariableSeparationName, ColorList<VariableColorPolicy>>` e um `PaintAttribute`.")
lines.append("")
lines.append("## Funções com evidência")
lines.append("")
lines.append("| Endereço | Função | ID | Arquivo | Confiança | O que faz |")
lines.append("|---|---|---|---|---|---|")

for addr, name, conf, fn in rows:
    desc = D.get(addr, "membro exportado `%s` (nome demangled da export table)" % name)
    lines.append("| `%s` | `%s` | `GHIDRA-DocumentVariableData-%s` | `rag/evidence/F-016/ghidra/%s` | %s | %s |"
                 % (addr, name, addr, fn, conf, desc))

lines.append("")
lines.append("Total: %d funções. IDs de manifest: `rag/evidence/F-016/ghidra/ids.txt`." % len(rows))
lines.append("")

out = r"H:\Desktop\ArtPlus\docs\reverse-engineering\DocumentVariableData_v240_GHIDRA.md"
open(out, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
print("rows:", len(rows), "->", out)
