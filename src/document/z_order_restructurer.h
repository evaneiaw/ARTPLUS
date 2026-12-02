#pragma once
#include "document_model.h"
#include <functional>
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

    // R2 — Bring Forward: move seleção uma posição para frente
    // (GHIDRA-DocumentEdit-0x18000f780)
    void bringForward(const std::vector<ObjectId>& ids);

    // R1 — Bring to Front: move seleção para topo do container imediato
    // (GHIDRA-DocumentEdit-0x18000f9f0)
    void bringToFront(const std::vector<ObjectId>& ids);

    // R3 — Send Backward: move seleção uma posição para trás
    // (GHIDRA-DocumentEdit-0x1800b7310)
    void sendBackward(const std::vector<ObjectId>& ids);

    // R4 — Send to Back: move seleção para fundo do container imediato
    // (GHIDRA-DocumentEdit-0x1800b75b0)
    void sendToBack(const std::vector<ObjectId>& ids);

    // Callback de elegibilidade consumido por BringForward/SendBackward
    // (equivalente ao callback virtual em `this+0xb8` do binário).
    //
    // Polaridade: o predicado retorna true quando o objeto PODE ser reordenado.
    // No binário o callback é consultado como predicado de bloqueio (reordena
    // quando retorna falso); quem liga esta API ao binário deve negar o valor.
    // Sem predicado definido, todos os objetos são elegíveis (comportamento
    // das chamadas atuais, preservado).
    void setEligibilityPredicate(std::function<bool(ObjectId)> predicate);

private:
    Document& m_doc;
    std::function<bool(ObjectId)> m_eligibility;
};

} // namespace ArtPlus
