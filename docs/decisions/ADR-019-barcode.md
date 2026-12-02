---
id: ADR-019
feature: F-019
status: aprovado
data: 2026-12-01
versao_ref: 24.03.10017
---

# ADR-019 — Barcode (`Prepress > Add Barcode`)

## Contexto

A spec `docs/features/F-019.md` (status `spec`, confiança `media`, `versao_ref: 24.03.10017`)
descreve a criação de código de barras como objeto de documento no ArtPro+ v24.03.10017, a partir de
duas evidências: 45 funções indexadas em `docs/reverse-engineering/F-019_GHIDRA.md`
(`DocumentBarCode.dll` + `ArtProBarcodes.dll`, confiança alta por função) e a captura
`CAP-20261201-07` (`rag/evidence/F-019/behavior/CAP-20261201-07.md`), que mediu a superfície de UI.

Fatos medidos que esta ADR usa como premissa:

- `Prepress > Add Barcode` (`Ctrl+Shift+B`) **não abre diálogo**: cria o objeto na hora com
  defaults `EAN-13` / dado `000000000000` / `37,29 × 25,93 mm` / `0,00°` e marca o documento como
  modificado (`CAP-20261201-07` passos 5–6, R1.5).
- A edição vive na **barra contextual `<Barcode>`** (10 controles, `CAP` passo 6), que **não aparece
  na árvore UIA** — é desenho nativo. Trocar a simbologia reescreve dado, tamanho e desenho sem
  confirmação (`CAP` passo 8, R2).
- A UI lista **39 simbologias** (`CAP` passo 7); o engine legado nomeia **136 IDs**
  (`GetBarCodeName` com limite `0x88`, `GHIDRA-ArtProBarcodes-0x18002dd90`, §Notas de leitura de
  `F-019_GHIDRA.md`).
- `Convert to Barcode` (`Ctrl+Alt+Shift+B`) ficou **desabilitado nos dois estados medidos**
  (`CAP` passos 3 e 9, R7) e o fluxo de conversão **não foi observado**.
- Existem mensagens de validação literais no engine (`ArtProBarcodes.dll`, R3.2), mas **nenhuma
  exibição na GUI foi observada**; o documento **não foi salvo**, portanto **não há prova de
  serialização** (`CAP` passo 11, §Saída, Em aberto 4).

No ArtPlus a UI é imutável (AGENTS.md LEI MÁXIMA): `Add Barcode` e `Convert to Barcode` estão hoje
em `addDisabledAction` (`src/ui/main_window.cpp:1457-1459`) e o botão de ferramenta `Barcode` é
criado desabilitado com tooltip `"Barcode requires the barcode contract"`
(`src/ui/main_window.cpp:1201`). Esta ADR decide **o backend** e a **ligação mínima** desses dois
controles existentes — nada além disso.

## Evidência estática que sustenta esta ADR

| Evidência | O que fixa |
|---|---|
| `GHIDRA-DocumentBarCode-0x180006460` | `AddBarCodeAction(Content&, Layer*, Transformation, Type, string, optional<string>, optional<Margins>)` — inserção como ação de conteúdo (tipo `0x10`) |
| `GHIDRA-DocumentBarCode-0x1800089b0` | `GetBarCode@AddBarCodeAction` — objeto resultante da ação |
| `GHIDRA-DocumentBarCode-0x18000dcc0` | `BarCode(Type, string)` — objeto a partir de tipo + dado |
| `GHIDRA-DocumentBarCode-0x18000dc30` | `BarCode(Parameters const&)` — objeto a partir de parâmetros |
| `GHIDRA-DocumentBarCode-0x18000da80` | clone de `BarCode` (`CloneStrategy`) — no original; o snapshot de undo do ArtPlus **não** usa `clone()` (geraria ids novos, D6) |
| `GHIDRA-DocumentBarCode-0x18001f060` / `-0x18001f120` | `BarCodeModule::Create` (registro) / `IsBarCodeTypeSupported` (filtro de tipo) |
| `GHIDRA-DocumentBarCode-0x18005b7f0` | `Regenerate(BarCode&)` — regeneração via `ParametersAction`/`ActionList::DoAction` |
| `GHIDRA-DocumentBarCode-0x180030700` / `-0x180030790` / `-0x180030940` / `-0x1800311f0` | narrow bar ratio/width são `std::optional<double>`; sete(r) de width+ratio é **uma** operação |
| `GHIDRA-DocumentBarCode-0x18000fd40` / `-0x18000fe40` | separações multicolor como `optional<ColorList>` (subconjunto de tipos, máscara `0x2a040000`) |
| `GHIDRA-DocumentBarCode-0x18005c920` | `AddCheckDigit(Content&, predicado, bool)` — dígito verificador sobre conteúdo |
| `GHIDRA-ArtProBarcodes-0x180050670` | `barcoupTyp::checkBarcode` — validação/normalização UPC/EAN/add-on |
| `GHIDRA-ArtProBarcodes-0x180050ff0` | `getEan13` — derivação do EAN-13 canônico |
| `GHIDRA-ArtProBarcodes-0x180004c80` | `crebarean13` — criador da simbologia EAN-13 |
| `GHIDRA-ArtProBarcodes-0x180025150` / `-0x180023b30` | `GenerateBarcodeObjects` / `BarcodeCreatorToObject` — desenho → objetos |
| `GHIDRA-ArtProBarcodes-0x18002dd90` | `GetBarCodeName(BarID)` — nomes por ID, limite `0x88` (136) |
| `GHIDRA-DocumentBarCode-0x180028b40` | `ConvertToBarCode` (confiança media) — **sem fluxo observado** |
| `CAP-20261201-07` | menu/atalho, ausência de diálogo, defaults EAN-13, 39 simbologias, troca em tempo real, `Convert to Barcode` desabilitado, camada `Unlayered Art`, documento não salvo |

## Decisão

### D1 — Escopo da v1: backend de barcode + representação no `Document`

Entra na v1:

1. **Modelo de dado** — `BarcodeType` (subconjunto), `BarcodeSpec` (dado + parâmetros medidos),
   `BarcodeValidation`/`BarcodeError` (erro fechado).
2. **Encoder puro** (sem Qt Widgets, sem I/O) para **duas** simbologias:
   - `EAN-13` — **medida** em `CAP-20261201-07` (default da UI, `R1.5`), com caminho estático
     nomeado em três pontos independentes: `crebarean13` (`0x180004c80`), `getEan13`
     (`0x180050ff0`) e `checkBarcode` (`0x180050670`).
   - `Code 128` — segunda simbologia escolhida por evidência estática e por ser 1D sem gramática GS1:
     está na lista de 39 da UI (`CAP` passo 7) e o engine legado tem criadores nomeados
     `crebar128` / `crebarcod128` (`F-019_GHIDRA.md` §Famílias de criadores). **Não** foi medida na
     GUI; entra como *encode suportado por API*, nunca como afirmativa de paridade visual.
3. **Validação por simbologia** com as mensagens literais medidas (D5).
4. **Representação no `Document`** — grupo de objetos existentes (D3), sem tipo novo.
5. **Undo** — uma ação por criação e uma por edição (D6).
6. **Ligação de dois controles existentes da UI** (D7).

Fica **fora** da v1 (declarado, não silenciado):

- as outras **37 simbologias** da lista de UI e os **136 IDs** do engine (Em aberto 7);
- `Convert to Barcode` (`0x180028b40`) — sem fluxo medido (Em aberto 3, R7);
- 2D (`Data Matrix`, `GS1 DataMatrix`, `QR`, `Micro QR`, `Aztec`, `GS1 QR`) — dependem de
  `BarECC200::GenerateBarcodePaths` (`0x180010470`) e `BarQR::GenerateBarcodePaths` (`0x18001c4c0`),
  sem evidência de layout/quiet zone para o ArtPlus;
- multicolor/separações (`optional<ColorList>`, máscara `0x2a040000`), bearer bars, `Bar Width
  Reduction`, `Device Compensation`, `OutputResolution`, magnificação validada, add-on EAN
  (`15`/`18` dígitos);
- serialização PDF/PDF+ privada do original (Em aberto 4);
- barra contextual `<Barcode>` e qualquer painel/diálogo — **não existe controle equivalente em
  `src/ui`** e criar um violaria a LEI MÁXIMA.

### D2 — Fronteira de módulo: `src/prepress/barcode.h/.cpp`

Novos arquivos:

- `src/prepress/barcode.h`
- `src/prepress/barcode.cpp`

Motivo de classe nova: não existe nada equivalente em `src/`. `src/prepress/marks.h` é marca estática
por preset (`MarksEngine` aplica geometria fixa e não conhece simbologia, dado, check digit nem
regeneração por tipo); `variable_data.h` é dado variável de texto/imagem; `packaging.h`,
`imposition.h`, `trapping.h` são domínios distintos. Reaproveitar `MarksEngine` obrigaria a inventar
um "preset de barcode" que o original não tem (`AddBarCodeAction` carrega `Type` + `string` + `Margins`
próprios, `0x180006460`).

Dependências **permitidas** (lista fechada):

| Dependência | Uso |
|---|---|
| `src/document/document_model.h` | `Document`, `Page`, `Layer`, `GroupObject`, `PathObject`, `TextObject`, `ObjectId`, `Color`, `PageBoxType` |
| `src/document/undo.h` | `Command`, `UndoStack`, `CreateObjectsCommand` |
| `src/prepress/marks.h` | **somente** `MarksUtils::mmToPoints` / `pointsToMm` (precedente: ADR-018 D1) |
| Qt 6.8.3 Core/Gui | `QString`, `QJsonObject`, `QRectF`, `QPointF`, `QVector`, `QColor` (já usados por `document_model.h`) |
| STL | `std::optional`, `std::vector`, `std::string_view` |

Dependências **proibidas**: `src/ui/**` (nenhum `QWidget`, `QAction`, `QMenu`, `QPainter`, `QFontMetrics`),
`src/pdf/**` (nenhuma mudança de import/export nesta feature), `src/color/**`, `src/automation/**`,
qualquer DLL nativa do ArtPro+ (`DocumentBarCode.dll`, `ArtProBarcodes.dll`, `BarCodeWrapper.dll`,
`BarCodeLib`) e qualquer `QLibrary`/`LoadLibrary`.

### D3 — Representação no documento: grupo de objetos existentes (sem `ObjectType` novo)

O barcode é gravado no `Document` como **um `GroupObject` raiz** com dois filhos:

1. um `PathObject` único de barras — uma subpath fechada por barra, `fill = Color::cmyk(0,0,0,1)`
   (medido: swatch **preto**, `CAP` passo 6 item 1), `stroke` ausente;
2. um `TextObject` com o texto legível (`fontFamily = "OCR-B"`, medido: `A OCR-B (Default)`,
   `CAP` passo 6 item 6).

Regras de geometria e posição:

- coordenadas do documento em **ponto PDF** (`1/72"`); conversão de mm fica em `MarksUtils`/borda;
- a geometria é escalada para `BarcodeSpec::widthMm × heightMm`; o **default medido** é
  `37,29 × 25,93 mm` para EAN-13 (`R5.5`);
- `rotationDeg` explícito no spec (default `0,00°`, medido);
- origem = canto superior esquerdo do `mediaBox` da página, com deslocamento `0` — inferência do
  `CAP` passo 5 ("canto superior esquerdo … sobre a linha do Media Box"). X/Y exatos **não** foram
  lidos (Em aberto 9): o valor é constante nomeada `kBarcodeDefaultOffsetPt = 0.0`, não um número
  inventado de layout;
- o objeto entra na **camada indicada no comando** (`BarcodeManager::addBarcode(PageId, LayerId)`),
  reproduzindo `AddBarCodeAction(..., Layer*, ...)`; camada inexistente ⇒ retorno `0` e nada criado
  (o `CAP` mediu `Unlayered Art` por ser a única camada do documento de teste).

O que **não** é persistido no objeto:

- nenhuma chave PDF/PDF+ privada (o original não foi salvo — Em aberto 4);
- nenhum campo fora de `BarcodeSpec` (D4): magnificação, `Bar Width Reduction`,
  `Device Compensation`, `OutputResolution`, bearer bars, multicolor/separações, symbol size de
  matriz, correção de erro QR, tags;
- o `quietZoneModules` **não** vira geometria desenhada nesta versão (D5.4).

O `BarcodeSpec` correspondente ao grupo é guardado em `metadata.Barcodes.items[]` do documento
(`Document::metadata()`/`setMetadata()`, `src/document/document_model.h:472-473`), indexado por
`groupId` — mesmo mecanismo já usado por `metadata.DocumentMarks` (ADR-001 D4, ADR-018 D4). Sem esse
registro o grupo continua sendo um grupo válido de paths/texto; o barcode perde apenas a identidade
semântica (mesma política de degradação de ADR-018 D4).

### D4 — Contrato de dados e de erro

```cpp
namespace ArtPlus {

// D1 — subconjunto fechado da v1. O enum NÃO espelha os 136 IDs nem os 39 nomes de UI.
enum class BarcodeType {
    Ean13,      // medido: default da UI (CAP-20261201-07), crebarean13/getEan13/checkBarcode
    Code128     // estático: crebar128/crebarcod128; comportamento não medido
};

// EAN-13: deixar a derivação de check digit explícita é decisão de dados, não heurística.
// Compute = dado de 12 dígitos, dígito derivado (default medido); Verify = dado de 13, dígito conferido.
enum class CheckDigitMode { Compute, Verify };

struct BarcodeSpec {
    BarcodeType type   = BarcodeType::Ean13;      // R1.5 default medido
    QString     code   = QStringLiteral("000000000000"); // R1.5 default medido (12 dígitos)
    CheckDigitMode checkDigit = CheckDigitMode::Compute;

    double widthMm     = 37.29;   // R5.5 medido (EAN-13)  — 35.03 para GS1 DataMatrix (fora da v1)
    double heightMm    = 25.93;   // R5.5 medido
    double rotationDeg = 0.0;     // R1.5 medido

    std::optional<double> narrowBarWidthMm;  // 0x180030790 / 0x1800311f0 — "não definido" é válido
    std::optional<double> narrowBarRatio;    // 0x180030700 / 0x180030940 — idem
    std::optional<double> magnificationPercent = 100.0; // slot 2 "100 %" medido (CAP passo 6)

    int quietZoneModules = 11;    // mínimo ISO 11 (EAN-13) / 10 (Code 128); NÃO medido (Em aberto 5) — só validação
    double humanReadableFontSizePt = 9.0; // TODO(F-019): não medido; ver Limitações
    Color  color = Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f); // swatch preto medido

    static BarcodeSpec defaultEan13();  // == os defaults acima, num único lugar
    static BarcodeSpec defaultCode128(); // type/code trocados; demais campos iguais
};

// Erro fechado. Não há valor para "alvo inválido": falha de página/camada retorna ObjectId 0.
enum class BarcodeError {
    None,                 // validação e encode ok
    InvalidType,          // tipo fora do subconjunto D1 (ou não suportado pelo módulo)
    InvalidData,          // contagem/caractere/check digit inválidos para a simbologia (D5)
    InvalidGeometry,      // widthMm/heightMm/quietZoneModules inválidos ou barra < 1 módulo
    EncodeUnsupported     // válido para a simbologia, não implementado na v1 (add-on 15/18, 2D, FNC)
};

struct BarcodeValidation {
    BarcodeError error = BarcodeError::None;
    QString      message;   // literal medido quando existe (D5); vazio quando não medido
    bool ok() const { return error == BarcodeError::None; }
};

struct BarcodeEncoding {
    BarcodeError error = BarcodeError::None;
    QString      message;
    QVector<bool> modules;        // true = barra, false = espaço, na ordem do símbolo
    int quietZoneModules = 0;     // declarado, não desenhado (D3)
    QString humanReadable;        // texto legível gerado
};

class BarcodeEncoder {
public:
    static bool isSupportedType(BarcodeType type);          // IsBarCodeTypeSupported (0x18001f120)
    static BarcodeValidation validate(const BarcodeSpec& spec); // Parameters::Validate
    static BarcodeEncoding  encode(const BarcodeSpec& spec);    // GenerateBarcodeObjects
    static std::optional<int> computeCheckDigit(const QString& digits12); // getEan13/AddCheckDigit
};

} // namespace ArtPlus
```

Regras do contrato:

- erros são **retornados**, nunca lançados (`Command`/`Document` do projeto não usam exceções);
- `message` só é preenchida com literal **medido** (D5); caso contrário fica vazia e o chamador usa
  `error`. Nenhuma mensagem é inventada;
- `narrowBarWidthMm`/`narrowBarRatio` usam a mesma semântica do binário: `std::nullopt` = "não
  definido" (R4.1, `0x180030700`/`0x180030790`), estado válido;
- `magnificationPercent` é **armazenado, não validado** na v1: a faixa dos `%d` de
  `BAR/ENTER MAGNIFICATION BETWEEN %d AND %d` não foi lida (Em aberto 6).

### D5 — Validação (mensagens literais medidas) e regra de check digit

Catálogo de literais **medidos** (R3.2), com alcance declarado na v1:

| Literal | Uso na v1 | Estado |
|---|---|---|
| `EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED %d` | contagem inválida para `Ean13` ⇒ `InvalidData` | **medido** (string do engine); exibição na GUI não medida |
| `UPC-E REQUIRES 8 OR 12 DIGITS, YOU ENTERED %d` | reservado — `UPC-E` **não** está no subconjunto v1 | **medido**; não alcançável na v1 |
| `BAR/EAN MAGNIFICATION RANGE` | reservado para F-019a (faixa não medida) | **medido**; não emitido na v1 |

Regras de validação (ordem fixa: tipo → dado → geometria → encode):

1. `isSupportedType(spec.type) == false` ⇒ `InvalidType` (equivalente a `IsBarCodeTypeSupported`,
   `0x18001f120`).
2. `Ean13`:
   - `code` deve conter **apenas dígitos**; caractere não numérico ⇒ `InvalidData` (literal
     `BAR/INVALID CHARACTER IN NUMBER` existe, R3.2; a v1 usa `InvalidData` + mensagem vazia quando o
     literal não foi medido no contexto exato);
   - `12` dígitos + `CheckDigitMode::Compute` ⇒ dígito verificador derivado (mod 10, pesos `3/1` da
     direita para a esquerda) e concatenado. Esse é o caminho do default medido
     (`000000000000` → `0000000000000`, coerente com os 13 dígitos desenhados em `0 000000000000>`);
   - `13` dígitos + `CheckDigitMode::Verify` ⇒ dígito conferido; divergência ⇒ `InvalidData`
     (mensagem literal **não** medida — campo `message` vazio; ver Limitações);
   - `12` dígitos + `CheckDigitMode::Verify` e `13` dígitos + `CheckDigitMode::Compute` ⇒ `InvalidData`
     **sem** mensagem de contagem: a contagem é válida; a incoerência está no modo de dígito
     verificador (`src/prepress/barcode.cpp:342-347`). Ramo **não** explicitado em D5.2 e declarado
     aqui para não ficar só no código;
   - `15` ou `18` dígitos (EAN-13 + add-on 2/5) ⇒ **`EncodeUnsupported`**, porque a contagem é aceita
     pela mensagem medida mas o desenho do add-on não foi medido;
   - qualquer outra contagem ⇒ `InvalidData` com a mensagem literal formatada pelo `%d` substituído
     pela contagem (`EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED 7`).
3. `Code128`:
   - `code` vazio ⇒ `InvalidData`;
   - qualquer caractere fora de ASCII imprimível `0x20..0x7E` (subset B) ⇒ `InvalidData`; FNC/AI,
     `Code 128 C` e `GS1 128` ⇒ `EncodeUnsupported`;
   - check mod 103 **sempre** calculado pelo encoder (nunca aceito do usuário).
4. Geometria (`InvalidGeometry`): `widthMm <= 0`, `heightMm <= 0`, `quietZoneModules < 0`,
   `quietZoneModules` menor que o **mínimo da simbologia** — 11 para `Ean13` e 10 para `Code128`
   (`src/prepress/barcode.cpp:27-28`, `380-382`) — ou `widthMm` menor que o mínimo necessário para
   manter a barra estreita ≥ 1 módulo.
   A largura estreita efetiva é `narrowBarWidthMm` quando definida; caso contrário `widthMm` dividido
   pelo número de módulos (sem inventar X-dimension: a densidade do original não foi medida).
5. `quietZoneModules` **participa da validação** (mínimo por simbologia) e **não** é desenhado: o
   original não expõe campo de quiet zone em lugar algum medido (`CAP` passo 6 / §Campos, Em aberto 5).
   Os mínimos 11 e 10 são **padrão ISO/IEC 15420 (EAN-13) e ISO/IEC 15417 (Code 128), não medidos no
   original** — são decisão de implementação declarada, não observação (`barcode.cpp:25-28`).

Ordem e granularidade espelham `AddBarCodeAction`: `CreateParameters` → `SetVersion` → `SetCode` →
`SetClearAreaMargins` → `Parameters::Validate` → `BarCode::BarCode(Parameters)` (`0x180006460`, R1.1–R1.4).

### D6 — Undo: uma ação por criação, uma ação por edição

- **Criação** (`Add Barcode`, `Create Barcode Object`): empilha **um**
  `CreateObjectsCommand` (`src/document/undo.h:55-68`) com o snapshot do `GroupObject` **e** dos dois
  filhos, cada um com sua `LayerId`, e rótulo `"Create Barcode"`
  (`src/prepress/barcode.cpp:716-717`). Reuso de classe existente: nenhum comando novo para criação.
- **Edição** (`setType`, `setNarrowBarRatio`, `setNarrowBarWidthAndRatio`, `setCode`): empilha **um**
  `BarcodeEditCommand` novo, modelado em `BearerBarEditCommand`
  (`src/prepress/bearer_bar.h:44-67`): captura `BarcodeSpec` + a raiz e o conteúdo
  (`m_beforeRoot`/`m_beforeContent`, `m_afterRoot`/`m_afterContent`) guardando **`std::shared_ptr`
  dos próprios objetos do documento** — **não** `DocumentObject::clone()`. Motivo: `clone()` gera
  **ids novos** e destruiria a identidade do `groupId`/filhos; o undo precisa restaurar **a mesma**
  subárvore sob o **mesmo** `groupId` (`src/prepress/barcode.h:104-130`, onde o comentário registra
  exatamente essa restrição). É o mesmo mecanismo de `bearer_bar.cpp`.
  Motivo de não reutilizar `BearerBarEditCommand`: ele carrega `BearerBarParams`/`BearerBarManager`
  e o callback `onMarkRestored`, que não existem para barcode.
- `setNarrowBarWidthAndRatio` grava largura **e** razão no **mesmo** comando — reproduz
  `SetNarrowBarWidthAndRatio` (`0x1800311f0`), que existe justamente para evitar dois estados de undo
  (R4.1).
- `undo`/`redo` do projeto são `Command::undo/redo(Document&)`; a criação volta a `redo` recriando o
  grupo na mesma posição de z-order/camada (semântica já implementada em `CreateObjectsCommand`).
- **A ausência de undo na v1 é proibida**: nenhum setter deste módulo pode mutar o documento sem
  `push`. `Barcode::setSpecOnly` (grava no objeto em memória, sem tocar o `Document`) é permitido
  apenas para montagem, como em `BearerBar::setParams` (`bearer_bar.h:75`).

### D7 — UI: ligar **somente** dois controles existentes

Ligações permitidas — nada além disto:

| Controle existente | Arquivo:linha | Mudança |
|---|---|---|
| `Prepress > Add Barcode` (`Ctrl+Shift+B`) | `src/ui/main_window.cpp:1457` | deixa de ser `addDisabledAction`; `setEnabled(true)` + `connect(triggered → slot que chama `BarcodeManager::addBarcode(currentPage, currentLayer)`) |
| botão `Barcode` da toolbar | `src/ui/main_window.cpp:1201` | `addTool(..., /*enabled=*/true, ...)` + `connect(triggered → mesmo slot)` |

Regras:

- `Convert to Barcode` (`:1458-1459`) **permanece desabilitado** e sem `connect` — `CAP-20261201-07`
  mediu `enabled=False` nos dois estados e o fluxo nunca foi observado (R7, Em aberto 3). Habilitar
  seria invenção.
- **Nenhum** controle novo: não se cria barra contextual `<Barcode>`, diálogo, painel, campo de dado,
  combo de simbologia ou inspetor. A barra do original é desenho nativo fora da árvore UIA
  (`CAP` §Erros e limites 5) e não tem equivalente em `src/ui`.
- **Nenhuma** mudança de texto, ícone, layout, ordem, tamanho ou estilo. Em particular o tooltip
  `"Barcode requires the barcode contract"` (`:1201`) fica **inalterado** nesta fase: reescrevê-lo é
  mudança de texto de UI e exigiria autorização do proprietário. Fica registrado como pendência de
  fidelidade (Limitações), não como parte desta entrega.
- O slot usa o documento ativo; sem documento/página/camada válidos ⇒ não cria nada e não empilha
  comando (retorno `ObjectId 0`), sem mensagem inventada.

### D8 — Contrato C++17/Qt da representação e do manager

```cpp
class Barcode {
public:
    Barcode() = default;
    explicit Barcode(const BarcodeSpec& spec);

    const BarcodeSpec& spec() const;
    void setSpecOnly(const BarcodeSpec& spec); // só grava; não regenera, não toca o Document

    ObjectId objectId() const;   // GroupObject raiz; 0 = não aplicado
    QString  displayName() const;

    // Geometria pura (sem Document): barras + texto legível em pontos.
    BarcodeEncoding buildEncoding() const;
    QVector<QRectF>  buildBarRectsPt() const;   // uma rect por barra, origem local (0,0)

    ObjectId applyTo(Document& doc, PageId page, LayerId layer); // 0 = nada criado
    bool regenerate(Document& doc);                              // substitui, não acumula (0x18005b7f0)

    QJsonObject toMetadata() const;
    static std::optional<Barcode> fromMetadata(const QJsonObject& json, const Document& doc);
private:
    BarcodeSpec m_spec;
    ObjectId    m_groupId = 0;
};

class BarcodeManager {
public:
    explicit BarcodeManager(Document& document);
    void setUndoStack(UndoStack* stack);

    // Add Barcode / Create Barcode Object: cria com defaults (D1) e empilha UMA ação.
    ObjectId addBarcode(PageId page, LayerId layer);
    ObjectId addBarcode(PageId page, LayerId layer, const BarcodeSpec& spec);

    Barcode* find(ObjectId groupId);
    const QVector<Barcode>& barcodes() const;

    // Cada setter valida antes e empilha UMA ação (D6); false = recusado, documento intacto.
    bool setCode(ObjectId groupId, const QString& code);
    bool setType(ObjectId groupId, BarcodeType type);            // 0x1800639a0 + Regenerate
    bool setNarrowBarRatio(ObjectId groupId, std::optional<double> ratio);   // 0x180030940
    bool setNarrowBarWidthAndRatio(ObjectId groupId,
                                   std::optional<double> widthMm,
                                   std::optional<double> ratio); // 0x1800311f0 — UM comando

    // Persistência da identidade semântica (D3). Geometria já segue o pipeline normal.
    bool loadFromMetadata();
    bool saveToMetadata() const;
    QJsonObject toMetadata() const;

private:
    Document*  m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<Barcode> m_barcodes;
};

class BarcodeEditCommand : public Command {
public:
    BarcodeEditCommand(BarcodeManager* manager, ObjectId groupId); // manager precisa sobreviver ao comando
    void capture(Document& doc, const BarcodeSpec& before);
    void captureAfter(Document& doc, const BarcodeSpec& after);
    QString description() const override;   // "Edit Barcode"
    void undo(Document& doc) const override;
    void redo(Document& doc) const override;

private:
    // Mesma subárvore, mesmos ids: shared_ptr dos objetos do documento (D6).
    // `DocumentObject::clone()` geraria ids novos e não serve.
    std::shared_ptr<DocumentObject> m_beforeRoot;
    std::shared_ptr<DocumentObject> m_afterRoot;
    std::vector<std::shared_ptr<DocumentObject>> m_beforeContent;
    std::vector<std::shared_ptr<DocumentObject>> m_afterContent;
};
```

Forma de metadata (decisão do ArtPlus, **não** observação do original):

```json
"metadata": {
  "Barcodes": {
    "version": 1,
    "items": [
      { "groupId": 42, "type": "EAN-13", "code": "000000000000",
        "checkDigit": "compute", "widthMm": 37.29, "heightMm": 25.93, "rotationDeg": 0.0,
        "narrowBarWidthMm": null, "narrowBarRatio": null,
        "magnificationPercent": 100.0, "quietZoneModules": 11 }
    ]
  }
}
```

`DocumentMarks.version` e o `format` do `.artplus` **não** mudam: a chave é opcional e nenhum leitor
ramifica por ela (mesma política de ADR-018 D4). `groupId` inexistente no documento ⇒ item descartado
na carga.

### D9 — Testabilidade sem GUI

Alvo `BarcodeF019Tests` (`tests/unit/test_barcode.cpp`, tolerância de geometria declarada
`kBarcodeTolPt = 0.03`), tudo sem instanciar widget:

1. **EAN-13 encode** — 12 dígitos ⇒ 95 módulos com guardas `101`/`01010`/`101` nas posições
   esperadas; `humanReadable` com 13 dígitos no formato `d1 d2..d13`.
2. **Check digit** — vetores conhecidos (`000000000000`→`0`, `400638133393`→`1`, `590123412345`→`7`);
   `Verify` aceita o dígito correto e recusa o errado com `InvalidData`.
3. **Validação EAN-13** — 7 dígitos ⇒ `InvalidData` e `message` ==
   `EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED 7`; 15/18 ⇒ `EncodeUnsupported`.
4. **Code 128** — subset B codifica e decodifica a própria tabela de módulos (round-trip do vetor de
   larguras); caractere não imprimível ⇒ `InvalidData`; GS1/FNC ⇒ `EncodeUnsupported`.
5. **Geometria** — `widthMm <= 0` / `heightMm <= 0` / quiet zone negativa ⇒ `InvalidGeometry`;
   `buildBarRectsPt()` de EAN-13 cabe em `37.29 × 25.93 mm` convertidos para pt (± `kBarcodeTolPt`).
6. **Documento** — `addBarcode` cria `GroupObject` com 2 filhos (`PathObject` + `TextObject`), ambos na
   `LayerId` pedida, `Color` CMYK K=1 no path, `fontFamily == "OCR-B"` no texto; página/camada inválida
   ⇒ `ObjectId 0` e documento inalterado.
7. **Undo de criação** — após `addBarcode` há 1 comando; `undo` remove grupo e filhos; `redo` recria
   com os mesmos ids e z-order.
8. **Undo de edição** — `setNarrowBarWidthAndRatio` empilha **1** comando e um `undo` restaura os dois
   campos; `setType` empilha 1 comando e o `undo` restaura tipo, dado e geometria.
9. **Metadata** — `toMetadata`/`loadFromMetadata` round-trip; `groupId` inexistente é descartado;
   documento sem a chave carrega com zero barcodes.
10. **Erro fechado** — `BarcodeError` não tem valor de "alvo inválido" (verificado por teste de
    `ObjectId 0` em página inválida).

## Mapeamento binário → ArtPlus

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `0x180006460` `AddBarCodeAction` ctor | `BarcodeManager::addBarcode(PageId, LayerId, const BarcodeSpec&)` | `CreateParameters`→`SetCode`→`Validate`→`BarCode`→`SetTransformation`; defaults medidos de R1.5 |
| `0x180007720` `AddBarCodeAction::DoActionSelf` | `Barcode::applyTo(Document&, PageId, LayerId)` | execução da inserção (`ContentAction` tipo `0x10`) |
| `0x1800089b0` `GetBarCode@AddBarCodeAction` | retorno `ObjectId` de `addBarcode` | identifica o grupo criado |
| `0x18000dcc0` `BarCode(Type, string)` | `Barcode(BarcodeSpec)` / `Barcode::buildEncoding` | tipo + dado |
| `0x18000dc30` `BarCode(Parameters const&)` | `BarcodeManager::addBarcode(spec)` | parâmetros completos |
| `0x18000da80` clone (`CloneStrategy`) | `BarcodeEditCommand::capture` / `captureAfter` | snapshot por `std::shared_ptr` dos próprios objetos (ids preservados); `DocumentObject::clone()` geraria ids novos e não serve para restaurar a mesma subárvore |
| `0x18000e340` dtor | implícito (`std::shared_ptr`) | — |
| `0x18001f060` `BarCodeModule::Create` | `BarcodeManager` (registro no núcleo) | módulo de documento |
| `0x18001f120` `IsBarCodeTypeSupported` | `BarcodeEncoder::isSupportedType` | subconjunto D1 |
| `0x18005b7f0` `Regenerate(BarCode&)` | `Barcode::regenerate(Document&)` | substitui conteúdo, não acumula |
| `0x180030700`/`0x180030790` getters | `BarcodeSpec::narrowBarRatio` / `narrowBarWidthMm` | `std::optional` = "não definido" |
| `0x180030940` `SetNarrowBarRatio` | `BarcodeManager::setNarrowBarRatio` | uma ação de undo |
| `0x1800311f0` `SetNarrowBarWidthAndRatio` | `BarcodeManager::setNarrowBarWidthAndRatio` | largura+razão em **um** comando |
| `0x1800639a0` `SetType` (export) | `BarcodeManager::setType` | valida → regenera → um comando |
| `0x18005c920` `AddCheckDigit` | `BarcodeEncoder::computeCheckDigit` + `CheckDigitMode` | dígito derivado, não digitado |
| `0x18002dd90` `GetBarCodeName` (limite `0x88`) | `BarcodeType` (registro v1: 2 de 136) | lista completa adiada (Em aberto 7) |
| `0x180025150` `GenerateBarcodeObjects` | `BarcodeEncoder::encode()` | módulos → `BarcodeEncoding` |
| `0x180023b30` `BarcodeCreatorToObject` | `Barcode::applyTo` (Path + Text) | creator → objetos do documento |
| `0x180004c80` `crebarean13` | `BarcodeEncoder` (ramo `Ean13`) | criador da simbologia medida |
| `0x180050670` `checkBarcode` | `BarcodeEncoder::validate` (ramo `Ean13`) | normalização/contagem de dígitos |
| `0x180050ff0` `getEan13` | `BarcodeEncoder::computeCheckDigit` | derivação do EAN-13 canônico |
| `0x18002ee00` `InitializeBarcodes` | `BarcodeEncoder::isSupportedType` (tabela v1) | registro só do subconjunto |
| `0x18000fd40`/`0x18000fe40`/`0x1800304a0`/`0x180030280`/`0x180030390` multicolor | **fora da v1** | `optional<ColorList>`, máscara `0x2a040000` |
| `0x18002c5c0` `SetHeight`, `0x18002e910` `SetMagnification`, `0x180022610` `SetBarWidthReduction`, `0x1800228a0`, `0x18002b520`, `0x180045ca0` `SetOutputResolution`, `0x18002efa0` `SetMargins`, `0x180022fb0` `SetBearerBars` | **fora da v1** (campos de `BarcodeSpec` reservados) | unidades/faixas não medidas (Em aberto 5, 6) |
| `0x1800608b0` `SetHumanReadable` | `BarcodeSpec::humanReadableFontSizePt` (texto sempre gerado) | toggle não medido |
| `0x180028b40` `ConvertToBarCode` | **não implementado** | UI permanece desabilitada (R7) |
| `0x18002dd90` `GetOrCreateConvertedBarCodeLayer` | **não implementado** | pertence ao caminho de conversão |
| `0x180010470` `BarECC200::GenerateBarcodePaths`, `0x18001c4c0` `BarQR::GenerateBarcodePaths`, `0x18000c330`/`0x18000f470`/`0x18000f6f0` encoders de matriz, `0x18005db90` `GetDataMatrixSymbolSize`, `0x18002b7f0` `GetQRErrorCorrection` | **fora da v1** (2D) | F-019a/F-019b |

## Alternativas descartadas

1. **Criar `ObjectType::Barcode` no núcleo do documento.** Descartada pelos mesmos motivos de ADR-001
   (alternativa 3) e ADR-018 (alternativa 2): `ObjectType` é consultado por seleção, hit-test,
   `clone`, exportação e todos os `switch` de `src/document`; um tipo novo obriga a alterar
   `src/pdf` sem nenhuma evidência de serialização (Em aberto 4). O grupo `GroupObject` +
   `metadata.Barcodes` cobre a v1 e degrada bem: sem metadata, o desenho continua correto.
2. **Herdeiro dedicado (`BarcodeObject : DocumentObject`) em vez de grupo.** Descartada: exige tipo
   novo em `ObjectType` (mesmo problema) ou um `ObjectType::Group` "disfarçado", que enganaria
   seleção/zoom/duplicação. O grupo é o mesmo mecanismo já usado por `BearerBar::applyTo` e
   `CutMark` (ADR-001/ADR-002), com prova de funcionamento no pipeline existente.
3. **Implementar as 39 simbologias da lista de UI na v1.** Descartada: só `EAN-13` tem caminho medido
   (`CAP` defaults + `crebarean13`/`getEan13`/`checkBarcode`); das 39, 2D inteiro depende de
   `GenerateBarcodePaths` sem layout medido, e `IsBarCodeTypeSupported` (o filtro que decide o que o
   módulo aceita) nunca foi enumerado (Em aberto 7). Implementar por nome de UI seria inventar
   semântica de encode.
4. **Ler o engine real (`BarCodeLib`/`ArtProBarcodes`) por DLL nativa.** Descartada: AGENTS.md exige
   clone em C++17/Qt próprio; carregar DLL do original criaria dependência de licença/binário,
   impossível de testar sem a instalação e proibida pela fronteira de D2.
5. **Barra contextual `<Barcode>` recriada na UI.** Descartada pela LEI MÁXIMA: é superfície nova
   (10 controles) e a original é desenho nativo fora da árvore UIA (`CAP` §Erros e limites 5). O
   contrato do manager (D8) já expõe os setters que uma barra futura consumiria, sem antecipar UI.
6. **Habilitar `Convert to Barcode` "por simetria".** Descartada: o item foi medido `enabled=False`
   nos dois estados e nenhum passo do fluxo existe (R7, Em aberto 3). Habilitar sem comportamento
   seria stub silencioso (AGENTS.md §6.6).
7. **Gravar parâmetros em `DocumentObject::name()`/`transform()`.** Descartada: nome é dado visível
   (quebra ao renomear) e a matriz não carrega tipo/dado/check digit; `metadata.Barcodes` é o local
   com precedente (`metadata.DocumentMarks`).
8. **Persistir todas as propriedades do objeto original (magnificação validada, BWR, device
   compensation, bearer bars, separações).** Descartada na v1: unidades e faixas não medidas
   (Em aberto 6) e multicolor depende de máscara de tipos (`0x2a040000`) sem enumeração. Campos
   ficam declarados e inertes no `BarcodeSpec`, nunca gravados às cegas.
9. **Escalar a geometria por `narrowBarRatio` derivado da caixa medida.** Descartada: implicaria
   afirmar uma X-dimension que o original não expõe (R4.3: razão/largura não têm campo na barra);
   o `BarcodeSpec` mantém `std::optional` "não definido" e escala pela largura total medida.

## Consequências

Arquivos afetados:

| Arquivo | Ação |
|---|---|
| `src/prepress/barcode.h` | novo (D2, D4, D8) |
| `src/prepress/barcode.cpp` | novo (encoder, validação, representação, undo) |
| `CMakeLists.txt` | adicionar os dois fontes ao alvo da biblioteca; alvo de teste `BarcodeF019Tests` **só** quando `tests/unit/test_barcode.cpp` existir (referenciar teste inexistente quebra o configure) |
| `src/ui/main_window.cpp` | **somente** `:1457` (habilitar `Add Barcode` + `connect`) e `:1201` (`enabled=true` + `connect`); nenhum outro trecho, nenhum texto |
| `src/document/**` | **nenhuma** mudança: `metadata()`, `addObject` e `undo.h` (`CreateObjectsCommand`) já bastam |
| `src/pdf/**` | **nenhuma** mudança nesta feature |
| `tests/unit/test_barcode.cpp` | entregue pelo agente `testes` (D9) |

Impacto e risco:

- **Risco de fidelidade (alto, declarado).** Só a UI e os defaults de EAN-13 são medidos. Encode
  EAN-13/Code 128, validação, undo e a representação grupo+path+texto são **decisão de projeto**,
  não observação. O gate `--stage audit` não pode tratar esta entrega como paridade visual com o
  original.
- **`Add Barcode` passa a modificar o documento** (cria objeto e empilha undo). É a primeira vez que
  `Prepress` escreve no documento pela UI; qualquer regressão de seleção/z-order aparece aqui.
- **Fidelidade visual parcial:** o texto legível v1 usa `d1 d2..d13` + OCR-B e fonte de 9 pt; o
  original desenha `0 000000000000>` (com `>` final de significado não determinado, R1 nota) e a
  fonte efetiva não foi lida. Divergência declarada, não mascarada.
- **Metadata é aditiva e opcional:** documentos antigos carregam com zero barcodes; `format` e
  `DocumentMarks.version` não mudam. Nenhuma migração de dados é necessária.
- **Contrato que atravessa módulos:** `prepress → document` já existe (mesma direção de
  `bearer_bar`, `cut_mark`, `variables`). A ligação `ui → prepress` é nova **apenas** para
  `Add Barcode`/botão `Barcode` e exige revisão do orquestrador antes de `implementacao`
  (AGENTS.md §6.8), porque a LEI MÁXIMA exige diff restrito às duas linhas declaradas em D7.

## Limitações (declaradas, não bloqueantes da v1)

1. **Serialização no PDF/PDF+ não provada** — nenhum arquivo foi gravado (`CAP` passo 11, Em aberto 4).
   Não se cria chave privada, camada OC ou marcação de PDF+ sem medição.
2. **39 simbologias / 136 IDs** — a v1 implementa `EAN-13` e `Code 128`; as 37 restantes e os 134 IDs
   não cobertos ficam para fases seguintes (Em aberto 7).
3. **`Convert to Barcode`** — permanece desabilitado; `0x180028b40` tem confiança media e nenhum
   fluxo observado (R7, Em aberto 3).
4. **Quiet zone** — sem campo medido no original (Em aberto 5). Os mínimos 11 (EAN-13) e 10 (Code 128)
   em `src/prepress/barcode.cpp:27-28` são **padrão ISO/IEC 15420 / 15417, não medidos** — decisão de
   implementação, usada só para validar; nenhuma zona clara é desenhada.
   `BarcodeSpec::defaultCode128()` (`barcode.cpp:256-263`) não inventa defaults: **reusa o dado medido
   `000000000000`** (válido no Code Set B) e mantém `quietZoneModules = 11` do struct (≥ mínimo 10).
5. **Check digit com mensagem não medida** — a regra (mod 10, `3/1`) é a do EAN-13; o texto literal
   para dígito divergente não foi medido, então `message` fica vazia e o código `InvalidData` é o
   contrato.
6. **Magnificação, BWR, device compensation, output resolution, bearer bars, multicolor** — campos
   declarados/`std::nullopt`, sem validação de faixa (Em aberto 6) e sem UI.
7. **Texto legível e fonte** — `>` final do desenho medido não reproduzido; tamanho de fonte 9 pt é
   `TODO(F-019)` (não medido). A v1 acerta os 13 dígitos e a família OCR-B.
8. **Posição exata em mm** não lida (Em aberto 9): v1 posiciona no canto superior esquerdo do
   `mediaBox` com offset `0`.
9. **Seleção de objeto não comprovada** (Em aberto 8): `Add Barcode` na v1 **sempre cria um novo**
   objeto; não há caminho que edite "o selecionado", porque o estado "com barcode selecionado" nunca
   foi medido com sucesso.
10. **Undo/redo na GUI não medido** (Em aberto 1): a v1 garante **uma** ação por operação no
    `UndoStack`, com rótulos internos `Create Barcode` (`src/prepress/barcode.cpp:717`) e
    `Edit Barcode` (`src/prepress/barcode.h:114`) — rótulos do original não foram observados.
11. **Tooltip do botão `Barcode`** (`main_window.cpp:1201`) continua dizendo
    `"Barcode requires the barcode contract"`; alterar texto de UI exige autorização do proprietário
    (LEI MÁXIMA). Pendência de fidelidade registrada, não executada.
12. **Relação `DocumentBarCode` ↔ `ArtProBarcodes`** (Em aberto 11) não resolvida; a v1 implementa o
    desenho por conta própria e não afirma qual engine do original renderiza o objeto.

## Ambiguidades registradas (não decididas em silêncio)

| # | Ambiguidade (spec) | Efeito nesta ADR |
|---|---|---|
| A1 | Em aberto 1 — rótulo e granularidade de undo não medidos | D6 fixa "uma ação por criação/edição" com rótulos internos `Create Barcode`/`Edit Barcode`; rótulo literal do original segue como pendência de `comportamento` |
| A2 | Em aberto 2 — nenhuma mensagem de erro vista na GUI | D5 usa os literais do engine apenas em `message`; exibição (barra/painel/modal) não é decidida |
| A3 | Em aberto 3 — `Convert to Barcode` sem fluxo | D7 mantém o item desabilitado; `0x180028b40` não implementado |
| A4 | Em aberto 4 — serialização PDF não provada | D3 proíbe chave privada; exportação usa só o pipeline existente de path/texto |
| A5 | Em aberto 5 — quiet zone/check digit sem campo visível | D5.5 trata quiet zone como validação; check digit derivado do padrão EAN-13 |
| A6 | Em aberto 6 — unidades/faixas de magnificação, BWR, compensação | campos inertes em `BarcodeSpec`; `BAR/EAN MAGNIFICATION RANGE` reservado |
| A7 | Em aberto 7 — lista efetiva de tipos suportados | D1 fixa o subconjunto v1; `isSupportedType` é o único filtro |
| A8 | Em aberto 8 — `Add Barcode` com seleção | D7 sempre cria novo; comportamento com seleção não é afirmado |
| A9 | Em aberto 9 — X/Y em mm | D3 usa canto do `mediaBox`, offset `0` |
| A10 | Em aberto 10 — `Get Properties From Server` | fora do escopo; nenhuma chamada de rede no módulo |
| A11 | Em aberto 11 — engine de render (`BarCodeLib` × `ArtProBarcodes`) | D2 proíbe DLL nativa; a v1 é encode próprio |

Se qualquer ambiguidade for resolvida com evidência contrária, o delta fica restrito a
`src/prepress/barcode.*` (encode/validação/geometria) e ao texto literal de `message`; o contrato do
manager (D8), a chave `metadata.Barcodes` e as duas ligações de UI (D7) não mudam.

## Estado

aprovado (arquitetura, 2026-12-01)

Feature: **F-019**.

---

_(Gate da etapa: `python scripts/gate.py --feature F-019 --stage adr` — saída colada no handoff do
agente `arquitetura`.)_
