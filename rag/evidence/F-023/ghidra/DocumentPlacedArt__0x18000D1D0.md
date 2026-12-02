---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x18000D1D0
funcao: DocumentPlacedArt::PlacedArtModule::PlacedArtModule
nome_ghidra: PlacedArtModule
confianca: alta
tamanho_bytes: 0x84
id: GHIDRA-DocumentPlacedArt-0x18000D1D0
xrefs_entrada: []
xrefs_saida: [0x1800128D0, 0x18000CE20]
strings: ["Placed Art module"]
---

# DocumentPlacedArt::PlacedArtModule::PlacedArtModule — `0x18000D1D0`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Construtor do modulo; liga nome, ID e registro de tipos.

## Observacoes

- Chama FUN_1800128d0 (registro PLACEDART/IMAGES).
- Chama FUN_18000ce20.
- GetName@0x18000d470 retorna "Placed Art module"; kModuleID em 0x180018b18.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x1800128D0` FUN_1800128d0
- `0x18000CE20` FUN_18000ce20

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  undefined PlacedArtModule(PlacedArtModule * this)
 * SIZE 0x84
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArtModule::PlacedArtModule(void) __ptr64 */

PlacedArtModule * __thiscall
DocumentPlacedArt::PlacedArtModule::PlacedArtModule(PlacedArtModule *this)

{
  LinksCategory *pLVar1;
  int in_EDX;
  
                    /* 0xd1d0  11  ??0PlacedArtModule@DocumentPlacedArt@@QEAA@XZ */
  if (in_EDX != 0) {
    *(undefined1 **)this = &_vbtable_;
    ArtDoc::Module::Module((Module *)(this + 0x10));
  }
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x10;
  FUN_18000ce20();
  pLVar1 = ArtDoc::GetLinksCategory();
  FUN_1800128d0(pLVar1);
  pLVar1 = ArtDoc::GetLinksCategory();
  VariableEngine::CCategoryPool::RegisterCategory((CDataCategory *)pLVar1,true);
  return this;
}


/* ============================================================
```
