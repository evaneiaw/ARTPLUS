#pragma once
#include "../document/document_model.h"
#include <QtGlobal>
#include <vector>
#include <optional>

namespace ArtPlus {

// Código de erro tipado de StrokableAction (GHIDRA-DocumentEdit-0x1800c2940):
// o binário lança `DocumentEdit::StrokableError` com código 1 quando nenhum
// objeto aceito é strokable. Aqui o erro é reportado por valor (sem throw):
// `isStrokable()`/`apply()` devolvem false e `lastError()` informa o motivo.
enum class StrokableError {
    None = 0,
    NotStrokable = 1
};

struct StrokeFlags {
    bool width = false;
    bool join = false;
    bool cap = false;
    bool miter = false;
    bool dash = false;
    bool paint = false;
};

class StrokeProperties {
public:
    explicit StrokeProperties(Document& doc);

    // R5 — Validar se objeto é strokable (GHIDRA-DocumentEdit-0x1800c2940).
    // Somente `PathObject` aceita traço no modelo ArtPlus; grupo/imagem/texto
    // são tratados como rejeitados, como no binário (`this+0x78..0x80`).
    bool isStrokable(ObjectId id) const;

    // R6 — Aplicar width/dash/join/cap/miter/paint (GHIDRA-DocumentEdit-0x1800c5880,
    // `StrokePropertiesAction::DoStrokableActionSelf`).
    //
    // Modo normal: `GetMeanScaleFactor` é derivado de `DocumentObject::transform()`
    // (raiz do determinante) e aplicado a width, dash pattern e dash phase.
    //
    // Retorna false sem mutar o objeto quando o id não resolve para um objeto
    // strokable (`lastError() == StrokableError::NotStrokable`).
    //
    // `cap`/`join`/`miterLimitPt` são entradas explícitas do chamador — nenhum
    // valor "típico" é fabricado aqui. `miterLimitPt < 0` faz o limite de miter
    // seguir a largura efetiva aplicada (única leitura do campo, sem constante
    // arbitrária); o binário não publica a constante usada internamente.
    bool apply(ObjectId id, const StrokeFlags& flags, double widthPt,
               const std::vector<double>& dashPattern,
               double dashPhase = 0.0,
               Qt::PenCapStyle cap = Qt::FlatCap,
               Qt::PenJoinStyle join = Qt::MiterJoin,
               double miterLimitPt = -1.0);

    // Flags correntes derivadas dos campos reais gravados no objeto.
    // `width`/`paint` só são verdadeiros quando há stroke paint válido: um objeto
    // recém-criado (stroke `Color::None`, width default) reporta ambos falsos.
    StrokeFlags flags(ObjectId id) const;

    // Último erro observado por `apply()` (resetado para None em cada chamada).
    StrokableError lastError() const { return m_lastError; }

    // Limite de miter default do Qt (10.0). Usado apenas para detectar se o campo
    // foi customizado em `flags()`; não é aplicado por `apply()`.
    static constexpr float kDefaultMiterLimit = 10.0f;

private:
    Document& m_doc;
    StrokableError m_lastError = StrokableError::None;
};

} // namespace ArtPlus
