---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
id_evidencia: GHIDRA-DocumentAutomationEngine-pseudocode
confianca: media
---

# Pseudocodigo (Ghidra Decompiler) - DocumentAutomationEngine.dll (v24.03.10017)

Fonte: projeto Ghidra 12.2 `F011_DAE`, programa `/DocumentAutomationEngine.dll`, script `DecompileF011.java`, log `tools/ghidra_analysis/f011_decompile.log`. 15 funcoes exportadas/decompliadas. Enderecos sao VAs (ImageBase 0x180000000).

Leitura de escopo:
- `AutomationEngineModule::Create` retorna `unique_ptr<ArtDoc::Module>` (factory).
- `RegisterWorkflowCategory` registra a categoria de variaveis de workflow.
- `Connect` (2 e 4 params) estabelece a conexao com o Automation Engine (proxy/identity provider).
- `GetWorkflows` / `GetWorkflowParameters` / `LoadWorkflowVariables` consomem workflows do servidor.
- `SetJobID` / `SetTaskID` associam job/task ao contexto.
- `SyncResources` sincroniza recursos (jobs/produtos) servidor <-> cache.
- Nao ha funcao de gravacao/replay de Action List neste modulo (ver DocumentAutomationEngine_GHIDRA.md).

---
### AutomationEngineModule @ 18000a8b0

Signature: undefined AutomationEngineModule(AutomationEngineModule * this)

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

---

### Connect @ 180014310

Signature: ConnectionProperties Connect(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, ProxyProvider * param_2)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* struct DocumentAutomationEngine::ConnectionProperties __cdecl
   DocumentAutomationEngine::Connect(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64,struct
   DocumentAutomationEngine::ProxyProvider const & __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::Connect
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1,
          ProxyProvider *param_2)

{
  ulonglong *puVar1;
  void *_Memory;
  char *in_R8;
  undefined1 auStack_68 [32];
  ulonglong local_48 [2];
  void *local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  ulonglong local_20;
  ulonglong local_18;
  
                    /* 0x14310  12
                       ?Connect@DocumentAutomationEngine@@YA?AUConnectionProperties@1@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBUProxyProvider@1@@Z
                        */
  local_18 = DAT_1800b3600 ^ (ulonglong)auStack_68;
  uStack_30 = 0;
  local_28 = 0;
  local_20 = 0xf;
  local_38 = (void *)0x0;
  puVar1 = FUN_18002b0b0(local_48,(char *)param_2,in_R8,&local_38);
  *(ulonglong *)param_1 = *puVar1;
  *(int *)(param_1 + 8) = (int)puVar1[1];
  if (0xf < local_20) {
    _Memory = local_38;
    if ((0xfff < local_20 + 1) &&
       (_Memory = *(void **)((longlong)local_38 + -8),
       0x1f < (ulonglong)((longlong)local_38 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  return param_1;
}


```

---

### Connect @ 1800143c0

Signature: ConnectionProperties Connect(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, variant<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,DocumentAutomationEngine::IdentityProvider> * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3, optional<DocumentAutomationEngine::ConnectionType> * param_4)

```c

/* struct DocumentAutomationEngine::ConnectionProperties __cdecl
   DocumentAutomationEngine::Connect(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64,class std::variant<struct
   std::pair<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char>
   >,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   >,struct DocumentAutomationEngine::IdentityProvider> const & __ptr64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64,class std::optional<enum DocumentAutomationEngine::ConnectionType> const & __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::Connect
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1,
          variant<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,DocumentAutomationEngine::IdentityProvider>
          *param_2,basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_3,
          optional<DocumentAutomationEngine::ConnectionType> *param_4)

{
  int *in_stack_00000028;
  
                    /* 0x143c0  13
                       ?Connect@DocumentAutomationEngine@@YA?AUConnectionProperties@1@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$variant@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@UIdentityProvider@DocumentAutomationEngine@@@4@0AEBV?$optional@W4ConnectionType@DocumentAutomationEngine@@@4@@Z
                        */
  FUN_18002b570((undefined8 *)param_1,(char *)param_2,(longlong *)param_3,(char *)param_4,
                in_stack_00000028);
  return param_1;
}


```

---

### Create @ 18000b880

Signature: unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void)

```c

/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentAutomationEngine::AutomationEngineModule::Create(void) */

void __cdecl DocumentAutomationEngine::AutomationEngineModule::Create(void)

{
  AutomationEngineModule *this;
  longlong *plVar1;
  longlong *in_RCX;
  
                    /* 0xb880  14
                       ?Create@AutomationEngineModule@DocumentAutomationEngine@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  this = (AutomationEngineModule *)FUN_1800790e0(0x18);
  if (this == (AutomationEngineModule *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    plVar1 = (longlong *)AutomationEngineModule(this);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}


```

---

### GetName @ 18000bb30

Signature: basic_string<char,std::char_traits<char>,std::allocator<char>_> GetName(AutomationEngineModule * this)

```c

/* public: virtual class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > __cdecl
   DocumentAutomationEngine::AutomationEngineModule::GetName(void)const __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::GetName(AutomationEngineModule *this)

{
  char *pcVar1;
  undefined8 *in_RDX;
  
                    /* 0xbb30  30
                       ?GetName@AutomationEngineModule@DocumentAutomationEngine@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0xf;
  pcVar1 = (char *)FUN_1800790e0(0x20);
  *in_RDX = pcVar1;
  in_RDX[2] = 0x18;
  in_RDX[3] = 0x1f;
  builtin_strncpy(pcVar1,"Automation Engine module",0x19);
  return;
}


```

---

### GetWorkflowParameters @ 1800666a0

Signature: vector<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> GetWorkflowParameters(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)

```c

/* class std::vector<struct std::pair<class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> >,class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > >,class std::allocator<struct std::pair<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > > > __cdecl
   DocumentAutomationEngine::GetWorkflowParameters(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::GetWorkflowParameters
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  undefined8 *in_RDX;
  
                    /* 0x666a0  43
                       ?GetWorkflowParameters@DocumentAutomationEngine@@YA?AV?$vector@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    return param_1;
  }
  FUN_18003b3a0(lVar1,(longlong *)param_1,in_RDX);
  return param_1;
}


```

---

### GetWorkflows @ 180066700

Signature: vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_> GetWorkflows(void)

```c

/* class std::vector<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> >,class std::allocator<class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > > > __cdecl
   DocumentAutomationEngine::GetWorkflows(void) */

void __cdecl DocumentAutomationEngine::GetWorkflows(void)

{
  longlong lVar1;
  longlong *in_RCX;
  
                    /* 0x66700  44
                       ?GetWorkflows@DocumentAutomationEngine@@YA?AV?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *in_RCX = 0;
    in_RCX[1] = 0;
    in_RCX[2] = 0;
    return;
  }
  FUN_18003b870(lVar1,in_RCX);
  return;
}


```

---

### LoadWorkflowVariables @ 180065c50

Signature: void LoadWorkflowVariables(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)

```c

/* void __cdecl DocumentAutomationEngine::LoadWorkflowVariables(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

void __cdecl
DocumentAutomationEngine::LoadWorkflowVariables
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  
                    /* 0x65c50  51
                       ?LoadWorkflowVariables@DocumentAutomationEngine@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  FUN_18003d680(lVar1,(char *)param_1);
  return;
}


```

---

### RegisterWorkflowCategory @ 18000bbb0

Signature: void RegisterWorkflowCategory(AutomationEngineModule * this)

```c

/* public: void __cdecl
   DocumentAutomationEngine::AutomationEngineModule::RegisterWorkflowCategory(void) __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::RegisterWorkflowCategory
          (AutomationEngineModule *this)

{
  CDataCategory *pCVar1;
  
                    /* 0xbbb0  61
                       ?RegisterWorkflowCategory@AutomationEngineModule@DocumentAutomationEngine@@QEAAXXZ
                        */
  pCVar1 = (CDataCategory *)FUN_180066220();
                    /* WARNING: Could not recover jumptable at 0x00018000bbc2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  VariableEngine::CCategoryPool::RegisterCategory(pCVar1,true);
  return;
}


```

---

### SetJobID @ 180065d60

Signature: void SetJobID(optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> param_1)

```c

/* void __cdecl DocumentAutomationEngine::SetJobID(class std::optional<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >) */

void __cdecl DocumentAutomationEngine::SetJobID(longlong *param_1)

{
  longlong lVar1;
  bool bVar2;
  longlong local_38 [4];
  undefined1 local_18;
  
                    /* 0x65d60  67
                       ?SetJobID@DocumentAutomationEngine@@YAXV?$optional@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  local_18 = 0;
  bVar2 = (char)param_1[4] != '\0';
  if (bVar2) {
    FUN_180010100(local_38,param_1);
  }
  local_18 = bVar2;
  FUN_180042f40(lVar1,local_38);
  FUN_180010610(param_1);
  return;
}


```

---

### SetTaskID @ 180065dd0

Signature: void SetTaskID(optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> param_1)

```c

/* void __cdecl DocumentAutomationEngine::SetTaskID(class std::optional<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >) */

void __cdecl DocumentAutomationEngine::SetTaskID(longlong *param_1)

{
  longlong lVar1;
  bool bVar2;
  longlong local_38 [4];
  undefined1 local_18;
  
                    /* 0x65dd0  68
                       ?SetTaskID@DocumentAutomationEngine@@YAXV?$optional@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  local_18 = 0;
  bVar2 = (char)param_1[4] != '\0';
  if (bVar2) {
    FUN_180010100(local_38,param_1);
  }
  local_18 = bVar2;
  FUN_180043920(lVar1,local_38);
  FUN_180010610(param_1);
  return;
}


```

---

### SyncResources @ 180065b30

Signature: optional<bool> SyncResources(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2, SyncDirection param_3)

```c

/* class std::optional<bool> __cdecl DocumentAutomationEngine::SyncResources(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   const & __ptr64,enum DocumentAutomationEngine::SyncDirection) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::SyncResources
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_2,
          SyncDirection param_3)

{
  longlong lVar1;
  undefined4 in_register_00000084;
  int in_R9D;
  
                    /* 0x65b30  69
                       ?SyncResources@DocumentAutomationEngine@@YA?AV?$optional@_N@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@0W4SyncDirection@1@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    param_1[1] = (basic_string<char,std::char_traits<char>,std::allocator<char>_>)0x0;
  }
  else {
    FUN_1800458d0(lVar1,(undefined2 *)param_1,(undefined8 *)param_2,
                  CONCAT44(in_register_00000084,param_3),in_R9D);
  }
  return param_1;
}


```

---

### ~AutomationEngineModule @ 18000b2e0

Signature: void ~AutomationEngineModule(AutomationEngineModule * this)

```c

/* public: virtual __cdecl
   DocumentAutomationEngine::AutomationEngineModule::~AutomationEngineModule(void) __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::~AutomationEngineModule
          (AutomationEngineModule *this)

{
  void *this_00;
  
                    /* 0xb2e0  2  ??1AutomationEngineModule@DocumentAutomationEngine@@UEAA@XZ */
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x10) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x14) =
       *(int *)(*(longlong *)(this + -0x10) + 4) + -0x10;
  this_00 = DAT_1800beeb8;
  DAT_1800beeb8 = (void *)0x0;
  if (this_00 != (void *)0x0) {
    FUN_180067ec0((undefined8 *)((longlong)this_00 + 0x200));
    FUN_1800671d0((undefined8 *)((longlong)this_00 + 0x18));
    FUN_1800099e0((longlong)this_00 + 8,(longlong)this_00 + 8,
                  *(longlong **)(*(longlong *)((longlong)this_00 + 8) + 8));
    free(*(void **)((longlong)this_00 + 8));
    ArtDoc::DocumentListener::~DocumentListener(this_00);
    free(this_00);
  }
  return;
}


```

---

### __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__ @ 1800097e0

Signature: undefined __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__(void)

```c

void __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__(void)

{
  char cVar1;
  
                    /* 0x97e0  73  __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__ */
  if (DAT_1800bee00 == '\0') {
    cVar1 = __BG_INITIALIZATION_FUNCTION_aaserver_c__();
    if (cVar1 != '\0') {
      cVar1 = __BG_INITIALIZATION_FUNCTION_aesynclib__();
      if (cVar1 != '\0') {
        cVar1 = __BG_INITIALIZATION_FUNCTION_bgtypes__();
        if (cVar1 != '\0') {
          cVar1 = __BG_INITIALIZATION_FUNCTION_BGMWare__();
          if (cVar1 != '\0') {
            cVar1 = __BG_INITIALIZATION_FUNCTION_Ticket__();
            if (cVar1 != '\0') {
              DAT_1800bee00 = 1;
              return;
            }
          }
        }
      }
    }
    DAT_1800bee00 = '\0';
  }
  return;
}


```

---

### `vbase_destructor' @ 18000b5c0

Signature: void `vbase_destructor'(AutomationEngineModule * this)

```c

/* public: void __cdecl DocumentAutomationEngine::AutomationEngineModule::`vbase destructor'(void)
   __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::_vbase_destructor_(AutomationEngineModule *this)

{
                    /* 0xb5c0  5  ??_DAutomationEngineModule@DocumentAutomationEngine@@QEAAXXZ */
  ~AutomationEngineModule(this + 0x10);
                    /* WARNING: Could not recover jumptable at 0x00018000b5da. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Module::~Module((Module *)(this + 0x10));
  return;
}


```