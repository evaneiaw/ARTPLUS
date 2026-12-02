---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x1800081E0
funcao: DocumentPlacedArt::PlacedArt::GetSeparationInfo
nome_ghidra: GetSeparationInfo
confianca: media
tamanho_bytes: 0x177
id: GHIDRA-DocumentPlacedArt-0x1800081E0
xrefs_entrada: []
xrefs_saida: [0x180008150]
strings: []
---

# DocumentPlacedArt::PlacedArt::GetSeparationInfo — `0x1800081E0`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Retorna o vetor de separacoes/tintas do conteudo colocado.

## Observacoes

- Retorna vector<ArtDoc::Separation::Entry> const*; sem chamadas internas (getter).
- Tamanho 0x293 -- contem logica de montagem, nao apenas leitura de campo.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x180008150` GetFormInstance

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> * GetSeparationInfo(PlacedArt * this)
 * SIZE 0x177
 * ============================================================ */

/* public: class std::vector<class ArtDoc::Separation::Entry,class std::allocator<class
   ArtDoc::Separation::Entry> > const * __ptr64 __cdecl
   DocumentPlacedArt::PlacedArt::GetSeparationInfo(void)const __ptr64 */

vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> * __thiscall
DocumentPlacedArt::PlacedArt::GetSeparationInfo(PlacedArt *this)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  FormPaint *this_00;
  longlong *plVar4;
  longlong *plVar5;
  longlong lVar6;
  Path *this_01;
  shared_ptr<ArtPaint::Paint_const_> *psVar7;
  shared_ptr<ArtDoc::Document> *psVar8;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar9;
  
                    /* 0x81e0  44
                       ?GetSeparationInfo@PlacedArt@DocumentPlacedArt@@QEBAPEBV?$vector@VEntry@Separation@ArtDoc@@V?$allocator@VEntry@Separation@ArtDoc@@@std@@@std@@XZ
                        */
  this_01 = GetFormInstance(this);
  if (this_01 != (Path *)0x0) {
    psVar7 = ArtDoc::Fillable::GetFillPaint((Fillable *)this_01);
    this_00 = *(FormPaint **)psVar7;
    if (*(longlong *)(psVar7 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar7 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar4 = *(longlong **)(psVar7 + 8);
    psVar8 = ArtPaint::FormPaint::GetDocumentReference(this_00);
    if (*(longlong *)(psVar8 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar8 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar5 = *(longlong **)(psVar8 + 8);
    if (*(Document **)psVar8 != (Document *)0x0) {
      pvVar9 = ArtDoc::Document::GetSeparationInfo(*(Document **)psVar8);
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar5 + 1;
        lVar6 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
      if (plVar4 != (longlong *)0x0) {
        LOCK();
        plVar5 = plVar4 + 1;
        lVar6 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*plVar4)(plVar4);
          LOCK();
          piVar1 = (int *)((longlong)plVar4 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar4 + 8))();
          }
        }
      }
      return pvVar9;
    }
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar5 + 1;
      lVar6 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar5 = plVar4 + 1;
      lVar6 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))();
        }
      }
    }
  }
  return (vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *)0x0;
}


/* ============================================================
```
