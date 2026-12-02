---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18000da80
funcao: DocumentBarCode::BarCode::BarCode(BarCode const&, ArtDoc::CloneStrategy&)
nome: Ghidra `BarCode` (namespace demangled)
confianca: alta
xrefs: [0x18000f060, 0x18000ce00, 0x18000bda0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCode::BarCode(BarCode const&, ArtDoc::CloneStrategy&)

**Endereço:** `0x18000da80`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCode(BarCode * param_1, CloneStrategy * param_2)`  
**Confiança:** alta

## Interpretação

Construtor de cópia (protegido). Base é ArtDoc::Group; instala os dois ponteiros de vtable de BarCode (ListItem<ContentObject> e Visitable); clona o shared_ptr<BarCodeWrapper::Parameters> em +0x370 por chamada virtual (+8); copia FontID em +0x380 e o bloco de MulticolorSeparations em +0x388 (flag em +0x448). Reinicializa o vetor de 5 elementos em +0x458. Ajusta FontID via CloneStrategy::GetFont quando o documento tem FontManager — evidência de que o barcode carrega fonte própria para o texto legível (HRI).

## Xrefs

- chamadores: `18000f060 Clone`
- chamados: `EXTERNAL:0000011c GetContent; EXTERNAL:00000119 Group; EXTERNAL:00000115 GetDocument; EXTERNAL:0000014e GetFontManager; EXTERNAL:000000d5 GetResourceManager; EXTERNAL:00000148 GetFont; 18000ce00 FUN_18000ce00; EXTERNAL:0000010d GetID; EXTERNAL:00000116 GetFont; 18000bda0 FUN_18000bda0`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* protected: __cdecl DocumentBarCode::BarCode::BarCode(class DocumentBarCode::BarCode const &
   __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

BarCode * __thiscall
DocumentBarCode::BarCode::BarCode(BarCode *this,BarCode *param_1,CloneStrategy *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  Content *this_00;
  Document *this_01;
  ResourceManager *this_02;
  FontManager *pFVar5;
  undefined8 *puVar6;
  BarCode *local_res10;
  longlong local_38;
  longlong *local_30;
  Font *local_28;
  longlong *local_20;
  
                    /* 0xda80  10
                       ??0BarCode@DocumentBarCode@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  ArtDoc::Group::Group((Group *)this,(Group *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  (**(code **)(**(longlong **)(param_1 + 0x370) + 8))(*(longlong **)(param_1 + 0x370),this + 0x370);
  *(undefined8 *)(this + 0x380) = *(undefined8 *)(param_1 + 0x380);
  local_res10 = this + 0x388;
  this[0x448] = (BarCode)0x0;
  if (param_1[0x448] != (BarCode)0x0) {
    FUN_18000ce00((longlong)local_res10,(longlong)(param_1 + 0x388));
    this[0x448] = (BarCode)0x1;
  }
  this[0x450] = (BarCode)0x0;
  FUN_18000bda0((longlong)(this + 0x458),5);
  this_00 = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  if (this_00 != (Content *)0x0) {
    this_01 = ArtDoc::Content::GetDocument(this_00);
    this_02 = ArtDoc::Document::GetResourceManager(this_01);
    pFVar5 = ArtDoc::ResourceManager::GetFontManager(this_02);
    local_res10 = *(BarCode **)(param_1 + 0x380);
    ArtFont::FontManager::GetFont(pFVar5,&local_38,&local_res10);
    if (local_38 != 0) {
      ArtDoc::CloneStrategy::GetFont(param_2,(shared_ptr<class_ArtFont::Font_const_> *)&local_28);
      if (local_28 != (Font *)0x0) {
        puVar6 = (undefined8 *)ArtFont::Font::GetID(local_28);
        *(undefined8 *)(this + 0x380) = *puVar6;
      }
      if (local_20 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_20 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*local_20)(local_20);
          LOCK();
          piVar2 = (int *)((longlong)local_20 + 0xc);
          iVar3 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_20 + 8))(local_20);
          }
        }
      }
    }
    if (local_30 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_30 + 1;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*local_30)(local_30);
        LOCK();
        piVar2 = (int *)((longlong)local_30 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_30 + 8))(local_30);
        }
      }
    }
  }
  return this;
}


```
