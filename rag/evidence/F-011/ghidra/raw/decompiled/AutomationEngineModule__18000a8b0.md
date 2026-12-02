modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18000a8b0
nome: AutomationEngineModule
assinatura: undefined AutomationEngineModule(AutomationEngineModule * this)
parametros: 1
retorno: undefined

## Callers (xrefs de entrada)
- 1800a7ec8 -> unknown (DATA)
- 1800c44f8 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 18000b8a9 -> Create @ 18000b880 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- EXTERNAL:0000003e Instance
- 180067ec0 FUN_180067ec0
- 1800671d0 FUN_1800671d0
- 180066fa0 FUN_180066fa0
- EXTERNAL:0000003f Register
- EXTERNAL:00000041 ~DocumentListener
- EXTERNAL:00000042 RegisterURIMappingCallbacks
- 1800647f0 FUN_1800647f0
- 18005bfe0 FUN_18005bfe0
- 18000bc80 FUN_18000bc80
- EXTERNAL:00000043 RegisterURIExistsCallback
- 1800795b0 __security_check_cookie
- 1800099e0 FUN_1800099e0
- 18007911c free
- 1800097e0 __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__
- EXTERNAL:0000007b RegisterCategory
- 180056d90 FUN_180056d90
- 18005fef0 FUN_18005fef0
- EXTERNAL:0000004e DocumentListener
- 1800790e0 FUN_1800790e0
- 180067d20 FUN_180067d20
- 1800607d0 FUN_1800607d0
- 180062600 FUN_180062600
- EXTERNAL:0000003b Module
- 180058ab0 FUN_180058ab0
- 180058570 FUN_180058570

## Strings referenciadas
- 1800b3600 : 0x2b992ddfa232
- 18008a0a0 : 0x0
- 180085520 : 000acaba
- 18008a0a4 : 0x10
- 1800855b8 : 000accbe
- 180085550 : 000acce4
- 180085538 : 000acba8
- 180085540 : 000acbda
- 180085e70 : 000adcae
- 180085558 : 000acd0a
- 180085560 : 000ace7e

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: __cdecl DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)
   __ptr64 */

AutomationEngineModule * __thiscall
DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule
          (AutomationEngineModule *this)

{
  DocumentListener *pDVar1;
  undefined8 *puVar2;
  undefined8 *this_00;
  DocumentListener *pDVar3;
  longlong lVar4;
  ChangesDispatcher *pCVar5;
  Category *pCVar6;
  CDataCategory *pCVar7;
  int in_EDX;
  undefined8 in_R9;
  bool bVar8;
  undefined1 auStack_178 [32];
  undefined4 local_158;
  uint local_148;
  DocumentListener *local_140;
  undefined **local_138 [7];
  undefined ***local_100;
  undefined **local_f8 [7];
  undefined ***local_c0;
  AutomationEngineModule *local_b8;
  DocumentListener *local_b0;
  undefined **local_a8 [7];
  undefined ***local_70;
  undefined **local_68;
  code *local_60;
  undefined ***local_30;
  ulonglong local_28;
  
                    /* 0xa8b0  1  ??0AutomationEngineModule@DocumentAutomationEngine@@QEAA@XZ */
  local_28 = DAT_1800b3600 ^ (ulonglong)auStack_178;
  local_148 = 0;
  bVar8 = in_EDX != 0;
  local_b8 = this;
  if (bVar8) {
    *(undefined **)this = &_vbtable_;
    ArtDoc::Module::Module((Module *)(this + 0x10));
  }
  local_148 = (uint)bVar8;
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x10;
  __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__();
  pDVar3 = (DocumentListener *)FUN_1800790e0(0x2d0);
  local_b0 = pDVar3;
  if (pDVar3 == (DocumentListener *)0x0) {
    pDVar3 = (DocumentListener *)0x0;
  }
  else {
    ArtDoc::DocumentListener::DocumentListener(pDVar3);
    *(undefined ***)pDVar3 = _anon_E9A611B6::DocumentUsageTracker::vftable;
    pDVar1 = pDVar3 + 8;
    *(undefined8 *)pDVar1 = 0;
    *(undefined8 *)(pDVar3 + 0x10) = 0;
    local_140 = pDVar1;
    lVar4 = FUN_1800790e0(0x48);
    *(longlong *)lVar4 = lVar4;
    *(longlong *)(lVar4 + 8) = lVar4;
    *(longlong *)(lVar4 + 0x10) = lVar4;
    *(undefined2 *)(lVar4 + 0x18) = 0x101;
    *(longlong *)pDVar1 = lVar4;
    local_68 = std::_Func_impl_no_alloc<void_(__cdecl*)(Parallel::Task),void,Parallel::Task>::
               vftable;
    local_60 = FUN_180066b30;
    local_30 = &local_68;
    FUN_180066fa0((ulonglong *)(pDVar3 + 0x18),1,(longlong)&local_68,in_R9);
    if (local_30 != (undefined ***)0x0) {
      (*(code *)(*local_30)[4])
                (local_30,CONCAT71((int7)((ulonglong)&local_68 >> 8),local_30 != &local_68));
      local_30 = (undefined ***)0x0;
    }
    FUN_180067d20((undefined8 *)(pDVar3 + 0x200),pDVar3 + 0x18);
  }
  this_00 = DAT_1800beeb8;
  local_148 = bVar8 | 2;
  if (DAT_1800beeb8 != (undefined8 *)0x0) {
    puVar2 = DAT_1800beeb8 + 0x40;
    DAT_1800beeb8 = (undefined8 *)pDVar3;
    FUN_180067ec0(puVar2);
    FUN_1800671d0(this_00 + 3);
    FUN_1800099e0(this_00 + 1,this_00 + 1,*(longlong **)(this_00[1] + 8));
    free((void *)this_00[1]);
    ArtDoc::DocumentListener::~DocumentListener((DocumentListener *)this_00);
    free(this_00);
    pDVar3 = (DocumentListener *)DAT_1800beeb8;
  }
  DAT_1800beeb8 = (undefined8 *)pDVar3;
  pCVar5 = ArtDoc::ChangesDispatcher::Instance();
  local_138[0] = std::
                 _Func_impl_no_alloc<`public:___cdecl_DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)___ptr64'::`2'::<lambda_1>,bool,ArtDoc::Document_const&___ptr64>
                 ::vftable;
  local_100 = local_138;
  local_158 = 1;
  ArtDoc::ChangesDispatcher::Register(pCVar5,DAT_1800beeb8,0x78,local_138);
  pCVar6 = FUN_180058570();
  VariableEngine::CCategoryPool::RegisterCategory((CDataCategory *)pCVar6,true);
  pCVar7 = (CDataCategory *)FUN_18005bfe0();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_180062600();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_1800647f0();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_180056d90();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_1800607d0();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_180058ab0();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  pCVar7 = (CDataCategory *)FUN_18005fef0();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  local_138[0] = std::
                 _Func_impl_no_alloc<`public:___cdecl_DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)___ptr64'::`2'::<lambda_4>,std::optional<boost::network::uri::uri>,ArtDoc::Document_const*___ptr64,boost::network::uri::uri>
                 ::vftable;
  local_100 = local_138;
  local_a8[0] = std::
                _Func_impl_no_alloc<`public:___cdecl_DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)___ptr64'::`2'::<lambda_3>,std::optional<boost::network::uri::uri>,ArtDoc::Document_const*___ptr64,boost::filesystem::path>
                ::vftable;
  local_70 = local_a8;
  local_f8[0] = std::
                _Func_impl_no_alloc<`public:___cdecl_DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)___ptr64'::`2'::<lambda_2>,std::optional<boost::filesystem::path>,ArtDoc::Document_const*___ptr64,boost::network::uri::uri,bool>
                ::vftable;
  local_c0 = local_f8;
  ArtDoc::RegisterURIMappingCallbacks(local_f8,local_a8,local_138);
  local_f8[0] = std::
                _Func_impl_no_alloc<`public:___cdecl_DocumentAutomationEngine::AutomationEngineModule::AutomationEngineModule(void)___ptr64'::`2'::<lambda_5>,bool,boost::network::uri::uri_const&___ptr64>
                ::vftable;
  local_c0 = local_f8;
  ArtDoc::RegisterURIExistsCallback(local_f8);
  return this;
}


```
