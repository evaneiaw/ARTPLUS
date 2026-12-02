// F-014 — Trim Marks & UI Integration. Unit tests dos BACKENDS que a UI de
// F-014 conecta (docs/features/F-014.md §2/§3/§4; ADR-016-trim-marks-ui-integration.md,
// CAP-20261121-01/02, CAP-20261126-01, CAP-20261127-01).
//
// Escopo deste arquivo: o comportamento observável que a janela principal apenas
// encaminha. A UI (§3.1 menu Prepress, §3.2 toolbar, §3.4 status bar) não é
// reconstruída aqui porque QTEST_APPLESS_MAIN não instancia QApplication/QWidget;
// o contrato que ela consome é exercitado por:
//   - F-014 §2 pré-condição / §3.4 mensagem "Color Management: Not initialized":
//     ColorManipulationLayer::initialize()/isInitialized()/shutdown().
//   - F-014 §4.1a/b/c/e: TrappingManager(doc), setUndoStack(), setTrapped(),
//     saveToMetadata()/loadFromMetadata() sobre Document::metadata()["Trapping"].
//   - F-014 §3.4 status bar: sinal trappingStateChanged(bool) que a UI escuta.
//   - F-014 §4.4c: trapping e cor independentes.
//
// Perfis ICC: F-008 R6 só registra um perfil padrão quando o .icc está instalado
// (ausência honesta, nunca perfil fabricado). A asserção é "existe sse instalado",
// verificada pelos mesmos caminhos de busca da implementação.

#include "../../src/color_management/color_manipulation_layer.h"
#include "../../src/color_management/icc_profile.h"
#include "../../src/document/document_model.h"
#include "../../src/document/undo.h"
#include "../../src/prepress/trapping_flag.h"

#include <QtTest/QtTest>

#include <QDir>
#include <QFileInfo>
#include <QJsonObject>
#include <QSignalSpy>
#include <QStringList>

#include <memory>

using namespace ArtPlus;

namespace {

// Espelha colorSearchPaths() de src/color_management/color_manipulation_layer.cpp
// para que a expectativa (instalado/não instalado) seja a mesma da implementação.
QStringList colorSearchPaths() {
    QStringList paths;
    for (const char* var : {"SystemColorFolder", "LocalColorFolder", "NetworkColorFolder",
                            "UserColorFolder", "EnfocusResourceFolder"}) {
        const QString value = qEnvironmentVariable(var);
        if (!value.isEmpty() && !paths.contains(value)) {
            paths.append(value);
        }
    }
    const QString systemRoot = qEnvironmentVariable("SystemRoot");
    if (!systemRoot.isEmpty()) {
        const QString colorDir =
            QDir::toNativeSeparators(systemRoot + QStringLiteral("/System32/spool/drivers/color"));
        if (!paths.contains(colorDir)) {
            paths.append(colorDir);
        }
    }
    return paths;
}

// Mesma resolução de nome/extensão usada por loadBuiltinProfile().
bool installedBuiltinProfile(const QStringList& relativeNames) {
    const QStringList roots = colorSearchPaths();
    const QStringList extensions = {QString(), QStringLiteral(".icc"), QStringLiteral(".icm")};
    for (const QString& relativeName : relativeNames) {
        for (const QString& root : roots) {
            for (const QString& extension : extensions) {
                if (QFileInfo::exists(QDir(root).filePath(relativeName + extension))) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool metadataTrapped(const Document& doc, bool* found = nullptr) {
    const QJsonObject meta = doc.metadata();
    const bool hasKey = meta.contains(QStringLiteral("Trapping"));
    if (found) {
        *found = hasKey;
    }
    const QJsonObject trapping = meta.value(QStringLiteral("Trapping")).toObject();
    return trapping.value(QStringLiteral("trapped")).toBool(false);
}

} // namespace

class TestF014TrimMarksUI : public QObject {
    Q_OBJECT

private slots:
    // F-014 §2 / §3.4 — pré-condição de cor: initialize() verdadeiro,
    // isInitialized() refletindo o contador, shutdown() seguro e re-init válido.
    void colorLayer_initializeAndShutdown_F014()
    {
        // Estado neutro antes do teste (o contador é global ao processo).
        artplus::color::ColorManipulationLayer::shutdown();
        QVERIFY(!artplus::color::ColorManipulationLayer::isInitialized());

        QVERIFY(artplus::color::ColorManipulationLayer::initialize());
        QVERIFY(artplus::color::ColorManipulationLayer::isInitialized());

        // Reingresso (F-008 R1a) mantém o subsistema disponível para a UI.
        QVERIFY(artplus::color::ColorManipulationLayer::initialize());
        QVERIFY(artplus::color::ColorManipulationLayer::isInitialized());

        artplus::color::ColorManipulationLayer::shutdown(); // 2 -> 1
        QVERIFY(artplus::color::ColorManipulationLayer::isInitialized());
        artplus::color::ColorManipulationLayer::shutdown(); // 1 -> 0
        QVERIFY(!artplus::color::ColorManipulationLayer::isInitialized());

        // shutdown() extra não derruba nada nem crasha (idempotente).
        artplus::color::ColorManipulationLayer::shutdown();
        QVERIFY(!artplus::color::ColorManipulationLayer::isInitialized());

        // Reinicialização após shutdown total deve voltar a funcionar.
        QVERIFY(artplus::color::ColorManipulationLayer::initialize());
        QVERIFY(artplus::color::ColorManipulationLayer::isInitialized());
        artplus::color::ColorManipulationLayer::shutdown();
        QVERIFY(!artplus::color::ColorManipulationLayer::isInitialized());
    }

    // F-014 §3.3 painel Colors / F-008 R6 — perfis padrão após initialize():
    // presentes sse o .icc estiver instalado, e todo perfil devolvido é real.
    void colorLayer_builtinProfilesAfterInitialize_F014()
    {
        using artplus::color::ColorManipulationLayer;
        using artplus::color::ColorType;

        ColorManipulationLayer::shutdown();
        QVERIFY(ColorManipulationLayer::initialize());

        const auto xyz = ColorManipulationLayer::builtinXYZProfile();
        const auto rgb = ColorManipulationLayer::builtinRGBProfile();
        const auto cmyk = ColorManipulationLayer::builtinCMYKProfile();

        // Invariante de não-fabricação: perfil devolvido tem bytes ICC válidos.
        for (const auto& profile : {xyz, rgb, cmyk}) {
            if (profile) {
                QVERIFY(profile->isValid());
                QVERIFY(!profile->data().isEmpty());
            }
        }

        const bool xyzInstalled =
            installedBuiltinProfile({QStringLiteral("Enfocus XYZ Profile.icc")});
        const bool rgbInstalled =
            installedBuiltinProfile({QStringLiteral("AdobeRGB1998.icc")});
        const bool cmykInstalled =
            installedBuiltinProfile({QStringLiteral("WAN-IFRA/ISOcoated_v2_eci.icc"),
                                     QStringLiteral("ISOcoated_v2_eci.icc")});

        QCOMPARE(xyz != nullptr, xyzInstalled);
        QCOMPARE(rgb != nullptr, rgbInstalled);
        QCOMPARE(cmyk != nullptr, cmykInstalled);

        if (rgb) {
            QVERIFY(rgb->colorSpaceType() == ColorType::RGB);
        }
        if (cmyk) {
            QVERIFY(cmyk->colorSpaceType() == ColorType::CMYK);
        }
        if (xyz) {
            QVERIFY(xyz->colorSpaceType() == ColorType::Lab);
        }

        ColorManipulationLayer::shutdown();
        // Após shutdown total os perfis padrão não sobrevivem (sem estado órfão).
        QVERIFY(!ColorManipulationLayer::builtinCMYKProfile());
        QVERIFY(!ColorManipulationLayer::builtinRGBProfile());
        QVERIFY(!ColorManipulationLayer::builtinXYZProfile());
    }

    // F-014 §4.1a/c — TrappingManager(doc) nasce não-trapped; setTrapped(true)
    // alterna o estado e persiste a flag no documento.
    void trappingManager_initialStateAndToggle_F014()
    {
        Document doc;
        TrappingManager manager(doc);

        QVERIFY(!manager.isTrapped());
        QVERIFY(manager.flag().source() == TrappingFlag::Source::Default);
        QVERIFY(!doc.modified());

        bool hasKey = false;
        QVERIFY(!metadataTrapped(doc, &hasKey));

        manager.setTrapped(true);
        QVERIFY(manager.isTrapped());
        QVERIFY(doc.modified());
        QVERIFY(metadataTrapped(doc, &hasKey));
        QVERIFY(hasKey);

        manager.setTrapped(false);
        QVERIFY(!manager.isTrapped());
        QVERIFY(!metadataTrapped(doc, &hasKey));
        QVERIFY(hasKey);
    }

    // F-014 §4.1e — saveToMetadata() grava metadata["Trapping"] com `trapped`
    // booleano e loadFromMetadata() restaura esse estado em outro documento.
    void trappingManager_metadataPersistence_F014()
    {
        Document saved;
        TrappingManager savedManager(saved);
        savedManager.setTrapped(true);

        QVERIFY(savedManager.saveToMetadata());
        {
            bool hasKey = false;
            QVERIFY(metadataTrapped(saved, &hasKey));
            QVERIFY(hasKey);
            const QJsonObject trapping =
                saved.metadata().value(QStringLiteral("Trapping")).toObject();
            QVERIFY(trapping.value(QStringLiteral("trapped")).isBool());
            QVERIFY(trapping.value(QStringLiteral("trapped")).toBool());
        }

        // "Reabertura": documento novo recebe os metadados gravados.
        Document reopened;
        reopened.setMetadata(saved.metadata());
        TrappingManager reopenedManager(reopened);
        QVERIFY(!reopenedManager.isTrapped()); // manager novo nasce default

        QVERIFY(reopenedManager.loadFromMetadata());
        QVERIFY(reopenedManager.isTrapped());

        // Documento novo, sem a chave: loadFromMetadata() não falha e fica default.
        Document fresh;
        TrappingManager freshManager(fresh);
        QVERIFY(freshManager.loadFromMetadata());
        QVERIFY(!freshManager.isTrapped());
        QVERIFY(!metadataTrapped(fresh)); // load não fabrica a chave

        // Objeto de metadata vazio/desconhecido => default (sem lixo de estado).
        QVERIFY(reopenedManager.loadFromMetadata(QJsonObject()));
        QVERIFY(!reopenedManager.isTrapped());
    }

    // F-014 §4.1b — setUndoStack(): um toggle empilha exatamente um comando;
    // undo restaura false, redo reaplica true, ambos atualizando metadata.
    void trappingManager_undoRedo_F014()
    {
        Document doc;
        UndoStack stack;
        TrappingManager manager(doc);
        manager.setUndoStack(&stack);

        QVERIFY(!stack.canUndo());

        manager.setTrapped(true);
        QVERIFY(manager.isTrapped());
        QVERIFY(stack.canUndo());
        QCOMPARE(stack.undoDescription(), QStringLiteral("Toggle Trapping"));

        stack.undo(doc);
        QVERIFY(!manager.isTrapped());
        QVERIFY(!metadataTrapped(doc)); // metadata reflete o undo
        QVERIFY(stack.canRedo());
        QCOMPARE(stack.redoDescription(), QStringLiteral("Toggle Trapping"));

        stack.redo(doc);
        QVERIFY(manager.isTrapped());
        QVERIFY(metadataTrapped(doc)); // metadata reflete o redo
        QVERIFY(stack.canUndo());
    }

    // F-014 §4.1c — setTrapped no mesmo estado não empilha comando extra:
    // após 3 chamadas iguais, um único undo esgota a pilha.
    void trappingManager_repeatedSetDoesNotPushExtraCommand_F014()
    {
        Document doc;
        UndoStack stack;
        TrappingManager manager(doc);
        manager.setUndoStack(&stack);

        manager.setTrapped(true);
        manager.setTrapped(true);
        manager.setTrapped(true);

        QVERIFY(manager.isTrapped());
        QVERIFY(stack.canUndo());

        stack.undo(doc);
        QVERIFY(!manager.isTrapped());
        QVERIFY(!stack.canUndo()); // havia só um comando
        QVERIFY(stack.canRedo());

        // Voltar para true (agora a partir de false) também empilha um único comando.
        manager.setTrapped(true);
        manager.setTrapped(true);
        QVERIFY(manager.isTrapped());
        QVERIFY(stack.canUndo());
        stack.undo(doc);
        QVERIFY(!manager.isTrapped()); // desfaz o único toggle novo
        QVERIFY(!stack.canUndo());
    }

    // F-014 §3.2/§3.4 — o checkbox "Trapping" e a status bar dependem de
    // trappingStateChanged(bool): uma emissão por mudança, nenhuma em no-op.
    void trappingStateChangedSignalForUi_F014()
    {
        Document doc;
        UndoStack stack;
        TrappingManager manager(doc);
        manager.setUndoStack(&stack);

        QSignalSpy spy(&manager, &TrappingManager::trappingStateChanged);
        QVERIFY(spy.isValid());

        manager.setTrapped(true);
        QCOMPARE(spy.count(), qsizetype(1));
        QCOMPARE(spy.takeFirst().at(0).toBool(), true);

        manager.setTrapped(true); // no-op: sem sinal
        QCOMPARE(spy.count(), qsizetype(0));

        stack.undo(doc); // undo também notifica a UI
        QCOMPARE(spy.count(), qsizetype(1));
        QCOMPARE(spy.takeFirst().at(0).toBool(), false);

        stack.redo(doc);
        QCOMPARE(spy.count(), qsizetype(1));
        QCOMPARE(spy.takeFirst().at(0).toBool(), true);
    }

    // F-014 §4.4c — trapping e cor são independentes: inicializar/desligar o
    // subsistema de cor não altera a flag de trapping e vice-versa.
    void colorAndTrappingAreIndependent_F014()
    {
        using artplus::color::ColorManipulationLayer;

        ColorManipulationLayer::shutdown();
        QVERIFY(!ColorManipulationLayer::isInitialized());

        Document doc;
        TrappingManager manager(doc);

        manager.setTrapped(true);
        QVERIFY(manager.isTrapped());

        QVERIFY(ColorManipulationLayer::initialize());
        QVERIFY(ColorManipulationLayer::isInitialized());
        QVERIFY(manager.isTrapped()); // cor não mexe em trapping

        ColorManipulationLayer::shutdown();
        QVERIFY(!ColorManipulationLayer::isInitialized());
        QVERIFY(manager.isTrapped());
        QVERIFY(metadataTrapped(doc));

        manager.setTrapped(false);
        QVERIFY(!manager.isTrapped());
        QVERIFY(!ColorManipulationLayer::isInitialized()); // trapping não mexe em cor
    }
};

QTEST_APPLESS_MAIN(TestF014TrimMarksUI)
#include "test_f014_trim_marks_ui.moc"
