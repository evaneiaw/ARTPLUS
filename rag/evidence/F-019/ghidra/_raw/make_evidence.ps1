# make_evidence.ps1 -- gera rag/evidence/F-019/ghidra/*.md a partir dos decodes do Ghidra.
# Uso: powershell -ExecutionPolicy Bypass -File make_evidence.ps1
$ErrorActionPreference = 'Stop'
$root = 'H:\Desktop\ArtPlus'
$out  = Join-Path $root 'rag\evidence\F-019\ghidra'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$raw = Join-Path $out '_raw'

$mods = @{
  DocumentBarCode = @{
    Bin   = 'DocumentBarCode.dll'
    Sha   = '8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E'
    Notes = @(
      @{a='0x18000da80'; f='DocumentBarCode::BarCode::BarCode(BarCode const&, ArtDoc::CloneStrategy&)'; c='alta'; id='BarCode'
        n='Construtor de cópia (protegido). Base é ArtDoc::Group; instala os dois ponteiros de vtable de BarCode (ListItem<ContentObject> e Visitable); clona o shared_ptr<BarCodeWrapper::Parameters> em +0x370 por chamada virtual (+8); copia FontID em +0x380 e o bloco de MulticolorSeparations em +0x388 (flag em +0x448). Reinicializa o vetor de 5 elementos em +0x458. Ajusta FontID via CloneStrategy::GetFont quando o documento tem FontManager — evidência de que o barcode carrega fonte própria para o texto legível (HRI).'},
      @{a='0x18000dc30'; f='DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Parameters const&)'; c='alta'; id='BarCode'
        n='Construtor a partir de um Parameters já existente. Cria Group com tipo 0x9d, clona Parameters em +0x370 via vtable slot +8, zera FontID, zera flags de multicolor (+0x448/+0x450) e inicializa o vetor de 5 elementos em +0x458. Usado por AddBarCodeAction e pela conversão.'},
      @{a='0x18000dcc0'; f='DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Type, std::string const&)'; c='alta'; id='BarCode'
        n='Construtor principal (Type, código). Cria Group tipo 0x9d, chama BarCodeWrapper::CreateParameters(+0x370) — este é o ponto de criação do objeto de parâmetros por symbology — e em seguida Parameters::SetCode com a string do código. É a fábrica efetiva de barcode no lado DocumentBarCode.'},
      @{a='0x18000e340'; f='DocumentBarCode::BarCode::~BarCode'; c='alta'; id='BarCode'
        n='Destrutor virtual. Restaura as duas vtables, destrói os 5 elementos de 0x10 bytes em +0x458 (vetor de shared_ptr), libera MulticolorSeparations (+0x388/+0x3a8) se +0x448 estiver setado, decrementa o shared_ptr de Parameters (+0x378) e encadeia ArtDoc::Group::~Group.'},
      @{a='0x18000fd40'; f='DocumentBarCode::BarCode::GetMulticolorSeparations'; c='alta'; id='BarCode'
        n='Getter trivial: retorna referência para o std::optional<ArtColor::ColorList<ColorSpacePolicy>> em this+0x388. Confirma o offset exato do campo e que o dado é guardado no próprio objeto de conteúdo, não em Parameters.'},
      @{a='0x18000fe40'; f='DocumentBarCode::BarCode::SetMulticolorSeparations'; c='alta'; id='BarCode'
        n='Setter com filtro por symbology: consulta BarCodeWrapper::Parameters::GetType e aceita o valor só se `(0x2a040000 >> (Type & 0x1f)) & 1` — ou seja, apenas um conjunto fixo de tipos (< 0x1e) suporta multicolor. Se aceito copia para +0x388; se não, limpa o campo e as flags +0x448/+0x390. Chamado por DoActionSelf/UndoActionSelf/RedoActionSelf de ParametersAction, portanto é o caminho de undo do multicolor.'},
      @{a='0x18001eac0'; f='DocumentBarCode::BarCodeModule::BarCodeModule'; c='alta'; id='BarCodeModule'
        n='Construtor do módulo: registra readers/writers de PieceInfo e EskoGroup (RegisterPieceInfoReader/Writer, RegisterEskoPieceInfoReader, RegisterContentPostReader, RegisterCategory). É a evidência de que o barcode é persistido dentro do PDF como PieceInfo/EskoGroup e não como anotação.'},
      @{a='0x18001f060'; f='DocumentBarCode::BarCodeModule::Create'; c='alta'; id='BarCodeModule'
        n='Fábrica estática do módulo: aloca 0x28 bytes, constrói BarCodeModule e devolve unique_ptr<ArtDoc::Module> com ajuste de ponteiro para o vtable (-1). É o entry point de plugin procurado por ArtDoc::Document::FindModule.'},
      @{a='0x18001f120'; f='DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported'; c='alta'; id='BarCodeModule'
        n='Consulta em std::set/map interno do módulo (árvore binária sobre +8, comparando o int em +0x1c) se o Type é suportado. Usada por ConvertToBarCode e pelos setters de parâmetros; é o gate que rejeita symbologies desconhecidas vindas de arquivo.'},
      @{a='0x180006460'; f='DocumentBarCode::AddBarCodeAction::AddBarCodeAction(Content&, Layer*, Transformation, Type, string, optional<string>, optional<Margins>)'; c='alta'; id='AddBarCodeAction'
        n='Construtor do comando "Add Barcode": deriva de ArtDoc::ContentAction (tipo 0x10), chama BarCodeWrapper::CreateParameters, GetMinimumSupportedVersion/SetVersion, SetCode, SetClearAreaMargins/Margins, SetTransformation e Parameters::Validate. É a operação canônica de inserção de um barcode novo no documento.'},
      @{a='0x1800089b0'; f='DocumentBarCode::AddBarCodeAction::GetBarCode'; c='alta'; id='AddBarCodeAction'
        n='Getter de uma linha: devolve o BarCode criado em this+0x60. Usado para encadear ações depois da inserção (ex.: aplicar parâmetros no objeto recém-criado).'},
      @{a='0x180028b40'; f='DocumentBarCode::ConvertToBarCode'; c='media'; id='DocumentBarCode'
        n='Conversão outlines/imagem -> barcode: recebe Document, vetores de Path/Text/Image/ImageMask/ContentObject, FlatPaint, HalftoneSet, ponto e Margins; usa FindModule + IsBarCodeTypeSupported, GetBoundingBox, GetTransformation/SetTransformation, GetSeparationInfo e Extract. Retorna ConvertedBarCode*. 30 parâmetros — o maior ponto de acoplamento com ArtDoc do módulo.'},
      @{a='0x18002b7f0'; f='DocumentBarCode::GetQRErrorCorrection'; c='alta'; id='DocumentBarCode'
        n='Faz __RTDynamicCast dos Parameters para BarCodeWrapper::QRErrorCorrection e devolve optional<ErrorCorrection>; retorna nullopt quando o symbology atual não expõe correção de erro. Padrão idêntico ao de GetDataMatrixSymbolSize.'},
      @{a='0x180030280'; f='DocumentBarCode::SetMulticolorAll(Content&, function<bool(BarCode const&)>, bool)'; c='alta'; id='MulticolorAllAction'
        n='Cria ParametersAction com vtable MulticolorAllAction, guarda o predicado std::function e o bool em +0xa0 e executa via ArtDoc::ActionList::DoAction. A ação percorre o conteúdo aplicando o filtro — é a forma de habilitar/desabilitar multicolor em lote com undo.'},
      @{a='0x180030390'; f='DocumentBarCode::SetMulticolorOverprint(Content&, function<bool(BarCode const&)>, bool)'; c='alta'; id='MulticolorOverprintAction'
        n='Gêmeo de SetMulticolorAll com vtable MulticolorOverprintAction; liga/desliga overprint das tintas multicolor, também via ActionList/DoAction (undo correto).'},
      @{a='0x1800304a0'; f='DocumentBarCode::SetMulticolorSeparations(BarCode&, optional<ColorList>)'; c='alta'; id='MulticolorSeparationsAction'
        n='Monta ParametersAction (0x168 bytes) com vtable MulticolorSeparationsAction, copia o optional<ColorList> para +0xa0 com flag em +0x160 e executa via FUN_18002f920 (helper de DoAction). Destrói corretamente o ColorList temporário nos dois caminhos.'},
      @{a='0x180030700'; f='DocumentBarCode::GetNarrowBarRatio'; c='alta'; id='DocumentBarCode'
        n='Obtém Parameters::GetParameters, faz __RTDynamicCast para BarCodeWrapper::NarrowBarRatio, chama GetNarrowToWideRatio e devolve optional<double> (flag no byte +8). Confirma que a razão estreito:largo não fica no DocumentBarCode e sim no objeto por symbology.'},
      @{a='0x180030790'; f='DocumentBarCode::GetNarrowBarWidth'; c='alta'; id='DocumentBarCode'
        n='Igual ao anterior, mas com NarrowBarWidth::GetNarrowBarWidth e multiplicação por FUN_1800626d0 (fator de conversão de unidade do wrapper). O valor devolvido é o narrow bar width já convertido, em ponto de milímetro.'},
      @{a='0x180030940'; f='DocumentBarCode::SetNarrowBarRatio(BarCode&, optional<double> const&)'; c='alta'; id='DocumentBarCode'
        n='Não muta o campo direto: aloca ParametersAction (0xe0) com lambda que aplica a razão, executa GetActionList/DoAction. Ou seja, alterar narrow bar ratio é sempre uma ação desfazível.'},
      @{a='0x1800311f0'; f='DocumentBarCode::SetNarrowBarWidthAndRatio(BarCode&, optional<optional<double>> const&, optional<optional<double>> const&)'; c='alta'; id='DocumentBarCode'
        n='Setter conjunto (largura e razão) com o mesmo padrão de ação: lambda captura dois optional<optional<double>>, ParametersAction é alocado e executado via ActionList::DoAction. Usado quando o diálogo altera os dois campos juntos para evitar dois estados de undo.'},
      @{a='0x180046e20'; f='DocumentBarCode::ParametersAction::AddBarcode'; c='alta'; id='ParametersAction'
        n='Coleta a lista de BarCode a partir de +0x360, obtém a transformation do Action e empurra um registro de 0x238 bytes em +0x60 (FUN_180045f50/FUN_1800463e0) com Parameters, FontID, ColorList, lista de barcodes e transformação. É o snapshot usado por DoAction/UndoAction de ParametersAction.'},
      @{a='0x180047340'; f='DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf'; c='alta'; id='ParametersAction'
        n='Virtual protegida: copia o optional<ColorList> recebido (flag no byte +0xc0) para o parâmetro de saída em param_1[0xc0], chamando FUN_18000ce00 (copy-ctor do ColorList). Hook usado para reescrever as separações de multicolor durante undo/redo.'},
      @{a='0x18005b7f0'; f='DocumentBarCode::Regenerate(BarCode&)'; c='alta'; id='DocumentBarCode'
        n='Só age se GetContent() != null; cria ParametersAction (0xa0) com vtable RegenerateAction e despacha por ActionList::DoAction. Regenerar é portanto uma ação com undo, e o barcode é recalculado dentro do Content.'},
      @{a='0x18005c920'; f='DocumentBarCode::AddCheckDigit(Content&, function<bool(BarCode const&)>, bool)'; c='alta'; id='DocumentBarCode'
        n='Aplica dígito verificador em lote: ParametersAction (0xe0) com lambda sobre os barcodes filtrados e bool ligado/desligado; executado via ActionList::DoAction e protegido por __security_check_cookie (uso de buffers locais).'},
      @{a='0x18005db90'; f='DocumentBarCode::GetDataMatrixSymbolSize'; c='alta'; id='DocumentBarCode'
        n='__RTDynamicCast dos Parameters para DataMatrixParameters e devolve optional<SymbolSize>; nullopt quando o barcode não é DataMatrix. Par de GetQRErrorCorrection/GetMicroQRSymbolSize (mesmo padrão, outros endereços).'}
    )
  }
  ArtProBarcodes = @{
    Bin   = 'ArtProBarcodes.dll'
    Sha   = '5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3'
    Notes = @(
      @{a='0x18002ee00'; f='InitializeBarcodes'; c='alta'; id='InitializeBarcodes'
        n='Registro global de symbologies: chama ArtProCore::registerCreator para cada família, Creator(), setGetBarParametersToXMPlBarcodeFunction, AddEventHandler e GetLocalizedUTF8String. É o inicializador que popula a tabela de criadores usada por toda a DLL — evidência de que o conjunto de symbologies é fixo e registrado em runtime.'},
      @{a='0x18002dd90'; f='GetBarCodeName(BarID)'; c='alta'; id='GetBarCodeName'
        n='Mapeia BarID -> nome textual: normaliza por GetReusedType, procura o ID na tabela `baridtab` (limite 0x88 = 136 entradas) e copia a string correspondente de `gBarcodeNames` (índice de 4 bytes). Prova de uma enumeração fechada de até 136 IDs de barcode.'},
      @{a='0x180025150'; f='GenerateBarcodeObjects'; c='alta'; id='GenerateBarcodeObjects'
        n='Gera o objeto gráfico do barcode no job (ArtDB): despacha por BarID para DataMatrix::BarECC200::GenerateBarcodePaths ou BarQR::GenerateBarcodePaths, aplica SetBarWidthReduction, SetClearArea/SetClearAreaSize, GenerateCodeString, getFormat (HRI) e monta a seqüência com gronew/patbox/patlin. 24 parâmetros — o pipeline de render real.'},
      @{a='0x180023b30'; f='BarcodeCreatorToObject'; c='alta'; id='BarcodeCreatorToObject'
        n='Converte um barCreator const& em ArtDB::Object: lê GetBarWidthReduction/GetClearArea/GetClearAreaSize, lê a CreatorMatrix e chama GenerateBarcodeObjects. É a ponte entre o criador (symbology + parâmetros) e a geometria produzida.'},
      @{a='0x180010470'; f='DataMatrix::BarECC200::GenerateBarcodePaths'; c='alta'; id='BarECC200'
        n='Gera os caminhos vetoriais do DataMatrix ECC200: usa GenerateMappingMatrix, FillBitmap, patbox/setPaint/SpreadChokeWrapper e iround, com ceil/floor para o grid de módulos. Recebe jobstr, ArtDB::List e três ints (provavelmente largura/altura/redução).'},
      @{a='0x18001c4c0'; f='BarQR::GenerateBarcodePaths'; c='alta'; id='BarQR'
        n='Gera caminhos do QR: chama CalcBitmapIfNecessary, consulta tabela DAT_180066a0c indexada por this[0x5cc0] (máscara/nível) e monta Path/Sequence no ArtDB::List. Confirma que QR é rasterizado internamente e convertido em vetores.'},
      @{a='0x18000f470'; f='DataMatrix::BarECC200::EncodeASCII'; c='alta'; id='BarECC200'
        n='Encodation ASCII do ECC200: converte o código de UTF-8 para C-string de plataforma, percorre os caracteres em pares (atoi) e emite os codewords de 2 dígitos. Chamada por EncodeBitstream.'},
      @{a='0x18000f6f0'; f='DataMatrix::BarECC200::EncodeBitstream'; c='alta'; id='BarECC200'
        n='Seleciona a encodation do ECC200 e produz o vector<unsigned char> final; chama EncodeASCII e os helpers de C40/Text/X12/EDIFACT/Base256 e __RTDynamicCast para o tipo de dados. É o encoder de alto nível do DataMatrix.'},
      @{a='0x18000c330'; f='DataMatrix::BarECC200::Encode3To2'; c='alta'; id='BarECC200'
        n='Corpo mínimo (return 1): símbolo com aliases de ICF (EncodeBase256, EncodeEDIFACT, getBarCodeID de crebaritf14) resolvidos para o mesmo endereço. Evidência de code folding/ICF: três nomes de função apontam para 0x18000c330 — não inferir comportamento de encodation a partir deste endereço.'},
      @{a='0x180050670'; f='barcoupTyp::checkBarcode'; c='alta'; id='barcoupTyp'
        n='Validação do código UPC/EAN/Add-on: se o tipo em +8 == 6 aceita direto; senão normaliza campos de dígitos (preenche com "0" quando o tamanho não bate: 1, 5, 4 dígitos), corrige o add-on para 10..99 e delega em toEan128/toHumanReadable. É a validação sintática por symbology no engine legado.'},
      @{a='0x180050950'; f='barcoupTyp::fromEan128'; c='alta'; id='barcoupTyp'
        n='Converte um "Coupon Extended Code" EAN-128: exige prefixo "810" (0x3138/0x30), emite debug "not a Coupon Extended Code" e retorna false se não casar. Chamada por setCode — evidência de que código inválido é rejeitado com log, não silenciosamente.'},
      @{a='0x180050ff0'; f='barcoupTyp::getEan13'; c='alta'; id='barcoupTyp'
        n='Extrai a visão EAN-13 de um código UPC/EAN (retorna barean13Typ por valor), usando setCode e debug para inconsistências. Usado por getParameters para preencher o objeto de parâmetros do symbology.'},
      @{a='0x180014d60'; f='QRBarData::GetBarCode'; c='alta'; id='QRBarData'
        n='Getter de uma linha: devolve BarQR& em this+0x10. Três símbolos (getNsc de barcoupTyp, GetBarCode const e não-const) foram dobrados neste endereço pelo ICF — registrar como aliasing, não como três métodos distintos.'},
      @{a='0x180014d80'; f='QRBarData::SetBarCode'; c='alta'; id='QRBarData'
        n='Setter: chama BarQR::operator=(this+0x10, param_1). Mostra que QRBarData agrega o BarQR por valor no offset 0x10.'},
      @{a='0x180004c80'; f='crebarean13::crebarean13(crebarean13 const&)'; c='alta'; id='crebarean13'
        n='Construtor de cópia do criador EAN-13: instala vtable de barData, copia os campos int de +8/+0xc, instala as vtables de crebarean13 e de barean13Typ (+0x10) e copia os dados de parâmetro (+0x18..+0x30). Documenta a herança barData -> crebarean13 -> barean13Typ.'},
      @{a='0x1800049d0'; f='crebarcodabar::crebarcodabar(crebarcodabar const&)'; c='alta'; id='crebarcodabar'
        n='Mesmo padrão de cópia para Codabar: vtable barData, campos +8/+0xc, vtables de crebarcodabar e do typ interno, e cópia dos parâmetros. Confirma que Codabar é uma família de criador registrada como as demais.'},
      @{a='0x18005d0f0'; f='BarCode::BarCode(UsedBarcodesListItem&)'; c='alta'; id='BarCode'
        n='Construtor do BarCode de controle (não o gráfico): guarda o ponteiro para UsedBarcodesListItem em +8 e instala a vtable. Usado pelo BarCodesController para iterar os barcodes usados no job.'},
      @{a='0x18005d130'; f='BarCodesController::BarCodesController'; c='alta'; id='BarCodesController'
        n='Construtor do controlador de barcodes (registra os eventos/iteradores da lista de barcodes usados). Ver também SelectBarCode no mesmo objeto.'},
      @{a='0x18005e650'; f='BarCodesController::SelectBarCode'; c='alta'; id='BarCodesController'
        n='Seleciona no job (jobGetSpahan/select/deselectAll) o objeto ArtDB correspondente ao BarCode: pega o objeto em (*(param_2+8))[1] e grava o estado de seleção global em DAT_18009ddc8. É a operação de "localizar/selecionar barcode" na UI.'},
      @{a='0x180003050'; f='barCode::barCode / barCode (classe base)'; c='media'; id='barCode'
        n='Rotina da classe base barCode (vtable em 0x180063d08, barData irmã em 0x180063d40). Ver corpo no arquivo para o trecho exato; usado como base comum dos tipos bar*Typ (barean13Typ, barcodabarTyp, baritfTyp...).'}
    )
  }
}

function Get-DecompField($lines, $name) {
  $l = $lines | Where-Object { $_ -match "^// ${name}:" } | Select-Object -First 1
  if ($l) { return ($l -replace "^// ${name}:\s*", '').Trim() }
  return ''
}
function Get-Addrs($s) {
  if (-not $s) { return @() }
  ($s -split ';\s*') | ForEach-Object { ($_ -split '\s+')[0] } | Where-Object { $_ -match '^[0-9A-Fa-f]+$' } | ForEach-Object { '0x' + $_.ToLower() }
}

$ids = New-Object System.Collections.Generic.List[string]
$rows = New-Object System.Collections.Generic.List[string]

foreach ($mod in $mods.Keys) {
  $m = $mods[$mod]
  $dir = Join-Path $raw $mod
  foreach ($n in $m.Notes) {
    $addr = $n.a
    $dec  = Join-Path $dir ("decomp_" + ($addr -replace '^0x','').ToLower() + '.c')
    if (-not (Test-Path $dec)) { Write-Warning "sem decomp para $mod $addr"; continue }
    $lines = Get-Content $dec
    $sig    = Get-DecompField $lines 'signature'
    $callee = Get-DecompField $lines 'callees'
    $caller = Get-DecompField $lines 'callers'
    $body   = $lines | Select-Object -Skip 5
    $mangled = ($lines | Where-Object { $_ -match '\?[A-Za-z_][^\s*]*@' } | Select-Object -First 1)
    if ($mangled) { $mangled = ($mangled -replace '^\s*', '') } else { $mangled = '' }
    $inX  = @(Get-Addrs $caller)
    $outX = @(Get-Addrs $callee)
    $xrefs = (@($inX + $outX) | Select-Object -Unique) -join ', '
    $id = "GHIDRA-$mod-$addr"
    $ids.Add($id)
    $rows.Add("| ``$($n.f)`` | ``$addr`` | ``$id`` | ``$mod" + "__$addr.md`` | $($n.c) |")

    $sb = New-Object System.Text.StringBuilder
    [void]$sb.AppendLine('---')
    [void]$sb.AppendLine("modulo: $($m.Bin)")
    [void]$sb.AppendLine('versao: 24.03.10017')
    [void]$sb.AppendLine("endereco: $addr")
    [void]$sb.AppendLine("funcao: $($n.f)")
    [void]$sb.AppendLine("nome: Ghidra ``$($n.id)`` (namespace demangled)")
    [void]$sb.AppendLine("confianca: $($n.c)")
    [void]$sb.AppendLine("xrefs: [$xrefs]")
    [void]$sb.AppendLine("binario_sha256: $($m.Sha)")
    [void]$sb.AppendLine('---')
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine("# $($n.f)")
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine("**Endereço:** ``$addr``  ")
    [void]$sb.AppendLine("**Módulo:** ``$($m.Bin)``  ")
    [void]$sb.AppendLine("**Assinatura (Ghidra):** ``$sig``  ")
    [void]$sb.AppendLine("**Confiança:** $($n.c)")
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine('## Interpretação')
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine($n.n)
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine('## Xrefs')
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine("- chamadores: ``$caller``")
    [void]$sb.AppendLine("- chamados: ``$callee``")
    [void]$sb.AppendLine('')
    if ($mangled) {
      [void]$sb.AppendLine('## Símbolo demangled (comentário do decompilador)')
      [void]$sb.AppendLine('')
      [void]$sb.AppendLine('```')
      [void]$sb.AppendLine($mangled)
      [void]$sb.AppendLine('```')
      [void]$sb.AppendLine('')
    }
    [void]$sb.AppendLine('## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)')
    [void]$sb.AppendLine('')
    [void]$sb.AppendLine('```c')
    foreach ($bl in $body) { [void]$sb.AppendLine($bl) }
    [void]$sb.AppendLine('```')

    $file = Join-Path $out ("$mod" + "__$addr.md")
    [System.IO.File]::WriteAllText($file, $sb.ToString(), (New-Object System.Text.UTF8Encoding($false)))
  }
}

# ids.txt (uma linha por arquivo existente)
[System.IO.File]::WriteAllLines((Join-Path $out 'ids.txt'), $ids, (New-Object System.Text.UTF8Encoding($false)))

# índice
$idx = New-Object System.Text.StringBuilder
[void]$idx.AppendLine('# F-019 (Barcode) — Índice Ghidra')
[void]$idx.AppendLine('')
[void]$idx.AppendLine('Referência: **v24.03.10017**. Projetos Ghidra 12.2/JDK 25: `DocumentBarCode_v240`, `ArtProBarcodes_v240`.')
[void]$idx.AppendLine('')
[void]$idx.AppendLine('| Binário | SHA-256 | image base | funções analisadas |')
[void]$idx.AppendLine('|---|---|---|---|')
[void]$idx.AppendLine('| DocumentBarCode.dll (783.280 B) | `8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E` | `0x180000000` | 1950 (2746 após pós-scripts) |')
[void]$idx.AppendLine('| ArtProBarcodes.dll (666.544 B) | `5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3` | `0x180000000` | 1562 (1878) |')
[void]$idx.AppendLine('')
[void]$idx.AppendLine('## Funções')
[void]$idx.AppendLine('')
[void]$idx.AppendLine('| Função | Endereço | ID | Arquivo | Confiança |')
[void]$idx.AppendLine('|---|---|---|---|---|')
foreach ($r in $rows) { [void]$idx.AppendLine($r) }
[System.IO.File]::WriteAllText((Join-Path $root 'docs\reverse-engineering\F-019_GHIDRA.md'), $idx.ToString(), (New-Object System.Text.UTF8Encoding($false)))

Write-Output ("arquivos=" + $ids.Count)
