# ADR-015 — Trim Marks Regeneration (regenerateMarkImp, 0x18001ccc0)

## Contexto

A spec `docs/features/F-001.md` (status `spec`, confiança `media`, versão-alvo **v24.03.10017**) descreve a funcionalidade **Trim Marks** (chamada **Cut Mark** no binário v240). A evidência comportamental `CAP-20261119-01` captura a criação histórica, mas não foi reconfirmada na versão-alvo; tudo o que depende dela está marcado como observação histórica.

O endereço binário `0x18001ccc0` corresponde à função **`regenerateMarkImp`** (`DocumentMarks.dll`), que é o ponto central de regeneração da geometria da marca. Esta ADR documenta o contrato de regeneração derivado dessa função e o modelo de parâmetros resultante para o ArtPlus, sem editar `src/` nem `tests/`.

## Decisão

### D1 — Modelo de parâmetros de regeneração v2 (substitui/implícita o contrato v1)

```cpp
struct CutMarkRegenerateParams {
    PageBoxType referenceBox = PageBoxType::TrimBox;   // PDF+ PageBox=3 (inferência do ctor v240: +0x7C0 = 3)
    double      offsetMm     = 0.0;                    // UI mm; convertido para pt na geometria
    QString     offsetFormula;                         // fx; seletor 1 em +0x770 (SetOffset)

    // Campos derivados do regenerateMarkImp (0x18001ccc0):
    //   +0x758 = offset numérico (double, mm); seletor +0x770 decide 0xFF/vazio / 0/1
    //   +0x770 = seletor de variant (0xFF=vazio, 0=quantidade, 1=fórmula)
    //   +0x838 = seletor de referência (0=PageBox, 1=objeto)
    //   +0x840/+0x848 = par shared_ptr de estado derivado (ambos nulos no ctor)
    //   +0x390 = referência inicial nula (setReferenceObject(this+0x390, 0))

    // CAMPOS QUE A V240 NÃO GRAVA/LEI (confirmado por análise estática):
    //   Orientation, Repetition, LineTypes (literais ausentes no binário v240)
    //   AllStructuralDesignStations

    // Defaults conservadores (inherited from ADR-012 D2):
    double lengthMm      = 10.0;   // fallback: 10 mm (observação histórica "projetadas para fora")
    double strokeWidthPt = 0.25;   // fallback: 0.25 pt (linha fina)
    Color  color = Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f); // fallback: Registration Black (setColorType(1,0))
    bool onAllSides = true;        // v240 gera posições nos 4 cantos (dm::MarkPositionVector)
};
```

### D2 — Fluxo de regeneração v2 (substitui `CutMark::buildGeometry` sintético v1)

A geometria **não é sintetizada**. O contrato v240 é:

1. `regenerateMarkImp` (`0x180136190`, slot [29]) obtém `dm::MarkPositionVector` via `FUN_180298840` (PageBox) ou `FUN_1802988F0` (Objeto).
2. **Para cada posição** no vetor: cria `ArtDoc::Group`, abre `DocumentEdit::Expander` sobre o conteúdo do `FormPaint` de origem (`DynamicMark::GetSourceContent` → `ArtPaint::FormPaint::GetContent`), calcula rotação (`atan2`/`cos`/`sin`), aplica `SetTransformation`, obtém bbox via `GetPDFPlusBoundingBox`, insere com `DocumentEdit::InsertNewObjectOnTop` dentro de `ArtDoc::ActionGroupCreator`, aplica cor via `DynamicMark::ApplyPDFPlusColor`.

### D3 — Mapeamento binário → ArtPlus (v24.03.10017)

| Função (Ghidra v24) | Classe/método ArtPlus | Observação |
|---|---|---|
| `0x18001ccc0` `regenerateMarkImp` | `CutMark::regenerate` (novo) | Apaga conteúdo anterior; resolve offset (numérico/fórmula); obtém caixa via `GetReferenceBox`; `dm::MarkPositionVector`, por posição: `Group`+`Expander`+`FormPaint`+`Transform`+`InsertNewObjectOnTop`+`ApplyPDFPlusColor` |
| `0x1801344E0` `PDFPlusCutMark::PDFPlusCutMark` | `CutMarkParams` defaults + `CutMark::CutMark()` | `PageBox=3` (`+0x7C0`), seletor ref `0` (`+0x838`), offset `0` (`+0x758/+0x770`), `setColorType(1,0)`, sem `Orientation`/`Repetition`/`LineTypes` |
| `0x180134B00` `GetReferenceBox` | `CutMark::resolveReferenceBox` | Ramo PageBox → `Page::GetPageBox`; Ramo Objeto → `GetObjectWithID` + `GetPDFPlusBoundingBox` (RTTI `Visitiable`) |
| `0x180135160` `SetOffset` | `CutMarkParams::offsetMm`/`offsetFormula` + `CutMarkManager::setParams` | Seletor variant `0xFF`/`0`/`1` |
| `0x1800AA1B0` / `0x1800A9FB0` | `SetCutMarkOffset` | Wrapper transacional via `ArtDoc::ActionList::DoAction` — **uma ação de undo por edição** |
| `0x180134F60` `RemoveInvalidCustomFormulasImp` (slot [39]) | `CutMarkManager::setParams` (validação fórmula) | Fórmula inválida → `MarkActionError` código 4 + offset vazio (`0xFF`) via `SetCutMarkOffset`, devolve `true` |
| `0x180135660` `getMarkType` (slot [12]) | `CutMark::toMetadata().kind` | `"DynamicObject_PDFPlusCutMark"` |
| `0x180172100` Parser PDF+ | `CutMark::fromPdfPlusDict` (F-001a) | Lê `Position`, `Reference` (`5`=objeto), `ReferenceID`, `Offset` |
| `0x1801683E0` Leitor PDF+ | `PdfImporter::createCutMarkFromDict` (F-001a) | `Source`→`FormPaint`, construtor, parser, pós-proc |
| `0x180136190` `regenerateMarkImp` (slot [29]) | `CutMark::regenerate` | Apaga, resolve offset/caixa, `MarkPositionVector`, por posição: `Group`+`Expander`+`FormPaint`+`Transform`+`InsertNewObjectOnTop`+`ApplyPDFPlusColor` |
| `0x1800FAE70` `Page::GetPageBox` | `PageBoxes` accessor | Índice cru, stride `0x58`, fallback `DAT_1802EF6D8` |

### D4 — Contrato de interface (assinaturas reais do código)

```cpp
// src/prepress/cut_mark.h (adicionado/atualizado)
struct CutMarkRegenerateParams { /* visto em D1 */ };

class CutMark {
public:
    // R2: regenerate a marca a partir de parâmetros (sem modal)
    bool regenerate(Document& doc, PageId page, const CutMarkRegenerateParams& params);

    // R3: resolve a caixa de referência
    RectF resolveReferenceBox(Document& doc, PageId page);

    // R4: grava offset (transacional, uma ação de undo)
    bool setOffset(double offsetMm, const QString& offsetFormula = QString());

    // R5: tipo persistido
    QString kind() const { return "DynamicObject_PDFPlusCutMark"; }
};

// src/prepress/cut_mark.cpp (implementação)
bool CutMark::regenerate(Document& doc, PageId page, const CutMarkRegenerateParams& params) {
    // 1. Apaga conteúdo anterior do grupo (R8: substitui, não acumula)
    auto group = doc.object(m_groupId);
    if (!group || group->type() != ObjectType::Group) return false;
    for (ObjectId childId : group->children()) {
        if (auto child = doc.object(childId))
            if (auto layer = doc.layer(child->layerId())) layer->removeObject(childId);
        doc.removeObject(childId);
        group->removeChild(childId);
    }

    // 2. Resolve caixa de referência
    RectF refBox = resolveReferenceBox(doc, page);
    if (refBox.isEmpty()) return false; // preserva geometria anterior (E5/E6)

    // 3. Obtém MarkPositionVector (via FUN_180298840 ou FUN_1802988F0)
    QVector<QPointF> positions = generatePositions(refBox, params);
    if (positions.isEmpty()) return false;

    // 4. Para cada posição: clona o símbolo (FormPaint) e transforma
    //    (placeholder: usa buildGeometry sintetizada até o core ter FormPaint/MarkPositionVector)
    for (const QPointF& pos : positions) {
        QVector<QLineF> segs = buildGeometryForPosition(refBox, pos, params);
        for (const QLineF& seg : segs) {
            auto path = makeSegment(seg, params, group->layerId());
            doc.addObject(path);
            group->addChild(path->id());
        }
    }
    return true;
}
```

### D5 — Alterações vs. ADR-012 (Cut Mark Geometry)

| Aspecto | ADR-012 D2/D3 | ADR-015 |
|---|---|---|
| `orientation`, `repetition`, `lineTypes` | Modelo v1; removidos nesta ADR | **Removidos explicitamente** (não existem no ctor/parser/strings v240) |
| Geometria | 8 `QLineF` sintéticos num único `Group` | **1 `Group` por posição**, clona `FormPaint` (modelo v2) |
| `color` default | Magenta (declaração) | **Registration Black** (`setColorType(1,0)` no ctor v240) |
| `lengthMm` default | `5.0` | **`10.0`** (fallback conservador) |
| `onAllSides` | Não explícito | **`true`** implícito em `dm::MarkPositionVector` de 4 cantos |
| Fórmula `fx` | Não tratado na geometria | **Suportado**: seletor `+0x770 == 1` grava string em `+0x750` |
| Parâmetros de forma | Defaults inferidos, **TODO(F-001)** | **Defaults documentados** com confiança média; `TODO` removido do escopo desta ADR |

### Consequências

**Arquivos afetados:**
- `src/prepress/cut_mark.h` — `CutMarkRegenerateParams`, `CutMark::regenerate`, `CutMark::resolveReferenceBox`, `CutMark::setOffset`, alterações de `CutMarkParams` (remove 3 campos, adiciona params de regeneração, muda defaults)
- `src/prepress/cut_mark.cpp` — `regenerate` v2, `resolveReferenceBox`, `setOffset`, `buildGeometryForPosition`, `makeSegment`, `fromMetadata`/`toMetadata` (schema v2)
- `src/prepress/marks.h/.cpp` — `MarksEngine` (sem alteração; bearer bar continua usando seu próprio manager)
- `CMakeLists.txt` — nenhuma mudança estrutural (já inclui `cut_mark.*`)

**Riscos:**
- Fidelidade visual: comprimento, espessura, cor, nº de caminhos por `Group` ainda **não medidos na v24** (§8 item 1 da F-001). O teste valida topologia/posição (±0,03 pt), **não** paridade pixel-a-pixel.
- Fórmula `fx`: campo existente no modelo para não perder dado; apresentação UI pendente captura v24.
- Numeração `Cut Mark N`: `displayIndex = max+1` por documento; renomear/excluir não tratados (§8 item 11 da F-001).
- Fallback geométrico: `buildGeometry` sintético v1 permanece como fallback até que o core tenha `FormPaint`/`MarkPositionVector` (dependência de `DocumentMarks.dll` v240) ou captura GUI v24 meça a geometria real.

**Estado:** aprovado — F-013 Trim Marks (Cut Mark)

---
> **Nota:** Esta ADR endereça o contrato de `regenerateMarkImp` (0x18001ccc0) e seus mappings para ArtPlus, baseado na evidência estática da v24.03.10017. Os gaps declarados em §8 da F-001 (geometria exata, Orientation/Repetition/LineTypes, serialização de saída, etc.) permanecem para F-001a/F-001b/F-001c ou reauditoria pós-captura. Esta ADR foca exclusivamente no contrato de regeneração e não tenta fechar todas as 16 ressalvas da F-001.