#include "expander.h"
#include "document_model.h"
#include <algorithm>

namespace ArtPlus {

Expander::Expander(Document& doc) : m_doc(doc) {}

void Expander::pushTargetGroup(ObjectId groupId)
{
    auto group = m_doc.object(groupId);
    if (!group || group->type() != ObjectType::Group) return;
    m_targetGroups.push_back(groupId);
}

void Expander::popTargetGroup()
{
    if (!m_targetGroups.empty()) m_targetGroups.pop_back();
}

void Expander::insertClonedObject(ObjectId clonedId, bool targetStackEmpty)
{
    // R7 — InsertClonedObject (GHIDRA-DocumentEdit-0x180038f00)
    // Pilha vazia (this+0x10 == this+0x18) → topo do Content raiz (Content::AddOnTop).
    // Pilha não vazia → topo do grupo atual (*(this+0x18 - 8)) via Group::AddOnTop.
    auto obj = m_doc.object(clonedId);
    if (!obj) return;

    if (!targetStackEmpty && !m_targetGroups.empty()) {
        const ObjectId groupId = m_targetGroups.back();
        auto group = m_doc.object(groupId);
        if (group && group->type() == ObjectType::Group) {
            std::vector<ObjectId> children = group->children();
            children.erase(std::remove(children.begin(), children.end(), clonedId), children.end());
            children.push_back(clonedId); // Group::AddOnTop
            group->setChildren(children);
            obj->setParentId(groupId);
            m_doc.setModified(true);
            return;
        }
        // Grupo alvo inexistente/não-grupo: cadeia de queda declarada na spec
        // (Exceções) — insere no topo do content raiz.
    }

    obj->setParentId(0);
    m_doc.addObject(obj); // Content::AddOnTop (reinsere no fim da ordem top-level)
    m_doc.setModified(true);
}

} // namespace ArtPlus
