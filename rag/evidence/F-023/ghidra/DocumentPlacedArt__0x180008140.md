---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x180008140
funcao: DocumentPlacedArt::PlacedArt::GetClippingPageBox
nome_ghidra: GetClippingPageBox
confianca: alta
tamanho_bytes: 0x7
id: GHIDRA-DocumentPlacedArt-0x180008140
xrefs_entrada: [0x18000CEC0, 0x18000E9C0]
xrefs_saida: []
strings: []
---

# DocumentPlacedArt::PlacedArt::GetClippingPageBox — `0x180008140`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Leitor trivial da caixa de recorte.

## Observacoes

- Retorna *(PageBox*)(this+0x370); o mesmo offset que Clone copia.

## Xrefs

Chamado por:
- `0x18000CEC0` FUN_18000cec0
- `0x18000E9C0` FUN_18000e9c0

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  PageBox GetClippingPageBox(PlacedArt * this)
 * SIZE 0x7
 * ============================================================ */

/* public: enum ArtDoc::PageBox __cdecl DocumentPlacedArt::PlacedArt::GetClippingPageBox(void)const
   __ptr64 */

PageBox __thiscall DocumentPlacedArt::PlacedArt::GetClippingPageBox(PlacedArt *this)

{
                    /* 0x8140  39
                       ?GetClippingPageBox@PlacedArt@DocumentPlacedArt@@QEBA?AW4PageBox@ArtDoc@@XZ
                        */
  return *(PageBox *)(this + 0x370);
}


/* ============================================================
```
