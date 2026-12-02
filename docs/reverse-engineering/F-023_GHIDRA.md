# F-023 — DocumentPlacedArt.dll (Ghidra)

Indice das funcoes extraidas do binario de referencia.

- **Modulo:** `DocumentPlacedArt.dll`
- **Versao de referencia:** `24.03.10017`
- **Caminho:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
- **Tamanho:** 192.432 bytes
- **SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
- **Projeto Ghidra:** `DocumentPlacedArt_v240` (Ghidra 12.2, JDK 25)
- **Image base:** `0x180000000` — PE32+, `x86:LE:64:default:windows`, 6 secoes

## Identidade

| Item | Valor |
|---|---|
| Formato | Portable Executable (PE), PE32+ |
| Maquina | 0x8664 (x64) |
| Image base | `0x180000000` |
| SizeOfImage | `0x30000` |
| `.text` | VA `0x1000`, VSize `0x15B6A` |
| `.rdata` | VA `0x17000`, VSize `0xF9DC` |
| `.data` | VA `0x27000`, VSize `0x4EC0` |
| `.pdata` | VA `0x2C000`, VSize `0x1710` |
| `.rsrc` | VA `0x2E000`, VSize `0x1E0` |
| `.reloc` | VA `0x2F000`, VSize `0x660` |
| Exports nomeados | 53 (ordinal base 1, sem exports por ordinal) |
| DllName | `DocumentPlacedArt.dll` |
| Funcoes (Ghidra) | 631 no espaco de enderecos; 482 decompiladas sem falha |

## Classes identificadas por RTTI

| Classe | Evidencia |
|---|---|
| `DocumentPlacedArt::PlacedArt` | TypeDescriptor `0x1800289A8`; vftables `0x180018098`, `0x180018100` |
| `DocumentPlacedArt::PlacedArtModule` | `0x18002ACD8`; `kModuleID` em `0x180018B18` |
| `DocumentPlacedArt::PlacedArtActionError` | `0x18002AD38` |
| `_anon_2E5FBCBA::PlacedArtWriter` | `0x18002A738`; vftable `0x180018A20` |
| `_anon_2E5FBCBA::PlacedArtReader` | `0x18002A7A0`; vftable `0x180018A48` |
| `_anon_DFF7525A::PlacedArtActionErrorReporter` | `0x18002ADA0` |
| `ArtDoc::Visitor<PlacedArt>` / `ConstVisitor` | `0x1800273C0`, `0x180027440` |
| `<lambda>` de `SetClippingPageBox` | `0x1800280F0`, `0x1800281D0` |
| `<lambda>` de `RefineLinksCategory` | `0x1800285C0`, `0x180028630` |

`PlacedArt` deriva de `ArtDoc::Group` (confirmado em `Clone` `0x180007CD0`, que chama `ArtDoc::Group::Group`) e expoe duas vftables (`ListItem<ContentObject>` em `0x180018098` e `Visitable` em `0x180018100`).

## Funcoes

| Endereco | Nome | Bytes | Confianca | Papel |
|---|---|---|---|---|
| `0x18000F390` | `DocumentPlacedArt::PlaceDocument` | `0xE6D` | alta | Núcleo de criacao: carrega o arquivo externo, monta um PlacedArt e o insere no documento. |
| `0x180004E50` | `DocumentPlacedArt::PlacedArt::PlacedArt` | `0x1C9` | alta | Construtor de PlacedArt a partir de shared_ptr<const ArtPaint::FormPaint> + PageBox. |
| `0x18000E280` | `DocumentPlacedArt::SetClippingCompound` | `0x105` | alta | Define o recorte (clipping) do PlacedArt a partir de um YAGL::Compound. |
| `0x18000E390` | `DocumentPlacedArt::SetClippingPageBox` | `0x490` | media | Aplica a caixa de pagina escolhida como recorte, propagando para todos os PlacedArt do Content. |
| `0x180008090` | `DocumentPlacedArt::PlacedArt::DumpInfo` | `0x67` | alta | Retorna par (tipo, estado) usado em relatorios/diagnostico. |
| `0x180007CD0` | `DocumentPlacedArt::PlacedArt::Clone` | `0x97` | alta | Clona o objeto para o CloneStrategy. |
| `0x1800077E0` | `DocumentPlacedArt::PlacedArt::Accept` | `0xAD` | alta | Despacho de visitante duplo (Visitor/ConstVisitor). |
| `0x180008100` | `DocumentPlacedArt::PlacedArt::GetClippingObject` | `0x39` | alta | Retorna o filho marcado como objeto de recorte. |
| `0x180008140` | `DocumentPlacedArt::PlacedArt::GetClippingPageBox` | `0x7` | alta | Leitor trivial da caixa de recorte. |
| `0x1800081E0` | `DocumentPlacedArt::PlacedArt::GetSeparationInfo` | `0x177` | media | Retorna o vetor de separacoes/tintas do conteudo colocado. |
| `0x18000D820` | `DocumentPlacedArt::ReportPlacedArtActionError` | `0x9E` | alta | Publica um PlacedArtActionError como ContentAction no documento. |
| `0x1800128D0` | `FUN_1800128d0` | `0x81E` | media | Registro do modulo: declara o tipo PLACEDART/IMAGES e as variaveis de preflight de placed art. |
| `0x18000D1D0` | `DocumentPlacedArt::PlacedArtModule::PlacedArtModule` | `0x84` | alta | Construtor do modulo; liga nome, ID e registro de tipos. |

## Vocabulario observado (strings)

| Endereco | String | Leitura |
|---|---|---|
| `0x180017DD0` | `DocumentPlacedArt::PlacedArtRegenerationHUB` | nome do hub de regeneracao |
| `0x180018358` | `embedded ` | prefixo de nome/estado |
| `0x180018930` | `Esko_PlacedArt` | chave PDF |
| `0x180019460` | `PLACEDART` | tipo no stream de serializacao |
| `0x18001946C` | `IMAGES` | categoria de links |
| `0x180019478` | `Placed Art` | nome de modulo/rotulo |
| `0x1800194A0` | `[path1][name1][ext1]` | padrao de variavel de preflight |
| `0x1800188F8`..`0x180018920` | `TrimBox`, `ArtBox`, `BleedBox`, `CropBox`, `MediaBox` | nomes de PageBox |
| `0x180018A00` | `Unrecognized page box` | erro de PageBox invalido |
| `0x180018B40` | `Placed Art module` | nome retornado por `GetName` |

## Serializacao

`PlacedArtModule::PlacedArtModule` (`0x18000D1D0`) chama `FUN_1800128D0`, que referencia `PLACEDART`, `IMAGES`, `Placed Art` e o padrao de variavel `[path1][name1][ext1]`. O par leitor/escritor existe como classes RTTI (`PlacedArtWriter` / `PlacedArtReader`), ligadas por `std::function` registrada em `0x180018AE0`. A leitura/escrita efetiva do payload **nao foi decompilada nesta passada** (ver PENDENTE no handoff).

## Evidencia

Um arquivo por funcao em `rag/evidence/F-023/ghidra/DocumentPlacedArt__0x<ADDR>.md`; lista em `ids.txt`.
Export bruto: `rag/evidence/F-023/ghidra/raw/DocumentPlacedArt/` (`info.txt`, `functions.csv`, `symbols.csv`, `strings.csv`, `callgraph.csv`, `xrefs_in.csv`, `decompiled_all.c`).
