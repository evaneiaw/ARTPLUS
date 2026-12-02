// F-009 — Gerenciamento de Objetos
// Unit tests for src/document/object_manager.h/.cpp and the Document integration.
// Covers R1–R5 from docs/features/F-009.md (v24.03.10017).
//
// Rules:
//   R1 — resolveObjectIndex via GetObjectIndex@Location@ArtDoc (0x180019900);
//        escopos explícitos Selected/ThisLayer/OtherLayers e objectsInScope
//        (ADR-016 revisão 2 §2).
//   R2 — move: mm → pt conversion, transform application, undo/redo.
//   R3 — remove: object and every layer membership, undo/redo.
//   R4 — setZOrder: one-neighbor BringFront / SendBack and undo/redo.
//   R5 — getProperties: via GetProperties@ActionGroup@ArtDoc (0x1800196B0);
//        applyProperties: posição absoluta em mm e troca de camada transacional
//        (ADR-016 revisão 2 §3).

#include <QtTest/QtTest>
#include <QTransform>
#include <algorithm>
#include <cmath>
#include <vector>

#include "../../src/document/document_model.h"
#include "../../src/document/object_manager.h"
#include "../../src/document/undo.h"

using namespace ArtPlus;

namespace {

// F-009 R2/R5 / F-003 R3 — mm <-> pt (ADR-016 §3).
constexpr double kNumericTolerance = 1e-9;

void verifyNear(double actual, double expected, double tolerance = kNumericTolerance) {
    const double diff = std::abs(actual - expected);
    QVERIFY2(diff <= tolerance,
             qPrintable(QStringLiteral("actual=%1 expected=%2 diff=%3")
                            .arg(actual, 0, 'g', 17)
                            .arg(expected, 0, 'g', 17)
                            .arg(diff, 0, 'g', 17)));
}

} // namespace

class ObjectManagerTests : public QObject {
    Q_OBJECT

private slots:
    // F-009 R1 — resolveObjectIndex válido: objeto existente, scope AllPage.
    void testResolveObjectIndexValid_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjValid"));
        ObjectId id = obj->id();
        doc.addObject(obj);

        ObjectManager mgr(doc);
        ObjectId resolved = mgr.resolveObjectIndex(id, ObjectManager::Scope::AllPage);
        QCOMPARE(resolved, id);
        QVERIFY(mgr.lastOperationSucceeded());
    }

    // F-009 R1/E1 — resolveObjectIndex inválido: documento sem página corrente.
    void testResolveObjectIndexInvalidNoPage_F009() {
        Document doc;
        auto obj = std::make_shared<PathObject>();
        ObjectId id = obj->id();
        doc.addObject(obj);

        ObjectManager mgr(doc);
        ObjectId resolved = mgr.resolveObjectIndex(id, ObjectManager::Scope::AllPage);
        QCOMPARE(resolved, ObjectId(0));
        QVERIFY(!mgr.lastOperationSucceeded());
    }

    // F-009 R2.3 — o transform real muda; undo restaura e redo reaplica.
    void testMoveUndoRedo_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjMove"));
        QTransform initial;
        initial.translate(7.0, -2.0);
        obj->setTransform(initial);
        ObjectId id = obj->id();
        doc.addObject(obj);

        UndoStack history;
        ObjectManager::Params p;
        p.objectId = id;
        p.action = QStringLiteral("move");
        p.dxMm = 5.0;
        p.dyMm = -3.0;
        p.undoable = true;

        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        mgr.move(p);
        QVERIFY(mgr.lastOperationSucceeded());

        const double kMmToPt = 360.0 / 127.0;
        const QTransform movedTransform = doc.object(id)->transform();
        QVERIFY(movedTransform != initial);
        QCOMPARE(movedTransform.dx(), initial.dx() + 5.0 * kMmToPt);
        QCOMPARE(movedTransform.dy(), initial.dy() - 3.0 * kMmToPt);
        QVERIFY(history.canUndo());

        history.undo(doc);
        QVERIFY(doc.object(id));
        QCOMPARE(doc.object(id)->transform(), initial);
        QVERIFY(history.canRedo());

        history.redo(doc);
        QVERIFY(doc.object(id));
        QCOMPARE(doc.object(id)->transform(), movedTransform);
    }

    // F-009 R3.2/R3.3 — delete retira o objeto de todas as camadas; undo/redo
    // restauram/reaplicam tanto o objeto quanto cada membership.
    void testRemoveUndoRedoRestoresAllLayerMemberships_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjRemove"));
        ObjectId id = obj->id();
        doc.addObject(obj);
        layerA->addObject(id);
        layerB->addObject(id);

        UndoStack history;
        ObjectManager::Params p;
        p.objectId = id;
        p.action = QStringLiteral("remove");
        p.undoable = true;

        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        mgr.remove(p);
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(!doc.object(id));
        QVERIFY(std::find(layerA->objects().begin(), layerA->objects().end(), id) ==
                layerA->objects().end());
        QVERIFY(std::find(layerB->objects().begin(), layerB->objects().end(), id) ==
                layerB->objects().end());
        QVERIFY(history.canUndo());

        history.undo(doc);
        QVERIFY(doc.object(id));
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 1);
        QCOMPARE(std::count(layerB->objects().begin(), layerB->objects().end(), id), 1);
        QVERIFY(history.canRedo());

        history.redo(doc);
        QVERIFY(!doc.object(id));
        QVERIFY(std::find(layerA->objects().begin(), layerA->objects().end(), id) ==
                layerA->objects().end());
        QVERIFY(std::find(layerB->objects().begin(), layerB->objects().end(), id) ==
                layerB->objects().end());
    }

    // F-009 R4 — BringFront move exatamente um vizinho; undo/redo restauram/reaplicam.
    void testBringFrontOneNeighborUndoRedo_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto a = std::make_shared<PathObject>();
        auto b = std::make_shared<PathObject>();
        auto c = std::make_shared<PathObject>();
        const ObjectId aId = a->id();
        const ObjectId bId = b->id();
        const ObjectId cId = c->id();
        doc.addObject(a);
        doc.addObject(b);
        doc.addObject(c);
        const std::vector<ObjectId> before{aId, bId, cId};
        const std::vector<ObjectId> after{aId, cId, bId};
        QVERIFY(doc.zOrderTopLevel() == before);

        UndoStack history;
        ObjectManager::Params p;
        p.objectId = bId;
        p.action = QStringLiteral("bringFront");
        p.undoable = true;

        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        mgr.setZOrder(p, ObjectManager::ActionZ::BringFront);
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(doc.zOrderTopLevel() == after);

        history.undo(doc);
        QVERIFY(doc.zOrderTopLevel() == before);
        QVERIFY(history.canRedo());

        history.redo(doc);
        QVERIFY(doc.zOrderTopLevel() == after);
    }

    // F-009 R4 — SendBack move exatamente um vizinho; undo/redo restauram/reaplicam.
    void testSendBackOneNeighborUndoRedo_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto a = std::make_shared<PathObject>();
        auto b = std::make_shared<PathObject>();
        auto c = std::make_shared<PathObject>();
        const ObjectId aId = a->id();
        const ObjectId bId = b->id();
        const ObjectId cId = c->id();
        doc.addObject(a);
        doc.addObject(b);
        doc.addObject(c);
        const std::vector<ObjectId> before{aId, bId, cId};
        const std::vector<ObjectId> after{bId, aId, cId};
        QVERIFY(doc.zOrderTopLevel() == before);

        UndoStack history;
        ObjectManager::Params p;
        p.objectId = bId;
        p.action = QStringLiteral("sendBack");
        p.undoable = true;

        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        mgr.setZOrder(p, ObjectManager::ActionZ::SendBack);
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(doc.zOrderTopLevel() == after);

        history.undo(doc);
        QVERIFY(doc.zOrderTopLevel() == before);
        QVERIFY(history.canRedo());

        history.redo(doc);
        QVERIFY(doc.zOrderTopLevel() == after);
    }

    // F-009 — tentativa sem efeito e referência inválida devem falhar sem fabricar sucesso.
    void testNoChangeAndInvalidObjectFail_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        const ObjectId id = obj->id();
        doc.addObject(obj);

        UndoStack history;
        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);

        ObjectManager::Params noChange;
        noChange.objectId = id;
        noChange.action = QStringLiteral("move");
        noChange.dxMm = 0.0;
        noChange.dyMm = 0.0;
        const QTransform original = doc.object(id)->transform();
        mgr.move(noChange);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(id)->transform(), original);
        QVERIFY(!history.canUndo());

        ObjectManager::Params invalid;
        invalid.objectId = id + 1000000;
        invalid.action = QStringLiteral("remove");
        mgr.remove(invalid);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(!doc.object(invalid.objectId));
        QVERIFY(!history.canUndo());

        // BringFront de um objeto que já está no topo também não altera a ordem.
        const std::vector<ObjectId> orderBefore = doc.zOrderTopLevel();
        ObjectManager::Params atFront;
        atFront.objectId = id;
        atFront.action = QStringLiteral("bringFront");
        mgr.setZOrder(atFront, ObjectManager::ActionZ::BringFront);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(doc.zOrderTopLevel() == orderBefore);
    }

    // F-009 R5 — getProperties: preenche propriedades do objeto.
    void testGetPropertiesFilled_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjProps"));
        ObjectId id = obj->id();
        doc.addObject(obj);

        ObjectManager mgr(doc);
        ObjectManager::ObjectProperties props = mgr.getProperties(id);
        QVERIFY(props.valid);
        QCOMPARE(props.objectId, id);
        QCOMPARE(props.name, QStringLiteral("ObjProps"));
        QCOMPARE(props.type, ObjectType::Path);
        QCOMPARE(props.xMm, 0.0);
        QCOMPARE(props.yMm, 0.0);
    }

    // F-009 — lastOperationSucceeded: inicial false, após operação bem-sucedida true.
    void testLastOperationSucceeded_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjToggle"));
        ObjectId id = obj->id();
        doc.addObject(obj);

        ObjectManager mgr(doc);
        QVERIFY(!mgr.lastOperationSucceeded());

        ObjectManager::Params p;
        p.objectId = id;
        p.action = QStringLiteral("move");
        p.dxMm = 1.0;
        p.dyMm = 0.0;
        p.undoable = true;
        mgr.move(p);
        QVERIFY(mgr.lastOperationSucceeded());
    }

    // ============================================================ R1 — escopos
    // ADR-016 revisão 2 §2 e §8 itens 1–6.

    // F-009 R1 — scope Selected: só o objeto selecionado é movido; o não
    // selecionado permanece intacto e a operação sobre ele falha.
    void testSelectedScopeMovesOnlySelected_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);

        auto selectedObject = std::make_shared<PathObject>();
        auto otherObject = std::make_shared<PathObject>();
        const ObjectId selectedId = selectedObject->id();
        const ObjectId otherId = otherObject->id();
        doc.addObject(selectedObject);
        doc.addObject(otherObject);
        doc.selectObject(selectedId);

        QTransform selectedBefore;
        selectedBefore.translate(1.0, 2.0);
        selectedObject->setTransform(selectedBefore);
        QTransform otherBefore;
        otherBefore.translate(-3.0, 4.0);
        otherObject->setTransform(otherBefore);

        const double kMmToPt = 360.0 / 127.0;
        ObjectManager mgr(doc);
        ObjectManager::Params p;
        p.scope = ObjectManager::Scope::Selected;
        p.dxMm = 5.0;
        p.dyMm = 5.0;

        p.objectId = selectedId;
        mgr.move(p);
        QVERIFY(mgr.lastOperationSucceeded());
        const QTransform selectedAfter = doc.object(selectedId)->transform();
        verifyNear(selectedAfter.dx(), selectedBefore.dx() + 5.0 * kMmToPt);
        verifyNear(selectedAfter.dy(), selectedBefore.dy() + 5.0 * kMmToPt);
        QCOMPARE(doc.object(otherId)->transform(), otherBefore);

        p.objectId = otherId;
        mgr.move(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(otherId)->transform(), otherBefore);
    }

    // F-009 R1 — scope ThisLayer com targetLayer = layerA: objeto em A resolve e
    // é movido; objeto em B falha sem efeito. lastOperationSucceeded espelha as
    // duas decisões (ADR-016 §2, tabela de escopo).
    void testThisLayerScopeFiltersByTargetLayer_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto objectA = std::make_shared<PathObject>();
        auto objectB = std::make_shared<PathObject>();
        objectA->setLayerId(layerA->id());
        objectB->setLayerId(layerB->id());
        const ObjectId idA = objectA->id();
        const ObjectId idB = objectB->id();
        QTransform beforeA;
        beforeA.translate(1.0, 1.0);
        QTransform beforeB;
        beforeB.translate(10.0, 10.0);
        objectA->setTransform(beforeA);
        objectB->setTransform(beforeB);
        doc.addObject(objectA);
        doc.addObject(objectB);
        layerA->addObject(idA);
        layerB->addObject(idB);

        const double kMmToPt = 360.0 / 127.0;
        ObjectManager mgr(doc);
        ObjectManager::Params p;
        p.scope = ObjectManager::Scope::ThisLayer;
        p.targetLayer = layerA->id();
        p.dxMm = 2.0;
        p.dyMm = -1.0;

        // Objeto em B está fora do escopo: falha, ambos intactos.
        p.objectId = idB;
        mgr.move(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(idB)->transform(), beforeB);
        QCOMPARE(doc.object(idA)->transform(), beforeA);

        // Objeto em A pertence ao escopo: move.
        p.objectId = idA;
        mgr.move(p);
        QVERIFY(mgr.lastOperationSucceeded());
        verifyNear(doc.object(idA)->transform().dx(), beforeA.dx() + 2.0 * kMmToPt);
        verifyNear(doc.object(idA)->transform().dy(), beforeA.dy() - 1.0 * kMmToPt);
        QCOMPARE(doc.object(idB)->transform(), beforeB);
    }

    // F-009 R1 — scope OtherLayers com targetLayer = layerA: objeto em B resolve;
    // objeto em A falha sem efeito.
    void testOtherLayersScopeFiltersByTargetLayer_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto objectA = std::make_shared<PathObject>();
        auto objectB = std::make_shared<PathObject>();
        objectA->setLayerId(layerA->id());
        objectB->setLayerId(layerB->id());
        const ObjectId idA = objectA->id();
        const ObjectId idB = objectB->id();
        QTransform beforeA;
        beforeA.translate(4.0, 5.0);
        QTransform beforeB;
        beforeB.translate(-2.0, 3.0);
        objectA->setTransform(beforeA);
        objectB->setTransform(beforeB);
        doc.addObject(objectA);
        doc.addObject(objectB);
        layerA->addObject(idA);
        layerB->addObject(idB);

        const double kMmToPt = 360.0 / 127.0;
        ObjectManager mgr(doc);
        ObjectManager::Params p;
        p.scope = ObjectManager::Scope::OtherLayers;
        p.targetLayer = layerA->id();
        p.dxMm = 3.0;
        p.dyMm = 2.0;

        // Objeto em A é a camada de referência: fora do escopo "outras camadas".
        p.objectId = idA;
        mgr.move(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(idA)->transform(), beforeA);
        QCOMPARE(doc.object(idB)->transform(), beforeB);

        // Objeto em B pertence ao escopo: move.
        p.objectId = idB;
        mgr.move(p);
        QVERIFY(mgr.lastOperationSucceeded());
        verifyNear(doc.object(idB)->transform().dx(), beforeB.dx() + 3.0 * kMmToPt);
        verifyNear(doc.object(idB)->transform().dy(), beforeB.dy() + 2.0 * kMmToPt);
        QCOMPARE(doc.object(idA)->transform(), beforeA);
    }

    // F-009 R1 — ThisLayer/OtherLayers com targetLayer == 0 falham sem fallback
    // para AllPage (ADR-016 §2, "Sem fallback inventado") e sem mudar o documento,
    // propagando o escopo às três operações.
    void testThisAndOtherLayersWithoutTargetLayerFail_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        doc.addLayer(layerA);
        page->addLayer(layerA->id());

        auto objectA = std::make_shared<PathObject>();
        auto objectB = std::make_shared<PathObject>();
        objectA->setLayerId(layerA->id());
        objectB->setLayerId(layerA->id());
        const ObjectId idA = objectA->id();
        const ObjectId idB = objectB->id();
        QTransform beforeA;
        beforeA.translate(6.0, -6.0);
        objectA->setTransform(beforeA);
        doc.addObject(objectA);
        doc.addObject(objectB);
        layerA->addObject(idA);
        layerA->addObject(idB);

        ObjectManager mgr(doc);
        ObjectManager::Params p;
        p.dxMm = 1.0;
        p.dyMm = 1.0;
        doc.setModified(false);

        // move + ThisLayer sem camada alvo.
        p.scope = ObjectManager::Scope::ThisLayer;
        p.targetLayer = 0;
        p.objectId = idA;
        mgr.move(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(idA)->transform(), beforeA);
        QVERIFY(!doc.modified());

        // move + OtherLayers sem camada alvo.
        p.scope = ObjectManager::Scope::OtherLayers;
        p.objectId = idB;
        mgr.move(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(idB)->transform(), QTransform());

        // remove + ThisLayer sem camada alvo: objeto permanece.
        p.scope = ObjectManager::Scope::ThisLayer;
        p.objectId = idA;
        mgr.remove(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(doc.object(idA));
        QVERIFY(!doc.modified());

        // setZOrder + OtherLayers sem camada alvo: ordem intacta. idB está no
        // índice 1, então SendBack teria efeito se houvesse fallback para AllPage.
        const std::vector<ObjectId> orderBefore = doc.zOrderTopLevel();
        p.scope = ObjectManager::Scope::OtherLayers;
        p.objectId = idB;
        mgr.setZOrder(p, ObjectManager::ActionZ::SendBack);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(doc.zOrderTopLevel() == orderBefore);
        QVERIFY(!doc.modified());
    }

    // F-009 R1 — objectsInScope: AllPage == zOrderTopLevel; ThisLayer devolve
    // somente ids da camada alvo, na ordem z; targetLayer 0 em ThisLayer/
    // OtherLayers devolve vazio e false.
    void testObjectsInScope_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto a1 = std::make_shared<PathObject>();
        auto b1 = std::make_shared<PathObject>();
        auto a2 = std::make_shared<PathObject>();
        a1->setLayerId(layerA->id());
        b1->setLayerId(layerB->id());
        a2->setLayerId(layerA->id());
        const ObjectId a1Id = a1->id();
        const ObjectId b1Id = b1->id();
        const ObjectId a2Id = a2->id();
        doc.addObject(a1);
        doc.addObject(b1);
        doc.addObject(a2);
        layerA->addObject(a1Id);
        layerB->addObject(b1Id);
        layerA->addObject(a2Id);

        ObjectManager mgr(doc);

        const std::vector<ObjectId> allPage = mgr.objectsInScope(
            ObjectManager::Scope::AllPage, 0);
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(allPage == doc.zOrderTopLevel());

        const std::vector<ObjectId> thisLayer = mgr.objectsInScope(
            ObjectManager::Scope::ThisLayer, layerA->id());
        QVERIFY(mgr.lastOperationSucceeded());
        const std::vector<ObjectId> expectedThisLayer{a1Id, a2Id};
        QVERIFY(thisLayer == expectedThisLayer);

        const std::vector<ObjectId> otherLayers = mgr.objectsInScope(
            ObjectManager::Scope::OtherLayers, layerA->id());
        QVERIFY(mgr.lastOperationSucceeded());
        const std::vector<ObjectId> expectedOtherLayers{b1Id};
        QVERIFY(otherLayers == expectedOtherLayers);

        QVERIFY(mgr.objectsInScope(ObjectManager::Scope::ThisLayer, 0).empty());
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(mgr.objectsInScope(ObjectManager::Scope::OtherLayers, 0).empty());
        QVERIFY(!mgr.lastOperationSucceeded());
    }

    // F-009 R1 — move/remove/setZOrder com ThisLayer e camada divergente falham
    // sem efeito (ADR-016 §8 item 5).
    void testThisLayerScopeBlocksRemoveAndZOrder_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto objectA = std::make_shared<PathObject>();
        auto objectB = std::make_shared<PathObject>();
        objectA->setLayerId(layerA->id());
        objectB->setLayerId(layerB->id());
        const ObjectId idA = objectA->id();
        const ObjectId idB = objectB->id();
        doc.addObject(objectB); // idB no índice 0 da ordem z.
        doc.addObject(objectA);
        layerA->addObject(idA);
        layerB->addObject(idB);
        const std::vector<ObjectId> orderBefore = doc.zOrderTopLevel();

        ObjectManager mgr(doc);
        ObjectManager::Params p;
        p.scope = ObjectManager::Scope::ThisLayer;
        p.targetLayer = layerA->id();
        p.objectId = idB;

        mgr.remove(p);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(doc.object(idB));

        // BringFront de idB (índice 0) teria efeito sem a checagem de escopo.
        mgr.setZOrder(p, ObjectManager::ActionZ::BringFront);
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(doc.zOrderTopLevel() == orderBefore);
    }

    // ============================================================ R5 — applyProperties
    // ADR-016 revisão 2 §3 e §8 itens 7–13.

    // F-009 R5.2 — posição absoluta em mm (360/127 pt) sem tocar nas partes
    // lineares do transform; getProperties faz o round-trip.
    void testApplyPropertiesSetsPositionInMm_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto obj = std::make_shared<PathObject>();
        obj->setName(QStringLiteral("ObjApplyPos"));
        const ObjectId id = obj->id();
        QTransform initial;
        initial.translate(7.0, -2.0);
        obj->setTransform(initial);
        doc.addObject(obj);

        const double kMmToPt = 360.0 / 127.0;
        ObjectManager mgr(doc);
        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = 0; // não alterar camada

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());

        const QTransform after = doc.object(id)->transform();
        verifyNear(after.dx(), 10.0 * kMmToPt);
        verifyNear(after.dy(), 20.0 * kMmToPt);
        QCOMPARE(after.m11(), initial.m11());
        QCOMPARE(after.m12(), initial.m12());
        QCOMPARE(after.m21(), initial.m21());
        QCOMPARE(after.m22(), initial.m22());

        const ObjectManager::ObjectProperties readBack = mgr.getProperties(id);
        QVERIFY(readBack.valid);
        QCOMPARE(readBack.objectId, id);
        verifyNear(readBack.xMm, 10.0);
        verifyNear(readBack.yMm, 20.0);
    }

    // F-009 R5.2 — troca de camada: membership antiga removida, nova adicionada
    // uma única vez; membership em terceira camada preservada (ADR-016 §3).
    void testApplyPropertiesMovesLayerMembership_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        auto layerC = std::make_shared<Layer>(QStringLiteral("Layer C"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        doc.addLayer(layerC);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());
        page->addLayer(layerC->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        const ObjectId id = obj->id();
        doc.addObject(obj);
        layerA->addObject(id);
        layerC->addObject(id);

        ObjectManager mgr(doc);
        ObjectManager::ObjectProperties props;
        props.layerId = layerB->id();

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(id)->layerId(), layerB->id());
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 0);
        QCOMPARE(std::count(layerB->objects().begin(), layerB->objects().end(), id), 1);
        QCOMPARE(std::count(layerC->objects().begin(), layerC->objects().end(), id), 1);
    }

    // F-009 R5.2 — layerId == 0 significa "não alterar camada": posição muda,
    // layerId e memberships permanecem.
    void testApplyPropertiesZeroLayerKeepsMembership_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        doc.addLayer(layerA);
        page->addLayer(layerA->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        const ObjectId id = obj->id();
        doc.addObject(obj);
        layerA->addObject(id);

        ObjectManager mgr(doc);
        ObjectManager::ObjectProperties props;
        props.xMm = 5.0;
        props.yMm = 6.0;
        props.layerId = 0;

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(id)->layerId(), layerA->id());
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 1);
        verifyNear(doc.object(id)->transform().dx(), 5.0 * 360.0 / 127.0);
        verifyNear(doc.object(id)->transform().dy(), 6.0 * 360.0 / 127.0);
    }

    // F-009 R5 — id inexistente ou camada inexistente: false, sem mutação,
    // sem marcar modified e sem empilhar comando (validação antes de mutar).
    void testApplyPropertiesFailuresLeaveDocumentUnchanged_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        const ObjectId id = obj->id();
        QTransform initial;
        initial.translate(2.0, 3.0);
        obj->setTransform(initial);
        doc.addObject(obj);
        layerA->addObject(id);

        UndoStack history;
        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        doc.setModified(false);

        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = layerB->id();

        // id inexistente.
        QVERIFY(!mgr.applyProperties(id + 1000000, props));
        QVERIFY(!mgr.lastOperationSucceeded());
        QVERIFY(!doc.modified());
        QVERIFY(!history.canUndo());
        QCOMPARE(doc.object(id)->transform(), initial);
        QCOMPARE(doc.object(id)->layerId(), layerA->id());

        // Camada inexistente: validação falha antes de qualquer mutação.
        props.layerId = LayerId(999999);
        QVERIFY(!mgr.applyProperties(id, props));
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(id)->transform(), initial);
        QCOMPARE(doc.object(id)->layerId(), layerA->id());
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 1);
        QCOMPARE(std::count(layerB->objects().begin(), layerB->objects().end(), id), 0);
        QVERIFY(!doc.modified());
        QVERIFY(!history.canUndo());
    }

    // F-009 R5 — no-op (mesma posição e mesma camada): true, documento não é
    // marcado modified e nenhum comando é empilhado (ADR-016 §3).
    void testApplyPropertiesNoOpIsSuccessfulWithoutUndo_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        doc.addLayer(layerA);
        page->addLayer(layerA->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        const ObjectId id = obj->id();
        const double kMmToPt = 360.0 / 127.0;
        QTransform initial;
        initial.translate(10.0 * kMmToPt, 20.0 * kMmToPt);
        obj->setTransform(initial);
        doc.addObject(obj);
        layerA->addObject(id);

        UndoStack history;
        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        doc.setModified(false);

        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = layerA->id();

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(!doc.modified());
        QVERIFY(!history.canUndo());
        QCOMPARE(doc.object(id)->transform(), initial);
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 1);
    }

    // F-009 R5.3 — com UndoStack: um único undo restaura posição E membership
    // (índice incluso); um redo reaplica ambas.
    void testApplyPropertiesUndoRedoRestoresPositionAndLayer_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto other1 = std::make_shared<PathObject>();
        auto obj = std::make_shared<PathObject>();
        auto other2 = std::make_shared<PathObject>();
        const ObjectId other1Id = other1->id();
        const ObjectId id = obj->id();
        const ObjectId other2Id = other2->id();
        doc.addObject(other1);
        doc.addObject(obj);
        doc.addObject(other2);
        obj->setLayerId(layerA->id());
        layerA->addObject(other1Id);
        layerA->addObject(id);
        layerA->addObject(other2Id);

        QTransform before;
        before.translate(3.0, -4.0);
        obj->setTransform(before);

        const double kMmToPt = 360.0 / 127.0;
        UndoStack history;
        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);

        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = layerB->id();

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());
        const QTransform after = doc.object(id)->transform();
        verifyNear(after.dx(), 10.0 * kMmToPt);
        verifyNear(after.dy(), 20.0 * kMmToPt);
        QCOMPARE(doc.object(id)->layerId(), layerB->id());
        QCOMPARE(history.undoDescription(), QStringLiteral("Object properties"));
        QVERIFY(history.canUndo());

        const std::vector<ObjectId> aWithoutId{other1Id, other2Id};
        const std::vector<ObjectId> bWithId{id};
        QVERIFY(layerA->objects() == aWithoutId);
        QVERIFY(layerB->objects() == bWithId);

        // Um único undo: posição, camada e índice restaurados juntos.
        doc.setModified(false);
        history.undo(doc);
        QVERIFY(doc.object(id));
        QCOMPARE(doc.object(id)->transform(), before);
        QCOMPARE(doc.object(id)->layerId(), layerA->id());
        const std::vector<ObjectId> aRestored{other1Id, id, other2Id};
        QVERIFY(layerA->objects() == aRestored);
        QVERIFY(layerB->objects().empty());
        QVERIFY(doc.modified());
        QVERIFY(!history.canUndo());
        QVERIFY(history.canRedo());

        // Um único redo: posição, camada e índice reaplicados.
        doc.setModified(false);
        history.redo(doc);
        QCOMPARE(doc.object(id)->transform(), after);
        QCOMPARE(doc.object(id)->layerId(), layerB->id());
        QVERIFY(layerA->objects() == aWithoutId);
        QVERIFY(layerB->objects() == bWithId);
        QVERIFY(doc.modified());
    }

    // F-009 R5 — sem UndoStack: aplica direto, retorna true e marca modified
    // (mesma política de move/remove).
    void testApplyPropertiesWithoutUndoStackAppliesDirectly_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        const ObjectId id = obj->id();
        doc.addObject(obj);
        layerA->addObject(id);
        doc.setModified(false);

        const double kMmToPt = 360.0 / 127.0;
        ObjectManager mgr(doc); // sem setUndoStack

        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = layerB->id();

        QVERIFY(mgr.applyProperties(id, props));
        QVERIFY(mgr.lastOperationSucceeded());
        QVERIFY(doc.modified());
        verifyNear(doc.object(id)->transform().dx(), 10.0 * kMmToPt);
        verifyNear(doc.object(id)->transform().dy(), 20.0 * kMmToPt);
        QCOMPARE(doc.object(id)->layerId(), layerB->id());
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 0);
        QCOMPARE(std::count(layerB->objects().begin(), layerB->objects().end(), id), 1);
    }

    // F-009 R5 — objeto locked() não é editado: false, sem posição, camada,
    // membership, modified ou comando.
    void testApplyPropertiesLockedObjectFails_F009() {
        Document doc;
        auto page = std::make_shared<Page>();
        doc.addPage(page);
        auto layerA = std::make_shared<Layer>(QStringLiteral("Layer A"));
        auto layerB = std::make_shared<Layer>(QStringLiteral("Layer B"));
        doc.addLayer(layerA);
        doc.addLayer(layerB);
        page->addLayer(layerA->id());
        page->addLayer(layerB->id());

        auto obj = std::make_shared<PathObject>();
        obj->setLayerId(layerA->id());
        obj->setLocked(true);
        const ObjectId id = obj->id();
        QTransform initial;
        initial.translate(8.0, 9.0);
        obj->setTransform(initial);
        doc.addObject(obj);
        layerA->addObject(id);

        UndoStack history;
        ObjectManager mgr(doc);
        mgr.setUndoStack(&history);
        doc.setModified(false);

        ObjectManager::ObjectProperties props;
        props.xMm = 10.0;
        props.yMm = 20.0;
        props.layerId = layerB->id();

        QVERIFY(!mgr.applyProperties(id, props));
        QVERIFY(!mgr.lastOperationSucceeded());
        QCOMPARE(doc.object(id)->transform(), initial);
        QCOMPARE(doc.object(id)->layerId(), layerA->id());
        QCOMPARE(std::count(layerA->objects().begin(), layerA->objects().end(), id), 1);
        QCOMPARE(std::count(layerB->objects().begin(), layerB->objects().end(), id), 0);
        QVERIFY(!doc.modified());
        QVERIFY(!history.canUndo());
    }
};

QTEST_APPLESS_MAIN(ObjectManagerTests)
#include "test_object_manager.moc"
