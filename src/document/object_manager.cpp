#include "object_manager.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <vector>

#include "undo.h"

namespace ArtPlus {
namespace {

// F-003 R3 / ADR-016: 360000/127 milipontos por mm; convertido para pontos.
constexpr double kMmToPt = 360.0 / 127.0;
constexpr double kPtToMm = 127.0 / 360.0;

bool layerContains(const Layer& layer, ObjectId id) {
    const auto& objects = layer.objects();
    return std::find(objects.begin(), objects.end(), id) != objects.end();
}

std::size_t layerIndexOf(const Layer& layer, ObjectId id) {
    const auto& objects = layer.objects();
    const auto position = std::find(objects.begin(), objects.end(), id);
    if (position == objects.end()) return objects.size();
    return static_cast<std::size_t>(std::distance(objects.begin(), position));
}

class ModifiedTransformCommand final : public TransformCommand {
public:
    using TransformCommand::TransformCommand;

    void undo(Document& doc) const override {
        TransformCommand::undo(doc);
        doc.setModified(true);
    }

    void redo(Document& doc) const override {
        TransformCommand::redo(doc);
        doc.setModified(true);
    }
};

class ModifiedDeleteObjectsCommand final : public Command {
public:
    explicit ModifiedDeleteObjectsCommand(std::unique_ptr<DeleteObjectsCommand> command)
        : m_command(std::move(command)) {}

    void undo(Document& doc) const override {
        m_command->undo(doc);
        doc.setModified(true);
    }

    void redo(Document& doc) const override {
        m_command->redo(doc);
        doc.setModified(true);
    }

    QString description() const override { return m_command->description(); }
    bool isExecutable() const override { return m_command && m_command->isExecutable(); }

private:
    std::unique_ptr<DeleteObjectsCommand> m_command;
};

class ZOrderCommand final : public Command {
public:
    ZOrderCommand(ObjectId objectId, std::size_t beforeIndex, std::size_t afterIndex)
        : m_objectId(objectId), m_beforeIndex(beforeIndex), m_afterIndex(afterIndex) {}

    void undo(Document& doc) const override { moveToIndex(doc, m_beforeIndex); }
    void redo(Document& doc) const override { moveToIndex(doc, m_afterIndex); }
    QString description() const override { return QStringLiteral("Reorder object"); }

private:
    void moveToIndex(Document& doc, std::size_t targetIndex) const {
        auto& order = doc.zOrderTopLevel();
        const auto position = std::find(order.begin(), order.end(), m_objectId);
        if (position == order.end()) return;

        const auto currentIndex = static_cast<std::size_t>(std::distance(order.begin(), position));
        if (currentIndex == targetIndex) return;

        const ObjectId id = *position;
        order.erase(position);
        targetIndex = std::min(targetIndex, order.size());
        order.insert(order.begin() + static_cast<std::ptrdiff_t>(targetIndex), id);
        doc.setModified(true);
    }

    ObjectId m_objectId;
    std::size_t m_beforeIndex;
    std::size_t m_afterIndex;
};

// ADR-016 rev2 §4 — comando composto privado (transform + camada + índice).
// Não é exposto em undo.h; vive no dono da operação (ObjectManager).
class ApplyPropertiesCommand final : public Command {
public:
    ApplyPropertiesCommand(ObjectId objectId, const QTransform& before, const QTransform& after,
                           LayerId beforeLayerId, LayerId afterLayerId,
                           std::size_t beforeIndex, std::size_t afterIndex,
                           bool layerChanged)
        : m_objectId(objectId), m_before(before), m_after(after),
          m_beforeLayerId(beforeLayerId), m_afterLayerId(afterLayerId),
          m_beforeIndex(beforeIndex), m_afterIndex(afterIndex),
          m_layerChanged(layerChanged) {}

    void undo(Document& doc) const override {
        if (auto obj = doc.object(m_objectId)) {
            obj->setTransform(m_before);
            if (m_layerChanged) {
                if (auto afterLayer = doc.layer(m_afterLayerId)) {
                    afterLayer->removeObject(m_objectId);
                }
                if (auto beforeLayer = doc.layer(m_beforeLayerId)) {
                    beforeLayer->insertObjectAt(m_beforeIndex, m_objectId);
                }
                obj->setLayerId(m_beforeLayerId);
            }
        }
        doc.setModified(true);
    }

    void redo(Document& doc) const override {
        if (auto obj = doc.object(m_objectId)) {
            obj->setTransform(m_after);
            if (m_layerChanged) {
                if (auto beforeLayer = doc.layer(m_beforeLayerId)) {
                    beforeLayer->removeObject(m_objectId);
                }
                if (auto afterLayer = doc.layer(m_afterLayerId)) {
                    if (!layerContains(*afterLayer, m_objectId)) {
                        afterLayer->insertObjectAt(m_afterIndex, m_objectId);
                    }
                }
                obj->setLayerId(m_afterLayerId);
            }
        }
        doc.setModified(true);
    }

    QString description() const override { return QStringLiteral("Object properties"); }

private:
    ObjectId m_objectId;
    QTransform m_before;
    QTransform m_after;
    LayerId m_beforeLayerId;
    LayerId m_afterLayerId;
    std::size_t m_beforeIndex;
    std::size_t m_afterIndex;
    bool m_layerChanged;
};

} // namespace

ObjectManager::ObjectManager(Document& doc) : m_doc(doc), m_lastSuccess(false) {}

void ObjectManager::setUndoStack(UndoStack* undoStack) {
    m_undoStack = undoStack;
}

ObjectId ObjectManager::resolveObjectIndex(ObjectId refId, Scope scope) const {
    // Sobrecarga de compatibilidade: equivale a (scope, targetLayer = 0).
    return resolveObjectIndex(refId, scope, 0);
}

ObjectId ObjectManager::resolveObjectIndex(ObjectId refId, Scope scope, LayerId targetLayer) const {
    // GHIDRA-Document-0x180019900 — GetObjectIndex@Location@ArtDoc.
    // ADR-016 rev2 §2: predicado único por escopo; sem fallback inventado.
    const bool needsLayer = (scope == Scope::ThisLayer || scope == Scope::OtherLayers);
    if (needsLayer && targetLayer == 0) {
        m_lastSuccess = false;
        return 0;
    }

    if (!m_doc.currentPage() || refId == 0) {
        m_lastSuccess = false;
        return 0;
    }

    const auto obj = m_doc.object(refId);
    if (!obj) {
        m_lastSuccess = false;
        return 0;
    }

    bool inScope = false;
    switch (scope) {
    case Scope::AllPage:
        inScope = true;
        break;
    case Scope::Selected: {
        const auto selected = m_doc.selectedObjects();
        inScope = std::find(selected.begin(), selected.end(), refId) != selected.end();
        break;
    }
    case Scope::ThisLayer:
        inScope = obj->layerId() == targetLayer;
        break;
    case Scope::OtherLayers:
        inScope = obj->layerId() != targetLayer;
        break;
    }

    m_lastSuccess = inScope;
    return inScope ? refId : 0;
}

std::vector<ObjectId> ObjectManager::objectsInScope(Scope scope, LayerId targetLayer) const {
    // ADR-016 rev2 §2 — enumeração determinística na ordem z (fundo → frente).
    const bool needsLayer = (scope == Scope::ThisLayer || scope == Scope::OtherLayers);
    if (needsLayer && targetLayer == 0) {
        m_lastSuccess = false;
        return {};
    }
    if (!m_doc.currentPage()) {
        m_lastSuccess = false;
        return {};
    }

    const auto selected = m_doc.selectedObjects();
    const auto& order = m_doc.zOrderTopLevel();
    std::vector<ObjectId> result;
    result.reserve(order.size());
    for (const ObjectId id : order) {
        const auto obj = m_doc.object(id);
        if (!obj) continue;

        bool inScope = false;
        switch (scope) {
        case Scope::AllPage:
            inScope = true;
            break;
        case Scope::Selected:
            inScope = std::find(selected.begin(), selected.end(), id) != selected.end();
            break;
        case Scope::ThisLayer:
            inScope = obj->layerId() == targetLayer;
            break;
        case Scope::OtherLayers:
            inScope = obj->layerId() != targetLayer;
            break;
        }
        if (inScope) result.push_back(id);
    }

    m_lastSuccess = true;
    return result;
}

void ObjectManager::move(const Params& p) {
    // GHIDRA-Document-0x18003BB50 (ActionGroup) + 0x180019900 (GetObjectIndex).
    const ObjectId id = resolveObjectIndex(p.objectId, p.scope, p.targetLayer);
    const auto obj = m_doc.object(id);
    if (!obj || obj->locked()) {
        m_lastSuccess = false;
        return;
    }

    const QTransform before = obj->transform();
    QTransform delta;
    delta.translate(p.dxMm * kMmToPt, p.dyMm * kMmToPt);
    const QTransform after = delta * before;
    if (after == before) {
        m_lastSuccess = false;
        return;
    }

    std::unique_ptr<ModifiedTransformCommand> command;
    if (p.undoable && m_undoStack) {
        command = std::make_unique<ModifiedTransformCommand>(
            std::vector<ObjectId>{id}, std::vector<QTransform>{before},
            std::vector<QTransform>{after}, QStringLiteral("Move object"));
    }

    obj->setTransform(after);
    m_doc.setModified(true);
    if (command) m_undoStack->push(std::move(command));
    m_lastSuccess = true;
}

void ObjectManager::remove(const Params& p) {
    // DocumentEdit::Delete — remove da hierarquia de conteúdo (spec R3).
    const ObjectId id = resolveObjectIndex(p.objectId, p.scope, p.targetLayer);
    if (id == 0) {
        m_lastSuccess = false;
        return;
    }

    std::unique_ptr<Command> command;
    if (p.undoable && m_undoStack) {
        auto captured = DeleteObjectsCommand::capture(m_doc, {id});
        if (!captured || captured->snapshots.empty()) {
            m_lastSuccess = false;
            return;
        }
        command = std::make_unique<ModifiedDeleteObjectsCommand>(std::move(captured));
    }

    m_doc.removeObject(id);
    m_doc.setModified(true);
    if (command) m_undoStack->push(std::move(command));
    m_lastSuccess = true;
}

void ObjectManager::setZOrder(const Params& p, ActionZ action) {
    // GHIDRA-Document-0x180019900 — âncora de índice para reordenação z (spec R4).
    const ObjectId id = resolveObjectIndex(p.objectId, p.scope, p.targetLayer);
    if (id == 0 || (action != ActionZ::BringFront && action != ActionZ::SendBack)) {
        m_lastSuccess = false;
        return;
    }

    auto& order = m_doc.zOrderTopLevel();
    const auto position = std::find(order.begin(), order.end(), id);
    if (position == order.end()) {
        m_lastSuccess = false;
        return;
    }

    const auto index = static_cast<std::size_t>(std::distance(order.begin(), position));
    if ((action == ActionZ::BringFront && index + 1 >= order.size()) ||
        (action == ActionZ::SendBack && index == 0)) {
        m_lastSuccess = false;
        return;
    }

    const std::size_t neighborIndex =
        action == ActionZ::BringFront ? index + 1 : index - 1;
    std::swap(order[index], order[neighborIndex]);

    if (p.undoable && m_undoStack) {
        m_undoStack->push(std::make_unique<ZOrderCommand>(id, index, neighborIndex));
    }
    m_doc.setModified(true);
    m_lastSuccess = true;
}

ArtPlus::ObjectManager::ObjectProperties ObjectManager::getProperties(ObjectId objId) const {
    // GHIDRA-Document-0x1800196B0 — GetProperties@ActionGroup@ArtDoc.
    ObjectProperties props;
    const auto obj = m_doc.object(objId);
    if (!obj) {
        m_lastSuccess = false;
        return props;
    }

    props.objectId = obj->id();
    props.name = obj->name();
    props.type = obj->type();
    props.layerId = obj->layerId();
    props.xMm = obj->transform().dx() * kPtToMm;
    props.yMm = obj->transform().dy() * kPtToMm;
    props.valid = true;
    m_lastSuccess = true;
    return props;
}

bool ObjectManager::applyProperties(ObjectId id, const ObjectProperties& props) {
    // ADR-016 rev2 §3 — escrita de posição absoluta (mm) e camada, transacional.
    m_lastSuccess = false;

    // Validação (toda antes de qualquer mutação).
    if (id == 0) return false;
    const auto obj = m_doc.object(id);
    if (!obj || !m_doc.currentPage()) return false;
    if (obj->locked()) return false;

    const LayerId beforeLayerId = obj->layerId();
    std::shared_ptr<Layer> targetLayer;
    if (props.layerId != 0 && props.layerId != beforeLayerId) {
        targetLayer = m_doc.layer(props.layerId);
        if (!targetLayer) return false;
    }
    const LayerId afterLayerId = targetLayer ? props.layerId : beforeLayerId;
    const bool layerChanged = targetLayer != nullptr;

    const QTransform before = obj->transform();
    const double targetDx = props.xMm * kMmToPt;
    const double targetDy = props.yMm * kMmToPt;
    const QTransform after =
        before * QTransform::fromTranslate(targetDx - before.dx(), targetDy - before.dy());

    if (!layerChanged && after == before) {
        // No-op exato: sucesso sem marcar modified e sem empilhar comando.
        m_lastSuccess = true;
        return true;
    }

    const auto beforeLayer = m_doc.layer(beforeLayerId);
    const std::size_t beforeIndex = beforeLayer ? layerIndexOf(*beforeLayer, id) : 0;

    std::size_t afterIndex = 0;
    if (layerChanged) {
        afterIndex = layerContains(*targetLayer, id) ? layerIndexOf(*targetLayer, id)
                                                     : targetLayer->objects().size();
    }

    std::unique_ptr<Command> command;
    if (m_undoStack) {
        command = std::make_unique<ApplyPropertiesCommand>(
            id, before, after, beforeLayerId, afterLayerId, beforeIndex, afterIndex,
            layerChanged);
    }

    obj->setTransform(after);
    if (layerChanged) {
        if (beforeLayer) beforeLayer->removeObject(id);
        if (!layerContains(*targetLayer, id)) targetLayer->addObject(id);
        obj->setLayerId(afterLayerId);
    }
    m_doc.setModified(true);
    if (command) m_undoStack->push(std::move(command));
    m_lastSuccess = true;
    return true;
}

} // namespace ArtPlus
