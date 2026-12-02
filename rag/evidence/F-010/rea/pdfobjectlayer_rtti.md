# PDFObjectLayer.dll — RTTI / Classes (F-010)

- **Binary**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\PDFObjectLayer.dll`
- **SHA-256**: `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0`
- **Fonte**: `rag/sources/PDFObjectLayer_strings_v240.txt` (strings64 -n 8) e `rag/sources/PDFObjectLayer_rtti_v240.txt`

## Classes e interfaces RTTI observadas (strings C++ mangled e demangled-ish)

### Espaços de cor / DeviceN / Separation
- `GODeviceNSpace` (`.?AVGODeviceNSpace@@`, `??0GODeviceNSpace@@6B@`, vtables com GOObjectBase/GOSelectable/GOUserFlags)
- `GOSeparationSpace` (`??0GOSeparationSpace@@`, `.?AVGOSeparationSpace@@`, `GOSharedObject<VGOSeparationSpace>`)
- `GOColorSpaceResource` (`GOColorSpaceResource`, `GOObjectBase`, `GOSelectable`, `GOUserFlags`)
- `GOColorState` (`GOColorState`, `GOSharedObject`, `GOObjectBase`, `GOSelectable`)
- `GOColorValue`, `GOColorNValue`, `GOColorPalette` (com vtables GOObjectBase/GOSelectable/GOUserFlags)
- `GOUniformColorSpace`, `GOCalibratedColorSpace`, `GODeviceColorSpace`, `GOSpecialColorSpace`, `GOPatternColorSpace`, `GOTilingColorSpace`, `GOShadingColorSpace`, `GOEmptyPatternColorSpace`
- `GOColoredTilingColorSpace`, `GOUncoloredTilingColorSpace` (herdam de GOContainer e GOPatternColorSpace)
- `GOCMYKValue`, `GORGBValue`, `GOLabValue`, `GOTintValue`, `GOHalftone`, `GAMixingHints`
- `GOColorSpaceSupport` (suporte a manipulação de espaços de cor)
- `GOColorantSelection` (com seleção de colorantes)

### Anotações
- `GOAnnotTrapNet` (construtor, vtable, GOObjectBase/GOSelectable/GOUserFlags)
- `GOAnnotPrinterMark`, `GOAnnotStamp`, `GOAnnotWatermark`, `GOAnnotInk`, `GOAnnotLink`, `GOAnnotMarkup`, `GOAnnotScreen`
- `GOMark`, `GOMarkable`, `GOMarkedContentProperty`, `GOMarkedContentState`
- `GOAnnot` base: `GOObjectBase`, `GOSelectable`, `GOUserFlags`

### Documento e mensagens
- `GADoc`, `GADocImp`, `GAOCDidChangeMessage`, `GAOCDidSaveMessage`, `GAOCInsertPagesMessage`, `GAOCDeletePagesMessage`, `GAOCMovePagesMessage`, `GAOCReplacePagesMessage`, `GAOCWillSaveMessage`
- `GAOCDigSignatureMessage`, `GODocSignParams`, `GOInteractiveFormFieldHandler`, `GOInteractiveFormManager`

### Content generator / XObject / fontes
- `GOContentGenerator`, `GOContent`, `GOContentObject`, `GOAppearanceContent`, `GOContentLexer`, `GOFunction`, `GOFunctionIdentity`, `GOFunctionType0..4`, `GOHalftone`, `GOImage`, `GOInlineImage`, `GOPSXObject`, `GOPSXObjectResource`, `GOForm`, `GOPath`, `GOPathNode`, `GOText`, `GOTextBase`, `GOTextField`, `GOImageChainingFilter`, `GOImageFilterSink`, `GOImageFilterSource`, `GOImageInterface`, `GOXObject`, `GOXObjectResource`, `GOExtGStateResource`
- `AVGFFont`, `AVGFFontResource`, `AVGFSImpleFontResource`, `AVGOTrueTypeFontResource`, `AVGOPType0FontResource`, `AVGOPType1FontResource`, `AVGOPType3FontResource`, `AVGOPType3GlyphContent`, `AVGOPMMFontResource`, `AVGOSimpleFontResource`

### Filtros e streams
- `GAFilter`, `GAFEncoding`, `GAFEncodingSimple`, `GAFEncodingComposite`, subclasses: `GADCTFilter`, `GAFlateFilter`, `GALZWFilter`, `GAJPXFilter`, `GAJPEGFilter`
- `GAStream`, `GAInStream`, `GAOutStream`, `GAInStreamConnector`, `GMemoryInStream`, `GBufferedInStream`, `GMemoryOutStream`, `GBuffer`, `GString`, `GName`, `GNPathName`, `GArray`, `GDateTime`, `GMatrix`, `GPoint`, `GRect`, `GSignalBase`, `GDelayedMessageBase`, `GException`, `GExceptionContext`

## RTTI demangled (forma lógica observável no binário)

- `GOAnnotTrapNet` — anotação de rede de trap (Trapping).
- `GODeviceNSpace` — espaço de cor do DeviceN.
- `GOSeparationSpace` — espaço de separação (Single Separation).
- `GOColorantSelection` — seleção de colorantes.
- `GOColorSpaceSupport` — suporte a manipulação de espaços de cor.
- `GOContentGenerator` — gerador de conteúdo gráfico.
- `GOAnnotPrinterMark` — anotação de marca de impressão (Printer Marks).
- `GOAnnotStamp` / `GOAnnotWatermark` — anotações genéricas.

## Observações

- O binário expõe RTTI para um conjunto grande de classes (`GO*` prefixadas) cobrindo cores, padrões, marcas, textos, XObjects, fontes, mensagens.
- A presença de `GOAnnotTrapNet` e `GOAnnotPrinterMark` RTTI no módulo indica que o módulo trata de anotações relacionadas a Trapping/Marks.
- **Não há RTTI de interfaces Qt** no módulo — o módulo é puramente C++.
- Confirmação completa de RTTI (base virtual layout, offsets) exige Ghidra headless com import do binário; a evidência aqui é de strings RTTI.