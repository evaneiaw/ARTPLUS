---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001000
nome: GridParameters
assinatura: "undefined GridParameters(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001000"
---

# LayoutParameters :: GridParameters @ 0x180001000

## Xrefs de entrada

- 18000012c  DATA  from <data>
- 180000214  DATA  from <data>
- 18000cec8  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: __cdecl LayoutParameters::GridParameters::GridParameters(void) __ptr64 */

GridParameters * __thiscall LayoutParameters::GridParameters::GridParameters(GridParameters *this)

{
                    /* 0x1000  1  ??0GridParameters@LayoutParameters@@QEAA@XZ */
  *(undefined4 *)(this + 0x10) = 1;
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x20) = 0;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined8 *)(this + 0x30) = 0;
  *(undefined4 *)(this + 0x38) = 0;
  this[0x3c] = (GridParameters)0x0;
  *(undefined8 *)(this + 0x40) = 0;
  *(undefined8 *)(this + 0x48) = 0;
  *(undefined4 *)(this + 0x50) = 0;
  *(undefined8 *)(this + 0x58) = 0;
  *(undefined4 *)(this + 0x60) = 0;
  this[100] = (GridParameters)0x0;
  *(undefined4 *)(this + 0x14) = 1;
  *(undefined8 *)(this + 0x68) = 2;
  *(undefined4 *)(this + 0x70) = 1;
  return this;
}

```
