# PDFObjectLayer.dll — Strings de UI e funções relevantes (F-010)

- **Binary**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\PDFObjectLayer.dll`
- **SHA-256**: `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0`
- **Fonte de strings**: `rag/sources/PDFObjectLayer_strings_v240.txt` (strings64 -n 8, UTF-16LE)

## Strings de UI / marcadores

### Printer Marks
- `Printer Marks`

### Trapping
- `Trapping`
- `?GetInfoDictTrappedFlag@GODocument@@...`
- `?SetTrappedFlag@GODocument@@...`
- `?GetTrappedFlag@GODocument@@...`
- `?GetXMPTrappedFlag@GODocument@@...`
- `?SetXMPTrappedFlagValue@GODocument@@...`
- `?GetInfoDictTrappedFlagValue@GODocument@@...`
- `?SetInfoDictTrappedFlagValue@GODocument@@...`
- `?GetInfoDictTrappedFlag@GODocument@@...`
- `?GetInfoDictTrappedFlagValue@GODocument@@...`
- `TrapNet` (anotação GOAnnotTrapNet — rede de trap)

### Separation
- `Separation`
- `Separation: %1 (Registration color)`
- `Separation: %1 (Process color)`
- `Separation: %1 (Spot color)`
- `Separation: %1 (Non-printing)`
- `Separation (Registration color)`
- `Separation (Process color)`
- `Separation (Spot color)`
- `Separation (Non-printing)`
- `SeparationSimulation`
- `SeparationColorSpaceName` (via `?GetSeparationColorSpaceName@GOColorSpaceSupport@@...`)
- `ColorantName` (via `?GetColorantName@GOSeparationSpace@@...`)
- `ColorantNames` (via `?GetColorantNames@GODeviceNSpace@@...`, `?SetColorantNames@...`)
- `ColorantSpace` (via `?GetColorantSpace@...`, `?SetColorantSpace@...`)
- `RemoveColorantSpace` (via `?RemoveColorantSpace@...`)
- `HasColorant` (via `?HasColorant@...`)
- `ReplaceColorantSpaces` (via `?ReplaceColorantSpaces@...`)

### DeviceN / NChannel
- `DeviceN (Multiple process colors)`
- `DeviceN (Multiple spot colors)`
- `DeviceN (Spot + process colors)`
- `DeviceN (Non-printing)`
- `NChannel (Multiple process colors)`
- `NChannel (Multiple spot colors)`
- `NChannel (Spot + process colors)`
- `NChannel (Non-printing)`
- `Spot Color`
- `?IsNChannel@GODeviceNSpace@@...`
- `?IsNChannelColorSpace@GOColorSpaceSupport@@...`
- `?RemoveAllNChannelData@GODeviceNSpace@@...`
- `?RemoveNChannelType@GODeviceNSpace@@...`

### Colored / Uncolored Pattern
- `ColoredPattern` (RTTI: `GOColoredTilingColorSpace`)
- `UncoloredPattern` (RTTI: `GOUncoloredTilingColorSpace`)
- `UncoloredTilingPattern` (string)
- `EmptyPattern` (RTTI: `GOEmptyPatternColorSpace`)
- `TilingPattern` (RTTI: `GOTilingPatternContent`, `GOTilingPatternResource`)

### Annotation / Mark classes
- `GOAnnotPrinterMark` (RTTI presente)
- `GOAnnotStamp` (RTTI presente)
- `GOAnnotWatermark` (RTTI presente)
- `GOAnnotTrapNet` (RTTI presente)
- `GOMark` (RTTI presente)
- `GOMarkable` (RTTI presente)
- `GOAnnotInk`, `GOAnnotLink`, `GOAnnotMarkup`, `GOAnnotScreen` (RTTI presente)

## Funções / símbolos relevantes (exportados, mangled)

### DeviceN / Separation creation
- `?CreateSeparationSpace@GOObjectFactory@@QEAAPEAVGOSeparationSpace@@AEBVGADoc@@AEBVGBuffer@@AEBV?$GSharedObject@VGOFunction@@@@AEBV?$GSharedObject@VGOUniformColorSpace@@@@@Z`
- `?CreateSeparationSpace@GOObjectFactory@@QEAAPEAVGOSeparationSpace@@AEBVGADoc@@AEBVGBuffer@@N@Z`
- `?CreateSeparationSpace@GOObjectFactory@@QEAAPEAVGOSeparationSpace@@AEBVGADoc@@AEBVGBuffer@@NNN@Z`
- `?CreateSeparationSpace@GOObjectFactory@@QEAAPEAVGOSeparationSpace@@AEBVGADoc@@AEBVGBuffer@@NNNN@Z`
- `?CreateSeparationSpaceWithLabAlternate@GOObjectFactory@@QEAAPEAVGOSeparationSpace@@AEBVGADoc@@AEBVGBuffer@@NNN@Z`
- `?CreateTrueColorSpec@GODeviceNSpace@@UEBAPEAVGOColorSpec@@AEBVGOColorValue@@@Z`
- `?CreateTrueColorSpec@GOSeparationSpace@@UEBAPEAVGOColorSpec@@AEBVGOColorValue@@@Z`
- `?CreateDefaultColorValue@GODeviceNSpace@@UEBAPEAVGOColorValue@@XZ`
- `?CreateDefaultColorValue@GOSeparationSpace@@UEBAPEAVGOColorValue@@XZ`
- `?GetCMYKDeviceNSpace@GOObjectFactory@@QEAAPEAVGODeviceNSpace@@AEBVGADoc@@@Z`
- `?GetColorantSpace@GODeviceNSpace@@UEBAPEAVGOSeparationSpace@@AEBVGBuffer@@@Z`
- `?GetColorantSpace@GOSeparationSpace@@UEBAPEAV1@AEBVGBuffer@@@Z`
- `?SetColorantSpace@GODeviceNSpace@@QEAAXPEBVGOSeparationSpace@@@Z`
- `?GetColorantName@GOSeparationSpace@@QEBAXAEAVGBuffer@@@Z`
- `?GetColorantNames@GODeviceNSpace@@UEBAXAEAV?$GTable@VGBuffer@@@@@Z`
- `?GetColorantNames@GOSeparationSpace@@UEBAXAEAV?$GTable@VGBuffer@@@@@Z`
- `?SetColorantNames@GODeviceNSpace@@UEAAXAEBV?$GTable@VGBuffer@@@@@Z`
- `?SetColorantNames@GOSeparationSpace@@UEAAXAEBV?$GTable@VGBuffer@@@@@Z`
- `?GetColorantsDict@GODeviceNSpace@@QEBA?AVGAObject@@XZ`
- `?GetProcessDict@GODeviceNSpace@@QEBA?AVGAObject@@XZ`
- `?HasColorant@GODeviceNSpace@@QEBA_NAEBVGBuffer@@@Z`
- `?HasNonTrivialProcessDict@GODeviceNSpace@@QEBA_NXZ`
- `?RemoveColorantSpace@GODeviceNSpace@@QEAAXAEBVGBuffer@@@Z`
- `?ReplaceColorantSpaces@GODeviceNSpace@@QEAAXAEBV?$GDict@VGBuffer@@V?$GSharedObject@VGOSeparationSpace@@@@@@@Z`
- `?RenameSpotColors@GODeviceNSpace@@UEAA_NAEBV?$GDict@VGBuffer@@V1@@@@Z`
- `?RenameSpotColors@GOSeparationSpace@@UEAA_NAEBV?$GDict@VGBuffer@@V1@@@@Z`
- `?RemapCMYKProcessColorComponents@GODeviceNSpace@@AEAAXAEAVGADict@@@Z`
- `?RemapProcessColors@GODeviceNSpace@@QEAA?AW4DidChange@1@XZ`
- `?GetProcessComponents@GODeviceNSpace@@QEBA_NAEAV?$GTable@VGBuffer@@@@@Z`
- `?GetCleanedColorantsTable@GOColorSpaceSupport@@YAXAEBVGODeviceNSpace@@AEAV?$GTable@VGBuffer@@@@@Z`
- `?GetCleanedColorantsTable@GOColorSpaceSupport@@YAXAEBVGODeviceNSpace@@PEBVGOColorValue@@AEAV?$GTable@VGBuffer@@@@AEAV?$GTable@N@@@Z`
- `?GetDeviceNColorSpaceName@GOColorSpaceSupport@@YAXPEBVGODeviceNSpace@@AEAVGString@@@Z`
- `?GetSeparationColorSpaceName@GOColorSpaceSupport@@YAXPEBVGOSeparationSpace@@AEAVGString@@_N@Z`
- `?IsSpotColor@GOColorSpaceSupport@@YA_NAEBVGOSeparationSpace@@@Z`
- `?IsNChannelColorSpace@GOColorSpaceSupport@@YA_NAEBVGOColorSpaceResource@@@Z`
- `?IsNChannel@GODeviceNSpace@@QEBA_NXZ`
- `?RemoveAllNChannelData@GODeviceNSpace@@QEAA?AW4DidChange@1@XZ`
- `?RemoveNChannelType@GODeviceNSpace@@QEAAXXZ`
- `?AdjustRange@GODeviceNSpace@@UEBAXPEAVGOColorValue@@@Z`
- `?AdjustRange@GOSeparationSpace@@UEBAXPEAVGOColorValue@@@Z`
- `?GetRange@GODeviceNSpace@@UEBAJAEAV?$GTable@UGOColorSpaceRange@@@@@Z`
- `?GetRange@GOSeparationSpace@@UEBAJAEAV?$GTable@UGOColorSpaceRange@@@@@Z`
- `?GetNrComponents@GODeviceNSpace@@UEBAJXZ`
- `?GetNrComponents@GOSeparationSpace@@UEBAJXZ`
- `?GetMixingHints@GODeviceNSpace@@QEBA?AV?$optional@VGOMixingHints@@@std@@XZ`
- `?GetTrueColorSpace@GODeviceNSpace@@UEBAPEBVGOColorSpaceResource@@XZ`
- `?GetTrueColorSpace@GOSeparationSpace@@UEBAPEBVGOColorSpaceResource@@XZ`
- `?GetType@GODeviceNSpace@@UEBA?AW4ColorSpaceType@GOColorSpaceResource@@XZ`
- `?GetType@GOSeparationSpace@@UEBA?AW4ColorSpaceType@GOColorSpaceResource@@XZ`
- `?GetClassType@GODeviceNSpace@@SAAEBVGOObjectType@@XZ`
- `?GetClassType@GOSeparationSpace@@SAAEBVGOObjectType@@XZ`
- `?GetObjectType@GODeviceNSpace@@UEBAAEBVGOObjectType@@XZ`
- `?GetObjectType@GOSeparationSpace@@UEBAAEBVGOObjectType@@XZ`
- `?IsEquivalent@GODeviceNSpace@@UEBA_NAEBVGOColorSpaceResource@@@Z`
- `?IsEquivalent@GOSeparationSpace@@UEBA_NAEBVGOColorSpaceResource@@@Z`
- `?MakeCompatibleValue@GODeviceNSpace@@UEBAPEAVGOColorValue@@PEAV2@@Z`
- `?MakeCompatibleValue@GOSeparationSpace@@UEBAPEAVGOColorValue@@PEAV2@@Z`
- `?Accept@GODeviceNSpace@@UEAAXAEAVGOVisitor@@@Z`
- `?Accept@GOSeparationSpace@@UEAAXAEAVGOVisitor@@@Z`
- `?CreateClone@GODeviceNSpace@@UEBAPEAVGOObject@@AEAVGOCloneStrategy@@@Z`
- `?CreateClone@GOSeparationSpace@@UEBAPEAVGOObject@@AEAVGOCloneStrategy@@@Z`

### Trapping / Trapped flag
- `?GetInfoDictTrappedFlag@GODocument@@QEBA?AW4GOTrappedFlag@1@XZ`
- `?GetInfoDictTrappedFlag@GODocument@@QEBA_NAEAW4GOTrappedFlag@1@@Z`
- `?GetTrappedFlag@GODocument@@QEBA?AW4GOTrappedFlag@1@XZ`
- `?SetTrappedFlag@GODocument@@QEAAXW4GOTrappedFlag@1@@Z`
- `?GetXMPTrappedFlag@GODocument@@QEBA?AW4ErrorCode@GOXMPMetadataResult@@AEAW4GOTrappedFlag@1@@Z`
- `?GetXMPTrappedFlag@GODocument@@QEBA?AW4GOTrappedFlag@1@XZ`
- `?GetInfoDictTrappedFlagValue@GODocument@@AEBA_NAEAVGBuffer@@@Z`
- `?SetInfoDictTrappedFlagValue@GODocument@@AEAAXAEBVGBuffer@@@Z`
- `?GetXMPTrappedFlagValue@GODocument@@AEBA?AW4ErrorCode@GOXMPMetadataResult@@AEAVGBuffer@@@Z`
- `?SetXMPTrappedFlagValue@GODocument@@AEAAXAEBVGBuffer@@@Z`
- `??0GOAnnotTrapNet@@AEAA@AEBVGADict@@@Z`
- `??0GOAnnotTrapNet@@AEAA@AEBVGADoc@@AEBV?$GRectBase@N@@@Z`
- `??1GOAnnotTrapNet@@UEAA@XZ`

### Printer marks / annotations
- `??0GOAnnotPrinterMark@@...` (construtor presente)
- `GOAnnotStamp`, `GOAnnotWatermark`, `GOMark`, `GOMarkable` (RTTI presente)
- `?GetBookmarks@GODocument@@QEBAPEAVGOBookmark@@_N@Z`
- `?RemoveBookmarks@GODocument@@QEAAXXZ`

### Color space / colorant support
- `GOColorSpaceResource`, `GOUniformColorSpace`, `GOCalibratedColorSpace`, `GODeviceColorSpace`, `GOSpecialColorSpace`, `GOPatternColorSpace`, `GOTilingColorSpace`, `GOShadingColorSpace`, `GOEmptyPatternColorSpace`
- `GOColoredTilingColorSpace`, `GOUncoloredTilingColorSpace`
- `GOColorValue`, `GOColorNValue`, `GOColorPalette`, `GOColorState`
- `GOCMYKValue`, `GORGBValue`, `GOLabValue`, `GOTintValue`
- `GOHalftone`
- `GOMixingHints`

### Location / colorant stack
- `?GetCurrentDeviceNSpace@GOLocation@@SAPEAVGODeviceNSpace@@XZ`
- `?GetLocation@GOLocation@@...`
- `sDeviceNStack@GOLocation@@0V?$GTable@PEAVGODeviceNSpace@@@@A`

## Observações

- A presença de strings de UI (`Printer Marks`, `Trapping`, `Separation`, `Spot Color`, `DeviceN`, `NChannel`, `ColoredPattern`, `UncoloredPattern`) é **evidência de que o módulo lida com estes conceitos no nível de modelo de dados PDF** (espaços de cores, anotações, flags de documento).
- Não se pode inferir daqui que o módulo implementa a UI/edição de trapping ou marks; apenas que o modelo de dados PDF (espaços de cores, anotações, flags de documento) contém estes conceitos.
- O módulo **não contém strings de menu/tooltips de UI de alto nível** (não é um módulo de interface); é uma biblioteca de modelo de dados PDF (`GO*` classes). Strings de UI de alto nível provavelmente estão em `PDFObjectViewLayer.dll` ou `PDFObjectActionViewLayer.dll`.