import os, re

base = r"H:\Desktop\ArtPlus\rag\evidence\F-016\ghidra"

ALTA = {
    "0x18004B1D0": "export nomeado (VariableDataModule::Create), 92 B, aloca 0x30 e constroi o modulo: e a fabrica do modulo.",
    "0x180033CC0": "construtor Database com strings de serializacao (DatabaseType/DataFileName/VariableName/Separator/Encoding/UseHeaderFile/EmptyLines) e chamador GetDatabase.",
    "0x180029730": "export GetChangeTracker; strings `DocumentVariableData.ChangeTracker` e `.ChangeTracker`; chama o ctor ChangeTracker.",
    "0x18000FCE0": "export AreaText::GetVariableText; le TextGroup do source content e devolve o texto da variavel.",
    "0x1800163B0": "export SetVariableText com predicado std::function sobre AreaText; aplica texto ao Content.",
    "0x18001BBA0": "export Barcode::GetFillColor; tipo variant<monostate,VariableSeparationName,ColorList<VariableColorPolicy>>.",
    "0x18001BF00": "export Barcode::SetFillColor; contraparte de GetFillColor.",
    "0x18000F3E0": "export AreaText::GetColor(PaintAttribute); variante de cor da variavel por atributo de pintura.",
    "0x1800100F0": "export AreaText::SetColor(PaintAttribute); contraparte de GetColor.",
}

for addr, why in ALTA.items():
    p = os.path.join(base, "DocumentVariableData__%s.md" % addr)
    t = open(p, encoding="utf-8").read()
    t2 = re.sub(r"^confianca: media$", "confianca: alta", t, count=1, flags=re.M)
    t2 = t2.rstrip("\n") + "\n\n## Justificativa de confianca\n\n" + why + "\n"
    if t2 != t:
        open(p, "w", encoding="utf-8", newline="\n").write(t2)
        print("alta:", addr)
    else:
        print("SKIP (no change):", addr)
