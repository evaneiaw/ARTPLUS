---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x1800657D0
funcao: DocumentWarp::RegenerateGridObject
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180042A00 GetGridInfo, 0x180029AB0 FUN_ (filtro de import profile), 0x18002B890 FUN_ (le import profile), 0x1800532B0 ValidateImportProfile]
strings: []
---

# DocumentWarp::RegenerateGridObject — 0x1800657D0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x1800657D0` |
| Nome Ghidra | `DocumentWarp::RegenerateGridObject` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
void __cdecl DocumentWarp::RegenerateGridObject(DocumentWarp::GridObject&)
```

## Xrefs

- `0x180042A00 GetGridInfo`
- `0x180029AB0 FUN_ (filtro de import profile)`
- `0x18002B890 FUN_ (le import profile)`
- `0x1800532B0 ValidateImportProfile`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
  GridObject::GetGridInfo(param_1)                 // grade atual do GridObject
  FUN_180029ab0(&local_1c8)                        // captura ImportProfile do documento
  FUN_18002b890(&local_1c8, ..., &str, ...)        // configura/valida profile
  ValidateImportProfile(...)
  DocumentEdit::Delete(pCVar6)                     // apaga conteudo derivado antigo
  DocumentEdit::InsertNewObjectOnTop(pCVar6, (Group*)param_1, false)
  DocumentEdit::SetSeparationInfo(documento, ...)  // reaplica separacoes

Reconstroi a representacao visual/hospedeira do GridObject depois de mudar a grade.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
