#include "z_order_restructurer.h"
#include "document_model.h"
#include <algorithm>
#include <utility>

namespace ArtPlus {

ZOrderRestructurer::ZOrderRestructurer(Document& doc) : m_doc(doc) {}

void ZOrderRestructurer::setEligibilityPredicate(std::function<bool(ObjectId)> predicate)
{
    // R2/R3 (GHIDRA-DocumentEdit-0x18000f780, 0x1800b7310): callback virtual `this+0xb8`.
    m_eligibility = std::move(predicate);
}

void ZOrderRestructurer::bringForward(const std::vector<ObjectId>& ids)
{
    // R2 — Bring Forward: move seleção uma posição para frente
    // GHIDRA-DocumentEdit-0x18000f780: BringForwardAction::DoRestructureActionSelf
    // Consulta o callback de elegibilidade (this+0xb8) e, para elegíveis, extrai o
    // objeto do container e o reinsere uma posição à frente (no binário:
    // ExtractFromParent + InsertAfter; aqui: troca com o vizinho seguinte dentro
    // do mesmo container, equivalente para um único objeto).
    // O callback nulo lança terminal no binário; aqui a ausência de predicado
    // significa "todos elegíveis" (ver contrato em z_order_restructurer.h).

    for (auto id : ids) {
        if (m_eligibility && !m_eligibility(id)) continue;

        auto obj = m_doc.object(id);
        if (!obj) continue;

        ObjectId parentId = obj->parentId();

        if (parentId != 0) {
            auto parent = m_doc.object(parentId);
            if (!parent || parent->type() != ObjectType::Group) continue;

            // Reordenar dentro do grupo: mover uma posição para frente (em direção ao topo/fim)
            std::vector<ObjectId> children = parent->children();
            auto it = std::find(children.begin(), children.end(), id);
            if (it == children.end()) continue;
            if (std::next(it) != children.end()) {
                std::iter_swap(it, std::next(it));
                parent->setChildren(children);
            }
        } else {
            // Top-level: mover uma posição para frente na z-order (fim = topo)
            auto& zOrder = m_doc.zOrderTopLevel();
            auto it = std::find(zOrder.begin(), zOrder.end(), id);
            if (it == zOrder.end()) continue;
            if (std::next(it) != zOrder.end()) {
                std::iter_swap(it, std::next(it));
            }
        }
    }
    m_doc.setModified(true);
}

void ZOrderRestructurer::bringToFront(const std::vector<ObjectId>& ids)
{
    // R1 — Bring to Front: move seleção para topo do container imediato
    // GHIDRA-DocumentEdit-0x18000f9f0: BringToFrontAction::DoRestructureActionSelf
    // Se não há pai (top-level no content), extrai do pai e adiciona no topo do Content
    // via Content::AddOnTop. Se há pai do tipo Group, extrai e adiciona no topo do grupo
    // via Group::AddOnTop.

    for (auto id : ids) {
        auto obj = m_doc.object(id);
        if (!obj) continue;

        ObjectId parentId = obj->parentId();

        if (parentId == 0) {
            auto& zOrder = m_doc.zOrderTopLevel();
            zOrder.erase(std::remove(zOrder.begin(), zOrder.end(), id), zOrder.end());
            zOrder.push_back(id); // AddOnTop: topo do content
        } else {
            auto parent = m_doc.object(parentId);
            if (!parent || parent->type() != ObjectType::Group) continue;

            std::vector<ObjectId> children = parent->children();
            children.erase(std::remove(children.begin(), children.end(), id), children.end());
            children.push_back(id); // Group::AddOnTop
            parent->setChildren(children);
        }
    }
    m_doc.setModified(true);
}

void ZOrderRestructurer::sendBackward(const std::vector<ObjectId>& ids)
{
    // R3 — Send Backward: move seleção uma posição para trás
    // GHIDRA-DocumentEdit-0x1800b7310: SendBackwardAction::DoRestructureActionSelf
    // Consulta o callback de elegibilidade (this+0xb8) e, para elegíveis, move o
    // objeto uma posição para trás no container (ExtractFromParent + InsertBefore
    // no binário; aqui: troca com o vizinho anterior, equivalente para um objeto).

    for (auto id : ids) {
        if (m_eligibility && !m_eligibility(id)) continue;

        auto obj = m_doc.object(id);
        if (!obj) continue;

        ObjectId parentId = obj->parentId();

        if (parentId != 0) {
            auto parent = m_doc.object(parentId);
            if (!parent || parent->type() != ObjectType::Group) continue;

            std::vector<ObjectId> children = parent->children();
            auto it = std::find(children.begin(), children.end(), id);
            if (it == children.end()) continue;
            if (it != children.begin()) {
                std::iter_swap(it, std::prev(it));
                parent->setChildren(children);
            }
        } else {
            auto& zOrder = m_doc.zOrderTopLevel();
            auto it = std::find(zOrder.begin(), zOrder.end(), id);
            if (it == zOrder.end()) continue;
            if (it != zOrder.begin()) {
                std::iter_swap(it, std::prev(it));
            }
        }
    }
    m_doc.setModified(true);
}

void ZOrderRestructurer::sendToBack(const std::vector<ObjectId>& ids)
{
    // R4 — Send to Back: move seleção para fundo do container imediato
    // GHIDRA-DocumentEdit-0x1800b75b0: SendToBackAction::DoRestructureActionSelf
    // Se o objeto não tem pai (GetParent==0), extrai, obtém children do Content;
    // se content vazio, AddOnTop; senão insere antes do primeiro child (InsertBefore).
    // Se tem pai Group, extrai; se grupo sem primeiro child, Group::AddOnTop;
    // senão InsertBefore no primeiro child do grupo.

    for (auto id : ids) {
        auto obj = m_doc.object(id);
        if (!obj) continue;

        ObjectId parentId = obj->parentId();

        if (parentId == 0) {
            auto& zOrder = m_doc.zOrderTopLevel();
            zOrder.erase(std::remove(zOrder.begin(), zOrder.end(), id), zOrder.end());
            if (zOrder.empty()) {
                zOrder.push_back(id); // content vazio: AddOnTop
            } else {
                zOrder.insert(zOrder.begin(), id); // InsertBefore primeiro child
            }
        } else {
            auto parent = m_doc.object(parentId);
            if (!parent || parent->type() != ObjectType::Group) continue;

            std::vector<ObjectId> children = parent->children();
            children.erase(std::remove(children.begin(), children.end(), id), children.end());
            if (children.empty()) {
                children.push_back(id); // Group::AddOnTop
            } else {
                children.insert(children.begin(), id); // InsertBefore primeiro child
            }
            parent->setChildren(children);
        }
    }
    m_doc.setModified(true);
}

} // namespace ArtPlus