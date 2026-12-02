# -*- coding: utf-8 -*-
'''Gera a evidencia Ghidra de F-021 (DocumentWarp.dll v24.03.10017).
Fonte: projeto Ghidra DocumentWarp_v240 (import 2026-12-01) e export
tools/ghidra_analysis/DocumentWarp_v240/{functions.csv,decompiled,decompiled_core,decompiled_targets}
'''
import os

OUT = r"H:\Desktop\ArtPlus\rag\evidence\F-021\ghidra"
SHA = "8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3"
MOD = "DocumentWarp.dll"

FUNCS = []

def add(addr, name, conf, xrefs, strs, sig, body):
    FUNCS.append(dict(addr=addr, name=name, conf=conf, xrefs=xrefs, strings=strs,
                      sig=sig, body=body))

add("0x18006D960", "DocumentWarp::WarpObjects", "alta",
    ["0x18006D960 (externo: chamado pelo modulo/acao de warp; sem caller resolvido no DLL)",
     "0x18006F1E0 WarpedArt", "0x18006B1F0 leitura de parametros de warp",
     "0x180073760 FUN_ (preparo do warp)", "0x180074780 FUN_ (finalizacao do warp)"],
    ["WarpObjects"],
    "WarpActionResult __cdecl DocumentWarp::WarpObjects(ArtDoc::Content&, "
    "std::function<bool(std::shared_ptr<ArtDoc::LayerProperties> const&)> const&, bool, "
    "std::function<bool(ArtDoc::ContentObject const&)>, DocumentWarp::GridObject const&, "
    "DocumentWarp::WarpOptions const&)",
    '''Fluxo observado (pseudocodigo resumido, nomes de locais originais omitidos):

  Document::GetDocument(Content)                          // documento alvo
  DocumentEdit::LayerVisitor(local_308, param_3, param_4) // selecao de camadas/objetos
  FUN_18006b1f0(&local_240, ...)    // carrega WarpOptions/parametros (sample/epsilon/threads)
  FUN_18006cc80(local_790, param_2, &local_838)  // coleta objetos a deformar
  FUN_18006cb70(&local_820, local_790)           // monta o conjunto de objetos
  FUN_18006ab40(&local_7b0, param_6, &local_820, ..., (double)param_7[2], Content, flag)
                                                 // monta o warp (grid de destino + transformacao)
  FUN_180056a70(local_228, ...)                  // aplica warp nos objetos (CloneStrategy)
  FUN_180073760(local_518, &local_7b0, &local_738) // gera WarpGrid resultante
  local_7b8 = FUN_18008dd7c(0x3d0);              // aloca WarpedArt (0x3D0 bytes)
  DocumentWarp::WarpedArt::ctor(...)             // cria grupo WarpedArt
  FUN_180074780(local_518)                       // finaliza/limpa estado do warp
  ...
  DocumentEdit::ExtractObjectFromParent / InsertObjectOnTop / Group::AddOnTop
  return WarpActionResult

Leitura: o warp e aplicado como acao de documento (ContentAction/ActionList::DoAction
aparece em SetWarpGrid e nas rotinas chamadas), com o resultado agrupado em um
objeto WarpedArt (id de grupo 0x1FE) sobre a camada de warp.''')
add("0x18006C780", "DocumentWarp::ReleaseWarpedArt", "alta",
    ["0x180068D00 FUN_ (enumera WarpedArt)", "0x1800691F0 FUN_ (visitor de camadas)",
     "0x180054C40 FUN_ (camada de warp)"],
    [],
    "std::vector<ArtDoc::ContentObject*> __cdecl DocumentWarp::ReleaseWarpedArt("
    "ArtDoc::Content&, std::function<bool(ArtDoc::ContentObject const&)>)",
    '''Objetivo inferido (nome exportado no RTTI/simbolo): desfaz o agrupamento do warp,
devolvendo os objetos originais a arvore do documento.

  FUN_180068d00(...)                 // coleta objetos WarpedArt do Content
  FUN_1800691f0(...)                 // visita camadas/candidatos
  ArtDoc::Group::Group(pGVar10, 0x1ff)   // grupo auxiliar (tipo 0x1FF)
  DocumentEdit::ExtractObjectFromParent(...)
  DocumentEdit::InsertObjectOnTop(psVar12, grupo, true)
  DocumentEdit::Delete(pCVar4)       // remove o WarpedArt esvaziado
  return vector<ContentObject*>

O par Group(0x1FE) em WarpedArt ctor e Group(0x1FF) aqui indica dois tipos internos de
grupo: o container warp e o container temporario de release.''')
add("0x18006F1E0", "DocumentWarp::WarpedArt::WarpedArt(shared_ptr<GridInfo const>, "
    "TransformationBase<Milli>, WarpInfo const&)", "alta",
    ["0x18006D960 WarpObjects", "0x180064880 FUN_ (WarpedArtReader)"],
    ["Esko_WarpedArt", "WarpedArt"],
    "DocumentWarp::WarpedArt::WarpedArt(std::shared_ptr<DocumentWarp::GridInfo const>, "
    "YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem> const&, "
    "DocumentWarp::WarpInfo const&) __ptr64",
    '''  ArtDoc::Group::Group((Group *)this, 0x1fe);   // tipo de grupo do WarpedArt
  ... armazena shared_ptr<GridInfo>, TransformationBase e WarpInfo
  vtable(s): ListItem<ArtDoc::ContentObject> + Visitable

Estrutura: o objeto deformado e um Group (0x1FE) que carrega (a) o GridInfo com a
grade usada, (b) a transformacao aplicada (TransformationBase<Milli>) e (c) WarpInfo
(parametros do warp). E esse par GridInfo+transformacao que a serializacao Esko_WarpedArt
grava.''')
add("0x1800657D0", "DocumentWarp::RegenerateGridObject", "alta",
    ["0x180042A00 GetGridInfo", "0x180029AB0 FUN_ (filtro de import profile)",
     "0x18002B890 FUN_ (le import profile)", "0x1800532B0 ValidateImportProfile"],
    [],
    "void __cdecl DocumentWarp::RegenerateGridObject(DocumentWarp::GridObject&)",
    '''  GridObject::GetGridInfo(param_1)                 // grade atual do GridObject
  FUN_180029ab0(&local_1c8)                        // captura ImportProfile do documento
  FUN_18002b890(&local_1c8, ..., &str, ...)        // configura/valida profile
  ValidateImportProfile(...)
  DocumentEdit::Delete(pCVar6)                     // apaga conteudo derivado antigo
  DocumentEdit::InsertNewObjectOnTop(pCVar6, (Group*)param_1, false)
  DocumentEdit::SetSeparationInfo(documento, ...)  // reaplica separacoes

Reconstroi a representacao visual/hospedeira do GridObject depois de mudar a grade.''')
add("0x180029B70", "DocumentWarp::CreateGridObjectFromWarpGrid", "alta",
    ["0x18003ECD0 GridInfoFactory", "0x18003EE90 Get", "0x180039850 GetBoundaryCompound",
     "0x180029AB0 FUN_", "0x18002B890 FUN_", "0x1800532B0 ValidateImportProfile"],
    ["Esko_WarpGrid"],
    "ArtDoc::ContentObject* __cdecl DocumentWarp::CreateGridObjectFromWarpGrid("
    "ArtDoc::Content&, std::shared_ptr<DocumentWarp::WarpGrid const> const&, "
    "std::basic_string<char> const&, std::optional<YAGL::TransformationBase<Milli>>)",
    '''  FUN_180029ab0(&local_3c8) / FUN_18002b890(...) / ValidateImportProfile(...)
  GridInfoFactory(...)   + GridInfoFactory::Get()      // GridInfo a partir do WarpGrid
  FUN_180029fd0(local_178, param_1, 3)                 // cria GridObject (tipo 3)
  GetBoundaryCompound(...)                             // contorno da grade
  ArtDoc::Transformable::SetTransformation(local_3b0, pTVar14, 0)
  DocumentEdit::SetSeparationInfo(documento, ...)

Cria o objeto de grade (GridObject) a partir de um WarpGrid + nome + transformacao opcional.''')
add("0x18005EAD0", "DocumentWarp::PlaceGrid", "alta",
    ["0x180028960 CreateGridFromFile", "0x18003BB30 GridFactory", "0x18003BED0 WarpGridFactory",
     "0x18003E4B0 Smooth", "0x18003DB30 SetDestination", "0x18003F0B0 SetUri"],
    ["Artpro Warp File V1.0"],
    "ArtDoc::ContentObject* __cdecl DocumentWarp::PlaceGrid(ArtDoc::Content&, "
    "boost::filesystem::path const&, std::basic_string<char> const&, "
    "std::optional<YAGL::Anchor>, YAGL::TransformationBase<Milli> const&)",
    '''  CreateGridFromFile(path)        // carrega WarpGrid do arquivo .warp/.grid
  GridFactory(...) / WarpGridFactory(...)
  Smooth(...)                     // suavizacao da grade importada
  SetDestination(...) / SetUri(...) // destino e URI de origem da grade
  DocumentEdit::SetSeparationInfo(documento, ...)
  ArtDoc::Transformable::SetTransformation(this, transformacao)
  return ContentObject

Fluxo de "colocar grade" (menu de warp): arquivo -> WarpGrid -> GridObject posicionado
com anchor + transformacao.''')
add("0x180028960", "DocumentWarp::CreateGridFromFile", "media",
    ["0x18005EAD0 PlaceGrid"],
    ["Artpro Warp File V1.0"],
    "std::shared_ptr<DocumentWarp::WarpGrid const> __cdecl "
    "DocumentWarp::CreateGridFromFile(boost::filesystem::path const&)",
    '''  FUN_18000e0c0(...)   // abre/valida o arquivo
  FUN_18000c2f0(...)   // le o conteudo (formato Artpro Warp File V1.0)
  FUN_180030880(...)   // converte em WarpGrid/GridNode
  return shared_ptr<WarpGrid const>

Confianca media: a leitura do arquivo esta delegada a tres rotinas cujo contrato nao foi
decompilado em detalhe nesta passada; o literal "Artpro Warp File V1.0" (0x18009C818)
delimita o formato esperado.''')
add("0x18003A8F0", "DocumentWarp::SetWarpGrid", "alta",
    ["0x180042A00 GetGridInfo", "0x18003F020 GetWarpGrid", "0x180039980 GetDestination",
     "0x180039850 GetBoundaryCompound", "0x18003A500 FUN_", "0x180039DD0 FUN_"],
    [],
    "void __cdecl DocumentWarp::SetWarpGrid(ArtDoc::Content&, "
    "std::function<bool(DocumentWarp::GridObject const&)> const&, "
    "std::shared_ptr<DocumentWarp::WarpGrid const> const&)",
    '''  ArtDoc::SimpleVisitor<GridObject> + Content::Accept(...)  // varre GridObjects
  para cada GridObject:
    FUN_18003a500(local_150, this, param_3)     // calcula novo GridInfo
    ContentAction::ctor(...) + ActionList::DoAction(...)   // aplica via undo/acao
    GridObject::GetGridInfo(this) -> GridInfo::GetWarpGrid
    Grid::GetBoundaryCompound(...) -> FUN_18003ae70(...)   // atualiza contorno origem
    WarpGrid::GetDestination -> Grid::GetBoundaryCompound -> FUN_18003ae70(...) // destino

Troca a grade de todos os GridObjects filtrados, atualizando contornos de origem e
destino dentro de uma ContentAction (portanto reversivel por undo).''')
add("0x1800219A0", "DocumentWarp::GetWarpGridFromParameters (impl. "
    "ComplexConicalLabelParameters)", "alta",
    ["0x180029A20 GetWarpGridFromParameters (wrapper variant)"],
    ["CreateCompoundsForCreateWarpGrid", "DistanceBetweenSamplePoints", "FitGridOnOriginalPaths",
     "GridInfoResources"],
    "std::variant<DocumentWarp::ComplexConicalWarpGridProperties, "
    "DocumentWarp::CreateGridErrorType> (impl.) __cdecl(ComplexConicalLabelParameters const&, "
    "ComplexConicalLabelDebugProperties&)",
    '''Rotulo de estagio (instrumentacao de desempenho) presente na funcao:
  s_CreateCompoundsForCreateWarpGrid_18009d448  -> FUN_18001cfb0(local_3d0, &local_380)
  s_DistanceBetweenSamplePoints_18009d470       -> usado no calculo de passo da grade
  s_FitGridOnOriginalPaths (0x18009D4C0)        -> FUN_180009500(&local_2e0, "FitGridOnOriginalPaths", 0x16)

Chamadas de dominio observadas (via xrefs): YAGL::GetSubpaths, YAGL::Segment,
YAGL::GetBeginPoint/GetEndPoint, YAGL::GetDistance, YAGL::IsClosed,
YAGL::CompoundFactory, YAGL::CreateCompoundFromSubpath, YAGL::append_v3, YAGL::convert,
Grid::GetRowCount/GetColumnCount/GetGridNodeAt, Grid::GetDestination, ceil().

Leitura: e o gerador de grade para rotulos conicos complexos. A grade e amostrada ao longo
dos paths originais (DistanceBetweenSamplePoints), ajustada aos paths
(FitGridOnOriginalPaths) e cada celula vira um GridNode; os compostos de destino sao
criados por CreateCompoundFromSubpath. Retorna variant<ComplexConicalWarpGridProperties,
CreateGridErrorType>, ou seja, ou as propriedades da grade gerada ou um codigo de erro.''')
add("0x180029A20", "DocumentWarp::GetWarpGridFromParameters(ComplexConicalLabelParameters const&, "
    "ComplexConicalLabelDebugProperties&)", "alta",
    ["0x1800219A0 FUN_ (implementacao)"],
    ["DocumentWarp::GridInfoResources"],
    "std::variant<DocumentWarp::ComplexConicalWarpGridProperties, "
    "DocumentWarp::CreateGridErrorType> __cdecl "
    "DocumentWarp::GetWarpGridFromParameters(DocumentWarp::ComplexConicalLabelParameters const&, "
    "DocumentWarp::ComplexConicalLabelDebugProperties&)",
    '''  FUN_1800219a0((undefined8 *)param_1, param_2, in_R8);
  return param_1;      // retorno por valor oculto (RVO): param_1 e o destination do variant

Wrapper fino: toda a construcao da grade complexa conica esta em 0x1800219A0.''')
add("0x180029A40", "DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&)", "alta",
    ["0x180028AE0 FUN_ (implementacao)"],
    [],
    "std::variant<std::shared_ptr<DocumentWarp::WarpGrid const>, "
    "DocumentWarp::CreateGridErrorType> __cdecl "
    "DocumentWarp::GetWarpGridFromParameters(DocumentWarp::ConicalLabelParameters const&)",
    '''  FUN_180028ae0((undefined8 *)param_1, in_RDX);
  return param_1;

Variante para rotulo conico simples: devolve shared_ptr<WarpGrid> ou erro, em vez das
propriedades da grade.''')
add("0x18006B1F0", "DocumentWarp::(leitura de WarpOptions/parametros de warp, nome nao "
    "recuperado)", "media",
    ["0x18006D960 WarpObjects"],
    ["WarpObjects", "WarpSampleDistance", "WarpEpsilonDistance", "MinimumImageResolution",
     "CreateCompoundFromWarpGrid", "ExecuteInMultipleThreads"],
    "void* __cdecl FUN_18006b1f0(void* out_params, void* in_defaults)  [nome nao recuperado]",
    '''Defaults gravados antes de ler as chaves:
  out[0x08] = 0x3F50624DD2F1A9FC   // double 1e-3
  out[0x18] = 0x4072C00000000000   // double 300.0
  out[0x20] = 2                    // contagem (threads/etapas)
  out[0x28] = 0x4072C00000000000   // double 300.0
  out[0x30..0x31] = bits booleanos; out[0x33] = 0

Chaves lidas (std::map<string, variant> a partir de %APPDATA%,
ExtraBoostFilesystem::UserApplicationDataDirectory):
  "WarpObjects"                -> out[0x00]
  "WarpEpsilonDistance"        -> out[0x08]
  "WarpSampleDistance"         -> out[0x10]
  "MinimumImageResolution"     -> out[0x28]
  "CreateCompoundFromWarpGrid" -> out[0x30]  (bool)
  "ExecuteInMultipleThreads"   -> out[0x31]  (bool)

Numeros de F-021: WarpEpsilonDistance default 1e-3 (unidade do sistema: mm),
MinimumImageResolution default 300 (dpi). Confianca media porque a associacao
chave->offset vem da ordem das chamadas FUN_180068b10, nao de tipos recuperados.''')
add("0x180038C50", "DocumentWarp::Grid::Grid(Grid::Key)", "alta",
    ["0x18003BB30 GridFactory", "0x18003BCD0 GridFactory"],
    [],
    "DocumentWarp::Grid::Grid(DocumentWarp::Grid::Key) __ptr64",
    '''  zeracao total (0x00..0x68).
Layout usado por GetGridNodeAt (0x180039990):
  Grid+0x00 : (tag/chave)
  Grid+0x08 : largura de linha em nos (row stride)
  Grid+0x10 : ponteiro para o vetor de GridNode (0xC0 bytes por no)
  Grid+0x18 : fim do vetor
  Grid+0x28 : dois bytes (flags)
  Grid+0x30..0x68 : shared_ptr de contorno/destino (BoundaryCompound)
Zeragem: 0x00,0x08,0x10,0x18,0x20,0x28(word),0x30..0x68.

Indexacao confirmada em 0x180039990:
  return *(Grid+0x10) + (row * *(Grid+0x08) + col) * 0xC0''')
add("0x18000B1E0", "DocumentWarp::GridNode::GridNode(GridNode const&) / (GridNode&&)", "alta",
    ["0x180038CA0 GridNode(PointBase<Milli>)",
     "chamadores: InsertColumn, Smooth, GridFactory, 0x18003B1D0, 0x18000C000, 0x180012345*"],
    [],
    "DocumentWarp::GridNode::GridNode(struct DocumentWarp::GridNode const&) __ptr64",
    '''Tamanho do no = 0xC0. Campos copiados:
  +0x00 : PointBase<Milli>      (24 bytes: x,y,? ) - ponto de origem
  +0x20 : optional Point        ( usado quando byte +0x40 == 1 )
  +0x48 : optional Point        ( flag em +0x68 )
  +0x70 : optional Point        ( flag em +0x90 )
  +0x98 : optional Point        ( flag em +0xB8 )

Cada no guarda 1 ponto obrigatorio + 4 pontos opcionais. Estrutura compativel com
grade de warp: ponto original e pontos de destino por estagio/derivada.''')
add("0x180062450", "DocumentWarp::GridInfoResources (lookup de propriedade do documento)", "media",
    ["0x180061C90 FUN_", "0x180061820 FUN_"],
    ["DocumentWarp::GridInfoResources"],
    "longlong* __cdecl FUN_180062450(ArtDoc::Document* param_1)  [nome inferido pelo literal]",
    '''  ArtDoc::Document::GetProperties(documento)            // mapa de propriedades
  procura chave de 0x1F caracteres == "DocumentWarp::GridInfoResources" (memcmp 0x1F)
  ao achar: devolve o valor (variant) e compara type_info (__std_type_info_compare)
  senao: caminho LAB_18006250e (valor nulo)

Confianca media: o literal e inequivoco, mas a funcao e um getter generico de propriedade
do documento; nao foi provado qual recurso (grade embutida no documento) ele carrega.''')
add("0x18005F620", "WarpGridWriter::GetTagName (slot +0x08 da vftable 0x1800A1B48)", "media",
    ["vftable WarpGridWriter @ 0x1800A1B48", "0x18005F630 FUN_ (registro do writer em WarpModule)"],
    ["Esko_WarpGrid"],
    "void __cdecl FUN_18005f620(void* this, void* out_string)",
    '''  *out = PTR_s_Esko_WarpGrid_1800a1b00;    // "Esko_WarpGrid"
  out[1] = _UNK_1800a1b08;                  // tamanho/segundo campo do basic_string
  return out;

Confirma que a serializacao da grade usa o nome de elemento XML "Esko_WarpGrid".
Vftable 0x1800A1B48 (WarpGridWriter) tem 24 slots; +0x08 e este provedor de tag e
+0x70 (0x1800657C0) coincide com o slot de escrita usado tambem por WarpedArtWriter.''')
add("0x180064A90", "WarpedArtWriter::GetTagName (slot +0x08 da vftable 0x1800A2670)", "media",
    ["vftable WarpedArtWriter @ 0x1800A2670", "0x180064AA0 FUN_ (registro do writer)"],
    ["Esko_WarpedArt"],
    "void __cdecl FUN_180064a90(void* this, void* out_string)",
    '''  *out = PTR_s_Esko_WarpedArt_1800a24d0;   // "Esko_WarpedArt"
  out[1] = _UNK_1800a24d8;
  return out;

Nome de elemento XML da arte deformada: "Esko_WarpedArt".''')
add("0x180054AA0", "DocumentWarp::GetOrCreateWarpLayer", "alta",
    ["0x180054580 FUN_", "0x1800548C0 FUN_", "0x180054DB0 IsWarpLayer"],
    ["Warp Layer", "DocumentWarp.WarpLayer"],
    "std::shared_ptr<ArtDoc::LayerProperties> __cdecl DocumentWarp::GetOrCreateWarpLayer("
    "ArtDoc::Document&, std::basic_string<char> const&)",
    '''  Document::GetAllLayers / GetLayers           // procura camada existente
  IsWarpLayer(variant<shared_ptr<LayerProperties>, LogicalLayerExpression>)  // teste
  se nao existe: Document::AddLayer(...)       // cria a camada de warp
  FUN_18002b2f0(...)/FUN_180053610(...)        // configura propriedades (tag "Warp Layer")

A camada e identificada pelo nome "Warp Layer" e pela propriedade
"DocumentWarp.WarpLayer"; o nome recebido por parametro permite uma camada por warp.''')
add("0x180054DB0", "DocumentWarp::IsWarpLayer", "alta",
    ["0x180054AA0 GetOrCreateWarpLayer", "0x180054C40 FUN_", "0x180054CE0 FUN_",
     "0x1800643A0 FUN_", "0x180054D70 IsOriginalObjectsLayer"],
    ["DocumentWarp.WarpLayer"],
    "bool __cdecl DocumentWarp::IsWarpLayer(std::variant<std::shared_ptr<ArtDoc::LayerProperties>, "
    "ArtDoc::LogicalLayerExpression> const&)",
    '''  LayerProperties::GetProperties(...)
  memcmp da chave de 0x1F caracteres == "DocumentWarp.WarpLayer"
  __std_type_info_compare (descarta a alternativa LogicalLayerExpression)
  return true/false

Predicado usado para reconhecer a camada de warp em qualquer lugar do documento.''')
add("0x18007A3A0", "DocumentWarp::WarpModule::WarpModule", "media",
    ["0x180064290 FUN_ (registro de fabrica de GridObject)",
     "0x18005F630 FUN_ (registro de WarpGridWriter)",
     "0x180064AA0 FUN_ (registro de WarpedArtWriter)",
     "ArtDoc::Module::Module"],
    ["Warp module"],
    "DocumentWarp::WarpModule::WarpModule(void) __ptr64",
    '''  ArtDoc::Module::Module(this+0x10)
  _vbtable_ / _vftable_ ajustados
  FUN_180064290();   // registra fabricas/objetos do modulo de warp
  FUN_18005f630();   // registra WarpGridWriter (tag Esko_WarpGrid)
  FUN_180064aa0();   // registra WarpedArtWriter (tag Esko_WarpedArt)

Ponto de entrada do modulo de documento; e aqui que a leitura/escrita de Esko_WarpGrid
e Esko_WarpedArt entra no sistema de serializacao. Nome de modulo: "Warp module".''')

TEMPLATE = '''---
modulo: {mod}
versao: 24.03.10017
endereco: {addr}
funcao: {name}
confianca: {conf}
sha256: {sha}
xrefs: [{xrefs}]
strings: [{strings}]
---

# {name} — {addr}

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `{addr}` |
| Nome Ghidra | `{name}` |
| Confianca | **{conf}** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\\Esko\\bg_prog_artpro+_v240\\ArtPro+.app\\Contents\\Windows\\DocumentWarp.dll` |
| SHA-256 | `{sha}` |

## Assinatura

```
{sig}
```

## Xrefs

{refs}

## Strings associadas

{strs}

## Pseudocodigo / comportamento observado

```
{body}
```

## Notas de confianca

{note}
'''

def refs_block(xrefs):
    if not xrefs:
        return "_Nenhuma referencia de entrada/saida resolvida dentro do modulo._"
    return "\n".join("- `%s`" % x for x in xrefs)

def strs_block(strs):
    if not strs:
        return "_Nenhum literal associado diretamente._"
    return "\n".join("- `%s`" % s for s in strs)

NOTES = {
 "alta": "Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento "
         "confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).",
 "media": "Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; "
          "nao ha tipo/simbolo completo recuperado para todos os parametros.",
 "baixa": "Confianca baixa: apenas indicios indiretos.",
}

def main():
    os.makedirs(OUT, exist_ok=True)
    ids = []
    for f in FUNCS:
        addr = f["addr"]
        fn = "DocumentWarp__%s.md" % addr
        txt = TEMPLATE.format(mod=MOD, addr=addr, name=f["name"], conf=f["conf"], sha=SHA,
                              xrefs=", ".join(f["xrefs"]), strings=", ".join(f["strings"]),
                              sig=f["sig"], refs=refs_block(f["xrefs"]),
                              strs=strs_block(f["strings"]),
                              body=f["body"].strip("\n"),
                              note=NOTES.get(f["conf"].split()[0], NOTES["media"]))
        with open(os.path.join(OUT, fn), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(txt)
        ids.append("GHIDRA-DocumentWarp-%s" % addr)
    with open(os.path.join(OUT, "ids.txt"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(ids) + "\n")
    print("files=%d ids=%d" % (len(FUNCS), len(ids)))

if __name__ == "__main__":
    main()
