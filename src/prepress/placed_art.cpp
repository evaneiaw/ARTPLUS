#include "placed_art.h"

#include "../pdf/pdf_document.h"
#include "../pdf/pdf_importer.h"

#include <QDateTime>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonValue>

#include <unordered_map>
#include <utility>

namespace ArtPlus {

namespace {

// ------------------------------------------------------------------ helpers
// Retângulo da page box em pt do documento, no mesmo espaço (y para baixo,
// origem no canto superior esquerdo da página) usado pelo PdfImporter.
const double* boxArray(const PDF::PageGeometry& geo, PlacedArtClipBox box) {
    switch (box) {
        case PlacedArtClipBox::MediaBox: return geo.mediaBox;
        case PlacedArtClipBox::CropBox:  return geo.cropBox;
        case PlacedArtClipBox::BleedBox: return geo.bleedBox;
        case PlacedArtClipBox::TrimBox:  return geo.trimBox;
        case PlacedArtClipBox::ArtBox:   return geo.artBox;
    }
    return geo.mediaBox;
}

QRectF clipBoxRect(const PDF::PageGeometry& geo, PlacedArtClipBox box) {
    const double* b = boxArray(geo, box);
    const double pageHeight = geo.height(); // mesmo flip do PdfImporter
    const QRectF rect(QPointF(b[0], pageHeight - b[3]), QPointF(b[2], pageHeight - b[1]));
    return rect.normalized();
}

void setRectGeometry(ClippingMaskObject& mask, const QRectF& rect) {
    auto& elements = mask.elements();
    elements.clear();
    mask.addMove(rect.topLeft());
    mask.addLine(rect.topRight());
    mask.addLine(rect.bottomRight());
    mask.addLine(rect.bottomLeft());
    mask.closePath();
}

// Materializa a subárvore da página de rascunho no documento real (ADR-023 D5.4).
// `clone()` do GroupObject é rasa: os filhos são clonados recursivamente aqui e
// os ids de recorte/máscara são remapeados.
struct CloneContext {
    Document& dst;
    std::shared_ptr<Layer> layer;
    ObjectId groupId = 0;
    std::unordered_map<ObjectId, ObjectId> mapped;
    std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> created;
};

ObjectId ensureCloned(const Document& src, ObjectId sourceId, CloneContext& ctx, int depth) {
    if (depth > 64) return 0; // guarda de ciclo
    const auto known = ctx.mapped.find(sourceId);
    if (known != ctx.mapped.end()) return known->second;
    auto obj = src.object(sourceId);
    if (!obj) return 0;

    auto copy = obj->clone();
    copy->setLayerId(ctx.layer->id());
    copy->setParentId(ctx.groupId);
    ctx.mapped[sourceId] = copy->id();

    if (std::dynamic_pointer_cast<GroupObject>(obj)) {
        // clone() copia os ids dos filhos do rascunho; recria com os ids novos.
        copy->setChildren(std::vector<ObjectId>());
        for (ObjectId childId : obj->children()) {
            const ObjectId newChild = ensureCloned(src, childId, ctx, depth + 1);
            if (newChild) copy->addChild(newChild);
        }
    }

    std::vector<ObjectId> clipIds;
    for (ObjectId clipId : obj->clipMaskIds()) {
        const ObjectId newClip = ensureCloned(src, clipId, ctx, depth + 1);
        if (newClip) clipIds.push_back(newClip);
    }
    copy->setClipMaskIds(clipIds);

    copy->setSoftMaskId(obj->softMaskId() != 0
                            ? ensureCloned(src, obj->softMaskId(), ctx, depth + 1)
                            : 0);

    ctx.dst.addObject(copy);
    ctx.layer->addObject(copy->id());
    ctx.created.emplace_back(copy->id(), copy);
    return copy->id();
}

QRectF sizeFromJson(const QJsonObject& json) {
    return QRectF(json.value("x").toDouble(0.0), json.value("y").toDouble(0.0),
                  json.value("w").toDouble(0.0), json.value("h").toDouble(0.0));
}

} // namespace

// ================================================================== commands
// Undo por ação (ADR-023 D6). Colocação compõe CreateObjectsCommand; o unlink e
// o recorte guardam os snapshots próprios. As classes ficam no namespace
// ArtPlus (e não em anônimo) para valer o `friend` declarado em placed_art.h.

class PlacedArtCreateCommand : public Command {
public:
    PlacedArtCreateCommand(std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> snapshots,
                           std::vector<std::pair<ObjectId, LayerId>> memberships,
                           PlacedArtManager* manager, const PlacedArt& item,
                           bool modifiedBefore, const QJsonObject& metaBefore,
                           const QJsonObject& metaAfter)
        : m_create(std::move(snapshots), std::move(memberships),
                   QStringLiteral("Place PDF files")),
          m_manager(manager), m_item(item),
          m_modifiedBefore(modifiedBefore), m_metaBefore(metaBefore), m_metaAfter(metaAfter) {}

    QString description() const override { return QStringLiteral("Place PDF files"); }

    void undo(Document& doc) const override {
        m_create.undo(doc);
        doc.setMetadata(m_metaBefore);
        doc.setModified(m_modifiedBefore);
        if (m_manager) m_manager->onPlacedArtRestored(m_item.groupId(), m_item, false);
    }

    void redo(Document& doc) const override {
        m_create.redo(doc);
        doc.setMetadata(m_metaAfter);
        doc.setModified(true);
        if (m_manager) m_manager->onPlacedArtRestored(m_item.groupId(), m_item, true);
    }

private:
    CreateObjectsCommand m_create;
    PlacedArtManager* m_manager = nullptr;
    PlacedArt m_item;
    bool m_modifiedBefore = false;
    QJsonObject m_metaBefore;
    QJsonObject m_metaAfter;
};

class PlacedArtUnlinkCommand : public Command {
public:
    PlacedArtUnlinkCommand(PlacedArtManager* manager, ObjectId groupId,
                           const PlacedArt& before, const PlacedArt& after,
                           bool modifiedBefore, const QJsonObject& metaBefore,
                           const QJsonObject& metaAfter)
        : m_manager(manager), m_groupId(groupId), m_before(before), m_after(after),
          m_modifiedBefore(modifiedBefore), m_metaBefore(metaBefore), m_metaAfter(metaAfter) {}

    QString description() const override { return QStringLiteral("Unlink Placed Art"); }

    void undo(Document& doc) const override {
        if (auto group = doc.object(m_groupId)) group->setName(m_before.m_name);
        doc.setMetadata(m_metaBefore);
        doc.setModified(m_modifiedBefore);
        if (m_manager) m_manager->onPlacedArtRestored(m_groupId, m_before, true);
    }

    void redo(Document& doc) const override {
        if (auto group = doc.object(m_groupId)) group->setName(m_after.m_name);
        doc.setMetadata(m_metaAfter);
        doc.setModified(true);
        if (m_manager) m_manager->onPlacedArtRestored(m_groupId, m_after, true);
    }

private:
    PlacedArtManager* m_manager = nullptr;
    ObjectId m_groupId = 0;
    PlacedArt m_before;
    PlacedArt m_after;
    bool m_modifiedBefore = false;
    QJsonObject m_metaBefore;
    QJsonObject m_metaAfter;
};

class PlacedArtClipCommand : public Command {
public:
    struct Change {
        ObjectId clipId = 0;
        std::vector<ClippingMaskObject::Element> before;
        std::vector<ClippingMaskObject::Element> after;
    };

    PlacedArtClipCommand(PlacedArtManager* manager, std::vector<Change> changes,
                         QVector<PlacedArt> beforeItems, QVector<PlacedArt> afterItems,
                         bool modifiedBefore, const QJsonObject& metaBefore,
                         const QJsonObject& metaAfter)
        : m_manager(manager), m_changes(std::move(changes)),
          m_beforeItems(std::move(beforeItems)), m_afterItems(std::move(afterItems)),
          m_modifiedBefore(modifiedBefore), m_metaBefore(metaBefore), m_metaAfter(metaAfter) {}

    // Declarado, não medido: nenhum undo de recorte foi capturado (ADR-023 D6).
    QString description() const override { return QStringLiteral("Clip Placed Art"); }

    void undo(Document& doc) const override { apply(doc, true); }
    void redo(Document& doc) const override { apply(doc, false); }

private:
    void apply(Document& doc, bool before) const {
        for (const Change& change : m_changes) {
            auto mask = std::dynamic_pointer_cast<ClippingMaskObject>(doc.object(change.clipId));
            if (!mask) continue;
            mask->elements() = before ? change.before : change.after;
        }
        doc.setMetadata(before ? m_metaBefore : m_metaAfter);
        doc.setModified(before ? m_modifiedBefore : true);
        if (m_manager) {
            for (const PlacedArt& item : (before ? m_beforeItems : m_afterItems)) {
                m_manager->setItemState(item);
            }
        }
    }

    PlacedArtManager* m_manager = nullptr;
    std::vector<Change> m_changes;
    QVector<PlacedArt> m_beforeItems;
    QVector<PlacedArt> m_afterItems;
    bool m_modifiedBefore = false;
    QJsonObject m_metaBefore;
    QJsonObject m_metaAfter;
};

// =============================================================== PlacedArtSpec
PlacedArtSpec PlacedArtSpec::defaults() {
    return PlacedArtSpec{}; // MediaBox + Linked + identidade (ADR-023 D3/D5)
}

bool PlacedArtSpec::operator==(const PlacedArtSpec& other) const {
    return sourcePath == other.sourcePath && pageIndex == other.pageIndex &&
           clipBox == other.clipBox && mode == other.mode && placement == other.placement;
}

// =================================================================== PlacedArt
QString PlacedArt::displayName() const {
    if (m_document) {
        if (auto obj = m_document->object(m_groupId)) return obj->name();
    }
    return m_name;
}

ObjectId PlacedArt::clippingObjectId() const {
    if (m_clipObjectId != 0) return m_clipObjectId;
    if (m_document) {
        if (auto group = m_document->object(m_groupId)) {
            const auto& clipIds = group->clipMaskIds();
            if (!clipIds.empty()) return clipIds.front();
        }
    }
    return 0;
}

PlacedArtTile PlacedArt::tile() const {
    PlacedArtTile out;
    out.displayName = displayName();
    out.pageNumber = m_pageIndex + 1;
    out.sizePt = m_sizePt;
    out.clipBox = m_clipBox;
    return out;
}

QPair<QString, QString> PlacedArt::dumpInfo() const {
    // GHIDRA-DocumentPlacedArt-0x180008090: par PlacedArt/embedded, que no
    // original não distingue link (F-023 R6.4).
    return qMakePair(QStringLiteral("PlacedArt"),
                     embedded() ? QStringLiteral("embedded") : QStringLiteral("linked"));
}

QJsonObject PlacedArt::toMetadata() const {
    QJsonObject o;
    o["groupId"] = static_cast<int>(m_groupId);
    o["name"] = displayName();
    o["sourcePath"] = m_sourcePath;
    o["page"] = m_pageIndex + 1; // 1-based, como no tile
    o["Cropping"] = placedArtClipBoxName(m_clipBox);
    o["embedded"] = embedded();
    o["LastModified"] = m_lastModified;
    o["clipObjectId"] = static_cast<int>(clippingObjectId());

    QJsonObject size;
    size["x"] = m_sizePt.x();
    size["y"] = m_sizePt.y();
    size["w"] = m_sizePt.width();
    size["h"] = m_sizePt.height();
    o["sizePt"] = size;
    return o;
}

std::optional<PlacedArt> PlacedArt::fromMetadata(const QJsonObject& json, const Document& doc,
                                                 QString* message) {
    if (message) message->clear();

    const ObjectId groupId = static_cast<ObjectId>(json.value("groupId").toInt(0));
    if (groupId == 0) return std::nullopt;

    auto group = doc.object(groupId);
    if (!group || group->type() != ObjectType::Group) return std::nullopt; // NotPlacedArt

    PlacedArt art;
    art.m_document = &doc;
    art.m_groupId = groupId;
    art.m_name = json.value("name").toString();
    if (art.m_name.isEmpty()) art.m_name = group->name();
    art.m_sourcePath = json.value("sourcePath").toString();

    const int page = json.value("page").toInt(1);
    art.m_pageIndex = page > 0 ? page - 1 : 0;

    if (json.contains("Cropping")) {
        const auto box = placedArtClipBoxFromName(json.value("Cropping").toString());
        if (!box) {
            // Exceção medida: "Unrecognized page box" (F-023 §Exceções).
            if (message) *message = QStringLiteral("Unrecognized page box");
            return std::nullopt;
        }
        art.m_clipBox = *box;
    }

    art.m_mode = json.value("embedded").toBool(false) ? PlacedArtMode::Embedded
                                                      : PlacedArtMode::Linked;
    art.m_clipObjectId = static_cast<ObjectId>(json.value("clipObjectId").toInt(0));
    if (art.m_clipObjectId == 0) {
        const auto& clipIds = group->clipMaskIds();
        if (!clipIds.empty()) art.m_clipObjectId = clipIds.front();
    }

    if (json.value("sizePt").isObject()) {
        art.m_sizePt = sizeFromJson(json.value("sizePt").toObject());
    } else if (auto clip = std::dynamic_pointer_cast<ClippingMaskObject>(
                   doc.object(art.clippingObjectId()))) {
        const QRectF bounds = clip->boundingBox();
        art.m_sizePt = QRectF(0.0, 0.0, bounds.width(), bounds.height());
    }

    art.m_lastModified = json.value("LastModified").toString();

    if (art.m_mode == PlacedArtMode::Embedded) art.m_sourcePath.clear();
    return art;
}

// ========================================================== PlacedArtManager
PlacedArtManager::PlacedArtManager(Document& document) : m_document(&document) {}

void PlacedArtManager::setUndoStack(UndoStack* stack) { m_undoStack = stack; }

PlacedArtResult PlacedArtManager::placeFile(PageId page, const PlacedArtSpec& spec) {
    PlacedArtResult result;

    // Pré-condições internas: nenhuma mutação sem página, camada e pilha.
    if (!m_document) {
        result.error = PlacedArtError::InvalidDocument;
        return result;
    }
    auto targetPage = m_document->page(page);
    if (!targetPage || targetPage->layers().empty()) {
        result.error = PlacedArtError::InvalidDocument;
        return result;
    }
    auto targetLayer = m_document->layer(targetPage->layers().back()); // InsertNewObjectOnTop
    if (!targetLayer) {
        result.error = PlacedArtError::InvalidDocument;
        return result;
    }
    if (!m_undoStack) {
        result.error = PlacedArtError::MissingUndoStack;
        return result;
    }

    // L8: o import do clone só entende PDF — antes de tocar o disco, o sufixo
    // decide (um caminho sem `.pdf` nunca é importável).
    const QFileInfo sourceInfo(spec.sourcePath);
    if (spec.sourcePath.isEmpty()) {
        result.error = PlacedArtError::FileNotFound;
        return result;
    }
    if (sourceInfo.suffix().compare(QStringLiteral("pdf"), Qt::CaseInsensitive) != 0) {
        result.error = PlacedArtError::UnsupportedFile;
        return result;
    }
    if (!sourceInfo.exists() || !sourceInfo.isFile()) {
        result.error = PlacedArtError::FileNotFound;
        return result;
    }
    if (!sourceInfo.isReadable()) {
        result.error = PlacedArtError::FileAccessDenied;
        return result;
    }

    PDF::PdfDocument pdf;
    if (!pdf.open(spec.sourcePath) || pdf.isEncrypted()) {
        result.error = PlacedArtError::FileInvalid;
        return result;
    }
    if (spec.pageIndex < 0 || spec.pageIndex >= pdf.pageCount()) {
        result.error = PlacedArtError::PageOutOfRange;
        return result;
    }

    // Import integral em um Document de rascunho (L9: sem filtro de página).
    Document scratch;
    const PdfImportResult imported = PdfImporter::import(pdf, scratch);
    if (!imported.ok) {
        result.error = PlacedArtError::FileInvalid;
        return result;
    }
    const auto& scratchOrder = scratch.pageOrder();
    if (spec.pageIndex >= static_cast<int>(scratchOrder.size())) {
        result.error = PlacedArtError::PageOutOfRange;
        return result;
    }
    auto scratchPage = scratch.page(scratchOrder[spec.pageIndex]);
    if (!scratchPage || scratchPage->layers().empty()) {
        result.error = PlacedArtError::FileInvalid;
        return result;
    }
    auto scratchLayer = scratch.layer(scratchPage->layers().back());
    if (!scratchLayer) {
        result.error = PlacedArtError::FileInvalid;
        return result;
    }

    const QJsonObject metaBefore = m_document->metadata();
    const bool modifiedBefore = m_document->modified();

    const QRectF clipRect = clipBoxRect(pdf.pageGeometry(spec.pageIndex), spec.clipBox);

    const QString displayName = spec.mode == PlacedArtMode::Embedded
                                    ? nextEmbeddedName()
                                    : sourceInfo.fileName();

    std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> created;
    auto record = [&](const std::shared_ptr<DocumentObject>& obj) {
        created.emplace_back(obj->id(), obj);
    };

    auto group = std::make_shared<GroupObject>();
    group->setName(displayName);
    group->setLayerId(targetLayer->id());
    // ADR-023 D3.4: transformação de colocação (identidade na v1; L5).
    group->setTransform(spec.placement);
    m_document->addObject(group);
    targetLayer->addObject(group->id());
    record(group);

    CloneContext ctx{*m_document, targetLayer, group->id(), {}, {}};
    for (ObjectId sourceId : scratchLayer->objects()) {
        const ObjectId newId = ensureCloned(scratch, sourceId, ctx, 0);
        if (newId) group->addChild(newId);
    }
    for (auto& entry : ctx.created) created.push_back(entry);

    auto clip = std::make_shared<ClippingMaskObject>();
    setRectGeometry(*clip, clipRect);
    clip->setLayerId(targetLayer->id());
    clip->setName(QStringLiteral("%1 Clip").arg(displayName));
    m_document->addObject(clip);
    targetLayer->addObject(clip->id());
    group->addClipMaskId(clip->id());
    group->addChild(clip->id());
    record(clip);

    // `CreateObjectsCommand` exige `layerPerObject` paralelo a `snapshots`
    // (posição a posição); as crianças clonadas entram por `ctx.created`.
    std::vector<std::pair<ObjectId, LayerId>> memberships;
    memberships.reserve(created.size());
    for (const auto& entry : created) memberships.emplace_back(entry.first, targetLayer->id());

    PlacedArt item;
    item.m_document = m_document;
    item.m_groupId = group->id();
    item.m_name = displayName;
    item.m_sourcePath = spec.mode == PlacedArtMode::Linked ? sourceInfo.absoluteFilePath()
                                                           : QString();
    item.m_pageIndex = spec.pageIndex;
    item.m_clipBox = spec.clipBox;
    item.m_mode = spec.mode;
    item.m_clipObjectId = clip->id();
    item.m_sizePt = QRectF(0.0, 0.0, clipRect.width(), clipRect.height());
    item.m_lastModified = spec.mode == PlacedArtMode::Linked
                              ? sourceInfo.lastModified().toString(Qt::ISODate)
                              : QString();

    pruneDetached();
    m_items.append(item);
    saveToMetadata();
    m_document->setModified(true);

    auto command = std::make_unique<PlacedArtCreateCommand>(
        std::move(created), std::move(memberships), this, item, modifiedBefore, metaBefore,
        m_document->metadata());
    m_undoStack->push(std::move(command));

    result.groupId = item.groupId();
    return result;
}

bool PlacedArtManager::unlink(ObjectId groupId) {
    if (!m_document || !m_undoStack) return false; // sem pilha não se muta o Document

    PlacedArt* art = find(groupId);
    if (!art) return false;                       // NotPlacedArt
    if (art->embedded()) return false;            // AlreadyEmbedded

    auto group = m_document->object(groupId);
    if (!group || group->type() != ObjectType::Group) return false;

    const PlacedArt before = *art;
    const QJsonObject metaBefore = m_document->metadata();
    const bool modifiedBefore = m_document->modified();

    const QString newName = nextEmbeddedName();
    group->setName(newName);
    art->m_name = newName;
    art->m_mode = PlacedArtMode::Embedded;
    art->m_sourcePath.clear();

    saveToMetadata();
    m_document->setModified(true);

    const PlacedArt after = *art;
    auto command = std::make_unique<PlacedArtUnlinkCommand>(
        this, groupId, before, after, modifiedBefore, metaBefore, m_document->metadata());
    m_undoStack->push(std::move(command));
    return true;
}

QVector<ObjectId> PlacedArtManager::setClippingPageBox(
    PageId page, PlacedArtClipBox box,
    const std::function<bool(const PlacedArt&)>& predicate) {
    QVector<ObjectId> affected;
    if (!m_document || !m_undoStack) return affected; // proibido mutar sem pilha
    if (!m_document->page(page)) return affected;

    const QJsonObject metaBefore = m_document->metadata();
    const bool modifiedBefore = m_document->modified();

    std::vector<PlacedArtClipCommand::Change> changes;
    QVector<PlacedArt> beforeItems;
    QVector<PlacedArt> afterItems;

    for (int i = 0; i < m_items.size(); ++i) {
        PlacedArt& item = m_items[i];
        if (pageOfItem(item) != page) continue;
        if (predicate && !predicate(item)) continue;
        // TODO(F-023): arte embutida não guarda a geometria das cinco boxes; só
        // a origem vinculada é re-medida (regeneração fora da v1, L10).
        if (item.m_sourcePath.isEmpty()) continue;

        PDF::PdfDocument pdf;
        if (!pdf.open(item.m_sourcePath) || pdf.isEncrypted()) continue; // sem geometria inventada
        if (item.m_pageIndex < 0 || item.m_pageIndex >= pdf.pageCount()) continue;

        auto mask = std::dynamic_pointer_cast<ClippingMaskObject>(
            m_document->object(item.clippingObjectId()));
        if (!mask) continue;

        const QRectF rect = clipBoxRect(pdf.pageGeometry(item.m_pageIndex), box);

        PlacedArtClipCommand::Change change;
        change.clipId = mask->id();
        change.before = mask->elements();
        setRectGeometry(*mask, rect);
        change.after = mask->elements();
        changes.push_back(std::move(change));

        beforeItems.append(item);
        item.m_clipBox = box;
        item.m_sizePt = QRectF(0.0, 0.0, rect.width(), rect.height());
        afterItems.append(item);
        affected.append(item.groupId());
    }

    if (changes.empty()) return affected;

    saveToMetadata();
    m_document->setModified(true);

    auto command = std::make_unique<PlacedArtClipCommand>(
        this, std::move(changes), beforeItems, afterItems, modifiedBefore, metaBefore,
        m_document->metadata());
    m_undoStack->push(std::move(command));
    return affected;
}

bool PlacedArtManager::setClippingPath(ObjectId groupId, const QRectF& rectPt) {
    if (!m_document || !m_undoStack) return false;
    PlacedArt* art = find(groupId);
    if (!art) return false;
    if (!rectPt.isValid() || rectPt.isEmpty()) return false; // recorte degenerado

    auto mask = std::dynamic_pointer_cast<ClippingMaskObject>(
        m_document->object(art->clippingObjectId()));
    if (!mask) return false;

    const QJsonObject metaBefore = m_document->metadata();
    const bool modifiedBefore = m_document->modified();

    PlacedArtClipCommand::Change change;
    change.clipId = mask->id();
    change.before = mask->elements();
    setRectGeometry(*mask, rectPt);
    change.after = mask->elements();

    std::vector<PlacedArtClipCommand::Change> changes;
    changes.push_back(std::move(change));

    QVector<PlacedArt> beforeItems;
    beforeItems.append(*art);
    const QRectF bounds = rectPt.normalized();
    art->m_sizePt = QRectF(0.0, 0.0, bounds.width(), bounds.height());
    QVector<PlacedArt> afterItems;
    afterItems.append(*art);

    saveToMetadata();
    m_document->setModified(true);

    auto command = std::make_unique<PlacedArtClipCommand>(
        this, std::move(changes), beforeItems, afterItems, modifiedBefore, metaBefore,
        m_document->metadata());
    m_undoStack->push(std::move(command));
    return true;
}

PlacedArtResult PlacedArtManager::update(ObjectId groupId) {
    // TODO(F-023): `Update` ficou habilitado no CAP mas nunca foi aberto
    // (F-023 R5, Em aberto 2). Nenhum comportamento é inventado.
    PlacedArtResult result;
    if (!m_document) {
        result.error = PlacedArtError::InvalidDocument;
        return result;
    }
    if (!find(groupId)) {
        result.error = PlacedArtError::NotPlacedArt;
        return result;
    }
    result.error = PlacedArtError::Unsupported;
    return result;
}

PlacedArtResult PlacedArtManager::replace(ObjectId groupId, const QString& /*sourcePath*/) {
    // TODO(F-023): `Replace...` ficou habilitado no CAP mas nunca foi aberto
    // (F-023 R5, Em aberto 2). Também sem detecção de link quebrado (Em aberto 3).
    PlacedArtResult result;
    if (!m_document) {
        result.error = PlacedArtError::InvalidDocument;
        return result;
    }
    if (!find(groupId)) {
        result.error = PlacedArtError::NotPlacedArt;
        return result;
    }
    result.error = PlacedArtError::Unsupported;
    return result;
}

PlacedArt* PlacedArtManager::find(ObjectId groupId) {
    for (auto& item : m_items) {
        if (item.groupId() != groupId) continue;
        if (!m_document) return nullptr;
        auto obj = m_document->object(groupId);
        if (!obj || obj->type() != ObjectType::Group) return nullptr; // órfão descartado
        return &item;
    }
    return nullptr;
}

PlacedArtTile PlacedArtManager::tile(ObjectId groupId) const {
    for (const auto& item : m_items) {
        if (item.groupId() == groupId) return item.tile();
    }
    return PlacedArtTile{};
}

bool PlacedArtManager::loadFromMetadata() {
    m_items.clear();
    if (!m_document) return false;

    const QJsonObject meta = m_document->metadata();
    // TODO(F-023): o dicionário PDF+ `Private`/`Esko_PlacedArt` não é lido nem
    // escrito (F-023 R6, Em aberto 9); a persistência do clone é esta metadata.
    if (!meta.contains(QStringLiteral("PlacedArt"))) {
        return true; // documento sem a chave carrega com zero objetos
    }
    const QJsonValue value = meta.value(QStringLiteral("PlacedArt"));
    if (!value.isObject()) return false;

    const QJsonArray items = value.toObject().value(QStringLiteral("items")).toArray();
    for (const auto& entry : items) {
        auto item = PlacedArt::fromMetadata(entry.toObject(), *m_document);
        if (item) m_items.append(*item); // malformado/órfão é descartado
    }
    return true;
}

bool PlacedArtManager::saveToMetadata() const {
    if (!m_document) return false;
    QJsonObject meta = m_document->metadata();
    QJsonObject placedArt = meta.value(QStringLiteral("PlacedArt")).toObject();
    QJsonArray items;
    for (const auto& item : m_items) items.append(item.toMetadata());
    placedArt["version"] = placedArt.value("version").toInt(1);
    placedArt["items"] = items;
    meta["PlacedArt"] = placedArt;
    m_document->setMetadata(meta);
    return true;
}

// ================================================================ internals
void PlacedArtManager::onPlacedArtRestored(ObjectId groupId, const PlacedArt& item, bool present) {
    if (!present) {
        for (int i = m_items.size() - 1; i >= 0; --i) {
            if (m_items[i].groupId() == groupId) m_items.remove(i);
        }
        return;
    }
    for (auto& existing : m_items) {
        if (existing.groupId() == groupId) {
            existing = item;
            return;
        }
    }
    m_items.append(item);
}

void PlacedArtManager::setItemState(const PlacedArt& item) {
    for (auto& existing : m_items) {
        if (existing.groupId() == item.groupId()) {
            existing = item;
            return;
        }
    }
}

QString PlacedArtManager::nextEmbeddedName() const {
    const QString prefix = QStringLiteral("Embedded Placed Art ");
    int next = 1;
    for (const auto& item : m_items) {
        const QString name = item.displayName();
        if (!name.startsWith(prefix)) continue;
        bool ok = false;
        const int number = name.mid(prefix.size()).toInt(&ok);
        if (ok && number >= next) next = number + 1;
    }
    return prefix + QString::number(next);
}

PageId PlacedArtManager::pageOfItem(const PlacedArt& item) const {
    if (!m_document) return 0;
    auto group = m_document->object(item.groupId());
    if (!group) return 0;
    const LayerId layerId = group->layerId();
    for (PageId pid : m_document->pageOrder()) {
        auto page = m_document->page(pid);
        if (!page) continue;
        for (LayerId lid : page->layers()) {
            if (lid == layerId) return pid;
        }
    }
    return 0;
}

void PlacedArtManager::pruneDetached() {
    if (!m_document) {
        m_items.clear();
        return;
    }
    QVector<PlacedArt> kept;
    kept.reserve(m_items.size());
    for (const auto& item : m_items) {
        auto group = m_document->object(item.groupId());
        if (group && group->type() == ObjectType::Group) kept.append(item);
    }
    m_items = kept;
}

// ============================================================== free helpers
QString placedArtClipBoxName(PlacedArtClipBox box) {
    switch (box) {
        case PlacedArtClipBox::MediaBox: return QStringLiteral("MediaBox");
        case PlacedArtClipBox::CropBox:  return QStringLiteral("CropBox");
        case PlacedArtClipBox::BleedBox: return QStringLiteral("BleedBox");
        case PlacedArtClipBox::TrimBox:  return QStringLiteral("TrimBox");
        case PlacedArtClipBox::ArtBox:   return QStringLiteral("ArtBox");
    }
    return QStringLiteral("MediaBox");
}

std::optional<PlacedArtClipBox> placedArtClipBoxFromName(const QString& name) {
    if (name == QStringLiteral("MediaBox")) return PlacedArtClipBox::MediaBox;
    if (name == QStringLiteral("CropBox")) return PlacedArtClipBox::CropBox;
    if (name == QStringLiteral("BleedBox")) return PlacedArtClipBox::BleedBox;
    if (name == QStringLiteral("TrimBox")) return PlacedArtClipBox::TrimBox;
    if (name == QStringLiteral("ArtBox")) return PlacedArtClipBox::ArtBox;
    return std::nullopt;
}

} // namespace ArtPlus
