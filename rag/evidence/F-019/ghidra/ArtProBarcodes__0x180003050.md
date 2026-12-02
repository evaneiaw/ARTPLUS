---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180003050
funcao: barCode::barCode / barCode (classe base)
nome: Ghidra `barCode` (namespace demangled)
confianca: media
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# barCode::barCode / barCode (classe base)

**Endereço:** `0x180003050`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `undefined __thiscall barCode(barCode * param_1)`  
**Confiança:** media

## Interpretação

Rotina da classe base barCode (vtable em 0x180063d08, barData irmã em 0x180063d40). Ver corpo no arquivo para o trecho exato; usado como base comum dos tipos bar*Typ (barean13Typ, barcodabarTyp, baritfTyp...).

## Xrefs

- chamadores: ``
- chamados: ``

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: __cdecl barCode::barCode(class barCode const & __ptr64) __ptr64 */

barCode * __thiscall barCode::barCode(barCode *this,barCode *param_1)

{
                    /* 0x3050  25  ??0barCode@@QEAA@AEBV0@@Z
                       0x3050  26  ??0barCode@@QEAA@XZ */
  *(undefined ***)this = _vftable_;
  return this;
}


```
