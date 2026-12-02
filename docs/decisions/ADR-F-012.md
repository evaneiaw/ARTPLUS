---
id: ADR-F-012
feature: F-012
titulo: DocumentEdit.dll — operações de edição de documento (z-order, stroke, expander, export gravura)
Estado: aprovado
data: 2026-11-26
versao_ref: 24.03.10017
autor: arquitetura
---

# ADR-F-012 — DocumentEdit.dll — operações de edição de documento

## Contexto

Spec **F-012** (status `spec`, confiança `média`, versao_ref `24.03.10017`) descreve o módulo
`DocumentEdit.dll` do ArtPro+ v24.03.10017 como provedor das ações de edição de documento:

- **Z-order** (Bring to Front, Bring Forward, Send Backward, Send to Back)
- **Edição de traço e path** (StrokableAction, StrokePropertiesAction)
- **Expansão de objetos** (Expander::InsertClonedObject)
- **Pipeline de exportação gravura/TIFF** (ExportGravureTIFF)

A evidência estática já possui 11 GHIDRA IDs confirmados e evidência comportamental
`CAP-20261126-01` (menu Object > Arrange z-order). A especificação ainda tem itens "Em aberto"
para stroke/path, expander e export gravura, mas a base estática é suficiente para aprovar a
infraestrutura desta ADR.

## Decisão

### D1 — Onde viver (módulo/camada)

A funcionalidade de edição de documento DocumentEdit será implementada distribuída entre dois
módulos, seguindo o padrão de separação de responsabilidades do projeto:

| Função DocumentEdit | Módulo ArtPlus | Justificativa |
|---|---|---|
| Z-order restructuring (RestructureAction, BringForward, BringToFront, SendBackward, SendToBack) | `src/document/` | Operações de reordenação de conteúdo são intrínsecas ao modelo de documento; a classe `ObjectManager` existente em `src/document/object_manager.h` já fornece `setZOrder()` e pode ser estendida. |
| StrokableAction e StrokePropertiesAction (validação e aplicação de stroke) | `src/document/` | Propriedades de stroke (width, join, cap, miter, dash) são atributos de objeto; integração com `ObjectProperties` e o modelo `Strokable` já definido em `src/document/document_model.h`. |
| Expander::InsertClonedObject (inserção de objeto clonado) | `src/document/` | Inserção de objeto no hierarchy de conteúdo; segue o mesmo padrão de `AddOnTop`/`Group::AddOnTop` usado por z-order e já coberto por `ObjectManager`. |
| ExportGravureTIFF (pipeline de exportação gravura/TIFF) | `src/prepress/` | Pipeline de saída (raster, resample, strips TIFF) é responsabilidade da camada `prepress` (ver `ADR-017` e `ADR-015`: trapping, automation engine também ficam em `src/prepress/`). |

### D2 — Classes e contratos de interface

#### 1. Z-order restructuring (`src/document/z_order_restructurer.h/.cpp`)

Nova classe que estende `ObjectManager` para encapsular as cinco ações z-order do DocumentEdit,
mapeando diretamente para as funções Ghidra via virtual hook `DoRestructureActionSelf`.

```cpp
// src/document/z_order_restructurer.h
#pragma once
#include "object_manager.h"
#include <vector>
#include <QString>

namespace ArtPlus {

enum class ZOrderAction {
    BringForward,
    BringToFront,
    SendBackward,
    SendToBack
};

class ZOrderRestructurer {
public:
    explicit ZOrderRestructurer(Document& doc);

    // R1 — Bring Forward: move seleção uma posição para frente
    void bringForward(const std::vector<ObjectId>& ids);

    // R2 — Bring to Front: move seleção para topo do container imediato
    void bringToFront(const std::vector<ObjectId>& ids);

    // R3 — Send Backward: move seleção uma posição para trás
    void sendBackward(const std::vector<ObjectId>& ids);

    // R4 — Send to Back: move seleção para fundo do container imediato
    void sendToBack(const std::vector<ObjectId>& ids);

private:
    Document& m_doc;
};

} // namespace ArtPlus
```

**Mapeamento para funções Ghidra** (todos herdam do hook virtual `RestructureAction::DoActionSelf` em `0x1800b6630`):

| Função (Ghidra) | Artefato ArtPlus | Observação |
|---|---|---|
| `0x1800b6630` | `RestructureAction::DoActionSelf` (base virtual) | Implementação base; iterada por todos os outros. |
| `0x18000f780` | `BringForwardAction::DoRestructureActionSelf` | Callback em `this+0xb8` para elegibilidade; `ExtractFromParent` + `InsertAfter`. |
| `0x18000f9f0` | `BringToFrontAction::DoRestructureActionSelf` | `GetParent` → `Content::AddOnTop` (raiz) ou `Group::AddOnTop`. |
| `0x1800b7310` | `SendBackwardAction::DoRestructureActionSelf` | Irmão seguinte + `InsertBefore`; callback em `this+0xb8`. |
| `0x1800b75b0` | `SendToBackAction::DoRestructureActionSelf` | `GetChildren` → primeiro child; fallback `AddOnTop` se container vazio. |

#### 2. Stroke properties (`src/document/stroke_properties.h/.cpp`)

Classe que encapsula `StrokableAction::DoActionSelf` (`0x1800c2940`) e
`StrokePropertiesAction::DoStrokableActionSelf` (`0x1800c5880`), oferecendo API fina
para validação e aplicação de propriedades de traço.

```cpp
// src/document/stroke_properties.h
#pragma once
#include "document_model.h"
#include <QtGlobal>
#include <vector>
#include <optional>

namespace ArtPlus {

struct StrokeFlags {
    bool width = false;
    bool join = false;
    bool cap = false;
    bool miter = false;
    bool dash = false;
    bool paint = false;
};

class StrokeProperties {
public:
    explicit StrokeProperties(Document& doc);

    // R1 — Validar se objeto é strokable
    bool isStrokable(ObjectId id) const;

    // R2 — Aplicar width/dash/join/cap/miter/paint
    // Modo normal: usa GetMeanScaleFactor para ajustar por escala
    void apply(ObjectId id, const StrokeFlags& flags, double widthPt, const std::vector<double>& dash);

    // R3 — Obter flags atuais do objeto
    StrokeFlags flags() const;

private:
    Document& m_doc;
};

} // namespace ArtPlus
```

**Mapeamento para funções Ghidra**:

| Função (Ghidra) | Artefato ArtPlus | Observação |
|---|---|---|
| `0x1800c2940` | `StrokableAction::DoActionSelf` | Valida rejeitados em `this+0x78..0x80`; lança `StrokableError` (code 1) se nenhum strokable aceito em `this+0x60..0x68`. |
| `0x1800c5880` | `StrokePropertiesAction::DoStrokableActionSelf` | Modo normal (`this+0x120==0`): fator de escala, `SetStrokeWidth`, `ApplyStrokePaint`; modo scale (`this+0x120!=0`): escala width/dash por `this+0x118`. |

#### 3. Expander (`src/document/expander.h/.cpp`)

Classe que encapsula `Expander::InsertClonedObject` (`0x180038f00`), oferecendo operação
de inserção de objeto clonado no content root ou group, seguindo o teste de pilha de grupos.

```cpp
// src/document/expander.h
#pragma once
#include "document_model.h"
#include <optional>
#include <vector>

namespace ArtPlus {

class Expander {
public:
    explicit Expander(Document& doc);

    // R1 — Inserir objeto clonado no destino de expansão
    // Se pilha de grupos alvo vazia, adiciona no topo do Content raiz; senão, no topo do grupo atual.
    void insertClonedObject(ObjectId clonedId, bool targetStackEmpty);

private:
    Document& m_doc;
};

} // namespace ArtPlus
```

**Mapeamento para função Ghidra**:

| Função (Ghidra) | Artefato ArtPlus | Observação |
|---|---|---|
| `0x180038f00` | `Expander::InsertClonedObject` | Se `this+0x10 == this+0x18` (pilha vazia), adiciona no topo do `Content` raiz via `AddOnTop`; caso contrário, no topo do grupo atual da pilha via `Group::AddOnTop`. |

#### 4. Export gravura/TIFF (`src/prepress/gravure_exporter.h/.cpp`)

Classe que encapsula `ExportGravureTIFF` (`0x180041d20`), oferecendo API para exportar
conteúdo de gravura para TIFF, usando o ambiente ArtSc, rasterização e escrita de strips.

```cpp
// src/prepress/gravure_exporter.h
#pragma once
#include "prepress_base.h"
#include <boost/filesystem/path.hpp>
#include <functional>
#include <vector>

namespace ArtPlus {

struct ExportedGravureTIFFProperties {
    std::string format;
    int resolutionDpi;
    bool progressEnabled;
    // ... outros campos extraídos do options struct do binário
};

class GravureExporter {
public:
    explicit GravureExporter(Document& doc);

    // R1 — Iniciar exportação gravura/TIFF
    // Parâmetros: rect internal, callback de coleta de objetos, options, path output, nome arq.
    bool exportTIFF(const boost::filesystem::path& outputPath,
                    const ExportedGravureTIFFProperties& properties);

    // R2 — Obter propriedades de exportação atuais
    ExportedGravureTIFFProperties defaultProperties() const;

private:
    Document& m_doc;
};

} // namespace ArtPlus
```

**Mapeamento para função Ghidra**:

| Função (Ghidra) | Artefato ArtPlus | Observação |
|---|---|---|
| `0x180041d20` | `ExportGravureTIFF` | Pipeline completo: ambiente ArtSc, matriz de transformação, retângulo interno,
    coleta/raster/resample, escrita `TIFFWriteEncodedStrip`, progresso, propriedades exportadas.
    Confiança `media` — pipeline muito grande (1142 asm), muitos helpers internos não nomeados;
    comportamento de UI/entrada exato não comprovado aqui. |

### D3 — Consequências

**Arquivos novos ou modificados:**

| Módulo | Arquivos |
|---|---|
| `src/document/` | `z_order_restructurer.h`, `z_order_restructurer.cpp`, `stroke_properties.h`, `stroke_properties.cpp`, `expander.h`, `expander.cpp` |
| `src/prepress/` | `gravure_exporter.h`, `gravure_exporter.cpp` (2 novos arquivos) |
| `CMakeLists.txt` (document) | Nova fonte `src/document/z_order_restructurer.cpp`, `src/document/stroke_properties.cpp`, `src/document/expander.cpp` adicionada |
| `CMakeLists.txt` (prepress) | Nova fonte `src/prepress/gravure_exporter.cpp` adicionada |

**Riscos e limitações declarados:**

- O pipeline de exportação gravura (`0x180041d20`) tem confiança `media`; o comportamento exato de entrada (diálogo de propriedades, seleção de camada, parâmetros de resample) não foi capturado behavioralmente (gap na spec). A implementação cobre o núcleo TIFF/raster baseado em evidência estática; gaps de UI serão tratados em tarefas futuras quando CAP comportamental estiver disponível.
- As ações z-order dependem do callback virtual de elegibilidade em `this+0xb8` (ver `BringForwardAction`/`SendBackwardAction`); se não houver callback (nulo), o comportamento original lança `std::_Xbad_function_call()`. O ArtPlus deve decidir se lança exceção semelhante ou tem fallback suave.
- A função `StrokePropertiesAction` tem dois modos (normal vs. scale por fator); a conversão de unidades mm↔pt deve ser feita na borda de UI, não neste módulo.
- O `ChangeCollectorExtension::RecordObjectChange` (`0x1800132d0`) é evidenciado staticamente; a integração automática em z-order/stroke será verificada em fase de teste.

### Estado

aprovado

Esta ADR aprova a infraestrutura de classes de apoio em `src/document/` e `src/prepress/`,
baseada inteiramente em evidência estática (11 GHIDRA IDs + 1 CAP comportamental). A decisão
não incorpora nenhuma especulação de UI; todas as operações declaradas correspondem a funções
já existentes no binário `DocumentEdit.dll` v24.03.10017. Gaps declarados (itens "Em aberto" da
spec) são intencionais e serão tratados em ADRs ou tasks posteriores quando evidência comportamental
ficar disponível.

## Mapeamento binário → ArtPlus (resumo)

| Função (Ghidra) | Classe/método ArtPlus | Módulo | Observação |
|---|---|---|---|
| `0x1800b6630` | `RestructureAction::DoActionSelf` (base virtual) | `src/document/` | Hook virtual base de todas as ações z-order. |
| `0x18000f780` | `BringForwardAction::DoRestructureActionSelf` | `src/document/` (via `ZOrderRestructurer`) | Callback `this+0xb8`; `ExtractFromParent` + `InsertAfter`. |
| `0x18000f9f0` | `BringToFrontAction::DoRestructureActionSelf` | `src/document/` (via `ZOrderRestructurer`) | `GetParent` → `Content/Group::AddOnTop`. |
| `0x1800b7310` | `SendBackwardAction::DoRestructureActionSelf` | `src/document/` (via `ZOrderRestructurer`) | Irmão seguinte + `InsertBefore`; callback `this+0xb8`. |
| `0x1800b75b0` | `SendToBackAction::DoRestructureActionSelf` | `src/document/` (via `ZOrderRestructurer`) | `GetChildren` → primeiro child; fallback `AddOnTop`. |
| `0x1800c2940` | `StrokableAction::DoActionSelf` | `src/document/` (via `StrokeProperties`) | Validação de strokable/rejeitados; throw `StrokableError`. |
| `0x1800c5880` | `StrokePropertiesAction::DoStrokableActionSelf` | `src/document/` (via `StrokeProperties`) | Aplicação width/join/cap/miter/dash/paint; modo scale. |
| `0x180038f00` | `Expander::InsertClonedObject` | `src/document/` (via `Expander`) | Inserção com teste de pilha de grupos. |
| `0x1800132d0` | `ChangeCollectorExtension::RecordObjectChange` | `src/document/` (integração futura) | Registro de mudança no ContentTracker. |
| `0x180041d20` | `ExportGravureTIFF` | `src/prepress/` (via `GravureExporter`) | Pipeline TIFF/raster/resample; confiança media. |

## Referências cruzadas

- Spec: `docs/features/F-012.md` (status: spec, confiança: media)
- Evidência: `rag/evidence/F-012/` (11 IDs GHIDRA + CAP-20261126-01)
- ADRs anteriores: `ADR-017-automation-engine.md`, `ADR-016-gerenciamento-objetos.md`, `ADR-015-trapping.md`
- Módulos: `src/document/` (z-order, stroke, expander), `src/prepress/` (export gravura)
- Pipeline: ghidra → documentação → F-012 → arquitetura → ADR → implementacao → testes → auditor