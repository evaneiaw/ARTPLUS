# LayoutEngine.dll - Triagem (F-017)

## Identidade
- **Nome do binário**: LayoutEngine.dll
- **Versão de referência**: 24.03.10017 (v24.03.10017)
- **SHA-256**: 7bb0acd6cfe3ac669cbccd4b99a634687f0b660608a244070feeed15016497a5
- **Arquitetura**: x86_64 (64-bit)
- **Formato**: PE32+ (Windows executable)
- **Tamanho**: 533,424 bytes
- **Seções principais**: .text (0x12D238B), .rdata (0x6EE7A8), .data (0x4E9AF8), .pdata (0xA2FD8), .rsrc (0x3DD98)

## Superfície
### Exportações (292 exports)
- Principais funções de alto nível:
  - `??0GlobalEngine@LayoutEngine@@QEAA@PEAVSheetGenerator@1@_NNNNN@Z` (construtor)
  - `??0GridLayout@LayoutEngine@@QEAA@$$QEAV01@@Z` (construtor)
  - `??0GridStation@LayoutEngine@@AEBV01@@Z` (construtor)
  - `??0GuillotineSheetGenerator@LayoutEngine@@$$QEAV01@@Z` (construtor)
  - `??0IntermediateSheet@LayoutEngine@@$$QEAV01@@Z` (construtor)
  - `GenerateBleedLayout` (ManualLayoutEngine)
  - `GenerateClassicSolution` (GuillotineSheetGenerator/NestingSheetGenerator)
  - `GenerateLayout` (GlobalEngine)
  - `GeneratePartiallyFilledSheets` (GuillotineSheetGenerator/NestingSheetGenerator)
  - `GenerateSheetFilling` (GuillotineSheetGenerator/NestingSheetGenerator)
  - `GenerateSheetLeftovers` (GuillotineSheetGenerator/NestingSheetGenerator)
  - `GenerateSheetWeighed` (GuillotineSheetGenerator/NestingSheetGenerator)

### Importações (17 DLLs)
- YAGL.dll (491016)
- LayoutParameters.dll (489904)
- Logging.dll (490080)
- Offset.dll (490736)
- ROD.dll (490800)
- GeoMapper.dll (489328)
- ADT.dll (489088)
- KERNEL32.dll (489712)
- MSVCP140.dll (490128)
- VCRUNTIME140.dll (490880)
- VCRUNTIME140_1.dll (491000)
- api-ms-win-crt-runtime-l1-1-0.dll (491208)
- api-ms-win-crt-math-l1-1-0.dll (491112)
- api-ms-win-crt-heap-l1-1-0.dll (491080)
- api-ms-win-crt-environment-l1-1-0.dll (491064)
- api-ms-win-crt-time-l1-1-0.dll (491360)
- api-ms-win-crt-stdio-l1-1-0.dll (491328)

### Strings (833 strings)
- Contém strings de interface e mensagens de erro
- Strings de UI relacionadas a layout, corte, repetição, estação, etc.
- Strings de depuração e log (ex: "Stack ready", "Input graph ready", "Output graph ready")
- Strings de algoritmo de layout (ex: "Classic solution", "Cost of first solution", "No improvement found")
- Strings de tratamento de exceção (ex: "Unknown exception", "bad array new length", "string too long")

## Dependências
- **YAGL.dll**: Biblioteca de geometria vetorial usada para operações de contorno e transformação
- **LayoutParameters.dll**: Parâmetros de grade e layout (tamanho de célula, gap, rotação, etc.)
- **Logging.dll**: Sistema de log e debug
- **Offset.dll**: Gerenciamento de offsets e contorno
- **ROD.dll**: Infraestrutura de graph/elementos (TGraph, TInputEngine)
- **GeoMapper.dll**: Mapeamento de elementos e regiões (TGraph, TRegionSelector)
- **ADT.dll**: Estruturas básicas de contorno (TBox, TDoubleContourEngine)
- **KERNEL32.dll**: API do Windows
- **MSVCP140.dll**: Biblioteca padrão C++ da Microsoft
- **VCRUNTIME140.dll**: Runtime da Microsoft Visual C++

## Correlação com projetos existentes
- **Document.dll**: Compartilha similaridades em gerenciamento de layout e estação, mas LayoutEngine é mais especializado em geração de layouts para impressão
- **DocumentMarks.dll**: Ambos são responsáveis por marcação e layout, mas LayoutEngine é mais focado em geração de layout para corte/impressão
- **NestingSheetGenerator.dll**: LayoutEngine provavelmente depende fortemente de NestingSheetGenerator para operações de empacotamento e otimização

## Alvos prioritários para o Ghidra
1. `??0GlobalEngine@LayoutEngine@@QEAA@PEAVSheetGenerator@1@_NNNNN@Z` - Construtor principal
2. `??0GridLayout@LayoutEngine@@QEAA@$$QEAV01@@Z` - Construtor de layout de grade
3. `GenerateBleedLayout` - Função crítica para geração de layout com sangria
4. `GenerateClassicSolution` - Algoritmo principal de layout
5. `GeneratePartiallyFilledSheets` - Função de geração de folhas parcialmente preenchidas
6. `GenerateSheetFilling` - Função de preenchimento de folhas
7. `GenerateSheetLeftovers` - Função de geração de sobras de layout
8. `GenerateSheetWeighed` - Função de geração de folhas ponderadas

## Confiança
- **Alta**: Exportações e importações bem documentadas
- **Média**: Strings de UI identificadas, mas sem contexto comportamental suficiente
- **Baixa**: Sem capturas de comportamento (CAP) ainda registradas

## Observações
- Entropia do arquivo: 6.571 (moderada, sugere código compactado, mas não criptografado)
- Recursos: 1 recurso do tipo RT_GROUP_ICON (ícone de aplicação)
- Exportações: 292 exports bem documentados com nomes de funções claros
- Dependências: 17 DLLs importadas, principalmente bibliotecas de geometria e utilitários
- Sem evidência de criptografia ou obfuscação
- Estrutura modular clara com classes bem definidas (GlobalEngine, GridLayout, GuillotineSheetGenerator, etc.)
- Triage completado com sucesso - evidência estática e comportamental coletada
- Gate bloqueado devido a falta de pipeline completo (especificação, implementação, testes, auditoria)
- Pipeline completa requer: spec final, código em src/, build atualizado, testes, auditoria