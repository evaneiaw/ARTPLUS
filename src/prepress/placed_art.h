#pragma once

// F-023 — Placed Art (`File > Place File...`).
// ADR-023-placed-art.md (D1–D9). Backend da colocação de uma página de um
// arquivo externo como objeto de documento. A v1 cobre:
//   - modelo `PlacedArt` (arquivo de origem, página 1-based na exibição,
//     page box de recorte, link × embutido, LastModified e dimensão da box);
//   - colocação de UMA página de PDF (`placeFile`): importa a página via
//     `src/pdf`, materializa o conteúdo como filhos de um `GroupObject` filho
//     da camada de topo e instala um `ClippingMaskObject` com o retângulo da
//     page box escolhida (default medido: MediaBox);
//   - `unlink`: converte o link em `Embedded Placed Art N`;
//   - undo por ação: `Place PDF files` e `Unlink Placed Art` (literais medidos);
//   - identidade semântica em `metadata.PlacedArt` (campos `Cropping`,
//     `embedded` e `LastModified`, medidos na triagem REA).
// Fora da v1 (ADR-023 D1/L4) e com falha honesta: `Update`, `Replace...`,
// detecção de link quebrado e o dicionário PDF+ `Esko_PlacedArt`.
//
// Sem `ObjectType` novo (ADR-023 D3): o objeto é um `GroupObject` raiz e a
// identidade "isto é arte colocada" vive na metadata do documento.
//
// Evidência: GHIDRA-DocumentPlacedArt-0x18000F390 (PlaceDocument, fábrica
// única), -0x180004E50 (ctor; deriva de ArtDoc::Group), -0x18000E390
// (SetClippingPageBox → IDs afetados), -0x18000E280 (SetClippingCompound),
// -0x180008090 (DumpInfo = PlacedArt/embedded), -0x180008100
// (GetClippingObject), -0x180008140 (GetClippingPageBox),
// CAP-20261201-11 (Place File, Options for placing file, tile, Unlink, undo).

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QJsonObject>
#include <QPair>
#include <QRectF>
#include <QString>
#include <QTransform>
#include <QVector>

#include <functional>
#include <optional>
#include <vector>

namespace ArtPlus {

// Nomes de page box medidos no binário (triagem REA §5; F-023 R2.3).
enum class PlacedArtClipBox { MediaBox, CropBox, BleedBox, TrimBox, ArtBox };

// "Keep link to external file": desmarcado = Embedded, marcado = Linked.
// A v1 fixa Linked como default da API (ADR-023 D3: único estado observado do
// objeto criado no CAP), mantendo Embedded disponível na API.
enum class PlacedArtMode { Embedded, Linked };

// Erro fechado. Só casos com evidência ou pré-condição interna do ArtPlus
// (ADR-023 D4, L11). `message` só recebe literal medido.
enum class PlacedArtError {
    None,
    FileNotFound,        // origem inexistente
    FileAccessDenied,    // sem permissão de leitura
    FileInvalid,         // PDF inválido/criptografado (PdfDocument::isEncrypted)
    UnsupportedFile,     // extensão não-PDF: o import do clone não cobre (L8)
    PageOutOfRange,      // pageIndex fora de [0, pageCount)
    UnrecognizedPageBox, // nome de box fora das 5 medidas -> "Unrecognized page box"
    InvalidDocument,     // sem página ou sem camada de destino
    AlreadyEmbedded,     // unlink sobre objeto já embutido
    NotPlacedArt,        // groupId não é arte colocada
    MissingUndoStack,    // sem pilha não se muta o Document (ADR-023 D6)
    // Adição declarada ao contrato de D4 (não existia no enum original): falha
    // honesta para as operações fora da v1 (Update/Replace/link quebrado e o
    // payload PDF+ `Esko_PlacedArt`). Não é erro do original; é pré-condição
    // interna do ArtPlus, mesma classe de MissingUndoStack. Ver TODO(F-023).
    Unsupported
};

struct PlacedArtSpec {
    QString sourcePath;                    // caminho absoluto da origem
    int pageIndex = 0;                     // 0-based; o tile mostra "p. <pageIndex+1>"
    PlacedArtClipBox clipBox = PlacedArtClipBox::MediaBox; // default medido
    PlacedArtMode mode = PlacedArtMode::Linked;            // ADR-023 D3 (divergência declarada)
    QTransform placement;                  // identidade na v1 (ADR-023 L5)

    static PlacedArtSpec defaults();
    bool operator==(const PlacedArtSpec& other) const;
    bool operator!=(const PlacedArtSpec& other) const { return !(*this == other); }
};

// Dados do tile do painel (não é widget): permite testar a apresentação sem GUI.
// A borda formata `sizePt` em mm (72/25,4), como o CAP mediu `210,00 × 297,00 mm`.
struct PlacedArtTile {
    QString displayName;      // "test_vector.pdf" | "Embedded Placed Art 1"
    int pageNumber = 1;       // 1-based, como exibido ("p. N")
    QRectF sizePt;            // dimensão da box de recorte, em pt do documento
    PlacedArtClipBox clipBox = PlacedArtClipBox::MediaBox;
};

struct PlacedArtResult {
    ObjectId groupId = 0;     // 0 = nada criado
    PlacedArtError error = PlacedArtError::None;
    QString message;          // só literal medido: "Unrecognized page box"
    bool ok() const { return groupId != 0 && error == PlacedArtError::None; }
};

class PlacedArt {
public:
    PlacedArt() = default;

    ObjectId groupId() const { return m_groupId; }
    QString displayName() const;              // nome atual do grupo
    QString sourcePath() const { return m_sourcePath; } // vazio quando embutido
    int pageIndex() const { return m_pageIndex; }
    PlacedArtClipBox clipBox() const { return m_clipBox; }
    PlacedArtMode mode() const { return m_mode; }
    bool embedded() const { return m_mode == PlacedArtMode::Embedded; }
    ObjectId clippingObjectId() const;        // filho de recorte; 0 se ausente
    QRectF sizePt() const { return m_sizePt; } // dimensão da box (pt)
    QString lastModified() const { return m_lastModified; } // ISO-8601; vazio se indisponível
    PlacedArtTile tile() const;
    QPair<QString, QString> dumpInfo() const; // {"PlacedArt", "embedded"|"linked"}

    QJsonObject toMetadata() const;
    static std::optional<PlacedArt> fromMetadata(const QJsonObject& json, const Document& doc,
                                                 QString* message = nullptr);

private:
    friend class PlacedArtManager;
    friend class PlacedArtCreateCommand;
    friend class PlacedArtUnlinkCommand;

    const Document* m_document = nullptr; // para ler o nome atual do grupo
    ObjectId m_groupId = 0;
    QString m_name;                       // snapshot do nome (fallback sem Document)
    QString m_sourcePath;
    int m_pageIndex = 0;
    PlacedArtClipBox m_clipBox = PlacedArtClipBox::MediaBox;
    PlacedArtMode m_mode = PlacedArtMode::Linked;
    ObjectId m_clipObjectId = 0;
    QRectF m_sizePt;
    QString m_lastModified;
};

class PlacedArtManager {
public:
    explicit PlacedArtManager(Document& document);
    void setUndoStack(UndoStack* stack);

    // Coloca UMA página de `spec.sourcePath` na página `page`: abre o PDF,
    // importa em um Document de rascunho, clona os objetos da página para um
    // GroupObject na camada de topo e instala o recorte da page box.
    PlacedArtResult placeFile(PageId page, const PlacedArtSpec& spec);

    // Embute: mode=Embedded, nome "Embedded Placed Art N", sourcePath limpo;
    // 1 entrada de undo (`Unlink Placed Art`).
    bool unlink(ObjectId groupId);

    // Equivalente de SetClippingPageBox(Content&, predicate, PageBox): percorre a
    // página, aplica a box aos PlacedArt que satisfazem o predicado e devolve os
    // IDs afetados. Só arte vinculada com origem legível é re-medida — o conteúdo
    // embutido não guarda a geometria das cinco boxes (TODO(F-023)).
    QVector<ObjectId> setClippingPageBox(
        PageId page, PlacedArtClipBox box,
        const std::function<bool(const PlacedArt&)>& predicate = {});

    // Equivalente de SetClippingCompound(PlacedArt&, Compound): troca só o
    // contorno de recorte. `rectPt` está no espaço local do grupo (o mesmo dos
    // filhos importados).
    bool setClippingPath(ObjectId groupId, const QRectF& rectPt);

    // Fora da v1 (ADR-023 D1/L4): `Update` e `Replace...` nunca foram abertos no
    // CAP. Falham honestamente com Unsupported e NÃO tocam o documento.
    PlacedArtResult update(ObjectId groupId);
    PlacedArtResult replace(ObjectId groupId, const QString& sourcePath);

    PlacedArt* find(ObjectId groupId);
    const QVector<PlacedArt>& placedArts() const { return m_items; }
    PlacedArtTile tile(ObjectId groupId) const;

    bool loadFromMetadata();     // ausente => zero objetos
    bool saveToMetadata() const;

private:
    friend class PlacedArtCreateCommand;
    friend class PlacedArtUnlinkCommand;
    friend class PlacedArtClipCommand;

    // Fim de undo/redo: mantém `m_items` coerente com o documento (mesmo padrão
    // de CutMarkManager::onMarkRestored).
    void onPlacedArtRestored(ObjectId groupId, const PlacedArt& item, bool present);
    void setItemState(const PlacedArt& item); // restaura box/dimensão após undo

    QString nextEmbeddedName() const;
    PageId pageOfItem(const PlacedArt& item) const;
    void pruneDetached();

    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<PlacedArt> m_items;
};

QString placedArtClipBoxName(PlacedArtClipBox box);                    // "MediaBox"...
std::optional<PlacedArtClipBox> placedArtClipBoxFromName(const QString& name);

} // namespace ArtPlus
