# -*- coding: utf-8 -*-
"""Generate F-023 Ghidra evidence files from the real Ghidra export.

Source of truth: rag/evidence/F-023/ghidra/raw/DocumentPlacedArt/decompiled_all.c
No address, name or pseudocode is invented here: bodies are copied verbatim
from the Ghidra export; analysis text is marked as observation/inference.
"""
import os, re, io, json, hashlib

ROOT = r'H:\Desktop\ArtPlus'
RAW = os.path.join(ROOT, 'rag', 'evidence', 'F-023', 'ghidra', 'raw', 'DocumentPlacedArt')
OUT = os.path.join(ROOT, 'rag', 'evidence', 'F-023', 'ghidra')
BIN = r'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll'
SHA = '610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119'
VER = '24.03.10017'

# ---------------------------------------------------------------- parse export
txt = io.open(os.path.join(RAW, 'decompiled_all.c'), encoding='utf-8', errors='replace').read()
blocks, cur, buf = {}, None, []
for line in txt.splitlines():
    m = re.match(r' \* FUNC ([0-9a-fA-F]+)\s+(.*)', line)
    if m:
        if cur:
            blocks[cur[0]] = (cur[1], '\n'.join(buf).strip())
        cur = (m.group(1), m.group(2).strip()); buf = []
        continue
    if cur:
        buf.append(line)
if cur:
    blocks[cur[0]] = (cur[1], '\n'.join(buf).strip())

funcs = {}
with io.open(os.path.join(RAW, 'functions.csv'), encoding='utf-8', errors='replace') as f:
    for row in f.read().splitlines()[1:]:
        m = re.match(r'([0-9a-f]+),"([^"]*)",.*?,(0x[0-9A-F]+),', row)
        if m:
            funcs[m.group(1)] = (m.group(2), int(m.group(3), 16))

callers = {}
callees = {}
with io.open(os.path.join(RAW, 'callgraph.csv'), encoding='utf-8', errors='replace') as f:
    for row in f.read().splitlines()[1:]:
        m = re.match(r'([0-9a-f]+),"([^"]*)",([0-9a-f]+),"([^"]*)"', row)
        if m:
            callers.setdefault(m.group(3), []).append((m.group(1), m.group(2)))
            callees.setdefault(m.group(1), []).append((m.group(3), m.group(4)))

# ---------------------------------------------------------------- curated set
# (addr, name_if_known_or_None, confianca, papel, observacoes[list], strings[list])
SEL = [
 ('18000f390', 'DocumentPlacedArt::PlaceDocument', 'alta',
  'Núcleo de criacao: carrega o arquivo externo, monta um PlacedArt e o insere no documento.',
  ['Unico chamador do construtor PlacedArt@0x180004e50 (callgraph.csv).',
   'Sem chamadores dentro da propria DLL: e API exportada consumida por outros modulos.',
   'Aloca 0x388 bytes, chama ArtDoc::ActionGroupCreator(...,0,0) antes de editar -> a insercao inteira e um passo de undo.',
   'Le PlaceParameters: PageBox (param_5) vai para o construtor; param_6 (YAGL::Anchor) alimenta um switch de posicionamento.',
   'Chama DocumentEdit::GetHalftoneSets e obtem ArtPaint::FormPaint::GetContent -> o conteudo colocado e um FormPaint (form XObject).',
   'Helpers internos chamados: FUN_18000eb20, FUN_18000ebb0, FUN_18000ed40, FUN_18000ee80, FUN_18000efa0, FUN_180010300, FUN_180008cc0.'],
  ['Placed Art', 'PLACEDART']),
 ('180004e50', 'DocumentPlacedArt::PlacedArt::PlacedArt', 'alta',
  'Construtor de PlacedArt a partir de shared_ptr<const ArtPaint::FormPaint> + PageBox.',
  ['Recebe shared_ptr<const FormPaint> e W4PageBox@ArtDoc.',
   'Chama FUN_1800148d8 -> funcao de alocacao/factory comum a todo o modulo.',
   'Deriva de ArtDoc::Group (Clone@0x180007cd0 chama ArtDoc::Group::Group).'],
  []),
 ('18000e280', 'DocumentPlacedArt::SetClippingCompound', 'alta',
  'Define o recorte (clipping) do PlacedArt a partir de um YAGL::Compound.',
  ['Percorre a lista de filhos em this+0x360 procurando o filho cujo slot virtual +0x20 retorna true (IsClippingObject).',
   'Se nao existe, aloca 0x488 bytes e constroi um ArtDoc::Path a partir do shared_ptr<const Compound> (incrementa refcount).',
   'Marca o Path com ArtDoc::Path::SetClippingObject(true) e insere com DocumentEdit::InsertNewObjectOnTop(...,true) -> entra por cima e dentro do grupo.',
   'Se ja existe, resolve por __RTDynamicCast para ArtDoc::Path e aplica DocumentEdit::SetTransformedOutlines(path, compound, false).'],
  []),
 ('18000e390', 'DocumentPlacedArt::SetClippingPageBox', 'media',
  'Aplica a caixa de pagina escolhida como recorte, propagando para todos os PlacedArt do Content.',
  ['Assinatura: vector<uint64> SetClippingPageBox(Content&, const function<bool(const PlacedArt&)>&, PageBox).',
   'Retorna vector<uint64> -> devolve os IDs dos objetos afetados.',
   'Sem chamadores internos: API exportada.',
   'Usa dois lambdas distintos (RTTI: <lambda_1>/<lambda_2> de ?1??SetClippingPageBox@) -> filtro + aplicacao.',
   'Chama FUN_18000dce0 e FUN_18000db40 (auxiliares de travessia/aplicacao).'],
  ['Unrecognized page box']),
 ('180008090', 'DocumentPlacedArt::PlacedArt::DumpInfo', 'alta',
  'Retorna par (tipo, estado) usado em relatorios/diagnostico.',
  ['Retorna pair("PlacedArt", "embedded\\n") -- literal, sem ramo condicional.',
   'CONSEQUENCIA: na v24.03.10017 DumpInfo NAO distingue missing/link; ele sempre reporta "embedded".',
   'Outros consumidores (preflight/links) precisam de outra fonte para o estado de link.'],
  ['PlacedArt', 'embedded']),
 ('180007cd0', 'DocumentPlacedArt::PlacedArt::Clone', 'alta',
  'Clona o objeto para o CloneStrategy.',
  ['Aloca 0x388 bytes e chama ArtDoc::Group::Group(dst, this, strategy).',
   'Reinstala as duas vftables: ListItem<ContentObject> e Visitable.',
   'Copia o campo PageBox (+0x370) e zera +0x378/+0x380 (ponteiros de instancia/form).'],
  []),
 ('1800077e0', 'DocumentPlacedArt::PlacedArt::Accept', 'alta',
  'Despacho de visitante duplo (Visitor/ConstVisitor).',
  ['__RTDynamicCast do VisitorBase para ArtDoc::Visitor<PlacedArt>; se falhar cai no caminho generico.',
   'Chama slot +0x18 do visitante (BeginVisit) -> se true chama +0x20 do proprio objeto (AcceptSelf) -> chama +0xb0 (EndVisit).',
   'this+ -0x20 aparece porque a vftable de Visitable e um subobjeto deslocado.'],
  []),
 ('180008100', 'DocumentPlacedArt::PlacedArt::GetClippingObject', 'alta',
  'Retorna o filho marcado como objeto de recorte.',
  ['Inicia em *(this+0x360) (primeiro filho) e percorre via +8 (proximo).',
   'Testa o slot virtual +0x20 de cada filho (IsClippingObject) e retorna o primeiro que responder true.'],
  []),
 ('180008140', 'DocumentPlacedArt::PlacedArt::GetClippingPageBox', 'alta',
  'Leitor trivial da caixa de recorte.',
  ['Retorna *(PageBox*)(this+0x370); o mesmo offset que Clone copia.'],
  []),
 ('1800081e0', 'DocumentPlacedArt::PlacedArt::GetSeparationInfo', 'media',
  'Retorna o vetor de separacoes/tintas do conteudo colocado.',
  ['Retorna vector<ArtDoc::Separation::Entry> const*; sem chamadas internas (getter).',
   'Tamanho 0x293 -- contem logica de montagem, nao apenas leitura de campo.'],
  []),
 ('18000d820', 'DocumentPlacedArt::ReportPlacedArtActionError', 'alta',
  'Publica um PlacedArtActionError como ContentAction no documento.',
  ['Aloca 0xa0 bytes, obtem ArtDoc::ContentObject::GetContent e constroi ContentAction(content, 0x10).',
   'Instala vftable de _anon_DFF7525A::PlacedArtActionErrorReporter e embute ArtSys::Core::Error.',
   'Copia o codigo de erro de param_2+0x38 e chama ArtDoc::AssociateObjectWithError.'],
  []),
 ('1800128d0', 'FUN_1800128d0', 'media',
  'Registro do modulo: declara o tipo PLACEDART/IMAGES e as variaveis de preflight de placed art.',
  ['Chamado por PlacedArtModule::PlacedArtModule@0x18000d1d0.',
   'Referencia os literais "PLACEDART", "IMAGES", "Placed Art", "[path1][name1][ext1]", "Images".',
   'Nome nao e exportado; papel inferido do conjunto de literais e do chamador (registro de modulo).'],
  ['PLACEDART', 'IMAGES', 'Placed Art', '[path1][name1][ext1]', 'Images']),
 ('18000d1d0', 'DocumentPlacedArt::PlacedArtModule::PlacedArtModule', 'alta',
  'Construtor do modulo; liga nome, ID e registro de tipos.',
  ['Chama FUN_1800128d0 (registro PLACEDART/IMAGES).',
   'Chama FUN_18000ce20.',
   'GetName@0x18000d470 retorna "Placed Art module"; kModuleID em 0x180018b18.'],
  ['Placed Art module']),
]

rows = []
ids = []
for addr, name, conf, papel, obs, strs in SEL:
    if addr not in blocks:
        raise SystemExit('address %s not present in decompiled_all.c' % addr)
    real = funcs.get(addr, (blocks[addr][0], 0))
    body = blocks[addr][1]
    demangled = name or blocks[addr][0]
    ins = [('%s' % c[0], c[1]) for c in callers.get(addr, [])]
    outs = [('%s' % c[0], c[1]) for c in callees.get(addr, []) if not c[1].startswith('FUN_1800148d8')]
    fid = 'GHIDRA-DocumentPlacedArt-0x%s' % addr.upper()
    ids.append(fid)
    md = []
    md.append('---')
    md.append('modulo: DocumentPlacedArt.dll')
    md.append('versao: %s' % VER)
    md.append('endereco: 0x%s' % addr.upper())
    md.append('funcao: %s' % demangled)
    md.append('nome_ghidra: %s' % blocks[addr][0])
    md.append('confianca: %s' % conf)
    md.append('tamanho_bytes: 0x%X' % real[1])
    md.append('id: %s' % fid)
    md.append('xrefs_entrada: [%s]' % ', '.join('0x' + a.upper() for a, _ in ins))
    md.append('xrefs_saida: [%s]' % ', '.join('0x' + a.upper() for a, _ in outs))
    md.append('strings: [%s]' % ', '.join('"%s"' % s for s in strs))
    md.append('---')
    md.append('')
    md.append('# %s — `0x%s`' % (demangled, addr.upper()))
    md.append('')
    md.append('**Binario:** `%s`' % BIN)
    md.append('**SHA-256:** `%s`' % SHA)
    md.append('**Versao de referencia:** %s' % VER)
    md.append('**Papel:** %s' % papel)
    md.append('')
    md.append('## Observacoes')
    md.append('')
    for o in obs:
        md.append('- %s' % o)
    md.append('')
    md.append('## Xrefs')
    md.append('')
    if ins:
        md.append('Chamado por:')
        for a, n in ins:
            md.append('- `0x%s` %s' % (a.upper(), n))
    else:
        md.append('- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).')
    if outs:
        md.append('')
        md.append('Chama:')
        for a, n in outs:
            md.append('- `0x%s` %s' % (a.upper(), n))
    md.append('')
    md.append('## Pseudocodigo (Ghidra 12.2, copia literal do export)')
    md.append('')
    md.append('```c')
    md.append(body)
    md.append('```')
    md.append('')
    p = os.path.join(OUT, 'DocumentPlacedArt__0x%s.md' % addr.upper())
    io.open(p, 'w', encoding='utf-8', newline='\n').write('\n'.join(md))
    rows.append((addr.upper(), demangled, real[1], conf, papel))

# ids.txt
io.open(os.path.join(OUT, 'ids.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(ids) + '\n')

# docs index
d = []
d.append('# F-023 — DocumentPlacedArt.dll (Ghidra)')
d.append('')
d.append('Indice das funcoes extraidas do binario de referencia.')
d.append('')
d.append('- **Modulo:** `DocumentPlacedArt.dll`')
d.append('- **Versao de referencia:** `%s`' % VER)
d.append('- **Caminho:** `%s`' % BIN)
d.append('- **Tamanho:** 192.432 bytes')
d.append('- **SHA-256:** `%s`' % SHA)
d.append('- **Projeto Ghidra:** `DocumentPlacedArt_v240` (Ghidra 12.2, JDK 25)')
d.append('- **Image base:** `0x180000000` — PE32+, `x86:LE:64:default:windows`, 6 secoes')
d.append('')
d.append('## Identidade')
d.append('')
d.append('| Item | Valor |')
d.append('|---|---|')
d.append('| Formato | Portable Executable (PE), PE32+ |')
d.append('| Maquina | 0x8664 (x64) |')
d.append('| Image base | `0x180000000` |')
d.append('| SizeOfImage | `0x30000` |')
d.append('| `.text` | VA `0x1000`, VSize `0x15B6A` |')
d.append('| `.rdata` | VA `0x17000`, VSize `0xF9DC` |')
d.append('| `.data` | VA `0x27000`, VSize `0x4EC0` |')
d.append('| `.pdata` | VA `0x2C000`, VSize `0x1710` |')
d.append('| `.rsrc` | VA `0x2E000`, VSize `0x1E0` |')
d.append('| `.reloc` | VA `0x2F000`, VSize `0x660` |')
d.append('| Exports nomeados | 53 (ordinal base 1, sem exports por ordinal) |')
d.append('| DllName | `DocumentPlacedArt.dll` |')
d.append('| Funcoes (Ghidra) | 631 no espaco de enderecos; 482 decompiladas sem falha |')
d.append('')
d.append('## Classes identificadas por RTTI')
d.append('')
d.append('| Classe | Evidencia |')
d.append('|---|---|')
d.append('| `DocumentPlacedArt::PlacedArt` | TypeDescriptor `0x1800289A8`; vftables `0x180018098`, `0x180018100` |')
d.append('| `DocumentPlacedArt::PlacedArtModule` | `0x18002ACD8`; `kModuleID` em `0x180018B18` |')
d.append('| `DocumentPlacedArt::PlacedArtActionError` | `0x18002AD38` |')
d.append('| `_anon_2E5FBCBA::PlacedArtWriter` | `0x18002A738`; vftable `0x180018A20` |')
d.append('| `_anon_2E5FBCBA::PlacedArtReader` | `0x18002A7A0`; vftable `0x180018A48` |')
d.append('| `_anon_DFF7525A::PlacedArtActionErrorReporter` | `0x18002ADA0` |')
d.append('| `ArtDoc::Visitor<PlacedArt>` / `ConstVisitor` | `0x1800273C0`, `0x180027440` |')
d.append('| `<lambda>` de `SetClippingPageBox` | `0x1800280F0`, `0x1800281D0` |')
d.append('| `<lambda>` de `RefineLinksCategory` | `0x1800285C0`, `0x180028630` |')
d.append('')
d.append('`PlacedArt` deriva de `ArtDoc::Group` (confirmado em `Clone` `0x180007CD0`, que chama `ArtDoc::Group::Group`) e expoe duas vftables (`ListItem<ContentObject>` em `0x180018098` e `Visitable` em `0x180018100`).')
d.append('')
d.append('## Funcoes')
d.append('')
d.append('| Endereco | Nome | Bytes | Confianca | Papel |')
d.append('|---|---|---|---|---|')
for a, n, sz, c, p in rows:
    d.append('| `0x%s` | `%s` | `0x%X` | %s | %s |' % (a, n, sz, c, p))
d.append('')
d.append('## Vocabulario observado (strings)')
d.append('')
d.append('| Endereco | String | Leitura |')
d.append('|---|---|---|')
d.append('| `0x180017DD0` | `DocumentPlacedArt::PlacedArtRegenerationHUB` | nome do hub de regeneracao |')
d.append('| `0x180018358` | `embedded ` | prefixo de nome/estado |')
d.append('| `0x180018930` | `Esko_PlacedArt` | chave PDF |')
d.append('| `0x180019460` | `PLACEDART` | tipo no stream de serializacao |')
d.append('| `0x18001946C` | `IMAGES` | categoria de links |')
d.append('| `0x180019478` | `Placed Art` | nome de modulo/rotulo |')
d.append('| `0x1800194A0` | `[path1][name1][ext1]` | padrao de variavel de preflight |')
d.append('| `0x1800188F8`..`0x180018920` | `TrimBox`, `ArtBox`, `BleedBox`, `CropBox`, `MediaBox` | nomes de PageBox |')
d.append('| `0x180018A00` | `Unrecognized page box` | erro de PageBox invalido |')
d.append('| `0x180018B40` | `Placed Art module` | nome retornado por `GetName` |')
d.append('')
d.append('## Serializacao')
d.append('')
d.append('`PlacedArtModule::PlacedArtModule` (`0x18000D1D0`) chama `FUN_1800128D0`, que referencia `PLACEDART`, `IMAGES`, `Placed Art` e o padrao de variavel `[path1][name1][ext1]`. O par leitor/escritor existe como classes RTTI (`PlacedArtWriter` / `PlacedArtReader`), ligadas por `std::function` registrada em `0x180018AE0`. A leitura/escrita efetiva do payload **nao foi decompilada nesta passada** (ver PENDENTE no handoff).')
d.append('')
d.append('## Evidencia')
d.append('')
d.append('Um arquivo por funcao em `rag/evidence/F-023/ghidra/DocumentPlacedArt__0x<ADDR>.md`; lista em `ids.txt`.')
d.append('Export bruto: `rag/evidence/F-023/ghidra/raw/DocumentPlacedArt/` (`info.txt`, `functions.csv`, `symbols.csv`, `strings.csv`, `callgraph.csv`, `xrefs_in.csv`, `decompiled_all.c`).')
d.append('')
io.open(os.path.join(ROOT, 'docs', 'reverse-engineering', 'F-023_GHIDRA.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(d))

print('wrote %d evidence files' % len(rows))
print('ids:', len(ids))
for a, n, sz, c, p in rows:
    print('  0x%s  %-58s 0x%X  %s' % (a, n, sz, c))
