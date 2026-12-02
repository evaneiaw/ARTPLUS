---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x18000E390
funcao: DocumentPlacedArt::SetClippingPageBox
nome_ghidra: SetClippingPageBox
confianca: media
tamanho_bytes: 0x490
id: GHIDRA-DocumentPlacedArt-0x18000E390
xrefs_entrada: []
xrefs_saida: [0x180008150, 0x18000DCE0, 0x18000E280, 0x18000DB40]
strings: ["Unrecognized page box"]
---

# DocumentPlacedArt::SetClippingPageBox — `0x18000E390`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Aplica a caixa de pagina escolhida como recorte, propagando para todos os PlacedArt do Content.

## Observacoes

- Assinatura: vector<uint64> SetClippingPageBox(Content&, const function<bool(const PlacedArt&)>&, PageBox).
- Retorna vector<uint64> -> devolve os IDs dos objetos afetados.
- Sem chamadores internos: API exportada.
- Usa dois lambdas distintos (RTTI: <lambda_1>/<lambda_2> de ?1??SetClippingPageBox@) -> filtro + aplicacao.
- Chama FUN_18000dce0 e FUN_18000db40 (auxiliares de travessia/aplicacao).

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x180008150` GetFormInstance
- `0x18000DCE0` FUN_18000dce0
- `0x18000E280` SetClippingCompound
- `0x18000DB40` FUN_18000db40

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  vector<unsigned___int64,std::allocator<unsigned___int64>_> SetClippingPageBox(Content * param_1, function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)> * param_2, PageBox param_3)
 * SIZE 0x490
 * ============================================================ */

/* class std::vector<unsigned __int64,class std::allocator<unsigned __int64> > __cdecl
   DocumentPlacedArt::SetClippingPageBox(class ArtDoc::Content & __ptr64,class std::function<bool
   __cdecl(class DocumentPlacedArt::PlacedArt const & __ptr64)> const & __ptr64,enum
   ArtDoc::PageBox) */

Content * __cdecl
DocumentPlacedArt::SetClippingPageBox
          (Content *param_1,
          function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)> *param_2,
          PageBox param_3)

{
  int *piVar1;
  int iVar2;
  FormPaint *this;
  undefined8 *puVar3;
  double dVar4;
  double dVar5;
  longlong lVar6;
  longlong *plVar7;
  Document *pDVar8;
  ContentAction *pCVar9;
  ActionList *pAVar10;
  Action *pAVar11;
  Path *this_00;
  shared_ptr<ArtPaint::Paint_const_> *psVar12;
  undefined8 uVar13;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar14;
  double *pdVar15;
  shared_ptr<YAGL::Compound_const_> *psVar16;
  undefined8 *puVar17;
  undefined4 in_register_00000084;
  PageBox in_R9D;
  longlong *plVar18;
  Action *local_250;
  Action *local_248;
  ContentAction *local_240;
  FormPaint *local_238;
  longlong *local_230;
  undefined8 local_228;
  double dStack_220;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *local_218;
  double dStack_210;
  undefined4 local_208;
  undefined4 uStack_204;
  double dStack_200;
  double local_1f8;
  double dStack_1f0;
  double local_1e8;
  double dStack_1e0;
  Action **local_1d8;
  double dStack_1d0;
  undefined8 local_1c8;
  double dStack_1c0;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_1b8 [16];
  undefined1 local_1a8 [8];
  longlong *local_1a0;
  ActionGroupCreator local_198 [16];
  undefined **local_188 [7];
  undefined ***local_150;
  undefined **local_148 [7];
  undefined ***local_110;
  longlong local_108 [7];
  undefined8 local_d0;
  undefined8 local_c8;
  double dStack_c0;
  undefined8 local_b8;
  double dStack_b0;
  Transformable local_a8 [112];
  
                    /* 0xe390  49
                       ?SetClippingPageBox@DocumentPlacedArt@@YA?AV?$vector@_KV?$allocator@_K@std@@@std@@AEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVPlacedArt@DocumentPlacedArt@@@Z@3@W4PageBox@5@@Z
                        */
  pDVar8 = ArtDoc::Content::GetDocument((Content *)param_2);
  ArtDoc::ActionGroupCreator::ActionGroupCreator(local_198,pDVar8,false,false);
  pCVar9 = (ContentAction *)FUN_1800148d8(0xc0);
  local_240 = pCVar9;
  if (pCVar9 == (ContentAction *)0x0) {
    local_250 = (Action *)0x0;
  }
  else {
    local_248 = (Action *)local_188;
    local_188[0] = std::
                   _Func_impl_no_alloc<`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'::`2'::<lambda_2>,void,DocumentPlacedArt::PlacedArt*___ptr64,ArtDoc::PageBox>
                   ::vftable;
    local_150 = local_188;
    local_238 = (FormPaint *)local_148;
    local_148[0] = std::
                   _Func_impl_no_alloc<`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'::`2'::<lambda_1>,ArtDoc::PageBox,DocumentPlacedArt::PlacedArt*___ptr64>
                   ::vftable;
    local_110 = local_148;
    local_218 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)local_108;
    local_d0 = 0;
    puVar17 = *(undefined8 **)(CONCAT44(in_register_00000084,param_3) + 0x38);
    if (puVar17 != (undefined8 *)0x0) {
      local_d0 = (**(code **)*puVar17)(puVar17,local_108);
    }
    local_250 = (Action *)
                FUN_18000dce0(pCVar9,(longlong *)param_2,local_108,(longlong *)local_148,
                              (longlong *)local_188,in_R9D,0x10,0x80);
  }
  local_218 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)&local_250;
  pAVar10 = ArtDoc::Action::GetActionList(local_250);
  local_248 = local_250;
  local_250 = (Action *)0x0;
  pAVar11 = ArtDoc::ActionList::DoAction(pAVar10,&local_248);
  if (local_250 != (Action *)0x0) {
    (*(code *)**(undefined8 **)local_250)(local_250,1);
  }
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  if ((pAVar11 != (Action *)0x0) &&
     (puVar17 = *(undefined8 **)(pAVar11 + 0x60), puVar17 != *(undefined8 **)(pAVar11 + 0x68))) {
    do {
      this_00 = PlacedArt::GetFormInstance((PlacedArt *)*puVar17);
      if (this_00 != (Path *)0x0) {
        psVar12 = ArtDoc::Fillable::GetFillPaint((Fillable *)this_00);
        this = *(FormPaint **)psVar12;
        if (*(longlong *)(psVar12 + 8) != 0) {
          LOCK();
          piVar1 = (int *)(*(longlong *)(psVar12 + 8) + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        plVar18 = *(longlong **)(psVar12 + 8);
        local_238 = this;
        local_230 = plVar18;
        if (this != (FormPaint *)0x0) {
          local_218 = local_1b8;
          DocumentEdit::GetPageBox(this,in_R9D);
          uVar13 = YAGL::GetRectangleCompound(local_1b8);
          pTVar14 = ArtPaint::FormPaint::GetFormTransformation(this);
          pdVar15 = (double *)ArtDoc::GetAbsoluteTransformation(local_a8);
          dStack_210 = *pdVar15;
          dStack_220 = pdVar15[1];
          dVar4 = pdVar15[2];
          dVar5 = pdVar15[3];
          local_1f8 = dVar4 * *(double *)(pTVar14 + 8) + dStack_210 * *(double *)pTVar14;
          dStack_1f0 = dVar5 * *(double *)(pTVar14 + 8) + dStack_220 * *(double *)pTVar14;
          local_1e8 = dVar4 * *(double *)(pTVar14 + 0x18) + dStack_210 * *(double *)(pTVar14 + 0x10)
          ;
          dStack_1e0 = dVar5 * *(double *)(pTVar14 + 0x18) +
                       dStack_220 * *(double *)(pTVar14 + 0x10);
          local_c8 = *(undefined8 *)(pTVar14 + 0x30);
          dStack_c0 = *(double *)(pTVar14 + 0x38);
          local_218 = *(RectangleBase<YAGL::MilliPointCoordinateSystem> **)(pTVar14 + 0x20);
          dStack_210 = *(double *)(pTVar14 + 0x28) * dStack_210;
          dStack_1d0 = dStack_c0 * dVar4 + dStack_210 + pdVar15[5];
          local_b8 = *(undefined8 *)(pTVar14 + 0x30);
          dStack_b0 = *(double *)(pTVar14 + 0x38);
          local_1c8 = *(undefined8 *)(pTVar14 + 0x20);
          dStack_220 = *(double *)(pTVar14 + 0x28) * dStack_220;
          local_228._0_4_ = (undefined4)local_1c8;
          local_228._4_4_ = (undefined4)((ulonglong)local_1c8 >> 0x20);
          dStack_200 = dStack_b0 * dVar5 + dStack_220;
          local_208 = (undefined4)local_228;
          uStack_204 = local_228._4_4_;
          dStack_1c0 = dStack_200 + pdVar15[7];
          local_228 = local_1c8;
          local_1d8 = (Action **)local_218;
          psVar16 = (shared_ptr<YAGL::Compound_const_> *)
                    YAGL::operator*(local_1a8,&local_1f8,uVar13);
          SetClippingCompound((PlacedArt *)*puVar17,psVar16);
          plVar7 = local_1a0;
          if (local_1a0 != (longlong *)0x0) {
            LOCK();
            plVar18 = local_1a0 + 1;
            lVar6 = *plVar18;
            *(int *)plVar18 = (int)*plVar18 + -1;
            UNLOCK();
            if ((int)lVar6 == 1) {
              (**(code **)*local_1a0)(local_1a0);
              LOCK();
              piVar1 = (int *)((longlong)plVar7 + 0xc);
              iVar2 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar2 == 1) {
                (**(code **)(*plVar7 + 8))(plVar7);
              }
            }
            plVar18 = local_230;
          }
          local_240 = (ContentAction *)ArtDoc::ContentObject::GetID((ContentObject *)*puVar17);
          puVar3 = *(undefined8 **)(param_1 + 8);
          if (puVar3 == *(undefined8 **)(param_1 + 0x10)) {
            FUN_18000db40((longlong *)param_1,puVar3,&local_240);
          }
          else {
            *puVar3 = local_240;
            *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 8;
          }
        }
        plVar7 = local_230;
        if (plVar18 != (longlong *)0x0) {
          LOCK();
          plVar18 = plVar18 + 1;
          lVar6 = *plVar18;
          *(int *)plVar18 = (int)*plVar18 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)*local_230)(local_230);
            LOCK();
            piVar1 = (int *)((longlong)plVar7 + 0xc);
            iVar2 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*local_230 + 8))();
            }
          }
        }
      }
      puVar17 = puVar17 + 2;
    } while (puVar17 != *(undefined8 **)(pAVar11 + 0x68));
  }
  ArtDoc::ActionGroupCreator::~ActionGroupCreator(local_198);
  return param_1;
}


/* ============================================================
```
