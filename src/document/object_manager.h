#pragma once

#include <memory>
#include <vector>
#include <QString>
#include <QTransform>

#include "document_model.h"

namespace ArtPlus {

class UndoStack;

class ObjectManager {
public:
    // R1 — Escopo de operação (ADR-016 rev2 §2). Declarado antes de Params
    // porque Params::scope usa este tipo no inicializador.
    enum class Scope { AllPage, Selected, ThisLayer, OtherLayers };
    enum class ActionZ { BringFront, SendBack };

    struct Params {
        ObjectId objectId = 0;   // Identificador do objeto (via GetObjectIndex)
        QString action;          // Metadado descritivo; NÃO seleciona a operação
        double dxMm = 0.0;      // Deslocamento em mm (eixo X)
        double dyMm = 0.0;      // Deslocamento em mm (eixo Y)
        LayerId targetLayer = 0; // Camada de referência do escopo; 0 = não informada
        Scope scope = Scope::AllPage; // Escopo aplicado pela operação
        bool undoable = true;    // Se a operação deve ser transacional
    };

    struct ObjectProperties {
        ObjectId objectId = 0;
        QString name;
        ObjectType type = ObjectType::Path;
        LayerId layerId = 0;
        double xMm = 0.0;
        double yMm = 0.0;
        bool valid = false;
    };

    explicit ObjectManager(ArtPlus::Document& doc);
    void setUndoStack(UndoStack* undoStack);

    // R1 — Escopo de seleção
    ObjectId resolveObjectIndex(ObjectId refId, Scope scope, LayerId targetLayer) const;
    ObjectId resolveObjectIndex(ObjectId refId, Scope scope) const;
    std::vector<ObjectId> objectsInScope(Scope scope, LayerId targetLayer = 0) const;

    // R2 — Ação de mover objeto
    void move(const Params& p);

    // R3 — Ação de remover objeto
    void remove(const Params& p);

    // R4 — Ação de trazer/enviar para frente
    void setZOrder(const Params& p, ActionZ action);

    // R5 — Propriedades do objeto
    ObjectProperties getProperties(ObjectId objId) const;
    bool applyProperties(ObjectId id, const ObjectProperties& props);

    bool lastOperationSucceeded() const { return m_lastSuccess; }

private:
    ArtPlus::Document& m_doc;
    UndoStack* m_undoStack = nullptr;
    mutable bool m_lastSuccess = false;
};

} // namespace ArtPlus
