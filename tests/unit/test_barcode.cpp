// F-019 — Barcode (`Prepress > Add Barcode`). Unit tests for ADR-019 D9.
//
// Contrato sob teste (docs/decisions/ADR-019-barcode.md):
//   D3   representação no documento: GroupObject + PathObject (CMYK K=1, sem
//        stroke) + TextObject (OCR-B); geometria em ponto PDF escalada para
//        BarcodeSpec::widthMm × heightMm;
//   D4   contrato de dados e erro fechado (BarcodeError, sem valor "alvo inválido");
//   D5   validação na ordem tipo → dado → geometria → encode, com os literais
//        medidos (R3.2: `EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED %d`);
//   D5.2 check digit mod 10, pesos 3/1 da direita para a esquerda
//        (GHIDRA-DocumentBarCode-0x18005c920, GHIDRA-ArtProBarcodes-0x180050ff0);
//   D5.3 Code 128: check mod 103 sempre calculado pelo encoder, Code Set B;
//   D6   undo: UMA ação por criação ("Create Barcode") e UMA por edição
//        ("Edit Barcode"); undo/redo restauram tipo, dado, geometria e z-order;
//   D8   toMetadata/fromMetadata e a chave metadata.Barcodes (version 1, items[]);
//   D9   casos 1..10 deste alvo.
//
// Defaults medidos em CAP-20261201-07 (R1.5 / R5.5): EAN-13, dado
// `000000000000`, 37,29 × 25,93 mm, rotação 0,00°, swatch preto, fonte OCR-B.
//
// Tolerância de geometria declarada por ADR-019 D9: ±0,03 pt (≈ 0,01 mm).
// Nenhum widget é instanciado: a feature é backend puro (D2/D9).
//
// Alvo esperado: `BarcodeF019Tests` (o CMakeLists é da implementação).
//
// Divergências encontradas entre src/prepress/barcode.* e a ADR-019 estão
// registradas no HANDOFF do agente `testes`; nada em src/ foi alterado aqui.

#include <QtTest/QtTest>

#include <QJsonArray>
#include <QJsonObject>
#include <QPointF>
#include <QRectF>
#include <QVector>

#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <vector>

#include "../../src/prepress/barcode.h"
#include "../../src/document/document_model.h"
#include "../../src/document/undo.h"

using namespace ArtPlus;

namespace {

// ADR-019 D9: tolerância de geometria declarada (±0,03 pt ≈ 0,01 mm).
constexpr double kBarcodeTolPt = 0.03;
constexpr double kPtsPerMm = 72.0 / 25.4;

// A4 (210,00 × 297,00 mm) em pontos PDF, página usada como fixture.
const QRectF kA4Pt(0.0, 0.0, 595.276, 841.89);

bool nearPt(double a, double b, double tol = kBarcodeTolPt) {
    return std::fabs(a - b) <= tol;
}

QString rectText(const QRectF& r) {
    return QStringLiteral("[%1,%2 - %3,%4]")
        .arg(r.left(), 0, 'f', 4).arg(r.top(), 0, 'f', 4)
        .arg(r.right(), 0, 'f', 4).arg(r.bottom(), 0, 'f', 4);
}

// Vetor de módulos a partir de uma string de padrão binário ('1' = barra).
QVector<bool> modulesFromPattern(const char* pattern) {
    QVector<bool> out;
    for (const char* p = pattern; *p != '\0'; ++p) out.append(*p == '1');
    return out;
}

// Vetor de módulos a partir das larguras bar/space/bar/space/... (ISO/IEC 15417).
QVector<bool> modulesFromWidths(const char* widths) {
    QVector<bool> out;
    bool bar = true;
    for (const char* p = widths; *p != '\0'; ++p) {
        const int count = *p - '0';
        for (int i = 0; i < count; ++i) out.append(bar);
        bar = !bar;
    }
    return out;
}

struct ModuleRun {
    int start = 0;
    int length = 0;
};

// Sequências máximas de módulos de barra: uma por barra desenhada (D3).
QVector<ModuleRun> barRuns(const QVector<bool>& modules) {
    QVector<ModuleRun> runs;
    const int count = static_cast<int>(modules.size());
    int index = 0;
    while (index < count) {
        if (!modules.at(index)) {
            ++index;
            continue;
        }
        const int start = index;
        while (index < count && modules.at(index)) ++index;
        runs.append(ModuleRun{start, index - start});
    }
    return runs;
}

int barRunCount(const QVector<bool>& modules) {
    return static_cast<int>(barRuns(modules).size());
}

// Todos os runs máximos (barras e espaços), na ordem do símbolo. Usado para
// provar a contagem de transições, que barRuns() não conta (ele só conta barras).
QVector<ModuleRun> allRuns(const QVector<bool>& modules) {
    QVector<ModuleRun> runs;
    const int count = static_cast<int>(modules.size());
    int index = 0;
    while (index < count) {
        const bool value = modules.at(index);
        const int start = index;
        while (index < count && modules.at(index) == value) ++index;
        runs.append(ModuleRun{start, index - start});
    }
    return runs;
}

struct PageFixture {
    PageId page = 0;
    LayerId layer = 0;
};

// Página com uma camada: pré-requisito de Barcode::applyTo (D3).
PageFixture setupPage(Document& doc, const QRectF& media) {
    auto layer = std::make_shared<Layer>(QStringLiteral("Page 1"));
    doc.addLayer(layer);

    auto page = std::make_shared<Page>();
    page->boxes().mediaBox = media;
    page->boxes().cropBox = media;
    page->boxes().bleedBox = media;
    page->boxes().trimBox = media;
    page->boxes().artBox = media;
    page->addLayer(layer->id());
    doc.addPage(page);

    PageFixture fixture;
    fixture.page = page->id();
    fixture.layer = layer->id();
    return fixture;
}

bool layerHas(const Document& doc, LayerId layerId, ObjectId objectId) {
    auto layer = doc.layer(layerId);
    if (!layer) return false;
    for (ObjectId id : layer->objects()) {
        if (id == objectId) return true;
    }
    return false;
}

// Classificação dos filhos do grupo de barcode (D3).
struct ContentSummary {
    int paths = 0;
    int texts = 0;
    std::shared_ptr<PathObject> path;
    std::shared_ptr<TextObject> text;
};

ContentSummary summarize(const Document& doc, ObjectId groupId) {
    ContentSummary summary;
    auto group = doc.object(groupId);
    if (!group) return summary;
    for (ObjectId childId : group->children()) {
        auto child = doc.object(childId);
        if (!child) continue;
        if (child->type() == ObjectType::Path) {
            ++summary.paths;
            if (!summary.path) summary.path = std::dynamic_pointer_cast<PathObject>(child);
        } else if (child->type() == ObjectType::Text) {
            ++summary.texts;
            if (!summary.text) summary.text = std::dynamic_pointer_cast<TextObject>(child);
        }
    }
    return summary;
}

} // namespace

class TestBarcodeF019 : public QObject {
    Q_OBJECT

private slots:
    // D9.2 — checker mod 10 (pesos 3/1) sobre vetores conhecidos; entradas que
    // não são 12 dígitos ASCII não produzem dígito (nenhum valor inventado).
    void testCheckDigit_D9_2() {
        struct Case {
            const char* digits12;
            int expected;
        };
        // Vetores de ADR-019 D9.2 (aritmética GTIN/EAN-13, independente do encoder).
        const Case cases[] = {
            {"000000000000", 0},
            {"400638133393", 1},
            {"590123412345", 7},
        };

        for (const Case& c : cases) {
            const std::optional<int> check =
                BarcodeEncoder::computeCheckDigit(QString::fromLatin1(c.digits12));
            QVERIFY2(check.has_value(),
                     qPrintable(QStringLiteral("F-019: %1 deve produzir check digit")
                                    .arg(QString::fromLatin1(c.digits12))));
            QCOMPARE(*check, c.expected);
        }

        // Limite/falha: contagens diferentes de 12 e caracteres não numéricos.
        QVERIFY2(!BarcodeEncoder::computeCheckDigit(QStringLiteral("40063813339")).has_value(),
                 "F-019: 11 dígitos não têm check digit");
        QVERIFY2(!BarcodeEncoder::computeCheckDigit(QStringLiteral("4006381333931")).has_value(),
                 "F-019: 13 dígitos já contêm o check digit");
        QVERIFY2(!BarcodeEncoder::computeCheckDigit(QString()).has_value(),
                 "F-019: string vazia não tem check digit");
        QVERIFY2(!BarcodeEncoder::computeCheckDigit(QStringLiteral("40063813339A")).has_value(),
                 "F-019: caractere não numérico não tem check digit");
    }

    // D9.1/D9.2 — EAN-13: 12 dígitos + Compute deriva o dígito e o formato
    // legível é `d1 d2..d13`; 13 dígitos + Verify aceita o correto e recusa o
    // errado com InvalidData (mensagem não medida fica vazia, D5/Limitações 5).
    void testEan13CheckDigitFlow_D9_1_D9_2() {
        // Default medido (CAP-20261201-07) — caminho do `000000000000`.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QVERIFY2(validation.ok(), "F-019: default EAN-13 (12 dígitos, compute) deve validar");
            QVERIFY2(validation.message.isEmpty(), "F-019: validação ok não emite mensagem");

            const BarcodeEncoding encoding = BarcodeEncoder::encode(spec);
            QCOMPARE(encoding.error, BarcodeError::None);
            QCOMPARE(encoding.humanReadable, QStringLiteral("0 000000000000"));
            QCOMPARE(encoding.modules.size(), 95);
        }

        // 12 dígitos ⇒ dígito derivado 1 ⇒ "4 006381333931".
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("400638133393");
            const BarcodeEncoding encoding = BarcodeEncoder::encode(spec);
            QCOMPARE(encoding.error, BarcodeError::None);
            QCOMPARE(encoding.humanReadable, QStringLiteral("4 006381333931"));
        }

        // 13 dígitos com o check digit correto ⇒ aceito (Verify).
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("4006381333931");
            spec.checkDigit = CheckDigitMode::Verify;
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QVERIFY2(validation.ok(), "F-019: 13 dígitos com check correto devem validar em Verify");

            const BarcodeEncoding encoding = BarcodeEncoder::encode(spec);
            QCOMPARE(encoding.error, BarcodeError::None);
            QCOMPARE(encoding.humanReadable, QStringLiteral("4 006381333931"));
        }

        // 13 dígitos com o check digit errado ⇒ InvalidData, mensagem vazia
        // (o literal para divergência de check digit não foi medido).
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("4006381333930");
            spec.checkDigit = CheckDigitMode::Verify;
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidData);
            QVERIFY2(validation.message.isEmpty(),
                     "F-019: mensagem de check digit divergente não foi medida ⇒ vazia");
            QCOMPARE(BarcodeEncoder::encode(spec).error, BarcodeError::InvalidData);
        }

        // 12 dígitos + Compute e 13 + Verify são os únicos pares coerentes de
        // (contagem, modo); os cruzados são InvalidData sem literal de contagem.
        {
            BarcodeSpec compute13 = BarcodeSpec::defaultEan13();
            compute13.code = QStringLiteral("4006381333931");
            QCOMPARE(BarcodeEncoder::validate(compute13).error, BarcodeError::InvalidData);

            BarcodeSpec verify12 = BarcodeSpec::defaultEan13();
            verify12.code = QStringLiteral("400638133393");
            verify12.checkDigit = CheckDigitMode::Verify;
            QCOMPARE(BarcodeEncoder::validate(verify12).error, BarcodeError::InvalidData);
        }
    }

    // D9.1 — 95 módulos, guardas 101 / 01010 / 101 nas posições do padrão
    // EAN-13 (3 + 6×7 + 5 + 6×7 + 3); quiet zone participa só da validação.
    void testEan13Encode_D9_1() {
        const BarcodeSpec spec = BarcodeSpec::defaultEan13();
        Barcode barcode(spec);
        const BarcodeEncoding encoding = barcode.buildEncoding();

        QCOMPARE(encoding.error, BarcodeError::None);
        QCOMPARE(encoding.modules.size(), 95);
        QCOMPARE(encoding.quietZoneModules, spec.quietZoneModules); // declarado, não desenhado
        QCOMPARE(encoding.humanReadable, QStringLiteral("0 000000000000"));

        // Guarda inicial: 0..2.
        QVERIFY2(encoding.modules.mid(0, 3) == modulesFromPattern("101"),
                 "F-019: guarda inicial 101 nas posições 0..2");
        // Guarda central: 45..49 (3 + 6×7 = 45).
        QVERIFY2(encoding.modules.mid(45, 5) == modulesFromPattern("01010"),
                 "F-019: guarda central 01010 nas posições 45..49");
        // Guarda final: 92..94 (95 - 3).
        QVERIFY2(encoding.modules.mid(92, 3) == modulesFromPattern("101"),
                 "F-019: guarda final 101 nas posições 92..94");

        // O mesmo símbolo obtido por dois caminhos (12+Compute e 13+Verify) tem
        // de ser idêntico: o check digit é dado derivado, não arbitrado.
        BarcodeSpec explicitCheck = BarcodeSpec::defaultEan13();
        explicitCheck.code = QStringLiteral("4006381333931");
        explicitCheck.checkDigit = CheckDigitMode::Verify;
        BarcodeSpec computedCheck = BarcodeSpec::defaultEan13();
        computedCheck.code = QStringLiteral("400638133393");
        QVERIFY2(BarcodeEncoder::encode(computedCheck).modules ==
                     BarcodeEncoder::encode(explicitCheck).modules,
                 "F-019: 12+Compute e 13+Verify devem gerar o mesmo vetor de módulos");

        // Texto legível: 13 dígitos no formato `d1 d2..d13`.
        const QString humanReadable = BarcodeEncoder::encode(computedCheck).humanReadable;
        QCOMPARE(humanReadable.size(), 14); // 13 dígitos + 1 separador
        QCOMPARE(humanReadable.at(0), QLatin1Char('4'));
        QCOMPARE(humanReadable.at(1), QLatin1Char(' '));
        QVERIFY2(humanReadable.mid(2) == QStringLiteral("006381333931"),
                 "F-019: humanReadable deve conter os 12 dígitos restantes");
    }

    // D9.3 — validação EAN-13: 7 dígitos ⇒ InvalidData com o literal medido;
    // 15/18 (add-on) ⇒ EncodeUnsupported; caractere não numérico ⇒ InvalidData.
    void testEan13Validation_D9_3() {
        // 7 dígitos: literal medido no engine (R3.2), `%d` = contagem.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("4006381"); // 7 dígitos
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidData);
            QCOMPARE(validation.message,
                     QStringLiteral("EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED 7"));

            const BarcodeEncoding encoding = BarcodeEncoder::encode(spec);
            QCOMPARE(encoding.error, BarcodeError::InvalidData);
            QCOMPARE(encoding.message, validation.message);
            QVERIFY2(encoding.modules.isEmpty(), "F-019: dado inválido não gera módulos");
        }

        // 15 dígitos (EAN-13 + add-on 2): contagem aceita pelo literal, desenho
        // do add-on não medido ⇒ EncodeUnsupported (D5.2).
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("400638133393100"); // 15 dígitos
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::EncodeUnsupported);
            QVERIFY2(validation.message.isEmpty(),
                     "F-019: EncodeUnsupported não tem literal medido ⇒ mensagem vazia");
            QCOMPARE(BarcodeEncoder::encode(spec).error, BarcodeError::EncodeUnsupported);
        }

        // 18 dígitos (EAN-13 + add-on 5) ⇒ EncodeUnsupported.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("400638133393100123"); // 18 dígitos
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::EncodeUnsupported);
        }

        // Caractere não numérico ⇒ InvalidData (literal não medido neste contexto).
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("40063813339X");
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidData);
            QVERIFY2(validation.message.isEmpty(),
                     "F-019: BAR/INVALID CHARACTER IN NUMBER não foi medido neste contexto");
        }

        // 1 dígito: o literal carrega a contagem real, não um `%d` fixo.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.code = QStringLiteral("4");
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidData);
            QCOMPARE(validation.message,
                     QStringLiteral("EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED 1"));
        }
    }

    // D9.4 — Code 128 subset B: start 104 no início, stop (13 módulos) no fim,
    // 11 módulos por símbolo, check mod 103 incluído pelo encoder.
    void testCode128Encode_D9_4() {
        const BarcodeSpec spec = BarcodeSpec::defaultCode128();
        QCOMPARE(spec.type, BarcodeType::Code128);
        QCOMPARE(BarcodeEncoder::isSupportedType(spec.type), true);

        Barcode barcode(spec);
        const BarcodeEncoding encoding = barcode.buildEncoding();
        QCOMPARE(encoding.error, BarcodeError::None);
        QCOMPARE(encoding.humanReadable, spec.code);

        // start + N dados + check = (N+2) símbolos de 11 módulos, stop de 13.
        const int codeLength = static_cast<int>(spec.code.size());
        QCOMPARE(encoding.modules.size(), 11 * (codeLength + 2) + 13);

        // Start B (valor 104) = larguras 2,1,1,2,1,4 (ISO/IEC 15417).
        QVERIFY2(encoding.modules.mid(0, 11) == modulesFromWidths("211214"),
                 "F-019: Code 128 deve iniciar com Start B (104)");
        // Stop (valor 106) = larguras 2,3,3,1,1,1,2 (13 módulos, termina em barra).
        const int modulesCount = static_cast<int>(encoding.modules.size());
        QVERIFY2(encoding.modules.mid(modulesCount - 13, 13) == modulesFromWidths("2331112"),
                 "F-019: Code 128 deve terminar com o padrão de stop");
        QVERIFY2(encoding.modules.last() == true,
                 "F-019: o último módulo do stop é barra (ISO/IEC 15417)");

        // Contagem de barras: o helper barRuns() conta apenas BARRAS. No Code
        // Set B cada símbolo de 11 módulos é bar-space-bar-space-bar-space
        // (3 barras), e o stop 2331112 fecha com 4 barras ⇒ 3*(N+2)+4.
        const QVector<ModuleRun> runs = barRuns(encoding.modules);
        const int expectedBars = 3 * (codeLength + 2) + 4;
        QVERIFY2(static_cast<int>(runs.size()) == expectedBars,
                 qPrintable(QStringLiteral("F-019: esperado %1 barras, obtido %2")
                                .arg(expectedBars).arg(runs.size())));
        for (const ModuleRun& run : runs) {
            QVERIFY2(run.length >= 1 && run.length <= 4,
                     qPrintable(QStringLiteral("F-019: largura de barra fora de 1..4 (%1 módulos)")
                                    .arg(run.length)));
        }

        // Contagem total de runs (barras + espaços): 6 por símbolo de 11 módulos
        // e 7 no stop ⇒ 6*(N+2)+7. Prova que não há fusão entre símbolos e que
        // cada transição é de 1 a 4 módulos (tabela ISO/IEC 15417).
        const QVector<ModuleRun> everyRun = allRuns(encoding.modules);
        const int expectedRuns = 6 * (codeLength + 2) + 7;
        QVERIFY2(static_cast<int>(everyRun.size()) == expectedRuns,
                 qPrintable(QStringLiteral("F-019: esperado %1 runs (barras+espaços), obtido %2")
                                .arg(expectedRuns).arg(everyRun.size())));
        for (const ModuleRun& run : everyRun) {
            QVERIFY2(run.length >= 1 && run.length <= 4,
                     qPrintable(QStringLiteral("F-019: largura de run fora de 1..4 (%1 módulos)")
                                    .arg(run.length)));
        }

        // Geometria de barras não vazia, dentro da caixa pedida.
        const QVector<QRectF> bars = barcode.buildBarRectsPt();
        QCOMPARE(static_cast<int>(bars.size()), barRunCount(encoding.modules));
        QVERIFY2(!bars.isEmpty(), "F-019: Code 128 deve produzir barras");
        const double widthPt = spec.widthMm * kPtsPerMm;
        const double heightPt = spec.heightMm * kPtsPerMm;
        for (const QRectF& r : bars) {
            QVERIFY2(r.width() > 0.0 && r.height() > 0.0,
                     qPrintable(QStringLiteral("F-019: barra sem área %1").arg(rectText(r))));
            QVERIFY2(r.left() >= -kBarcodeTolPt && r.right() <= widthPt + kBarcodeTolPt,
                     qPrintable(QStringLiteral("F-019: barra fora da largura %1").arg(rectText(r))));
            QVERIFY2(r.top() >= -kBarcodeTolPt && r.bottom() <= heightPt + kBarcodeTolPt,
                     qPrintable(QStringLiteral("F-019: barra fora da altura %1").arg(rectText(r))));
        }

        // Um caractere a mais ⇒ exatamente um símbolo de 11 módulos a mais.
        BarcodeSpec shorter = BarcodeSpec::defaultCode128();
        shorter.code = QStringLiteral("00000000000"); // 11 caracteres
        QCOMPARE(BarcodeEncoder::encode(shorter).modules.size(),
                 encoding.modules.size() - 11);
    }

    // D9.4 — Code 128: vazio/não imprimível ⇒ InvalidData; FNC (0xF1..0xF4),
    // que é gramática válida mas não implementada, ⇒ EncodeUnsupported.
    void testCode128Validation_D9_4() {
        {
            BarcodeSpec spec = BarcodeSpec::defaultCode128();
            spec.code = QString();
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidData);
            QVERIFY2(validation.message.isEmpty(), "F-019: sem literal medido ⇒ mensagem vazia");
        }

        {
            BarcodeSpec spec = BarcodeSpec::defaultCode128();
            spec.code = QStringLiteral("\x01");
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::InvalidData);
        }

        {
            // U+00E9 (é) está fora de 0x20..0x7E: Code Set B não cobre.
            BarcodeSpec spec = BarcodeSpec::defaultCode128();
            spec.code = QString::fromUtf8("caf\xc3\xa9");
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::InvalidData);
        }

        {
            // FNC1 não implementado na v1 (D5.3).
            BarcodeSpec spec = BarcodeSpec::defaultCode128();
            spec.code = QString(QChar(0xF1));
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::EncodeUnsupported);
            QCOMPARE(BarcodeEncoder::encode(spec).error, BarcodeError::EncodeUnsupported);
        }
    }

    // D9.5 / D5.4 — geometria inválida ⇒ InvalidGeometry: largura/altura não
    // positivas, quiet zone negativa ou abaixo do mínimo da simbologia, largura
    // estreita que não cabe na largura pedida, razão não positiva.
    void testGeometryValidation_D9_5() {
        const double invalidWidths[] = {0.0, -1.0, -37.29};
        for (double widthMm : invalidWidths) {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.widthMm = widthMm;
            const BarcodeValidation validation = BarcodeEncoder::validate(spec);
            QCOMPARE(validation.error, BarcodeError::InvalidGeometry);
            QVERIFY2(validation.message.isEmpty(),
                     "F-019: geometria inválida não tem literal medido ⇒ mensagem vazia");
            QCOMPARE(BarcodeEncoder::encode(spec).error, BarcodeError::InvalidGeometry);
        }

        const double invalidHeights[] = {0.0, -25.93};
        for (double heightMm : invalidHeights) {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.heightMm = heightMm;
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::InvalidGeometry);
        }

        // Quiet zone negativa.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.quietZoneModules = -1;
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::InvalidGeometry);
        }

        // Quiet zone abaixo do mínimo da simbologia (EAN-13 = 11, Code 128 = 10).
        {
            BarcodeSpec ean = BarcodeSpec::defaultEan13();
            ean.quietZoneModules = 10;
            QCOMPARE(BarcodeEncoder::validate(ean).error, BarcodeError::InvalidGeometry);

            BarcodeSpec eanOk = BarcodeSpec::defaultEan13();
            eanOk.quietZoneModules = 11;
            QVERIFY2(BarcodeEncoder::validate(eanOk).ok(),
                     "F-019: quiet zone 11 satisfaz o mínimo do EAN-13");

            BarcodeSpec c128 = BarcodeSpec::defaultCode128();
            c128.quietZoneModules = 9;
            QCOMPARE(BarcodeEncoder::validate(c128).error, BarcodeError::InvalidGeometry);

            BarcodeSpec c128Ok = BarcodeSpec::defaultCode128();
            c128Ok.quietZoneModules = 10;
            QVERIFY2(BarcodeEncoder::validate(c128Ok).ok(),
                     "F-019: quiet zone 10 satisfaz o mínimo do Code 128");
        }

        // Largura estreita definida que não cabe: 95 módulos × 1,0 mm = 95 mm.
        {
            BarcodeSpec spec = BarcodeSpec::defaultEan13();
            spec.narrowBarWidthMm = 1.0;
            QCOMPARE(BarcodeEncoder::validate(spec).error, BarcodeError::InvalidGeometry);

            BarcodeSpec fits = BarcodeSpec::defaultEan13();
            fits.narrowBarWidthMm = 0.3; // 95 × 0,3 mm = 28,5 mm ≤ 37,29 mm
            QVERIFY2(BarcodeEncoder::validate(fits).ok(),
                     "F-019: largura estreita que cabe na caixa deve validar");
        }

        // Largura estreita não positiva e razão não positiva.
        {
            BarcodeSpec zeroWidth = BarcodeSpec::defaultEan13();
            zeroWidth.narrowBarWidthMm = 0.0;
            QCOMPARE(BarcodeEncoder::validate(zeroWidth).error, BarcodeError::InvalidGeometry);

            BarcodeSpec zeroRatio = BarcodeSpec::defaultEan13();
            zeroRatio.narrowBarRatio = 0.0;
            QCOMPARE(BarcodeEncoder::validate(zeroRatio).error, BarcodeError::InvalidGeometry);

            BarcodeSpec negativeRatio = BarcodeSpec::defaultEan13();
            negativeRatio.narrowBarRatio = -2.0;
            QCOMPARE(BarcodeEncoder::validate(negativeRatio).error, BarcodeError::InvalidGeometry);

            BarcodeSpec nulls = BarcodeSpec::defaultEan13();
            nulls.narrowBarWidthMm = std::nullopt; // "não definido" é estado válido (R4.1)
            nulls.narrowBarRatio = std::nullopt;
            QVERIFY2(BarcodeEncoder::validate(nulls).ok(),
                     "F-019: std::nullopt nas opções de barra é estado válido");
        }
    }

    // D9.5 — buildBarRectsPt() de EAN-13: uma rect por barra, cabe em
    // 37,29 × 25,93 mm convertidos para pt (± kBarcodeTolPt), com escalonamento
    // de um módulo por módulo (D5.4: larguraMm / número de módulos).
    void testEan13BarGeometry_D9_5() {
        const BarcodeSpec spec = BarcodeSpec::defaultEan13();
        Barcode barcode(spec);

        const BarcodeEncoding encoding = barcode.buildEncoding();
        QCOMPARE(encoding.error, BarcodeError::None);

        const QVector<ModuleRun> runs = barRuns(encoding.modules);
        const QVector<QRectF> bars = barcode.buildBarRectsPt();
        QVERIFY2(!bars.isEmpty(), "F-019: EAN-13 deve produzir barras");
        QCOMPARE(static_cast<int>(bars.size()), static_cast<int>(runs.size()));

        const double widthPt = spec.widthMm * kPtsPerMm;   // 37,29 mm
        const double heightPt = spec.heightMm * kPtsPerMm; // 25,93 mm
        const double modulePt = widthPt / 95.0;

        double minLeft = bars.at(0).left();
        double maxRight = bars.at(0).right();
        for (int i = 0; i < bars.size(); ++i) {
            const QRectF& r = bars.at(i);
            const ModuleRun& run = runs.at(i);

            QVERIFY2(nearPt(r.left(), run.start * modulePt),
                     qPrintable(QStringLiteral("F-019: barra %1 left=%2, esperado %3")
                                    .arg(i).arg(r.left(), 0, 'f', 4)
                                    .arg(run.start * modulePt, 0, 'f', 4)));
            QVERIFY2(nearPt(r.width(), run.length * modulePt),
                     qPrintable(QStringLiteral("F-019: barra %1 width=%2, esperado %3")
                                    .arg(i).arg(r.width(), 0, 'f', 4)
                                    .arg(run.length * modulePt, 0, 'f', 4)));
            QVERIFY2(nearPt(r.top(), 0.0),
                     qPrintable(QStringLiteral("F-019: barra %1 deve começar em y=0 (%2)")
                                    .arg(i).arg(rectText(r))));
            QVERIFY2(r.height() > 0.0 && r.bottom() <= heightPt + kBarcodeTolPt,
                     qPrintable(QStringLiteral("F-019: barra %1 excede a altura do spec (%2)")
                                    .arg(i).arg(rectText(r))));

            minLeft = std::min(minLeft, r.left());
            maxRight = std::max(maxRight, r.right());
        }

        QVERIFY2(nearPt(minLeft, 0.0), "F-019: a primeira barra começa na origem local");
        QVERIFY2(nearPt(maxRight, widthPt),
                 qPrintable(QStringLiteral("F-019: extensão horizontal %1, esperado %2")
                                .arg(maxRight, 0, 'f', 4).arg(widthPt, 0, 'f', 4)));

        // Com largura estreita explícita, a barra usa essa X-dimension e não a
        // densidade derivada da caixa.
        BarcodeSpec narrow = BarcodeSpec::defaultEan13();
        narrow.narrowBarWidthMm = 0.3;
        Barcode narrowBarcode(narrow);
        const QVector<QRectF> narrowBars = narrowBarcode.buildBarRectsPt();
        QCOMPARE(static_cast<int>(narrowBars.size()), static_cast<int>(runs.size()));
        QVERIFY2(nearPt(narrowBars.first().width(), runs.first().length * 0.3 * kPtsPerMm),
                 "F-019: com narrowBarWidthMm a X-dimension vem do spec");
        QVERIFY2(nearPt(narrowBars.last().right(), 95.0 * 0.3 * kPtsPerMm),
                 "F-019: a largura total segue 95 módulos da X-dimension declarada");
    }

    // D9.6 / D3 — criação válida: GroupObject com PathObject (preto, sem stroke)
    // + TextObject (OCR-B), ambos na camada pedida; metadata.Barcodes com 1 item.
    void testDocumentCreation_D9_6() {
        Document doc;
        const PageFixture fixture = setupPage(doc, kA4Pt);

        BarcodeManager manager(doc);
        const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
        QVERIFY2(groupId != 0, "F-019: addBarcode em página/camada válidas deve criar o grupo");

        auto group = doc.object(groupId);
        QVERIFY2(group != nullptr, "F-019: o grupo criado deve existir no documento");
        QCOMPARE(group->type(), ObjectType::Group);
        QCOMPARE(group->layerId(), fixture.layer);
        QVERIFY2(group->children().size() >= 2,
                 "F-019: o grupo deve ter ao menos PathObject e TextObject");

        const ContentSummary content = summarize(doc, groupId);
        QCOMPARE(content.paths, 1);
        QCOMPARE(content.texts, 1);
        QVERIFY2(content.path != nullptr, "F-019: deve existir um PathObject de barras");
        QVERIFY2(content.text != nullptr, "F-019: deve existir um TextObject legível");

        Barcode* created = manager.find(groupId);
        QVERIFY2(created != nullptr, "F-019: find deve devolver o barcode criado");
        QCOMPARE(created->objectId(), groupId);
        QVERIFY2(created->spec() == BarcodeSpec::defaultEan13(),
                 "F-019: addBarcode sem spec deve usar os defaults medidos");

        // Barras: uma subpath fechada por barra, fill CMYK K=1, stroke ausente.
        const BarcodeEncoding encoding = created->buildEncoding();
        const QVector<ModuleRun> runs = barRuns(encoding.modules);
        const int elementsPerBar = 5; // Move + 3 Line + Close
        QCOMPARE(static_cast<int>(content.path->elements().size()),
                 elementsPerBar * static_cast<int>(runs.size()));
        for (int i = 0; i < runs.size(); ++i) {
            const int base = i * elementsPerBar;
            QCOMPARE(content.path->elements().at(base).type,
                     PathObject::PathElement::Type::Move);
            QCOMPARE(content.path->elements().at(base + 1).type,
                     PathObject::PathElement::Type::Line);
            QCOMPARE(content.path->elements().at(base + 2).type,
                     PathObject::PathElement::Type::Line);
            QCOMPARE(content.path->elements().at(base + 3).type,
                     PathObject::PathElement::Type::Line);
            QCOMPARE(content.path->elements().at(base + 4).type,
                     PathObject::PathElement::Type::Close);
        }
        QVERIFY2(content.path->fillStroke().fill == Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f),
                 "F-019: barras devem ser preenchidas com o swatch preto medido (K=1)");
        QCOMPARE(content.path->fillStroke().stroke.type, Color::Type::None);
        QCOMPARE(content.path->layerId(), fixture.layer);

        // Texto legível: 13 dígitos no formato medido de dados (d1 d2..d13), OCR-B.
        QCOMPARE(content.text->text(), QStringLiteral("0 000000000000"));
        QCOMPARE(content.text->fontFamily(), QStringLiteral("OCR-B"));
        QCOMPARE(content.text->fontSize(), static_cast<float>(BarcodeSpec::defaultEan13().humanReadableFontSizePt));
        QCOMPARE(content.text->layerId(), fixture.layer);
        QVERIFY2(content.text->fillStroke().fill == Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f),
                 "F-019: texto legível usa a mesma cor do spec");

        // Registro na camada e no manager.
        QVERIFY2(layerHas(doc, fixture.layer, groupId), "F-019: o grupo deve estar na camada pedida");
        QVERIFY2(layerHas(doc, fixture.layer, content.path->id()),
                 "F-019: o PathObject deve estar na camada pedida");
        QVERIFY2(layerHas(doc, fixture.layer, content.text->id()),
                 "F-019: o TextObject deve estar na camada pedida");
        QCOMPARE(manager.barcodes().size(), 1);

        // Identidade semântica persistida em metadata.Barcodes (D3/D8).
        QVERIFY2(manager.saveToMetadata(), "F-019: saveToMetadata deve gravar a chave");
        const QJsonObject barcodes =
            doc.metadata().value(QStringLiteral("Barcodes")).toObject();
        QCOMPARE(barcodes.value(QStringLiteral("version")).toInt(), 1);
        const QJsonArray items = barcodes.value(QStringLiteral("items")).toArray();
        QCOMPARE(items.size(), 1);
        QCOMPARE(items.at(0).toObject().value(QStringLiteral("groupId")).toInt(),
                 static_cast<int>(groupId));
    }

    // D9.6/D9.10 — alvo inválido devolve ObjectId 0, nada é criado e nenhum
    // comando é empilhado (BarcodeError não tem valor para "alvo inválido").
    void testInvalidTarget_D9_6_D9_10() {
        Document doc;
        const PageFixture fixture = setupPage(doc, kA4Pt);

        // Camada existente no documento, mas que não pertence à página.
        auto stray = std::make_shared<Layer>(QStringLiteral("Stray"));
        doc.addLayer(stray);

        UndoStack history;
        BarcodeManager manager(doc);
        manager.setUndoStack(&history);

        const std::vector<ObjectId> before = doc.objectIds();
        const size_t layerBefore = doc.layer(fixture.layer)->objects().size();

        QCOMPARE(manager.addBarcode(999999, fixture.layer), ObjectId(0)); // página inexistente
        QCOMPARE(manager.addBarcode(0, fixture.layer), ObjectId(0));      // página 0
        QCOMPARE(manager.addBarcode(fixture.page, 999999), ObjectId(0));  // camada inexistente
        QCOMPARE(manager.addBarcode(fixture.page, stray->id()), ObjectId(0)); // camada de outra página

        QCOMPARE(doc.objectIds().size(), before.size());
        QCOMPARE(doc.layer(fixture.layer)->objects().size(), layerBefore);
        QVERIFY2(stray->objects().empty(), "F-019: camada não pertencente à página não recebe objeto");
        QVERIFY2(!history.canUndo(), "F-019: falha de alvo não empilha comando de undo");
        QCOMPARE(manager.barcodes().size(), 0);

        // Dado inválido também não cria objeto nem comando.
        BarcodeSpec invalid = BarcodeSpec::defaultEan13();
        invalid.code = QStringLiteral("12345");
        QCOMPARE(manager.addBarcode(fixture.page, fixture.layer, invalid), ObjectId(0));
        QCOMPARE(doc.objectIds().size(), before.size());
        QVERIFY2(!history.canUndo(), "F-019: dado inválido não empilha comando de undo");
    }

    // D9.7 / D6 — criação é UMA ação ("Create Barcode"); undo remove grupo e
    // filhos; redo recria com os mesmos ids e a mesma camada.
    void testCreationUndo_D9_7() {
        Document doc;
        const PageFixture fixture = setupPage(doc, kA4Pt);

        UndoStack history;
        BarcodeManager manager(doc);
        manager.setUndoStack(&history);

        const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
        QVERIFY(groupId != 0);
        QVERIFY2(history.canUndo(), "F-019: criação deve empilhar um comando");
        QCOMPARE(history.undoDescription(), QStringLiteral("Create Barcode"));

        auto group = doc.object(groupId);
        QVERIFY(group != nullptr);
        const std::vector<ObjectId> childIds = group->children();
        QCOMPARE(childIds.size(), static_cast<size_t>(2));

        // Undo: grupo e filhos saem do documento e da camada.
        history.undo(doc);
        QVERIFY2(doc.object(groupId) == nullptr, "F-019: undo deve remover o grupo");
        for (ObjectId childId : childIds) {
            QVERIFY2(doc.object(childId) == nullptr,
                     qPrintable(QStringLiteral("F-019: undo deve remover o filho %1").arg(childId)));
        }
        QVERIFY2(doc.layer(fixture.layer)->objects().empty(),
                 "F-019: undo deve limpar a camada");
        QVERIFY2(!history.canUndo(), "F-019: criação é exatamente UM comando");
        QVERIFY2(history.canRedo(), "F-019: undo deve habilitar redo");
        QVERIFY2(manager.find(groupId) == nullptr,
                 "F-019: depois do undo o barcode não resolve mais no documento");

        // Redo: recria com os mesmos ids, mesmos filhos e mesma camada.
        history.redo(doc);
        auto restored = doc.object(groupId);
        QVERIFY2(restored != nullptr, "F-019: redo deve recriar o grupo com o mesmo id");
        QCOMPARE(restored->type(), ObjectType::Group);
        QCOMPARE(restored->layerId(), fixture.layer);
        QVERIFY2(restored->children() == childIds,
                 "F-019: redo deve restaurar os mesmos filhos, na mesma ordem");
        QVERIFY2(layerHas(doc, fixture.layer, groupId),
                 "F-019: redo deve restaurar a associação com a camada");
        for (ObjectId childId : childIds) {
            QVERIFY2(doc.object(childId) != nullptr,
                     qPrintable(QStringLiteral("F-019: redo deve restaurar o filho %1").arg(childId)));
            QVERIFY2(layerHas(doc, fixture.layer, childId),
                     qPrintable(QStringLiteral("F-019: redo deve devolver o filho %1 à camada")
                                    .arg(childId)));
        }
        QVERIFY2(!history.canRedo(), "F-019: redo consome a entrada de redo");
    }

    // D9.8 / D6 — edição: setNarrowBarWidthAndRatio grava largura e razão em UM
    // comando; setType empilha UM comando; undo restaura tipo/dado/geometria e
    // redo volta ao estado editado.
    void testEditUndo_D9_8() {
        // Largura + razão no mesmo comando (0x1800311f0).
        {
            Document doc;
            const PageFixture fixture = setupPage(doc, kA4Pt);
            UndoStack history;
            BarcodeManager manager(doc);
            manager.setUndoStack(&history);

            const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
            QVERIFY(groupId != 0);

            QVERIFY2(manager.setNarrowBarWidthAndRatio(groupId, 0.3, 2.5),
                     "F-019: largura 0,3 mm e razão 2,5 são válidas");
            QVERIFY2(manager.find(groupId) != nullptr, "F-019: o barcode editado continua resolvendo");
            const BarcodeSpec afterEdit = manager.find(groupId)->spec();
            QVERIFY(afterEdit.narrowBarWidthMm.has_value());
            QVERIFY(nearPt(*afterEdit.narrowBarWidthMm, 0.3, 1e-9));
            QVERIFY(afterEdit.narrowBarRatio.has_value());
            QVERIFY(nearPt(*afterEdit.narrowBarRatio, 2.5, 1e-9));

            QCOMPARE(history.undoDescription(), QStringLiteral("Edit Barcode"));

            // Um undo restaura os DOIS campos...
            history.undo(doc);
            const BarcodeSpec restored = manager.find(groupId)->spec();
            QVERIFY2(!restored.narrowBarWidthMm.has_value(),
                     "F-019: undo deve limpar narrowBarWidthMm");
            QVERIFY2(!restored.narrowBarRatio.has_value(),
                     "F-019: undo deve limpar narrowBarRatio no MESMO comando");
            QVERIFY2(doc.object(groupId) != nullptr,
                     "F-019: undo de edição mantém o grupo no documento");

            // ...e o próximo undo é o da criação: prova que só houve 1 comando de edição.
            QVERIFY2(history.canUndo(), "F-019: deve restar o comando de criação");
            QCOMPARE(history.undoDescription(), QStringLiteral("Create Barcode"));

            history.redo(doc);
            const BarcodeSpec redone = manager.find(groupId)->spec();
            QVERIFY(redone.narrowBarWidthMm.has_value());
            QVERIFY(nearPt(*redone.narrowBarWidthMm, 0.3, 1e-9));
            QVERIFY(redone.narrowBarRatio.has_value());
            QVERIFY(nearPt(*redone.narrowBarRatio, 2.5, 1e-9));
            QCOMPARE(summarize(doc, groupId).paths, 1);
            QCOMPARE(summarize(doc, groupId).texts, 1);
        }

        // setType: UM comando; undo restaura tipo, dado e geometria; redo volta.
        {
            Document doc;
            const PageFixture fixture = setupPage(doc, kA4Pt);
            UndoStack history;
            BarcodeManager manager(doc);
            manager.setUndoStack(&history);

            const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
            QVERIFY(groupId != 0);

            const ContentSummary before = summarize(doc, groupId);
            QVERIFY(before.text != nullptr);
            QVERIFY(before.path != nullptr);
            const QString eanText = before.text->text();
            const int eanElements = static_cast<int>(before.path->elements().size());

            QVERIFY2(manager.setType(groupId, BarcodeType::Code128),
                     "F-019: troca para Code 128 com o dado medido (12 dígitos) é válida");
            QCOMPARE(manager.find(groupId)->spec().type, BarcodeType::Code128);
            QCOMPARE(history.undoDescription(), QStringLiteral("Edit Barcode"));

            const ContentSummary edited = summarize(doc, groupId);
            QVERIFY(edited.text != nullptr);
            QVERIFY(edited.path != nullptr);
            QCOMPARE(edited.text->text(), QStringLiteral("000000000000")); // Code 128 legível
            QVERIFY2(static_cast<int>(edited.path->elements().size()) != eanElements,
                     "F-019: a geometria deve ser regenerada ao trocar de simbologia");

            history.undo(doc);
            QCOMPARE(manager.find(groupId)->spec().type, BarcodeType::Ean13);
            QCOMPARE(manager.find(groupId)->spec().code, QStringLiteral("000000000000"));
            QCOMPARE(history.undoDescription(), QStringLiteral("Create Barcode"));

            const ContentSummary undone = summarize(doc, groupId);
            QVERIFY(undone.text != nullptr);
            QVERIFY(undone.path != nullptr);
            QCOMPARE(undone.text->text(), eanText);
            QCOMPARE(static_cast<int>(undone.path->elements().size()), eanElements);

            history.redo(doc);
            QCOMPARE(manager.find(groupId)->spec().type, BarcodeType::Code128);
            const ContentSummary redone = summarize(doc, groupId);
            QVERIFY(redone.text != nullptr);
            QCOMPARE(redone.text->text(), QStringLiteral("000000000000"));
        }

        // Recusa de edição inválida: documento intacto e nenhum comando novo.
        {
            Document doc;
            const PageFixture fixture = setupPage(doc, kA4Pt);
            UndoStack history;
            BarcodeManager manager(doc);
            manager.setUndoStack(&history);

            const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
            QVERIFY(groupId != 0);
            const size_t objectsBefore = doc.objectIds().size();

            QVERIFY2(!manager.setNarrowBarWidthAndRatio(groupId, 1.0, 2.0),
                     "F-019: 95 módulos × 1,0 mm não cabem em 37,29 mm");
            QVERIFY2(!manager.setCode(groupId, QStringLiteral("12345")),
                     "F-019: dado EAN-13 com 5 dígitos deve ser recusado");
            QCOMPARE(doc.objectIds().size(), objectsBefore);
            QCOMPARE(history.undoDescription(), QStringLiteral("Create Barcode"));
            QVERIFY(manager.find(groupId)->spec() == BarcodeSpec::defaultEan13());
        }
    }

    // D9.9 / D8 — metadata: toMetadata/saveToMetadata/loadFromMetadata round-trip,
    // outras chaves preservadas, groupId inexistente descartado e documento sem a
    // chave carrega com zero barcodes.
    void testMetadataRoundtrip_D9_9() {
        Document doc;
        const PageFixture fixture = setupPage(doc, kA4Pt);

        // Chave alheia: saveToMetadata não pode apagá-la (single-writer).
        QJsonObject initialMetadata;
        initialMetadata[QStringLiteral("Unrelated")] = 7;
        doc.setMetadata(initialMetadata);

        BarcodeManager manager(doc);
        const ObjectId groupId = manager.addBarcode(fixture.page, fixture.layer);
        QVERIFY(groupId != 0);

        QVERIFY2(manager.saveToMetadata(), "F-019: saveToMetadata deve gravar em doc.metadata()");
        const QJsonObject metadata = doc.metadata();
        QCOMPARE(metadata.value(QStringLiteral("Unrelated")).toInt(), 7);

        const QJsonObject barcodes = metadata.value(QStringLiteral("Barcodes")).toObject();
        QCOMPARE(barcodes.value(QStringLiteral("version")).toInt(), 1);
        const QJsonArray items = barcodes.value(QStringLiteral("items")).toArray();
        QCOMPARE(items.size(), 1);

        const QJsonObject item = items.at(0).toObject();
        QCOMPARE(item.value(QStringLiteral("groupId")).toInt(), static_cast<int>(groupId));
        QCOMPARE(item.value(QStringLiteral("type")).toString(), QStringLiteral("EAN-13"));
        QCOMPARE(item.value(QStringLiteral("code")).toString(), QStringLiteral("000000000000"));
        QCOMPARE(item.value(QStringLiteral("checkDigit")).toString(), QStringLiteral("compute"));
        QVERIFY(nearPt(item.value(QStringLiteral("widthMm")).toDouble(), 37.29, 1e-9));
        QVERIFY(nearPt(item.value(QStringLiteral("heightMm")).toDouble(), 25.93, 1e-9));
        QVERIFY(nearPt(item.value(QStringLiteral("rotationDeg")).toDouble(), 0.0, 1e-9));
        QVERIFY2(item.value(QStringLiteral("narrowBarWidthMm")).isNull(),
                 "F-019: optional não definido é gravado como null");
        QVERIFY2(item.value(QStringLiteral("narrowBarRatio")).isNull(),
                 "F-019: optional não definido é gravado como null");
        QCOMPARE(item.value(QStringLiteral("magnificationPercent")).toDouble(), 100.0);
        QCOMPARE(item.value(QStringLiteral("quietZoneModules")).toInt(), 11);

        // Editar e gravar: o round-trip preserva os dois campos opcionais.
        QVERIFY(manager.setNarrowBarWidthAndRatio(groupId, 0.33, 2.2));
        QVERIFY(manager.saveToMetadata());

        BarcodeManager reloaded(doc);
        QVERIFY2(reloaded.loadFromMetadata(), "F-019: loadFromMetadata deve aceitar a chave");
        QCOMPARE(reloaded.barcodes().size(), 1);

        const Barcode& back = reloaded.barcodes().front();
        QCOMPARE(back.objectId(), groupId);
        QCOMPARE(back.spec().type, BarcodeType::Ean13);
        QCOMPARE(back.spec().code, QStringLiteral("000000000000"));
        QCOMPARE(back.spec().checkDigit, CheckDigitMode::Compute);
        QCOMPARE(back.spec().quietZoneModules, 11);
        QVERIFY(back.spec().narrowBarWidthMm.has_value());
        QVERIFY(nearPt(*back.spec().narrowBarWidthMm, 0.33, 1e-9));
        QVERIFY(back.spec().narrowBarRatio.has_value());
        QVERIFY(nearPt(*back.spec().narrowBarRatio, 2.2, 1e-9));
        QVERIFY2(reloaded.find(groupId) != nullptr,
                 "F-019: o groupId carregado deve resolver no documento");

        // Metadata com groupId inexistente: item descartado, carga continua ok (D8).
        {
            Document ghostDoc;
            setupPage(ghostDoc, kA4Pt);

            QJsonObject ghostItem;
            ghostItem[QStringLiteral("groupId")] = 424242;
            ghostItem[QStringLiteral("type")] = QStringLiteral("EAN-13");
            ghostItem[QStringLiteral("code")] = QStringLiteral("400638133393");

            QJsonArray ghostItems;
            ghostItems.append(ghostItem);

            QJsonObject ghostBarcodes;
            ghostBarcodes[QStringLiteral("version")] = 1;
            ghostBarcodes[QStringLiteral("items")] = ghostItems;

            QJsonObject ghostMetadata;
            ghostMetadata[QStringLiteral("Barcodes")] = ghostBarcodes;
            ghostDoc.setMetadata(ghostMetadata);

            BarcodeManager ghostManager(ghostDoc);
            QVERIFY2(ghostManager.loadFromMetadata(),
                     "F-019: item órfão não invalida a carga de metadata");
            QCOMPARE(ghostManager.barcodes().size(), 0);
        }

        // Documento sem a chave: carrega com zero barcodes.
        {
            Document plain;
            BarcodeManager plainManager(plain);
            QVERIFY2(plainManager.loadFromMetadata(),
                     "F-019: documento sem metadata.Barcodes é válido");
            QCOMPARE(plainManager.barcodes().size(), 0);
        }

        // toMetadata() direto: version 1 e um item por barcode com id != 0.
        {
            const QJsonObject written = manager.toMetadata();
            QCOMPARE(written.value(QStringLiteral("version")).toInt(), 1);
            QCOMPARE(written.value(QStringLiteral("items")).toArray().size(), 1);
            QCOMPARE(written.value(QStringLiteral("items")).toArray().at(0).toObject()
                         .value(QStringLiteral("groupId")).toInt(),
                     static_cast<int>(groupId));
        }
    }
};

QTEST_APPLESS_MAIN(TestBarcodeF019)
#include "test_barcode.moc"
