---
modulo: DocumentMarks.dll
versao: 25.0
funcao: n/a (identidade do binário)
nome: DocumentMarks.dll
confianca: alta
xrefs: []
strings: []
---

# DocumentMarks.dll — identidade e base da análise (F-001 / Trim Marks)

Coleta estática. Nada aqui foi obtido por execução do ArtPro+.

## Arquivo analisado

| Campo | Valor |
|---|---|
| Caminho | `C:\Esko\bg_prog_artpro+_v250\ArtPro+.app\Contents\Windows\DocumentMarks.dll` |
| Tamanho | 4.922.408 bytes |
| SHA-256 | `ffa8809d294a7aa08bd2794e0b0c1e64608d898b5f7ba698a4e58a8e575bee10` |
| Arquitetura | PE32+ / x64 |
| Image base | `0x180000000` |
| Linker / compilador (DIE) | Microsoft Linker 14.41.34435 / MSVC 19.41.34435 (C++) |
| Runtime | MSVC dynamic (`VCRUNTIME140`/`MSVCP140` style) |
| Assinatura | Windows Authenticode (PKCS#7) presente |
| PDB | ausente (`Skipping PDB processing: missing PDB information`) |
| Export table | 2.268 nomes exportados, todos símbolos C++ decorados (`?…@DocumentMarks@@…`) |
| Seções | 6 (`.text`, `.rdata`, `.data`, `.pdata`, `.rsrc`, `.reloc`) |

### Seções (parse independente do header PE, confere com `DocumentMarks_AUTO_TRIAGE.md`)

| Seção | VA | VSize | RawPtr | RawSize | Entropia (triagem) |
|---|---|---|---|---|---|
| .text | 0x1000 | 0x2F99C7 | 0x400 | 0x2F9A00 | 6.362 |
| .rdata | 0x2FB000 | 0x11BEBC | 0x2F9E00 | 0x11C000 | 5.689 |
| .data | 0x417000 | 0x74AF8 | 0x415E00 | 0x71400 | 5.136 |
| .pdata | 0x48C000 | 0x1CE0C | 0x487200 | 0x1D000 | 6.256 |
| .rsrc | 0x4A9000 | 0x1E0 | 0x4A4200 | 0x200 | 4.725 |
| .reloc | 0x4AA000 | 0xAB90 | 0x4A4400 | 0xAC00 | 5.455 |

Não há packer: 6 seções, entropia de `.text` 6.36, exports legíveis, RTTI completo. A
"proteção" aparente do produto não está neste módulo como cifra de seção.

## Por que o nome do módulo não é o nome da funcionalidade

Não existe, neste binário, nenhuma string literal `Trim Marks` / `TrimMark` / `Trim Mark`.
O que existe é a família **Cut Mark**:

- `AIDynamicMarks-CutMark` — chave do mark dinâmico estilo Illustrator
- `DynamicObject_PDFPlusCutMark` — chave do objeto dinâmico PDF+
- `DM-CutMarkParams`, `DM-CutMarkParams-Offset`, `DM-CutMarkParams-SymbolDefinition`,
  `DM-CutMarkParams-Version` — parâmetros persistidos
- `DocumentMarks_CutMark_ReferenceID`, `PDFPlusCutMark_Offset`,
  `PDFPlusCutMark_OriginalReferenceName`
- classes RTTI `DocumentMarks::CutMark`, `DocumentMarks::PDFPlusCutMark`,
  `dm::CutMarkPositionGenerator`

**Mapeamento adotado (inferência, confiança alta):** a funcionalidade que o projeto chama de
*Trim Marks* (F-001) é implementada pela classe `DocumentMarks::PDFPlusCutMark` (objeto
dinâmico PDF+) e, no fluxo legado, por `DocumentMarks::CutMark`. Motivo: (a) são as únicas
classes do módulo que geram marcas de corte posicionadas nas caixas de página; (b) a
referência de posicionamento inclui `PageBox` (enum que contém TrimBox) —
`GetReferenceObject` devolve `variant<variant<PageBox, ...>, ...>`; (c) as strings de UI
associadas são "Cut Mark has invalid Orientation value" e "Cut Mark has invalid Repetition
value", não havendo outro tipo de marca de corte no módulo.

> Observação de nomenclatura: o ArtPro+ chama a marca de **Cut Mark**; o projeto a chama de
> **Trim Marks**. Esta evidência não renomeia nada no binário; apenas documenta a
> correspondência. Se o orquestrador discordar do mapeamento, o bloqueio é de spec, não de
> análise.

## Versão de referência v240

| Campo | Valor |
|---|---|
| Caminho | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentMarks.dll` |
| Tamanho | 4.841.904 bytes |
| SHA-256 | `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102` |

`strings -n 8` na v240 (12.202 strings; v250 tem 12.302) contém as mesmas chaves
`AIDynamicMarks-CutMark`, `DynamicObject_PDFPlusCutMark`, `DM-CutMarkParams*`,
`DocumentMarks_CutMark_ReferenceID`, `PDFPlusCutMark_Offset` e `Cut Mark has invalid …`.
Também aparecem as mesmas lambdas `regenerateMarkImp@PDFPlusCutMark` (nomes com hash de
compilador diferente). **Conclusão de versão:** o tipo de marca e seu pipeline de geração
existem igualmente em 24.0 e 25.0; nada nesta evidência é específico de uma versão. A
comparação foi por strings/RTTI, não por diff de função.

## Método e limites

- Análise: Ghidra 12.2 headless, JDK 25, projeto `ArtProPlus`, import padrão (uma vez).
- Export: `ExportFunctions.java` + `ExportMarksFocus.java` + `ExportDecompile.java`
  (scripts em `tools/ghidra_analysis/ghidra_scripts/`), saída em
  `rag/ghidra/exports/DocumentMarks.dll/`.
- Não houve execução do ArtPro+ nem depuração dinâmica.
- Nomes de função vêm dos exports do PE (símbolos MSVC reais), não de recuperação
  especulativa. Onde a Ghidra não aplicou o nome, a evidência diz isso.
