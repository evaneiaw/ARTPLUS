---
adr: ADR-016
feature: F-016
modulo: DocumentVariableData.dll
status: aprovado
versao_ref: 24.03.10017
data: 2026-12-01
---

# ADR-016 — Variable Data (F-016)

## Contexto

A spec `docs/features/F-016.md` (`status: spec`, confiança `media`, `versao_ref: 24.03.10017`)
descreve o módulo `DocumentVariableData.dll` do ArtPro+ v24.03.10017: conversão de um documento
em template de dados variáveis a partir de um banco CSV (`File > Convert To Variable Data
Template...`), estado de template no documento (`Template`, `ChangeTracker`), conversão de
objetos selecionados em quatro tipos de mark (`VariableData_AreaText`,
`VariableData_Barcode`, `VariableData_ExternalFile`, `VariableData_PlacedArt`), navegação de
registro e saída VDP/PDF-VT (`ExpandDocument`, `PDFVTExport`).

Evidência que sustenta esta decisão:

| Evidência | O que fixa |
|---|---|
| `rag/evidence/F-016/manifest.json` | `DocumentVariableData.dll`, 1.376.688 B, sha256 `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC`, 50 IDs `GHIDRA-DocumentVariableData-*`, 3 CAPs, sem bloqueios |
| `docs/reverse-engineering/DocumentVariableData_v240_GHIDRA.md` | 4.140 funções analisadas; 50 com pseudocódigo: `Database` (`0x180033CC0`), `Database::ExecuteChecks` (`0x180034E80`), `ChangeTracker` (`0x1800244C0`), `GetChangeTracker` (`0x180029730`), `AreaText` (`0x18000C7A0`/`0x18000C990`), `Get/SetVariableText` (`0x18000FCE0`/`0x1800163B0`), `Barcode` (`0x1800195A0`/`0x1800197A0`), `ExternalFile::Get/SetColor` (`0x180042480`/`0x180043840`), `VariableDataModule::Create` (`0x18004B1D0`) |
| `CAP-20261201-03` | `File > Convert To Variable Data Template...`; diálogo CSV; template com `Database`, `Record 1 of 3`, 3 campos; `Export...` sem efeito com 0 objetos |
| `CAP-20261201-04` | rota `Prepress > Variable Data` com 4 conversões; `Object > Convert to Placeholder...` **não** vincula campo; `Export...` cinza com 0 objetos |
| `CAP-20261201-05` | `Variable Data Text Object 1` criado de um Text Box, undo nomeado, canvas e texto inalterados, `Export...` habilita, diálogo `Export` com `Expand Variable Data` / `Expand Variable Data and Step & Repeat`; nenhum PDF gerado |
| `ADR-018-variables.md` | padrão de backend-only, separação `prepress → document` e limitação de UI |

Regras medidas que esta ADR precisa honrar: R1 (CSV → campos/registros + estado template),
R2 (conversão de objeto, sem diálogo, conteúdo preservado, undo), R3 (lista de objetos variáveis),
R4 (navegação `1..N`, lista de campos atualiza, canvas **não** muda), R5 (`Export...` só habilita
com ≥ 1 objeto; 2 formatos; exportação não executada), R6 (`Variable Data Messages`).

**Lei máxima do projeto:** `src/ui/` é imutável visualmente. Só é permitido ligar controles já
existentes. O clone não possui painel `Variable Data`, nem `Variable Data Objects`, nem
`Variable Data Messages`, nem diálogo de seleção de CSV. Isso é **limitação declarada**, não
autorização para criar UI.

## Decisão

### D1 — Escopo da v1: backend de template e expansão de texto

Novos arquivos `src/prepress/variable_data.h` e `src/prepress/variable_data.cpp`, em C++17 e
Qt 6.8.3, sem QtWidgets. A v1 entrega:

1. **Banco CSV** — cabeçalho → campos; linhas de dados → registros; leitura de arquivo e de
   texto (esta última como seam de teste); diagnóstico de entrada inválida (R1.3, R1.4).
2. **Estado de template por documento** — banco associado, índice de registro corrente `1..N`,
   registro de objetos variáveis (R1.5, R1.6, R4.5, R3).
3. **Conversão de objeto** — `convertObject(ObjectId, VariableDataType)` registra o objeto e
   gera o nome `Variable Data <tipo> Object <n>`; **não** altera conteúdo, cor nem geometria
   (R2.3, R2.4, R2.7). Na v1 somente `ObjectType::Text` → `VariableDataType::AreaText` é aceito.
4. **Navegação de registro** — `first/previous/next/last/setCurrentRecord` e
   `currentFields()`; a troca de registro **não** toca no canvas (R4.1–R4.4).
5. **Vínculo explícito objeto → campo** — `bindField(ObjectId, fieldName)`. O vínculo é dado de
   API, não inferido de UI nem de nome de objeto. A forma como o original estabelece o vínculo
   não foi medida (`F-016` "Em aberto" 4); ver Limitações L4.
6. **Expansão explícita** — `expandObject()` / `expandCurrentRecord()` substituem o texto de
   `TextObject` pelo valor do campo vinculado no registro ativo. Expansão é operação explícita;
   navegar de registro **não** expande, porque R4.4 mediu canvas inalterado.
7. **Predicado de exportação** — `canExport()` retorna `true` com ≥ 1 objeto variável vivo
   (R5.1). Não exporta nada.
8. **Undo** — criação do template, conversão e expansão empilham **uma** ação cada no
   `UndoStack` recebido (R2.6; R1.6 é inferência declarada na spec).

Fica **fora da v1** (declarado, não stub):

- PDF/VT real, `ExpandDocument`, `PDFVTExport`, `SupportsOptimizedExport`, `PreflightDocument`
  e o diálogo `Export` (R5.4–R5.7; `F-016` "Em aberto" 2).
- Geração, regeneração e validação de barcode; políticas de cor variável
  (`Get/SetVariableColor`, `Get/SetFillColor`) (R2; "Em aberto" 1).
- Conversão `Barcode`, `Image`/`ExternalFile` e `Placed Art` (R2.2; "Em aberto" 1).
- `Checks` (`Add/RemoveAreaTextCheck`, `Add/RemoveBarcodeCheck`), `Preflight` e
  `Variable Data Messages` (R2.5, R6; "Em aberto" 3).
- Persistência em PDF+ / `.artplus`, reabertura em modo template e roundtrip
  (`F-016` "Em aberto" 7).
- `Object > Convert to Placeholder...` e qualquer associação por nome de placeholder
  (R3.3; "Em aberto" 9).
- Toda a UI (painéis, menus, diálogos, barra de propriedades) — ver D4.
- Chamada nativa a `DocumentVariableData.dll`.

### D2 — Fronteira de módulo

Direção permitida: `src/prepress/variable_data.*` → `src/document/`.

| Dependência | Uso |
|---|---|
| `src/document/document_model.h` | `Document`, `ObjectId`, `ObjectType`, `TextObject` |
| `src/document/undo.h` | `Command`, `UndoStack` para as ações únicas de R2.6/R1.6 |
| Qt Core | `QString`, `QStringList`, `QVector`, `QFile`, `QTextStream`, `QChar` |

Proibido incluir ou chamar:

| Proibido | Motivo |
|---|---|
| `src/ui/**`, `QtWidgets` | backend não conhece janela/painel/menu; UI é imutável |
| `src/prepress/variables.h/.cpp` (F-018) | subsistemas distintos; ver D7 |
| `MarksEngine`/`marks.h` como estado | `MarksEngine` aplica presets estáticos, não possui banco/registro/vínculo |
| `src/pdf/**` | exportação PDF/VT está fora da v1; direção correta seria `pdf → prepress` em fase futura |
| `src/color/**`, `color_management/**` | cor variável não foi medida e está fora da v1 |
| `src/automation/**` | automação já depende de prepress; inverter criaria ciclo |
| `DocumentVariableData.dll` (P/Invoke, `LoadLibrary`, link) | o ArtPlus é reimplementação; nenhum artefato nativo do ArtPro+ entra no build |

Não se cria `ObjectType::VariableText` nem se altera `DocumentSerializer`: a v1 identifica o
objeto variável por `ObjectId` + entrada de template, sem tocar nos `switch` de tipo do núcleo.

### D3 — Contrato de dados (declaração, sem implementação nesta etapa)

```cpp
#pragma once
#include "../document/document_model.h"
#include "../document/undo.h"
#include <QChar>
#include <QString>
#include <QStringList>
#include <QVector>

namespace ArtPlus {

// R2.2 — os 4 tipos de mark do binário (strings getMarkType, triagem §6.1).
enum class VariableDataType { AreaText, Barcode, ExternalFile, PlacedArt };

enum class VariableDataError {
    None,
    FileNotReadable,      // QFile não abre
    EmptyFile,            // arquivo vazio
    MissingHeader,        // primeira linha sem campos
    EmptyFieldName,       // cabeçalho com coluna de nome vazio
    DuplicateFieldName,   // duas colunas com o mesmo nome
    WrongColumnCount,     // linha de dados com nº de colunas != cabeçalho
    NoRecords,            // cabeçalho válido e zero linhas de dados
    DatabaseInvalid,      // VariableDatabase::isValid() == false
    DatabaseMissing,      // operação exige template e não há banco
    TemplateAlreadySet,   // segunda criação de template no mesmo documento (R1, exceção medida)
    RecordOutOfRange,     // índice fora de 1..N
    ObjectNotFound,       // ObjectId inexistente no Document
    ObjectWrongType,      // objeto não é ObjectType::Text
    TypeNotSupported,     // Barcode/ExternalFile/PlacedArt na v1
    AlreadyVariableObject,// objeto já convertido (não duplica linha)
    FieldNotFound,        // campo inexistente no cabeçalho
    FieldNameEmpty,       // bindField com nome vazio
    ObjectNotVariable,    // bindField/expand em objeto não convertido
    BindingMissing        // expansão sem vínculo
};

struct VariableDataDiagnostic {
    VariableDataError code = VariableDataError::None;
    int line = 0;         // 1-based; 0 = não aplicável
    QString field;
    QString detail;
};

struct VariableField {
    QString name;         // nome da coluna
    QString value;        // valor no registro
};

struct VariableCsvOptions {
    QChar separator = QLatin1Char(','); // v1: vírgula (sem autodetecção)
    bool skipEmptyLines = true;         // linhas totalmente vazias ignoradas
};

class VariableDatabase {
public:
    // R1.3/R1.4. CSV UTF-8, primeira linha = cabeçalho, vírgula como separador.
    static VariableDatabase fromCsvFile(const QString& path,
                                        const VariableCsvOptions& options = {},
                                        VariableDataDiagnostic* out = nullptr);
    static VariableDatabase fromCsvText(const QString& text,
                                        const VariableCsvOptions& options = {},
                                        VariableDataDiagnostic* out = nullptr);

    bool isValid() const;
    QString sourcePath() const;
    QStringList fieldNames() const;
    int recordCount() const;                  // 0 se inválido
    bool hasField(const QString& field) const;
    QVector<VariableField> recordFields(int recordNumber) const; // 1..N; vazio se inválido
    QString value(int recordNumber, const QString& field, bool* ok = nullptr) const;
    const VariableDataDiagnostic& diagnostic() const;
};

struct VariableObjectEntry {
    ObjectId objectId = 0;
    VariableDataType type = VariableDataType::AreaText;
    int ordinal = 1;               // n de "Variable Data <tipo> Object <n>", inicia em 1
    QString displayName;           // "Variable Data Text Object 1" (R2.4)
    QString boundField;            // vazio até bindField()
};

class VariableDataTemplate {
public:
    explicit VariableDataTemplate(Document& document);
    ~VariableDataTemplate();
    void setUndoStack(UndoStack* stack);       // nullptr = opera sem undo

    // R1 — estado de template
    bool setDatabase(const VariableDatabase& database); // uma ação de undo
    bool hasDatabase() const;
    const VariableDatabase* database() const;
    int recordCount() const;

    // R4 — navegação (sem undo na v1; ver D5/R4.5)
    int currentRecord() const;                 // 1..N; 0 = sem registro
    bool setCurrentRecord(int recordNumber);   // fora de faixa: false, índice inalterado
    bool firstRecord();
    bool previousRecord();
    bool nextRecord();
    bool lastRecord();
    QVector<VariableField> currentFields() const; // R4.3

    // R2/R3 — conversão e registro de objetos
    bool convertObject(ObjectId objectId, VariableDataType type);
    const QVector<VariableObjectEntry>& variableObjects() const; // registro; entradas órfãs são ignoradas
    const VariableObjectEntry* variableObject(ObjectId objectId) const;

    // Vínculo explícito (D1.5) — não inferido de UI/nome
    bool bindField(ObjectId objectId, const QString& fieldName);
    QString boundField(ObjectId objectId) const;

    // R5.1 — predicado, não exportação
    bool canExport() const;

    // Expansão explícita (D1.6). Atômica: valida tudo antes de alterar.
    bool expandObject(ObjectId objectId);      // uma ação de undo
    bool expandCurrentRecord();                // uma ação de undo para todos os objetos

    VariableDataError lastError() const;
    QString lastErrorText() const;             // mensagem própria do ArtPlus (sem paridade com o original)

private:
    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    VariableDatabase m_database;
    int m_currentRecord = 0;
    QVector<VariableObjectEntry> m_objects;
    VariableDataError m_lastError = VariableDataError::None;
};

} // namespace ArtPlus
```

Semântica de erro (contrato fechado):

| Situação | Retorno | Erro | Estado |
|---|---|---|---|
| CSV inexistente/ilegível | banco inválido | `FileNotReadable` | nada criado |
| arquivo/CSV vazio | banco inválido | `EmptyFile` | nada criado |
| primeira linha sem campos | banco inválido | `MissingHeader` | nada criado |
| coluna de cabeçalho vazia | banco inválido | `EmptyFieldName` | nada criado |
| colunas com nome repetido | banco inválido | `DuplicateFieldName` | nada criado |
| linha de dados com nº de colunas diferente | banco inválido | `WrongColumnCount` no nº da linha | **fail-closed**: nenhum registro parcial |
| cabeçalho válido, zero registros | banco inválido | `NoRecords` | nada criado |
| `setDatabase` com banco inválido | `false` | `DatabaseInvalid` | documento não vira template |
| segundo `setDatabase` | `false` | `TemplateAlreadySet` | estado anterior preservado |
| `setCurrentRecord(0)` ou `> N` | `false` | `RecordOutOfRange` | índice anterior preservado |
| célula vazia | valor `""` válido | — | expansão grava texto vazio |
| `convertObject` sem template | `false` | `DatabaseMissing` | nada convertido |
| `convertObject` com id inexistente | `false` | `ObjectNotFound` | nada convertido |
| `convertObject` em objeto não `Text` | `false` | `ObjectWrongType` | nada convertido |
| `convertObject` com tipo != `AreaText` | `false` | `TypeNotSupported` | nada convertido |
| `convertObject` repetido | `false` | `AlreadyVariableObject` | sem linha duplicada |
| `bindField` com campo inexistente | `false` | `FieldNotFound` | vínculo anterior preservado |
| `bindField` com nome vazio | `false` | `FieldNameEmpty` | vínculo anterior preservado |
| `bindField` em objeto não variável | `false` | `ObjectNotVariable` | nada alterado |
| `expandObject` sem banco/registro | `false` | `DatabaseMissing` | nada alterado |
| `expandObject` sem vínculo | `false` | `BindingMissing` | nada alterado |
| `expandCurrentRecord` com qualquer objeto inválido | `false` | primeiro erro encontrado | **atômica**: nenhum texto alterado |

Regras adicionais do contrato:

- `variableObjects()` devolve o registro como armazenado; entradas cujo `ObjectId` não existe
  mais no `Document` são **ignoradas** por `canExport()`, `bindField()` e expansão. A remoção de
  objeto não é uma operação deste módulo.
- `canExport()` conta apenas entradas cujo objeto ainda existe (R5.1).
- `lastErrorText()` pertence ao ArtPlus; **não** reivindica as mensagens `CSV: …` do binário
  (`F-016` "Em aberto" 10).
- UTF-8 apenas; sem autodetecção de separador, sem `UseHeaderFile`, sem aspas/escape e sem
  `Encoding` alternativo na v1 (todos não medidos — "Em aberto" 10).
- Nome do objeto: `Variable Data Text Object N`, `N` inicia em `1` e incrementa por objeto
  convertido; como a v1 só aceita `AreaText`, a dúvida "contador por tipo ou global"
  (`F-016` "Em aberto" 6) fica sem efeito até um segundo tipo entrar.

### D4 — Integração com a UI existente

Nenhuma linha de `src/ui/` é alterada na v1. Mapeamento regra → controle existente:

| Regra | Controle em `src/ui` | Situação |
|---|---|---|
| R1.1 `File > Convert To Variable Data Template...` | ação **desabilitada** em `main_window.cpp:1271` | **não conectado**: falta o diálogo `Select Variable Data Database File`; criá-lo é proibido pela lei máxima |
| R1.1 `Prepress > Variable Data > Convert to Variable Data Template...` | submenu `Variable Data` existe, mas está desabilitado e **sem itens** (`main_window.cpp:1487-1488`) | **não conectado**: adicionar item é criar controle |
| R2.1/R2.2 itens `Convert to Variable Data Text Object/Barcode/Image/Placed Art` | não existem | **não conectado** |
| R2.5 barra de propriedades (`Checks`, `Expand`, combo de conteúdo) | `InspectorPanel` existente cobre apenas Cut Mark/Bearer Bar; não há `Checks`/`Expand`/conteúdo variável | **não conectado**: não há controle a ligar |
| R2.6 undo nomeado | `Edit > Undo` genérico existe (`main_window.cpp:1314`) e lê `UndoStack::undoDescription()` | **conectado indiretamente** pelo `UndoStack`; nenhuma mudança de UI |
| R3 `Variable Data Objects` | painel inexistente | **não conectado** |
| R4 `Database`, `Record`, `|< < > >|`, lista de campos | painel inexistente | **não conectado** |
| R5 `Variable Data > Export...` e diálogo `Export` | submenu vazio; `Export To > Variable Data Template...` desabilitado (`main_window.cpp:1267`) | **não conectado**; exportação está fora da v1 |
| R6 `Variable Data Messages` | painel inexistente | **não conectado**; fora da v1 |

Consequência operacional: a feature existe apenas como backend. O bloqueio de UI (falta de
painel/diálogo medido) deve ser reportado ao orquestrador; a v1 **não** cria substituto visual.
Também não se marca `Document::setModified` nem se altera o título `… (Variable Data Template)*`
(R1.5): sem persistência, sinalizar "modificado" prometeria um save que não grava o template.

### D5 — Decisões de comportamento não medidas

| Tema | Decisão v1 | Base |
|---|---|---|
| Undo da navegação de registro | **não** empilha ação | R4.5 é explicitamente inferência (`SetCurrentRecordIndexAsAction`); R4.4 mediu canvas inalterado. Revisitar em F-016a |
| Undo de `bindField` | **não** empilha ação | vínculo não foi observado na UI ("Em aberto" 4); é operação de API |
| CSV com linha malformada | banco inteiro inválido (`WrongColumnCount`) | R1.3/R1.4 mediram apenas CSV bem formado; aceitação parcial não medida ("Em aberto" 10) |
| `TemplateAlreadySet` | segunda criação falha | exceção medida: item `Convert To Variable Data Template...` fica cinza em documento já template |
| Conversão de `Barcode`/`Image`/`PlacedArt` | `TypeNotSupported` | `src/document` não possui objeto de barcode/arquivo externo; R2.2 `Image ↔ ExternalFile` é inferência; matriz de habilitação não medida ("Em aberto" 1) |
| Expansão de múltiplos objetos | atômica, uma ação | nenhuma expansão foi medida ("Em aberto" 2/4); contrato próprio, sem paridade declarada |

## Mapeamento binário → ArtPlus

Endereços `0x1800…` são endereços de imagem dos 50 IDs `GHIDRA-DocumentVariableData-*`
(`rag/evidence/F-016/manifest.json`). Endereços `0x…` menores são os citados como RVA na
triagem/spec e **não** têm ID Ghidra próprio; estão marcados como tal. Nenhum endereço foi
inventado.

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `VariableDataModule::Create` (`0x18004B1D0`) | sem equivalente v1 | registro do módulo no host do ArtPro+; o ArtPlus não carrega a DLL |
| `Database` ctor (`0x180033CC0`) | `VariableDatabase::fromCsvFile/fromCsvText` | chaves `DatabaseType`, `DataFileName`, `Separator`, `Encoding`, `UseHeaderFile`, `EmptyLines` (R1.7); v1 implementa só CSV/vírgula/UTF-8 |
| `Database::ExecuteChecks` (`0x180034E80`) | validação em `VariableDatabase::fromCsv*` | v1 falha fechado; não acumula `RecordError` por registro |
| `ChangeTracker` ctor (`0x1800244C0`) | `VariableDataTemplate::m_currentRecord` | estado de registro do documento, em memória |
| `GetChangeTracker(Document&)` (`0x180029730`) | `VariableDataTemplate::VariableDataTemplate(Document&)` | uma instância viva por `Document`, criada pelo composition root; sem registry global |
| `AreaText` ctor (`0x18000C7A0`, `0x18000C990`) | `VariableDataTemplate::convertObject(id, AreaText)` + `VariableObjectEntry` | não cria tipo novo em `src/document` |
| `~AreaText` (`0x18000D660`) | sem equivalente v1 | ciclo de vida fica com `Document`; entrada é filtrada quando o objeto some |
| `AreaText::GetVariableText` (`0x18000FCE0`) | leitura de `TextObject::text()` em conversão/expansão | R2.7: conversão preserva o texto de origem |
| `SetVariableText` (`0x1800163B0`) | `expandObject` / `expandCurrentRecord` (`TextObject::setText`) | aplica o valor do campo vinculado |
| `AreaText::GetColor` (`0x18000F3E0`), `AreaText::GetVariableColor` (`0x18000FCA0`), `AreaText::GetVariableSeparationName` (`0x18000FCC0`), `AreaText::SetColor` (`0x1800100F0`) | sem equivalente v1 | política de cor variável fora do escopo |
| `AddAreaTextCheck` (`0x180015900`), `RemoveAreaTextCheck` (`0x1800160F0`) | sem equivalente v1 | `Checks` fora do escopo (R2.5 / "Em aberto" 3) |
| `Barcode` ctor (`0x1800195A0`, `0x1800197A0`) | sem equivalente v1 (`VariableDataType::Barcode` reservado) | conversão rejeitada com `TypeNotSupported` |
| `Barcode::GetFillColor` (`0x18001BBA0`), `Barcode::SetFillColor` (`0x18001BF00`) | sem equivalente v1 | cor de barcode fora do escopo |
| `Barcode::GetVariableCode` (`0x18001BDC0`), `GetVariableCompositeComponent` (`0x18001BDF0`), `GetVariableDecimalCode` (`0x18001BE20`), `GetVariableSupplementalDigits` (`0x18001BE50`), `SetVariableCode` (`0x18001BF40`), `SetVariableCompositeComponent` (`0x18001BF60`), `SetVariableDecimalCode` (`0x18001BF80`), `SetVariableSupplementalDigits` (`0x18001BFA0`) | sem equivalente v1 | código variável de barcode fora do escopo |
| `RegenerateBarcode` (`0x18001BE90`), `ValidateBarcode` (`0x18001BFC0`) | sem equivalente v1 | geração/validação de símbolo fora do escopo |
| `AddBarcodeCheck` (`0x180020B20`), `RemoveBarcodeCheck` (`0x1800213F0`) | sem equivalente v1 | checks de barcode fora do escopo |
| `SetFillColor(Barcode&, variant)` (`0x180021570`), `SetVariableCode(Content&)` (`0x1800218B0`) | sem equivalente v1 | funções livres de aplicação de barcode |
| `GetSourceBarcode` (`0x18000FC20`) | sem equivalente v1 | derivação de barcode do conteúdo de origem |
| `ExternalFile::GetColor` (`0x180042480`), `ExternalFile::SetColor` (`0x180043840`) | sem equivalente v1 | tipo `Image`/`ExternalFile` fora da v1 |
| `ConstVisitor<AreaText/Object>` (`0x18000BB80`, `0x18000BB90`), `Visitor<AreaText/Object>` (`0x18000BBA0`, `0x18000BBB0`) e destrutores (`0x18000CE90`–`0x18000CEC0`) | sem equivalente v1 | operações por `ObjectId`; sem travessia de visitor |
| `CreateVariableDynamicObjectName` (`0x52140` — RVA citado em F-016 R3.5) | geração de `VariableObjectEntry::displayName` | `Variable Data Text Object N` (R2.4); sem contador por tipo enquanto só há um tipo |
| `GetObjectsInContent` (`0x52b40` — RVA citado em F-016 R3.5) | `variableObjects()` a partir do registro do template | não percorre conteúdo do PDF na v1 |
| `SetCurrentRecordIndexAsAction` (`0x36ed0` — RVA citado em F-016 R4.5) | `setCurrentRecord` | sem undo na v1 (D5) |
| `Template`/`SetTemplate`/`GetTemplate`/`SetTemplateAsAction` (`0x7b690`, `0x7c580`, `0x7db20`, `0x7c180` — endereços citados em F-016 R1.6) | `setDatabase` / `hasDatabase` / `database` | par banco/template em memória; sem serialização |
| `ExpandDocument` (RVA `0x3e2e0` — F-016 R5.7) | sem equivalente v1 | laço de expansão por registro/exportação fora do escopo |
| `PDFVTExport` ctor/`AddRecord`/`Finalize` (RVA `0x731f0`, `0x73670`, `0x74970` — F-016 R5.7) | sem equivalente v1 | escritor PDF/VT fora do escopo |
| `SupportsOptimizedExport` (RVA `0x3e530` — F-016 R5.7) | sem equivalente v1 | exportação fora do escopo |
| `PreflightDocument` (RVA `0x79a40` — F-016 R5.7) | sem equivalente v1 | `Preflight` fora do escopo (R6 / "Em aberto" 3) |

## Alternativas descartadas

1. **Reutilizar `VariablesManager`/`variables.*` (F-018).** Rejeitada: F-018 modela variáveis
   escalares nomeadas (`GvVariant`, expressão, gráfico) de `VariablesViewLayer.dll`; F-016 é
   banco de registros CSV + template + objetos variáveis de `DocumentVariableData.dll`.
   Não há registro, coluna, nem `ChangeTracker` em `variables.*`. Compartilhar o nome criaria
   dependência artificial e misturaria duas evidências.
2. **Estender `MarksEngine`.** Rejeitada: `MarksEngine` aplica presets estáticos em lote;
   não tem banco de dados, índice de registro, vínculo objeto→campo nem estado de template.
3. **Criar `ObjectType::VariableText` no núcleo.** Rejeitada para v1: obrigaria a mexer em
   `TypeTag`, exportador, seleção e todos os `switch` de `ObjectType`; a v1 resolve com
   `ObjectId` + entrada de template, sem mudança de modelo. Revisitar se a fidelidade exigir
   propriedades próprias de mark.
4. **Implementar PDF/VT (`ExpandDocument`/`PDFVTExport`) na v1.** Rejeitada: nenhum PDF foi
   gerado nas capturas (R5.6; "Em aberto" 2); destino, nome, nº de páginas e conteúdo não são
   conhecidos. Implementar seria inventar o formato de saída.
5. **Aceitar as 4 conversões.** Rejeitada: `src/document` não tem objeto de barcode nem de
   arquivo externo; a matriz tipo-de-objeto × item habilitado não foi medida ("Em aberto" 1);
   `Image ↔ ExternalFile` é inferência (`F-016` R2.2). A v1 aceita só o caso medido (Text Box).
6. **Implementar o parser `Database` completo (autodetecção de separador/encoding/header
   file).** Rejeitada: só o CSV simples foi medido; as strings `CSV: invalid delimiter`,
   `CSV: invalid encoding`, `CSV: header file not found` existem, mas o gatilho e o canal de
   exibição não ("Em aberto" 10). v1 declara o subconjunto e falha fechado.
7. **Criar diálogo/painel para "completar" a UI.** Proibida pela lei máxima: a UI é imutável e
   os controles não existem. O correto é reportar a limitação.
8. **Persistir o template em `Document::metadata()` já na v1.** Adiada: as chaves de
   persistência (`DocumentVariableData.Template`, `.Index`, `.ChangeTracker`,
   `Esko_VariableDataTemplate`) não foram observadas em arquivo salvo ("Em aberto" 7);
   gravar um esquema próprio agora criaria contrato que pode divergir do original.
9. **Registry global para `GetChangeTracker(Document&)`.** Rejeitada: estado global escondido
   contamina testes e cria ambiguidade de ciclo de vida. A v1 usa uma instância explícita por
   `Document`, criada pelo composition root.

## Consequências

Arquivos afetados por esta decisão (execução em `implementacao`):

- **Novos:** `src/prepress/variable_data.h`, `src/prepress/variable_data.cpp`.
- **`CMakeLists.txt`:** somente as duas fontes novas na lista de fontes. O alvo
  `VariableDataF016Tests` / `tests/unit/test_variable_data.cpp` entra em **segunda passada**,
  depois que `testes` criar o arquivo; referenciar teste inexistente quebraria o configure
  (mesmo padrão de `ADR-018` D5).
- **Nenhum** arquivo de `src/ui/`, `src/document/`, `src/pdf/`, `src/color/`, `src/automation/`,
  `src/prepress/variables.*`, `tests/` ou `docs/` é editado por esta ADR.

Impactos:

- **Backend de prepress** ganha um módulo isolado de VDP. A dependência continua
  `prepress → document`; o núcleo do documento permanece sem conhecer Variable Data.
- **Fidelidade**: o que está implementado (CSV → registros, template, conversão de texto,
  navegação, expansão explícita, predicado de exportação, undo) tem evidência direta em
  R1–R5. O que depende do vínculo e da exportação é **contrato próprio**, não paridade.
- **UI**: zero diff. A feature não aparece no produto até existir autorização para os controles
  medidos; a limitação fica registrada para o orquestrador.
- **Persistência**: fechar e reabrir o documento perde o template. O texto expandido, por ser
  `TextObject::text()`, entra no save normal do documento; a expansão é a única alteração que
  sobrevive ao save na v1.
- **Risco de confusão com F-018**: mitigado por D7 e por arquivos/classes com nome
  `VariableData*`; nenhum símbolo de `variables.*` é reutilizado.
- **Numeração de ADR**: já existem dois arquivos `ADR-016-*` (F-009, gerenciamento de objetos).
  O nome `ADR-016-variable-data.md` segue a designação desta tarefa; o gate resolve a ADR por
  menção a `F-016`, não por número.
- **Próximas etapas**: `--stage code` exige `codigo:` na spec apontando para os dois arquivos e
  build real; `--stage test` exige teste que cite `F-016`; `--stage audit` exige laudo novo.

## Testabilidade

O contrato foi desenhado para teste sem GUI, com `QCoreApplication` + `QtTest`, `Document`
vazio criado pelo próprio teste e `TextObject` inserido por `Document::addObject`.

Fixtures:

- CSV em memória: `Name,Price,Code\nWidget A,10.50,WA-001\nWidget B,12.00,WB-002\nWidget C,9.75,WC-003\n`
  (mesmo conteúdo de CAP-20261201-03).
- CSV inválidos: vazio, só cabeçalho, cabeçalho duplicado, linha com 2 colunas, coluna vazia.
- `Document` com um `TextObject` (texto `"ArtPlus Text Test"`, cor/geometria irrelevantes).

Casos mínimos que o teste deve poder exercitar:

1. **CSV → campos/registros (R1.3/R1.4)** — `fieldNames() == {"Name","Price","Code"}`,
   `recordCount() == 3`, `value(2, "Price") == "12.00"`.
2. **CSV inválido falha fechado (R1)** — cada fixture inválida retorna `isValid() == false` e o
   `VariableDataError` esperado; nenhuma exceção escapando.
3. **Template e registro (R1.5/R4.1)** — `setDatabase` válido ⇒ `hasDatabase()`,
   `currentRecord() == 1`, `recordCount() == 3`; segundo `setDatabase` ⇒
   `TemplateAlreadySet` e estado anterior intacto.
4. **Navegação e lista de campos (R4.2/R4.3)** — `nextRecord()` leva a `2` e
   `currentFields()` devolve `Widget B / 12.00 / WB-002`; `lastRecord()` ⇒ `3 of 3`;
   `setCurrentRecord(4)` ⇒ `false` e índice permanece `3`.
5. **Navegação não altera o canvas (R4.4)** — após converter e navegar por 1→2→3, o
   `TextObject::text()` continua `"ArtPlus Text Test"`.
6. **Conversão preserva conteúdo (R2.4/R2.7)** — `convertObject(textId, AreaText)` ⇒
   `true`, entrada `Variable Data Text Object 1`, `canExport() == true`, texto inalterado;
   segunda conversão ⇒ `AlreadyVariableObject`, sem linha duplicada.
7. **Conversão rejeitada (R2.1/R2.2)** — `PathObject` ⇒ `ObjectWrongType`; sem banco ⇒
   `DatabaseMissing`; `Barcode`/`ExternalFile`/`PlacedArt` ⇒ `TypeNotSupported`.
8. **Vínculo e expansão (D1.5/D1.6)** — `bindField(textId, "Name")`; registro 2;
   `expandObject(textId)` ⇒ texto `"Widget B"`; `bindField(textId, "Nope")` ⇒
   `FieldNotFound` e vínculo anterior preservado; sem vínculo ⇒ `BindingMissing` e texto intacto.
9. **Atomicidade da expansão** — dois objetos, um sem vínculo ⇒ `expandCurrentRecord()`
   retorna `false` e **nenhum** texto muda; com ambos vinculados ⇒ ambos mudam.
10. **Undo/redo (R2.6)** — com `UndoStack`: `undoDescription()` da conversão contém
    `Create Variable Data Text Object`; undo remove a entrada e `canExport()` volta a `false`;
    redo recria a entrada. Expansão: undo restaura o texto anterior; redo reaplica.
11. **Predicado de exportação (R5.1)** — `canExport() == false` com zero objetos; `true` com 1;
    volta a `false` quando o último objeto é removido do `Document`.
12. **Sem UI** — o alvo de teste linka apenas `variable_data.cpp` + fontes de
    `src/document/` necessárias; nenhum `QWidget` é instanciado.

Tolerâncias: não há geometria nesta v1; comparações de texto são exatas. Se um teste de cor for
adicionado em fase futura, usar a tolerância de cor do módulo que a define — esta ADR não fixa
tolerância de cor.

## Separação de F-018 (`variables.*`)

| Aspecto | F-016 (`variable_data.*`) | F-018 (`variables.*`) |
|---|---|---|
| Binário | `DocumentVariableData.dll` | `VariablesViewLayer.dll` |
| Unidade de dado | coluna + registro de CSV | variável nomeada escalar (`GvVariant`) |
| Estado | template + índice de registro + objetos variáveis | lista de variáveis + parâmetros/gráfico |
| Operação | converter objeto, navegar registro, expandir texto | expressão, valor, update gráfico, controles Gvv* |
| UI medida | painel `Variable Data` **existe** no original (CAP-20261201-03/04/05) | UI de Variables negativa (CAP-20261129-01) |
| Dependência entre módulos | nenhuma; proibido incluir `variables.h` | nenhuma; proibido incluir `variable_data.h` |

Nenhum tipo de F-018 é estendido e nenhuma função de F-016 é registrada como variável Gvv. Se
uma fase futura precisar de um valor tipado comum, a decisão é uma ADR própria — não um include
cruzado silencioso.

## Limitações

Itens abertos da spec e o efeito nesta ADR:

| # | Item aberto (`docs/features/F-016.md`) | Efeito na v1 |
|---|---|---|
| 1 | Matriz tipo-de-objeto × item de conversão habilitado | Só o caso medido (`Text` → `AreaText`); os outros 3 tipos são modelados e rejeitados com `TypeNotSupported` |
| 2 | Exportação de PDF/VT não executada | `ExpandDocument`/`PDFVTExport` e o diálogo `Export` ficam fora; `canExport()` é apenas predicado |
| 3 | `Variable Data Messages` não provocado | Fora da v1; nenhuma mensagem do original é inventada |
| 4 | Vínculo coluna↔objeto não observado | `bindField` é contrato de API explícito; a forma de vínculo da UI original continua em aberto. A expansão prova a mecânica, não a paridade de associação |
| 5 | Função dos glifos `+`/`▾` | Fora da v1 (não há painel nem controle no clone) |
| 6 | Numeração/unicidade de nomes | `n` inicia em 1 e incrementa por objeto convertido; a questão "por tipo vs global" é inócua enquanto só `AreaText` é aceito |
| 7 | Persistência no documento | Fora da v1: template só em memória; sem `setModified`, sem título `*`, sem roundtrip |
| 8 | Carga do módulo (`NDLModelLocal.dll`) | Irrelevante: o ArtPlus não carrega a DLL nativa |
| 9 | `Convert to Placeholder` ≠ Variable Data | Fora da v1; placeholder não é pré-requisito adotado |
| 10 | Comportamento com entrada inválida | v1 define erros próprios e falha fechado; não reivindica paridade com as mensagens `CSV: …` |

Limitações declaradas do desenho:

- **L1 — Sem UI.** Não há painel `Variable Data`, `Variable Data Objects`, `Variable Data
  Messages`, diálogo de CSV nem diálogo `Export` no clone. Nada é criado; a feature é
  inacessível pelo produto até autorização e fase de UI.
- **L2 — Sem exportação.** Nenhum PDF/VT é gerado; `canExport()` não substitui R5.4–R5.6.
- **L3 — Sem persistência.** O template não é serializado; fechar/reabrir perde o estado.
- **L4 — Expansão de texto é contrato próprio.** O original não teve expansão observada; a
  semântica de "substituir conteúdo pelo valor do campo" é a leitura direta de R5.1/R4, não
  uma medição de canvas por registro.
- **L5 — Barcode/ExternalFile/PlacedArt não implementados.** O enum existe para preservar a
  correspondência R2.2, mas a v1 não os converte nem os expande.

## Estado

aprovado (arquitetura, 2026-12-01). Gate de referência:
`python scripts/gate.py --feature F-016 --stage adr`.
