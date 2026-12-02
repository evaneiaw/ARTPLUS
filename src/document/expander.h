#pragma once
#include "../document/document_model.h"
#include <optional>
#include <vector>

namespace ArtPlus {

class Expander {
public:
    explicit Expander(Document& doc);

    // R7 — Inserir objeto clonado no destino de expansão
    // (GHIDRA-DocumentEdit-0x180038f00: Expander::InsertClonedObject).
    //
    // `targetStackEmpty` reflete o teste `this+0x10 == this+0x18` do binário. Quando
    // há pilha de grupos alvo não vazia e o grupo do topo resolve para `GroupObject`,
    // o clone vai para o topo desse grupo (`Group::AddOnTop`); caso contrário cai
    // para o topo do `Content` raiz, como na cadeia de queda da spec.
    void insertClonedObject(ObjectId clonedId, bool targetStackEmpty);

    // Pilha de grupos alvo do Expander (equivalente a `this+0x10..0x18`).
    // Só aceita ids que resolvem para `ObjectType::Group`; ids inválidos não são
    // empilhados (a pilha representa destinos válidos, não histórico de chamadas).
    void pushTargetGroup(ObjectId groupId);
    void popTargetGroup();

private:
    Document& m_doc;
    std::vector<ObjectId> m_targetGroups;
};

} // namespace ArtPlus
