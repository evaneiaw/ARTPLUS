#include "stroke_properties.h"
#include "document_model.h"
#include <QDebug>
#include <algorithm>
#include <cmath>

namespace ArtPlus {
namespace {

// Fator de escala médio de uma transformação afim: raiz quadrada do valor
// absoluto do determinante da matriz 2x2 (equivalente a `GetMeanScaleFactor`
// usado por StrokePropertiesAction no modo normal). Sem rotação cisalhante
// singular o determinante é ~1; quando degenerado, mantém 1.0.
double meanScaleFactor(const QTransform& transform)
{
    const double determinant = transform.m11() * transform.m22()
                             - transform.m12() * transform.m21();
    const double scale = std::sqrt(std::abs(determinant));
    if (!std::isfinite(scale) || scale <= 0.0) return 1.0;
    return scale;
}

} // namespace

StrokeProperties::StrokeProperties(Document& doc) : m_doc(doc) {}

bool StrokeProperties::isStrokable(ObjectId id) const
{
    // R5 — Validar se objeto é strokable
    // GHIDRA-DocumentEdit-0x1800c2940: StrokableAction::DoActionSelf
    // valida objetos strokable/rejeitados em this+0x78..0x80.
    // Objetos Path são strokables; grupos, imagens e texto são rejeitados.
    auto obj = m_doc.object(id);
    if (!obj) return false;

    ObjectType type = obj->type();
    return type == ObjectType::Path;
}

bool StrokeProperties::apply(ObjectId id, const StrokeFlags& flags, double widthPt,
                              const std::vector<double>& dashPattern, double dashPhase,
                              Qt::PenCapStyle cap, Qt::PenJoinStyle join,
                              double miterLimitPt)
{
    // R6 — StrokePropertiesAction::DoStrokableActionSelf
    // GHIDRA-DocumentEdit-0x1800c5880.
    m_lastError = StrokableError::None;

    if (!isStrokable(id)) {
        // StrokableAction: objeto rejeitado não recebe propriedades de traço.
        m_lastError = StrokableError::NotStrokable;
        return false;
    }

    auto obj = m_doc.object(id);
    if (!obj) {
        // Inalcançável após isStrokable(), mas mantém a recusa explícita.
        m_lastError = StrokableError::NotStrokable;
        return false;
    }

    FillStroke& fillStroke = obj->fillStroke();

    // Modo normal (this+0x120 == 0): fator de escala médio do próprio objeto.
    const double scaleFactor = meanScaleFactor(obj->transform());
    const double effectiveWidthPt = widthPt * scaleFactor;

    if (flags.width) {
        fillStroke.strokeWidth = static_cast<float>(effectiveWidthPt);
    }

    if (flags.cap) {
        fillStroke.capStyle = cap;
    }

    if (flags.join) {
        fillStroke.joinStyle = join;
    }

    if (flags.miter) {
        // Entrada explícita; o fallback segue a largura efetiva (um único cálculo),
        // sem constante arbitrária.
        const double miter = miterLimitPt < 0.0 ? effectiveWidthPt : miterLimitPt;
        fillStroke.miterLimit = static_cast<float>(miter);
    }

    if (flags.dash && !dashPattern.empty()) {
        fillStroke.dashPattern.clear();
        fillStroke.dashPattern.reserve(dashPattern.size());
        for (double val : dashPattern) {
            fillStroke.dashPattern.push_back(static_cast<float>(val * scaleFactor));
        }
        fillStroke.dashOffset = static_cast<float>(dashPhase * scaleFactor);
    }

    if (flags.paint) {
        // ApplyStrokePaint: preto sólido, como no binário para traço sem paint.
        fillStroke.stroke = Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f);
        fillStroke.strokeAlpha = 1.0f;
    }

    // O objeto é dono de `m_fillStroke`; o serializer persiste as mudanças.
    m_doc.setModified(true);
    return true;
}

StrokeFlags StrokeProperties::flags(ObjectId id) const
{
    StrokeFlags result;
    auto obj = m_doc.object(id);
    if (!obj) return result;

    const FillStroke& fillStroke = obj->fillStroke();
    const bool hasStrokePaint = fillStroke.stroke.isValid();

    // width/paint exigem traço efetivo: o valor default de `strokeWidth` (1.0)
    // sozinho não prova que o objeto foi traçado.
    result.width = hasStrokePaint && fillStroke.strokeWidth > 0.0f;
    result.paint = hasStrokePaint && fillStroke.strokeAlpha > 0.0f;
    result.cap = fillStroke.capStyle != Qt::FlatCap;
    result.join = fillStroke.joinStyle != Qt::MiterJoin;
    result.miter = !qFuzzyCompare(fillStroke.miterLimit, kDefaultMiterLimit);
    result.dash = !fillStroke.dashPattern.empty();

    return result;
}

} // namespace ArtPlus
