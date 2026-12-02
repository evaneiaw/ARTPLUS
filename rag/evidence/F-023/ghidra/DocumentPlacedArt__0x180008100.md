---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x180008100
funcao: DocumentPlacedArt::PlacedArt::GetClippingObject
nome_ghidra: GetClippingObject
confianca: alta
tamanho_bytes: 0x39
id: GHIDRA-DocumentPlacedArt-0x180008100
xrefs_entrada: [0x18000F390]
xrefs_saida: []
strings: []
---

# DocumentPlacedArt::PlacedArt::GetClippingObject — `0x180008100`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Retorna o filho marcado como objeto de recorte.

## Observacoes

- Inicia em *(this+0x360) (primeiro filho) e percorre via +8 (proximo).
- Testa o slot virtual +0x20 de cada filho (IsClippingObject) e retorna o primeiro que responder true.

## Xrefs

Chamado por:
- `0x18000F390` PlaceDocument

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  ContentObject * GetClippingObject(PlacedArt * this)
 * SIZE 0x39
 * ============================================================ */

/* public: class ArtDoc::ContentObject const * __ptr64 __cdecl
   DocumentPlacedArt::PlacedArt::GetClippingObject(void)const __ptr64 */

ContentObject * __thiscall DocumentPlacedArt::PlacedArt::GetClippingObject(PlacedArt *this)

{
  ContentObject *pCVar1;
  char cVar2;
  
                    /* 0x8100  38
                       ?GetClippingObject@PlacedArt@DocumentPlacedArt@@QEBAPEBVContentObject@ArtDoc@@XZ
                        */
  pCVar1 = *(ContentObject **)(this + 0x360);
  while( true ) {
    if (pCVar1 == (ContentObject *)0x0) {
      return (ContentObject *)0x0;
    }
    cVar2 = (**(code **)(*(longlong *)pCVar1 + 0x20))(pCVar1);
    if (cVar2 != '\0') break;
    pCVar1 = *(ContentObject **)(pCVar1 + 8);
  }
  return pCVar1;
}


/* ============================================================
```
