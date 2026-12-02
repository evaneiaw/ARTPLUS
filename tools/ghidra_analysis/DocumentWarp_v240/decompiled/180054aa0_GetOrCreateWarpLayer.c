// 180054aa0  GetOrCreateWarpLayer
// shared_ptr<ArtDoc::LayerProperties> GetOrCreateWarpLayer(Document * param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2)

/* class std::shared_ptr<class ArtDoc::LayerProperties> __cdecl
   DocumentWarp::GetOrCreateWarpLayer(class ArtDoc::Document & __ptr64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) */

Document * __cdecl
DocumentWarp::GetOrCreateWarpLayer
          (Document *param_1,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  bool bVar7;
  Layers *pLVar8;
  vector<std::shared_ptr<ArtDoc::LayerProperties>,std::allocator<std::shared_ptr<ArtDoc::LayerProperties>_>_>
  *pvVar9;
  PropertiesWithNotification *pPVar10;
  undefined8 *puVar11;
  char local_res20 [8];
  LayerProperties *local_60;
  undefined8 local_58;
  undefined8 local_50;
  longlong *aplStack_48 [3];
  char local_30;
  
                    /* 0x54aa0  128
                       ?GetOrCreateWarpLayer@DocumentWarp@@YA?AV?$shared_ptr@VLayerProperties@ArtDoc@@@std@@AEAVDocument@ArtDoc@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@@Z
                        */
  pLVar8 = ArtDoc::Document::GetLayers((Document *)param_2);
  pvVar9 = ArtDoc::Layers::GetAllLayers(pLVar8);
  puVar4 = *(undefined8 **)(pvVar9 + 8);
  puVar11 = *(undefined8 **)pvVar9;
  if (puVar11 != puVar4) {
    do {
      if (puVar11[1] != 0) {
        LOCK();
        piVar1 = (int *)(puVar11[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_50 = *puVar11;
      aplStack_48[0] = (longlong *)puVar11[1];
      local_30 = '\0';
      bVar7 = IsWarpLayer((variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>
                           *)&local_50);
      plVar6 = aplStack_48[0];
      if (local_30 != -1) {
        if (local_30 == '\0') {
          if (aplStack_48[0] != (longlong *)0x0) {
            LOCK();
            plVar2 = aplStack_48[0] + 1;
            lVar5 = *plVar2;
            *(int *)plVar2 = (int)*plVar2 + -1;
            UNLOCK();
            if ((int)lVar5 == 1) {
              (**(code **)*aplStack_48[0])(aplStack_48[0]);
              LOCK();
              piVar1 = (int *)((longlong)plVar6 + 0xc);
              iVar3 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar3 == 1) {
                (**(code **)(*plVar6 + 8))(plVar6);
              }
            }
          }
        }
        else {
          FUN_18002b2f0((longlong *)aplStack_48);
        }
      }
    } while ((!bVar7) && (puVar11 = puVar11 + 2, puVar11 != puVar4));
  }
  if (puVar11 == *(undefined8 **)(pvVar9 + 8)) {
    pLVar8 = ArtDoc::Document::GetLayers((Document *)param_2);
    ArtDoc::Layers::AddLayer
              (pLVar8,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_60);
    pPVar10 = ArtDoc::LayerProperties::GetProperties(local_60);
    local_res20[0] = '\x01';
    FUN_180053610((longlong *)pPVar10,&PTR_s_DocumentWarp_WarpLayer_1800a0318,local_res20);
    *(LayerProperties **)param_1 = local_60;
    *(undefined8 *)(param_1 + 8) = local_58;
  }
  else {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    if (puVar11[1] != 0) {
      LOCK();
      piVar1 = (int *)(puVar11[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    *(undefined8 *)param_1 = *puVar11;
    *(undefined8 *)(param_1 + 8) = puVar11[1];
  }
  return param_1;
}

