/* ============================================================
 * FUNC 180001000  FUN_180001000
 * SIG  undefined FUN_180001000(void)
 * SIZE 0x19
 * ============================================================ */

void FUN_180001000(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_180006780();
  DAT_18002b7d4 = (char)uVar1;
  return;
}


/* ============================================================
 * FUNC 180001610  FUN_180001610
 * SIG  ulonglong FUN_180001610(void)
 * SIZE 0x73
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_180001610(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  undefined4 extraout_var;
  undefined1 auStack_1d8 [32];
  WSADATA local_1b8;
  ulonglong local_18;
  
  local_18 = DAT_1800270c0 ^ (ulonglong)auStack_1d8;
  atexit((_func_5014 *)&LAB_180016b50);
  LOCK();
  UNLOCK();
  uVar4 = (ulonglong)(DAT_18002b8c8 + 1U);
  iVar2 = DAT_18002b8c8 + 1;
  if (DAT_18002b8c8 + 1U == 1) {
    sVar1 = (short)DAT_18002b8c8;
    DAT_18002b8c8 = DAT_18002b8c8 + 1;
    iVar3 = WSAStartup(sVar1 + 2,&local_1b8);
    LOCK();
    uVar4 = CONCAT44(extraout_var,DAT_18002b8cc);
    UNLOCK();
    iVar2 = DAT_18002b8c8;
    DAT_18002b8cc = iVar3;
  }
  DAT_18002b8c8 = iVar2;
  _DAT_18002b848 = &DAT_18002b810;
  return uVar4;
}


/* ============================================================
 * FUNC 1800016d0  FUN_1800016d0
 * SIG  undefined8 * FUN_1800016d0(undefined8 * param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x8d
 * ============================================================ */

undefined8 * FUN_1800016d0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  FUN_180002210(param_1,(void *)*param_2,param_2[1]);
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *puVar1 = boost::any::holder<std::shared_ptr<_anon_48C04A40::RegenerationHUB>_>::vftable;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[1] = *param_3;
    puVar1[2] = param_3[1];
    *param_3 = 0;
    param_3[1] = 0;
  }
  param_1[4] = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001760  FUN_180001760
 * SIG  undefined8 * FUN_180001760(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180001760(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x70);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>,boost::signals2::dummy_mutex>*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>,boost::signals2::dummy_mutex>_>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 1800017c0  FUN_1800017c0
 * SIG  undefined8 * FUN_1800017c0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_1800017c0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x70);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>,boost::signals2::mutex>*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>,boost::signals2::mutex>_>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001820  FUN_180001820
 * SIG  undefined8 * FUN_180001820(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180001820(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x70);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>,boost::signals2::dummy_mutex>*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>,boost::signals2::dummy_mutex>_>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001880  FUN_180001880
 * SIG  undefined8 * FUN_180001880(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180001880(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x40);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::ChangeCollector&___ptr64,bool)>,boost::signals2::dummy_mutex>::invocation_state*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::ChangeCollector&___ptr64,bool)>,boost::signals2::dummy_mutex>::invocation_state>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 1800018e0  FUN_1800018e0
 * SIG  undefined8 * FUN_1800018e0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_1800018e0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x40);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::Content&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Content&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Content&___ptr64)>,boost::signals2::mutex>::invocation_state*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::Content&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Content&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Content&___ptr64)>,boost::signals2::mutex>::invocation_state>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001940  FUN_180001940
 * SIG  undefined8 * FUN_180001940(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180001940(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x40);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_pd<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::Document&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Document&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Document&___ptr64)>,boost::signals2::dummy_mutex>::invocation_state*___ptr64,boost::detail::sp_ms_deleter<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::Document&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Document&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Document&___ptr64)>,boost::signals2::dummy_mutex>::invocation_state>_>
              ::vftable;
    puVar1[2] = param_2;
    *(undefined1 *)(puVar1 + 3) = 0;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 1800019a0  FUN_1800019a0
 * SIG  undefined8 * FUN_1800019a0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_1800019a0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::detail::grouped_list<int,std::less<int>,boost::shared_ptr<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>,boost::signals2::dummy_mutex>_>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001a00  FUN_180001a00
 * SIG  undefined8 * FUN_180001a00(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x90
 * ============================================================ */

undefined8 * FUN_180001a00(undefined8 *param_1,undefined8 param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *local_res10;
  
  *param_1 = param_2;
  param_1[1] = 0;
  puVar6 = FUN_180001a90(&local_res10,param_2);
  uVar4 = param_1[1];
  param_1[1] = *puVar6;
  *puVar6 = uVar4;
  if (local_res10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res10 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_res10 + 8))(local_res10);
      LOCK();
      piVar2 = (int *)((longlong)local_res10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_res10 + 0x10))(local_res10);
      }
    }
  }
  FUN_18000c880();
  return param_1;
}


/* ============================================================
 * FUNC 180001a90  FUN_180001a90
 * SIG  undefined8 * FUN_180001a90(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001a90(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::detail::grouped_list<int,std::less<int>,boost::shared_ptr<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>,boost::signals2::mutex>_>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001af0  FUN_180001af0
 * SIG  undefined8 * FUN_180001af0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001af0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::detail::grouped_list<int,std::less<int>,boost::shared_ptr<boost::signals2::detail::connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>,boost::signals2::dummy_mutex>_>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001b50  FUN_180001b50
 * SIG  undefined8 * FUN_180001b50(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001b50(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::sp_counted_impl_p<boost::signals2::optional_last_value<void>_>::vftable
    ;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001bb0  FUN_180001bb0
 * SIG  undefined8 * FUN_180001bb0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001bb0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::detail::signal_impl<void___cdecl(ArtDoc::Content&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Content&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Content&___ptr64)>,boost::signals2::mutex>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001c10  FUN_180001c10
 * SIG  undefined8 * FUN_180001c10(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001c10(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001c70  FUN_180001c70
 * SIG  undefined8 * FUN_180001c70(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001c70(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001cd0  FUN_180001cd0
 * SIG  undefined8 * FUN_180001cd0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001cd0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::
              sp_counted_impl_p<boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>_>
              ::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001d30  FUN_180001d30
 * SIG  undefined8 * FUN_180001d30(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_180001d30(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  *param_1 = 0;
  puVar1 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar1 != (undefined8 *)0x0) {
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = boost::detail::sp_counted_impl_p<boost::signals2::mutex>::vftable;
    puVar1[2] = param_2;
  }
  *param_1 = puVar1;
  return param_1;
}


/* ============================================================
 * FUNC 180001d90  FUN_180001d90
 * SIG  undefined * * * FUN_180001d90(undefined * * * param_1, undefined8 * param_2)
 * SIZE 0x218
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined *** FUN_180001d90(undefined ***param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined **ppuVar7;
  undefined1 auStack_d8 [32];
  undefined8 local_b8;
  longlong *local_b0;
  undefined8 local_a8;
  longlong *local_a0;
  undefined8 *local_98;
  undefined **local_90;
  undefined8 local_88 [4];
  ulonglong local_68;
  undefined1 local_60 [32];
  ulonglong local_40;
  
  local_40 = DAT_1800270c0 ^ (ulonglong)auStack_d8;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_b8 = *param_2;
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
  }
  local_90 = (undefined **)0x0;
  ppuVar7 = &PTR_FUN_180018838;
  local_b0 = plVar4;
  local_a8 = local_b8;
  local_a0 = plVar4;
  local_98 = param_2;
  uVar6 = FUN_180002c60(&PTR_FUN_180018838,&local_a8,local_88);
  if ((char)uVar6 == '\0') {
    ppuVar7 = (undefined **)0x0;
  }
  local_90 = ppuVar7;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  plVar4 = local_b0;
  if (local_b0 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_b0 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_b0)(local_b0);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_b0 + 8))();
      }
    }
  }
  if (param_1 != &local_90) {
    local_68 = 0;
    FUN_18000bbd0(&local_68,(ulonglong *)&local_90);
    FUN_18000bbd0((ulonglong *)&local_90,(ulonglong *)param_1);
    FUN_18000bbd0((ulonglong *)param_1,&local_68);
    if (((local_68 != 0) && ((local_68 & 1) == 0)) &&
       (*(code **)(local_68 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)(local_68 & 0xfffffffffffffffe))(local_60,local_60,2);
    }
  }
  if (((local_90 != (undefined **)0x0) && (((ulonglong)local_90 & 1) == 0)) &&
     (*(code **)((ulonglong)local_90 & 0xfffffffffffffffe) != (code *)0x0)) {
    (**(code **)((ulonglong)local_90 & 0xfffffffffffffffe))(local_88,local_88,2);
  }
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 180001fb0  FUN_180001fb0
 * SIG  undefined FUN_180001fb0(undefined8 param_1, longlong * param_2, longlong * param_3)
 * SIZE 0x5c
 * ============================================================ */

void FUN_180001fb0(undefined8 param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  
  while( true ) {
    plVar1 = (longlong *)*param_2;
    if (plVar1 == (longlong *)*param_3) break;
    FUN_180009d60(param_2);
    *param_2 = *plVar1;
    FUN_18000afe0(param_2);
    if (*(char *)param_2[2] != '\0') {
      *(char *)param_2[2] = '\0';
    }
  }
  return;
}


/* ============================================================
 * FUNC 180002020  FUN_180002020
 * SIG  longlong FUN_180002020(longlong * param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x1e8
 * ============================================================ */

longlong FUN_180002020(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *_Size;
  int iVar3;
  TypeDescriptor *pTVar4;
  undefined8 *puVar5;
  undefined8 *_Buf2;
  undefined8 *puVar6;
  longlong *plVar7;
  longlong lVar8;
  undefined8 *local_res10;
  undefined8 *local_58;
  undefined8 *puStack_50;
  undefined8 local_48;
  
  puVar6 = (undefined8 *)*param_1;
  lVar1 = param_1[1];
  puVar5 = puVar6 + lVar1 * 5;
  if (puVar6 != puVar5) {
    puVar2 = (undefined8 *)*param_2;
    _Size = (undefined8 *)param_2[1];
    local_58 = puVar2;
    puStack_50 = _Size;
    do {
      _Buf2 = puVar6;
      if (0xf < (ulonglong)puVar6[3]) {
        _Buf2 = (undefined8 *)*puVar6;
      }
      if (_Size == (undefined8 *)puVar6[2]) {
        iVar3 = memcmp(puVar2,_Buf2,(size_t)_Size);
        if (iVar3 == 0) break;
      }
      puVar6 = puVar6 + 5;
    } while (puVar6 != puVar5);
  }
  lVar8 = 0;
  if (puVar6 == puVar5) {
    puStack_50 = param_2;
    if (param_1[2] == lVar1) {
      local_58 = param_3;
      FUN_180003800(param_1,(longlong *)&local_res10,puVar5,1,&local_58);
      puVar6 = local_res10;
    }
    else {
      local_res10 = puVar5;
      local_58 = puVar5;
      if (puVar5 != (undefined8 *)0x0) {
        FUN_1800016d0(puVar5,param_2,param_3);
      }
      param_1[1] = param_1[1] + 1;
      puVar6 = puVar5;
    }
  }
  else {
    puVar5 = (undefined8 *)FUN_1800148d8(0x18);
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      *puVar5 = boost::any::holder<std::shared_ptr<_anon_48C04A40::RegenerationHUB>_>::vftable;
      puVar5[1] = 0;
      puVar5[2] = 0;
      puVar5[1] = *param_3;
      puVar5[2] = param_3[1];
      *param_3 = 0;
      param_3[1] = 0;
    }
    puVar2 = (undefined8 *)puVar6[4];
    puVar6[4] = puVar5;
    if (puVar2 != (undefined8 *)0x0) {
      (**(code **)*puVar2)(puVar2,1);
    }
  }
  plVar7 = puVar6 + 4;
  if (plVar7 != (longlong *)0x0) {
    if ((longlong *)*plVar7 == (longlong *)0x0) {
      pTVar4 = &.X::RTTI_Type_Descriptor;
    }
    else {
      pTVar4 = (TypeDescriptor *)(**(code **)(*(longlong *)*plVar7 + 8))();
    }
    iVar3 = __std_type_info_compare(&pTVar4->spare,0x180027ce8);
    if (iVar3 == 0) {
      lVar8 = *plVar7 + 8;
    }
  }
  if (lVar8 == 0) {
    local_58 = (undefined8 *)0x0;
    puStack_50 = (undefined8 *)0x0;
    local_48 = 0;
    puVar5 = FUN_1800051e0(&local_58);
                    /* WARNING: Subroutine does not return */
    FUN_180003980((longlong)puVar5);
  }
  return lVar8;
}


/* ============================================================
 * FUNC 180002210  FUN_180002210
 * SIG  undefined FUN_180002210(undefined8 * param_1, void * param_2, size_t param_3)
 * SIZE 0x10c
 * ============================================================ */

void FUN_180002210(undefined8 *param_1,void *param_2,size_t param_3)

{
  size_t sVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  void *_Dst;
  
  if (0x7fffffffffffffff < param_3) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 0xf;
  if (param_3 < 0x10) {
    param_1[2] = param_3;
    memcpy(param_1,param_2,param_3);
    *(undefined1 *)(param_3 + (longlong)param_1) = 0;
    return;
  }
  uVar2 = param_3 | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    sVar1 = uVar2 + 1;
    if (sVar1 < 0x1000) {
      if (sVar1 == 0) {
        _Dst = (void *)0x0;
      }
      else {
        _Dst = (void *)FUN_1800148d8(sVar1);
      }
      goto LAB_1800022db;
    }
    uVar3 = uVar2 + 0x28;
    if (uVar3 <= sVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_180008ba0();
    }
  }
  else {
    uVar3 = 0x8000000000000027;
    uVar2 = 0x7fffffffffffffff;
  }
  lVar4 = FUN_1800148d8(uVar3);
  if (lVar4 == 0) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar4;
LAB_1800022db:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,param_3);
  *(undefined1 *)((longlong)_Dst + param_3) = 0;
  return;
}


/* ============================================================
 * FUNC 180002320  FUN_180002320
 * SIG  longlong * FUN_180002320(longlong param_1, undefined8 * param_2, longlong param_3, undefined8 param_4)
 * SIZE 0xb1
 * ============================================================ */

longlong * FUN_180002320(longlong param_1,undefined8 *param_2,longlong param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  
  plVar4 = *(longlong **)(param_1 + 8);
  if (*(char *)((longlong)param_2 + 0x19) == '\0') {
    plVar2 = (longlong *)FUN_1800148d8(0x38);
    lVar1 = param_2[5];
    plVar2[4] = param_2[4];
    plVar2[5] = lVar1;
    plVar2[6] = param_2[6];
    *plVar2 = (longlong)plVar4;
    plVar2[2] = (longlong)plVar4;
    *(undefined2 *)(plVar2 + 3) = 0;
    plVar2[1] = param_3;
    *(undefined1 *)(plVar2 + 3) = *(undefined1 *)(param_2 + 3);
    if (*(char *)((longlong)plVar4 + 0x19) != '\0') {
      plVar4 = plVar2;
    }
    plVar3 = FUN_180002320(param_1,(undefined8 *)*param_2,(longlong)plVar2,param_4);
    *plVar2 = (longlong)plVar3;
    plVar3 = FUN_180002320(param_1,(undefined8 *)param_2[2],(longlong)plVar2,param_4);
    plVar2[2] = (longlong)plVar3;
  }
  return plVar4;
}


/* ============================================================
 * FUNC 1800023e0  FUN_1800023e0
 * SIG  undefined FUN_1800023e0(longlong * param_1, undefined8 param_2)
 * SIZE 0x71
 * ============================================================ */

void FUN_1800023e0(longlong *param_1,undefined8 param_2)

{
  char cVar1;
  longlong *plVar2;
  longlong *_Memory;
  
  cVar1 = *(char *)((longlong)*(longlong **)(*param_1 + 8) + 0x19);
  _Memory = *(longlong **)(*param_1 + 8);
  while (cVar1 == '\0') {
    FUN_180002460(param_1,param_2,(longlong *)_Memory[2]);
    plVar2 = (longlong *)*_Memory;
    free(_Memory);
    _Memory = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  free((void *)*param_1);
  return;
}


/* ============================================================
 * FUNC 180002460  FUN_180002460
 * SIG  undefined FUN_180002460(undefined8 param_1, undefined8 param_2, longlong * param_3)
 * SIZE 0x55
 * ============================================================ */

void FUN_180002460(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_180002460(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    free(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}


/* ============================================================
 * FUNC 1800024c0  FUN_1800024c0
 * SIG  undefined8 FUN_1800024c0(uint * param_1)
 * SIZE 0x30d
 * ============================================================ */

undefined8 FUN_1800024c0(uint *param_1)

{
  uint uVar1;
  longlong lVar2;
  undefined8 uVar3;
  int iVar4;
  uint uVar5;
  
  uVar1 = *param_1;
  uVar5 = ~uVar1;
  if (-1 < (int)uVar1) {
    uVar5 = uVar1;
  }
  switch(uVar5) {
  case 0:
  case 1:
    lVar2 = *(longlong *)(param_1 + 4);
    if (lVar2 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)(lVar2 + 8);
    }
    return CONCAT71((int7)((ulonglong)lVar2 >> 8),iVar4 == 0);
  case 2:
                    /* WARNING: Could not recover jumptable at 0x000180002539. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar3 = (**(code **)(**(longlong **)(param_1 + 2) + 0x10))();
    return uVar3;
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  }
}


/* ============================================================
 * FUNC 180002830  FUN_180002830
 * SIG  undefined4 * FUN_180002830(uint * param_1, undefined4 * param_2, longlong * param_3)
 * SIZE 0x3c6
 * ============================================================ */

undefined4 * FUN_180002830(uint *param_1,undefined4 *param_2,longlong *param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  longlong *plVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  uint uVar8;
  longlong *local_res18;
  
  uVar2 = *param_1;
  uVar8 = ~uVar2;
  if (-1 < (int)uVar2) {
    uVar8 = uVar2;
  }
  local_res18 = param_3;
  switch(uVar8) {
  case 0:
    *(undefined8 *)(param_2 + 2) = 0;
    *(undefined8 *)(param_2 + 4) = 0;
    *param_2 = 0;
    break;
  case 1:
    lVar3 = *(longlong *)(param_1 + 4);
    if (lVar3 != 0) {
      iVar6 = *(int *)(lVar3 + 8);
      do {
        iVar5 = iVar6;
        if (iVar5 == 0) goto LAB_1800028c4;
        LOCK();
        iVar1 = *(int *)(lVar3 + 8);
        if (iVar5 == iVar1) {
          *(int *)(lVar3 + 8) = iVar5 + 1;
          iVar6 = iVar5;
        }
        else {
          iVar6 = iVar1;
        }
        UNLOCK();
      } while (iVar5 != iVar1);
      if (iVar5 != 0) {
        *(undefined8 *)(param_2 + 2) = *(undefined8 *)(param_1 + 2);
        *(longlong *)(param_2 + 4) = lVar3;
        *param_2 = 0;
        return param_2;
      }
    }
LAB_1800028c4:
    *(undefined8 *)(param_2 + 2) = 0;
    *(undefined8 *)(param_2 + 4) = 0;
    *param_2 = 0;
    break;
  case 2:
    plVar4 = *(longlong **)(param_1 + 2);
    (**(code **)(*plVar4 + 8))(plVar4,&local_res18);
    uVar7 = (**(code **)(*local_res18 + 8))();
    *(undefined8 *)(param_2 + 2) = uVar7;
    *param_2 = 1;
    if (local_res18 != (longlong *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    break;
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a70();
  }
  return param_2;
}


/* ============================================================
 * FUNC 180002c60  FUN_180002c60
 * SIG  undefined8 FUN_180002c60(undefined8 param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x176
 * ============================================================ */

undefined8 FUN_180002c60(undefined8 param_1,undefined8 *param_2,undefined8 *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  char cVar6;
  undefined8 uVar7;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  uVar7 = *param_2;
  plVar4 = (longlong *)param_2[1];
  cVar6 = FUN_18000af30();
  if (cVar6 == '\0') {
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
      UNLOCK();
    }
    *param_3 = 0;
    param_3[1] = 0;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
      UNLOCK();
    }
    *param_3 = uVar7;
    param_3[1] = plVar4;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    uVar7 = 1;
  }
  else {
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    uVar7 = 0;
  }
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return uVar7;
}


/* ============================================================
 * FUNC 180002de0  FUN_180002de0
 * SIG  undefined FUN_180002de0(longlong * param_1)
 * SIZE 0x34
 * ============================================================ */

void FUN_180002de0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
    FUN_1800023e0(param_1 + 3,param_1 + 3);
    FUN_180005a00(param_1);
    free(param_1);
  }
  return;
}


/* ============================================================
 * FUNC 180002e20  FUN_180002e20
 * SIG  undefined FUN_180002e20(void * param_1)
 * SIZE 0xa
 * ============================================================ */

void FUN_180002e20(void *param_1)

{
  free(param_1);
  return;
}


/* ============================================================
 * FUNC 180002e30  FUN_180002e30
 * SIG  undefined FUN_180002e30(void * param_1)
 * SIZE 0xa1
 * ============================================================ */

void FUN_180002e30(void *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  if (param_1 != (void *)0x0) {
    plVar4 = *(longlong **)((longlong)param_1 + 0x20);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 0x10))(plVar4);
        }
      }
    }
    plVar4 = *(longlong **)((longlong)param_1 + 8);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 0x10))(plVar4);
        }
      }
    }
    free(param_1);
  }
  return;
}


/* ============================================================
 * FUNC 180002f70  FUN_180002f70
 * SIG  undefined FUN_180002f70(longlong * param_1, undefined8 * param_2)
 * SIZE 0x6d
 * ============================================================ */

void FUN_180002f70(longlong *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined1 local_18 [8];
  longlong *local_10;
  
  piVar1 = (int *)((longlong)param_1 + 0x1c);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    puVar5 = (undefined8 *)(**(code **)(*param_1 + 0x20))(param_1,local_18);
    FUN_18000c5f0(param_2,puVar5);
    if (local_10 != (longlong *)0x0) {
      LOCK();
      plVar2 = local_10 + 1;
      lVar4 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
        LOCK();
        piVar1 = (int *)((longlong)local_10 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_10 + 0x10))(local_10);
        }
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180002fe0  FUN_180002fe0
 * SIG  undefined FUN_180002fe0(void)
 * SIZE 0x1
 * ============================================================ */

void FUN_180002fe0(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* ============================================================
 * FUNC 180002ff0  FUN_180002ff0
 * SIG  longlong * FUN_180002ff0(longlong * param_1, longlong param_2, longlong * param_3, undefined8 param_4)
 * SIZE 0x18f
 * ============================================================ */

longlong * FUN_180002ff0(longlong *param_1,longlong param_2,longlong *param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  longlong *plVar2;
  int *piVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  undefined1 *puVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  longlong *local_res8;
  undefined8 *local_res10;
  longlong *local_38 [2];
  
  local_res8 = param_1;
  FUN_180001880(local_38,0);
  uVar9 = 0;
  FUN_18000c880();
  if (local_38[0] == (longlong *)0x0) {
    puVar7 = (undefined1 *)0x0;
  }
  else {
    puVar7 = (undefined1 *)(**(code **)(*local_38[0] + 0x28))();
  }
  puVar1 = (undefined8 *)(puVar7 + 8);
  local_res10 = puVar1;
  local_res8 = (longlong *)FUN_1800148d8(0x30);
  if (local_res8 == (longlong *)0x0) {
    puVar8 = (undefined8 *)0x0;
  }
  else {
    puVar8 = FUN_180003e90(local_res8,param_3,uVar9,param_4);
  }
  *puVar1 = puVar8;
  *(undefined8 *)(puVar7 + 0x10) = 0;
  puVar8 = FUN_1800019a0(&local_res8,puVar8);
  plVar4 = local_res8;
  uVar9 = *(undefined8 *)(puVar7 + 0x10);
  *(undefined8 *)(puVar7 + 0x10) = *puVar8;
  *puVar8 = uVar9;
  if (local_res8 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_res8 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_res8 + 8))(local_res8);
      LOCK();
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  FUN_18000c880();
  *(undefined8 *)(puVar7 + 0x18) = *(undefined8 *)(param_2 + 0x10);
  lVar6 = *(longlong *)(param_2 + 0x18);
  *(longlong *)(puVar7 + 0x20) = lVar6;
  if (lVar6 != 0) {
    LOCK();
    *(int *)(lVar6 + 8) = *(int *)(lVar6 + 8) + 1;
    UNLOCK();
  }
  *puVar7 = 1;
  FUN_18000c880();
  *param_1 = (longlong)puVar1;
  param_1[1] = (longlong)local_38[0];
  if (local_38[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_38[0] + 1) = (int)local_38[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar4 = local_38[0] + 1;
    lVar6 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_38[0] + 8))(local_38[0]);
      LOCK();
      piVar3 = (int *)((longlong)local_38[0] + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*local_38[0] + 0x10))(local_38[0]);
      }
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 180003180  FUN_180003180
 * SIG  undefined8 * FUN_180003180(undefined8 * param_1, longlong param_2, longlong * param_3, undefined8 param_4)
 * SIZE 0x12c
 * ============================================================ */

undefined8 *
FUN_180003180(undefined8 *param_1,longlong param_2,longlong *param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined1 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  longlong *local_28 [2];
  
  puVar7 = (undefined8 *)0x0;
  FUN_1800018e0(local_28,0);
  uVar8 = 0;
  FUN_18000c880();
  if (local_28[0] == (longlong *)0x0) {
    puVar5 = (undefined1 *)0x0;
  }
  else {
    puVar5 = (undefined1 *)(**(code **)(*local_28[0] + 0x28))();
  }
  puVar6 = (undefined8 *)FUN_1800148d8(0x30);
  if (puVar6 != (undefined8 *)0x0) {
    puVar7 = FUN_180003e90(puVar6,param_3,uVar8,param_4);
  }
  FUN_180001a00((undefined8 *)(puVar5 + 8),puVar7);
  *(undefined8 *)(puVar5 + 0x18) = *(undefined8 *)(param_2 + 0x10);
  lVar4 = *(longlong *)(param_2 + 0x18);
  *(longlong *)(puVar5 + 0x20) = lVar4;
  if (lVar4 != 0) {
    LOCK();
    *(int *)(lVar4 + 8) = *(int *)(lVar4 + 8) + 1;
    UNLOCK();
  }
  *puVar5 = 1;
  FUN_18000c880();
  *param_1 = puVar5 + 8;
  param_1[1] = local_28[0];
  if (local_28[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_28[0] + 1) = (int)local_28[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar1 = local_28[0] + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_28[0] + 8))(local_28[0]);
      LOCK();
      piVar2 = (int *)((longlong)local_28[0] + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_28[0] + 0x10))(local_28[0]);
      }
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800032b0  FUN_1800032b0
 * SIG  undefined8 * FUN_1800032b0(undefined8 * param_1, longlong * param_2, longlong * param_3, undefined8 param_4)
 * SIZE 0x19b
 * ============================================================ */

undefined8 *
FUN_1800032b0(undefined8 *param_1,longlong *param_2,longlong *param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  int iVar4;
  longlong lVar5;
  undefined1 *puVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  longlong *local_res18 [2];
  longlong *local_48 [2];
  
  local_res18[0] = param_3;
  FUN_1800018e0(local_48,0);
  uVar8 = 0;
  FUN_18000c880();
  if (local_48[0] == (longlong *)0x0) {
    puVar6 = (undefined1 *)0x0;
  }
  else {
    puVar6 = (undefined1 *)(**(code **)(*local_48[0] + 0x28))();
  }
  local_res18[0] = (longlong *)FUN_1800148d8(0x30);
  if (local_res18[0] == (longlong *)0x0) {
    puVar7 = (undefined8 *)0x0;
  }
  else {
    puVar7 = FUN_180003e90(local_res18[0],param_2,uVar8,param_4);
  }
  FUN_180001a00((undefined8 *)(puVar6 + 8),puVar7);
  uVar8 = FUN_1800148d8(1);
  *(undefined8 *)(puVar6 + 0x18) = uVar8;
  *(undefined8 *)(puVar6 + 0x20) = 0;
  puVar7 = FUN_180001b50(local_res18,uVar8);
  plVar3 = local_res18[0];
  uVar8 = *(undefined8 *)(puVar6 + 0x20);
  *(undefined8 *)(puVar6 + 0x20) = *puVar7;
  *puVar7 = uVar8;
  if (local_res18[0] != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res18[0] + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_res18[0] + 8))(local_res18[0]);
      LOCK();
      piVar2 = (int *)((longlong)plVar3 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar3 + 0x10))(plVar3);
      }
    }
  }
  FUN_18000c880();
  *puVar6 = 1;
  FUN_18000c880();
  *param_1 = puVar6 + 8;
  param_1[1] = local_48[0];
  if (local_48[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_48[0] + 1) = (int)local_48[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar3 = local_48[0] + 1;
    lVar5 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_48[0] + 8))(local_48[0]);
      LOCK();
      piVar2 = (int *)((longlong)local_48[0] + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*local_48[0] + 0x10))(local_48[0]);
      }
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 180003450  FUN_180003450
 * SIG  longlong * FUN_180003450(longlong * param_1, longlong param_2, longlong * param_3, undefined8 param_4)
 * SIZE 0x18f
 * ============================================================ */

longlong * FUN_180003450(longlong *param_1,longlong param_2,longlong *param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  longlong *plVar2;
  int *piVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  undefined1 *puVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  longlong *local_res8;
  undefined8 *local_res10;
  longlong *local_38 [2];
  
  local_res8 = param_1;
  FUN_180001940(local_38,0);
  uVar9 = 0;
  FUN_18000c880();
  if (local_38[0] == (longlong *)0x0) {
    puVar7 = (undefined1 *)0x0;
  }
  else {
    puVar7 = (undefined1 *)(**(code **)(*local_38[0] + 0x28))();
  }
  puVar1 = (undefined8 *)(puVar7 + 8);
  local_res10 = puVar1;
  local_res8 = (longlong *)FUN_1800148d8(0x30);
  if (local_res8 == (longlong *)0x0) {
    puVar8 = (undefined8 *)0x0;
  }
  else {
    puVar8 = FUN_180003e90(local_res8,param_3,uVar9,param_4);
  }
  *puVar1 = puVar8;
  *(undefined8 *)(puVar7 + 0x10) = 0;
  puVar8 = FUN_180001af0(&local_res8,puVar8);
  plVar4 = local_res8;
  uVar9 = *(undefined8 *)(puVar7 + 0x10);
  *(undefined8 *)(puVar7 + 0x10) = *puVar8;
  *puVar8 = uVar9;
  if (local_res8 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_res8 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_res8 + 8))(local_res8);
      LOCK();
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  FUN_18000c880();
  *(undefined8 *)(puVar7 + 0x18) = *(undefined8 *)(param_2 + 0x10);
  lVar6 = *(longlong *)(param_2 + 0x18);
  *(longlong *)(puVar7 + 0x20) = lVar6;
  if (lVar6 != 0) {
    LOCK();
    *(int *)(lVar6 + 8) = *(int *)(lVar6 + 8) + 1;
    UNLOCK();
  }
  *puVar7 = 1;
  FUN_18000c880();
  *param_1 = (longlong)puVar1;
  param_1[1] = (longlong)local_38[0];
  if (local_38[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_38[0] + 1) = (int)local_38[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar4 = local_38[0] + 1;
    lVar6 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_38[0] + 8))(local_38[0]);
      LOCK();
      piVar3 = (int *)((longlong)local_38[0] + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*local_38[0] + 0x10))(local_38[0]);
      }
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800035e0  FUN_1800035e0
 * SIG  undefined FUN_1800035e0(longlong * param_1, undefined8 * param_2)
 * SIZE 0x77
 * ============================================================ */

void FUN_1800035e0(longlong *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined1 local_18 [8];
  longlong *local_10;
  
  if ((char)param_1[3] != '\0') {
    *(undefined1 *)(param_1 + 3) = 0;
    piVar1 = (int *)((longlong)param_1 + 0x1c);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      puVar5 = (undefined8 *)(**(code **)(*param_1 + 0x20))(param_1,local_18);
      FUN_18000c5f0(param_2,puVar5);
      if (local_10 != (longlong *)0x0) {
        LOCK();
        plVar2 = local_10 + 1;
        lVar4 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)(*local_10 + 8))(local_10);
          LOCK();
          piVar1 = (int *)((longlong)local_10 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_10 + 0x10))(local_10);
          }
        }
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180003660  FUN_180003660
 * SIG  undefined FUN_180003660(undefined8 * param_1, undefined8 * param_2, undefined8 param_3, undefined8 * param_4, longlong param_5, undefined8 * param_6)
 * SIZE 0x19d
 * ============================================================ */

void FUN_180003660(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 *param_4,
                  longlong param_5,undefined8 *param_6)

{
  undefined8 *puVar1;
  void *pvVar2;
  undefined8 *puVar3;
  void *_Memory;
  ulonglong *puVar4;
  longlong lVar5;
  
  puVar1 = (undefined8 *)*param_1;
  lVar5 = param_1[1];
  puVar3 = FUN_1800039e0(param_1,puVar1,param_4,param_2);
  if (puVar3 != (undefined8 *)0x0) {
    FUN_1800016d0(puVar3,(undefined8 *)param_6[1],(undefined8 *)*param_6);
  }
  FUN_1800039e0(param_1,param_4,puVar1 + lVar5 * 5,puVar3 + param_5 * 5);
  if (puVar1 != (undefined8 *)0x0) {
    lVar5 = param_1[1];
    if (lVar5 != 0) {
      puVar4 = puVar1 + 3;
      do {
        lVar5 = lVar5 + -1;
        puVar1 = (undefined8 *)puVar4[1];
        if (puVar1 != (undefined8 *)0x0) {
          (**(code **)*puVar1)(puVar1,1);
        }
        if (0xf < *puVar4) {
          pvVar2 = (void *)puVar4[-3];
          _Memory = pvVar2;
          if ((0xfff < *puVar4 + 1) &&
             (_Memory = *(void **)((longlong)pvVar2 - 8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(_Memory);
        }
        puVar4[-1] = 0;
        *puVar4 = 0xf;
        *(undefined1 *)(puVar4 + -3) = 0;
        puVar4 = puVar4 + 5;
      } while (lVar5 != 0);
    }
    if (param_1 + 3 != (undefined8 *)*param_1) {
      free((undefined8 *)*param_1);
    }
  }
  *param_1 = param_2;
  param_1[1] = param_1[1] + param_5;
  param_1[2] = param_3;
  return;
}


/* ============================================================
 * FUNC 180003800  FUN_180003800
 * SIG  longlong * FUN_180003800(longlong * param_1, longlong * param_2, undefined8 * param_3, longlong param_4, undefined8 * param_5)
 * SIZE 0x144
 * ============================================================ */

longlong *
FUN_180003800(longlong *param_1,longlong *param_2,undefined8 *param_3,longlong param_4,
             undefined8 *param_5)

{
  longlong lVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined8 local_28;
  undefined8 uStack_20;
  
  lVar1 = *param_1;
  uVar2 = param_1[2];
  uVar5 = (param_1[1] - uVar2) + param_4;
  if (uVar5 <= 0x333333333333333 - uVar2) {
    if (uVar2 < 0x2000000000000000) {
      uVar4 = (uVar2 * 8) / 5;
    }
    else {
      uVar4 = 0xffffffffffffffff;
      if (uVar2 < 0xa000000000000000) {
        uVar4 = uVar2 * 8;
      }
    }
    uVar2 = uVar2 + uVar5;
    if (0x333333333333333 < uVar4) {
      uVar4 = 0x333333333333333;
    }
    if (uVar4 < uVar2) {
      uVar4 = uVar2;
    }
    if (uVar4 < 0x333333333333334) {
      puVar3 = (undefined8 *)FUN_1800148d8(uVar4 * 0x28);
      local_28 = *param_5;
      uStack_20 = param_5[1];
      FUN_180003660(param_1,puVar3,uVar4,param_3,param_4,&local_28);
      *param_2 = *param_1 + (((longlong)param_3 - lVar1) / 0x28) * 0x28;
      return param_2;
    }
  }
                    /* WARNING: Subroutine does not return */
  FUN_18000c8a0("get_next_capacity, allocator\'s max size reached");
}


/* ============================================================
 * FUNC 180003950  FUN_180003950
 * SIG  undefined FUN_180003950(char * param_1)
 * SIZE 0x21
 * ============================================================ */

void FUN_180003950(char *param_1)

{
  if (*param_1 == '\0') {
    (**(code **)(param_1 + 0x10))
              (*(undefined8 *)(param_1 + 8),*(undefined8 *)(param_1 + 0x18),
               *(undefined8 *)(param_1 + 0x20));
  }
  return;
}


/* ============================================================
 * FUNC 180003980  FUN_180003980
 * SIG  undefined FUN_180003980(longlong param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_180003980(longlong param_1)

{
  undefined8 local_58 [11];
  
  FUN_180004c40(local_58,param_1);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_18001fb48);
}


/* ============================================================
 * FUNC 1800039b0  FUN_1800039b0
 * SIG  undefined FUN_1800039b0(longlong param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_1800039b0(longlong param_1)

{
  undefined8 local_58 [11];
  
  FUN_180004d70(local_58,param_1);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_18001fc18);
}


/* ============================================================
 * FUNC 1800039e0  FUN_1800039e0
 * SIG  undefined8 * FUN_1800039e0(undefined8 param_1, undefined8 * param_2, undefined8 * param_3, undefined8 * param_4)
 * SIZE 0x7c
 * ============================================================ */

undefined8 *
FUN_1800039e0(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined8 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  
  if (param_2 != param_3) {
    puVar6 = param_2 + 4;
    do {
      if (param_4 != (undefined8 *)0x0) {
        *param_4 = 0;
        param_4[1] = 0;
        param_4[2] = 0;
        param_4[3] = 0;
        uVar2 = *(undefined4 *)((longlong)puVar6 + -0x1c);
        uVar3 = *(undefined4 *)(puVar6 + -3);
        uVar4 = *(undefined4 *)((longlong)puVar6 + -0x14);
        *(undefined4 *)param_4 = *(undefined4 *)(puVar6 + -4);
        *(undefined4 *)((longlong)param_4 + 4) = uVar2;
        *(undefined4 *)(param_4 + 1) = uVar3;
        *(undefined4 *)((longlong)param_4 + 0xc) = uVar4;
        uVar5 = puVar6[-1];
        param_4[2] = puVar6[-2];
        param_4[3] = uVar5;
        puVar6[-2] = 0;
        puVar6[-1] = 0xf;
        *(undefined1 *)(puVar6 + -4) = 0;
        param_4[4] = *puVar6;
        *puVar6 = 0;
      }
      param_4 = param_4 + 5;
      puVar1 = puVar6 + 1;
      puVar6 = puVar6 + 5;
    } while (puVar1 != param_3);
  }
  return param_4;
}


/* ============================================================
 * FUNC 180003a60  FUN_180003a60
 * SIG  undefined FUN_180003a60(void)
 * SIZE 0xa
 * ============================================================ */

void FUN_180003a60(void)

{
  code *pcVar1;
  
  FUN_180002fe0();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* ============================================================
 * FUNC 180003a70  FUN_180003a70
 * SIG  undefined FUN_180003a70(void)
 * SIZE 0xa
 * ============================================================ */

void FUN_180003a70(void)

{
  code *pcVar1;
  
  FUN_180002fe0();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* ============================================================
 * FUNC 180003a80  ConstVisitor<DocumentPlacedArt::PlacedArt>
 * SIG  undefined ConstVisitor<DocumentPlacedArt::PlacedArt>(ConstVisitor<DocumentPlacedArt::PlacedArt> * this, ConstVisitor<class_DocumentPlacedArt::PlacedArt> * param_1)
 * SIZE 0xe
 * ============================================================ */

/* public: __cdecl ArtDoc::ConstVisitor<class DocumentPlacedArt::PlacedArt>::ConstVisitor<class
   DocumentPlacedArt::PlacedArt>(class ArtDoc::ConstVisitor<class DocumentPlacedArt::PlacedArt>
   const & __ptr64) __ptr64 */

ConstVisitor<DocumentPlacedArt::PlacedArt> * __thiscall
ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::ConstVisitor<DocumentPlacedArt::PlacedArt>
          (ConstVisitor<DocumentPlacedArt::PlacedArt> *this,
          ConstVisitor<class_DocumentPlacedArt::PlacedArt> *param_1)

{
                    /* 0x3a80  1
                       ??0?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAA@AEBV01@@Z
                       0x3a80  2  ??0?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return this;
}


/* ============================================================
 * FUNC 180003a90  Visitor<DocumentPlacedArt::PlacedArt>
 * SIG  undefined Visitor<DocumentPlacedArt::PlacedArt>(Visitor<DocumentPlacedArt::PlacedArt> * this, Visitor<class_DocumentPlacedArt::PlacedArt> * param_1)
 * SIZE 0xe
 * ============================================================ */

/* public: __cdecl ArtDoc::Visitor<class DocumentPlacedArt::PlacedArt>::Visitor<class
   DocumentPlacedArt::PlacedArt>(class ArtDoc::Visitor<class DocumentPlacedArt::PlacedArt> const &
   __ptr64) __ptr64 */

Visitor<DocumentPlacedArt::PlacedArt> * __thiscall
ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::Visitor<DocumentPlacedArt::PlacedArt>
          (Visitor<DocumentPlacedArt::PlacedArt> *this,
          Visitor<class_DocumentPlacedArt::PlacedArt> *param_1)

{
                    /* 0x3a90  3  ??0?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAA@AEBV01@@Z
                       0x3a90  4  ??0?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAA@XZ */
  *(undefined ***)this = _vftable_;
  return this;
}


/* ============================================================
 * FUNC 180003aa0  FUN_180003aa0
 * SIG  undefined8 * FUN_180003aa0(undefined8 * param_1, longlong * param_2, undefined8 * param_3)
 * SIZE 0x141
 * ============================================================ */

undefined8 * FUN_180003aa0(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *local_res18;
  undefined8 *local_res20;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *(undefined4 *)((longlong)param_1 + 0x1c) = 1;
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>,boost::signals2::dummy_mutex>
             ::vftable;
  local_res20 = param_1 + 4;
  plVar7 = (longlong *)FUN_1800148d8(0x48);
  local_res18 = plVar7;
  if (plVar7 == (longlong *)0x0) {
    plVar7 = (longlong *)0x0;
  }
  else {
    FUN_180005510(plVar7,param_2);
    plVar7[4] = 0;
    uVar4 = param_2[4];
    if (uVar4 != 0) {
      plVar7[4] = uVar4;
      if ((uVar4 & 1) == 0) {
        (**(code **)(uVar4 & 0xfffffffffffffffe))(param_2 + 5,plVar7 + 5,0);
      }
      else {
        lVar6 = param_2[6];
        plVar7[5] = param_2[5];
        plVar7[6] = lVar6;
        lVar6 = param_2[8];
        plVar7[7] = param_2[7];
        plVar7[8] = lVar6;
      }
    }
  }
  param_1[4] = plVar7;
  param_1[5] = 0;
  puVar8 = FUN_180001c10(&local_res18,plVar7);
  plVar7 = local_res18;
  uVar5 = param_1[5];
  param_1[5] = *puVar8;
  *puVar8 = uVar5;
  if (local_res18 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res18 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_res18 + 8))(local_res18);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar7 + 0x10))(plVar7);
      }
    }
  }
  FUN_18000c880();
  param_1[6] = *param_3;
  lVar6 = param_3[1];
  param_1[7] = lVar6;
  if (lVar6 != 0) {
    LOCK();
    *(int *)(lVar6 + 8) = *(int *)(lVar6 + 8) + 1;
    UNLOCK();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined1 *)((longlong)param_1 + 0x44) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 180003bf0  FUN_180003bf0
 * SIG  undefined8 * FUN_180003bf0(undefined8 * param_1, longlong * param_2, undefined8 * param_3)
 * SIZE 0x141
 * ============================================================ */

undefined8 * FUN_180003bf0(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *local_res18;
  undefined8 *local_res20;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *(undefined4 *)((longlong)param_1 + 0x1c) = 1;
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>,boost::signals2::mutex>
             ::vftable;
  local_res20 = param_1 + 4;
  plVar7 = (longlong *)FUN_1800148d8(0x48);
  local_res18 = plVar7;
  if (plVar7 == (longlong *)0x0) {
    plVar7 = (longlong *)0x0;
  }
  else {
    FUN_180005510(plVar7,param_2);
    plVar7[4] = 0;
    uVar4 = param_2[4];
    if (uVar4 != 0) {
      plVar7[4] = uVar4;
      if ((uVar4 & 1) == 0) {
        (**(code **)(uVar4 & 0xfffffffffffffffe))(param_2 + 5,plVar7 + 5,0);
      }
      else {
        lVar6 = param_2[6];
        plVar7[5] = param_2[5];
        plVar7[6] = lVar6;
        lVar6 = param_2[8];
        plVar7[7] = param_2[7];
        plVar7[8] = lVar6;
      }
    }
  }
  param_1[4] = plVar7;
  param_1[5] = 0;
  puVar8 = FUN_180001c70(&local_res18,plVar7);
  plVar7 = local_res18;
  uVar5 = param_1[5];
  param_1[5] = *puVar8;
  *puVar8 = uVar5;
  if (local_res18 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res18 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_res18 + 8))(local_res18);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar7 + 0x10))(plVar7);
      }
    }
  }
  FUN_18000c880();
  param_1[6] = *param_3;
  lVar6 = param_3[1];
  param_1[7] = lVar6;
  if (lVar6 != 0) {
    LOCK();
    *(int *)(lVar6 + 8) = *(int *)(lVar6 + 8) + 1;
    UNLOCK();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined1 *)((longlong)param_1 + 0x44) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 180003d40  FUN_180003d40
 * SIG  undefined8 * FUN_180003d40(undefined8 * param_1, longlong * param_2, undefined8 * param_3)
 * SIZE 0x141
 * ============================================================ */

undefined8 * FUN_180003d40(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *local_res18;
  undefined8 *local_res20;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *(undefined4 *)((longlong)param_1 + 0x1c) = 1;
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>,boost::signals2::dummy_mutex>
             ::vftable;
  local_res20 = param_1 + 4;
  plVar7 = (longlong *)FUN_1800148d8(0x48);
  local_res18 = plVar7;
  if (plVar7 == (longlong *)0x0) {
    plVar7 = (longlong *)0x0;
  }
  else {
    FUN_180005510(plVar7,param_2);
    plVar7[4] = 0;
    uVar4 = param_2[4];
    if (uVar4 != 0) {
      plVar7[4] = uVar4;
      if ((uVar4 & 1) == 0) {
        (**(code **)(uVar4 & 0xfffffffffffffffe))(param_2 + 5,plVar7 + 5,0);
      }
      else {
        lVar6 = param_2[6];
        plVar7[5] = param_2[5];
        plVar7[6] = lVar6;
        lVar6 = param_2[8];
        plVar7[7] = param_2[7];
        plVar7[8] = lVar6;
      }
    }
  }
  param_1[4] = plVar7;
  param_1[5] = 0;
  puVar8 = FUN_180001cd0(&local_res18,plVar7);
  plVar7 = local_res18;
  uVar5 = param_1[5];
  param_1[5] = *puVar8;
  *puVar8 = uVar5;
  if (local_res18 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res18 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*local_res18 + 8))(local_res18);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar7 + 0x10))(plVar7);
      }
    }
  }
  FUN_18000c880();
  param_1[6] = *param_3;
  lVar6 = param_3[1];
  param_1[7] = lVar6;
  if (lVar6 != 0) {
    LOCK();
    *(int *)(lVar6 + 8) = *(int *)(lVar6 + 8) + 1;
    UNLOCK();
  }
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined1 *)((longlong)param_1 + 0x44) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 180003e90  FUN_180003e90
 * SIG  undefined8 * FUN_180003e90(undefined8 * param_1, longlong * param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x3a9
 * ============================================================ */

undefined8 *
FUN_180003e90(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  longlong lVar12;
  undefined8 *puVar13;
  longlong local_40;
  longlong *local_38;
  
  *param_1 = 0;
  param_1[1] = 0;
  plVar11 = (longlong *)*param_2;
  plVar8 = (longlong *)*plVar11;
  lVar12 = 0;
  if (plVar8 == plVar11) {
    plVar5 = (longlong *)0x0;
    plVar6 = (longlong *)0x0;
  }
  else {
    plVar5 = (longlong *)FUN_1800148d8(0x20);
    plVar5[2] = plVar8[2];
    lVar12 = plVar8[3];
    plVar5[3] = lVar12;
    if (lVar12 != 0) {
      LOCK();
      *(int *)(lVar12 + 8) = *(int *)(lVar12 + 8) + 1;
      UNLOCK();
    }
    lVar12 = 1;
    local_40 = 1;
    plVar8 = (longlong *)*plVar8;
    plVar6 = plVar5;
    local_38 = plVar5;
    if (plVar8 != plVar11) {
      do {
        plVar6 = (longlong *)FUN_1800148d8(0x20);
        plVar6[2] = plVar8[2];
        lVar12 = plVar8[3];
        plVar6[3] = lVar12;
        if (lVar12 != 0) {
          LOCK();
          *(int *)(lVar12 + 8) = *(int *)(lVar12 + 8) + 1;
          UNLOCK();
        }
        *local_38 = (longlong)plVar6;
        plVar6[1] = (longlong)local_38;
        lVar12 = local_40 + 1;
        plVar8 = (longlong *)*plVar8;
        local_40 = lVar12;
        local_38 = plVar6;
      } while (plVar8 != plVar11);
    }
  }
  puVar7 = (undefined8 *)FUN_1800148d8(0x20);
  if (lVar12 == 0) {
    *puVar7 = puVar7;
    puVar7[1] = puVar7;
  }
  else {
    *puVar7 = plVar5;
    puVar7[1] = plVar6;
    plVar5[1] = (longlong)puVar7;
    *plVar6 = (longlong)puVar7;
  }
  param_1[1] = lVar12;
  *param_1 = puVar7;
  *(char *)(param_1 + 2) = (char)param_2[2];
  plVar11 = param_1 + 3;
  *plVar11 = 0;
  param_1[4] = 0;
  lVar12 = FUN_1800148d8(0x38);
  *(longlong *)lVar12 = lVar12;
  *(longlong *)(lVar12 + 8) = lVar12;
  *(longlong *)(lVar12 + 0x10) = lVar12;
  *(undefined2 *)(lVar12 + 0x18) = 0x101;
  *plVar11 = lVar12;
  plVar8 = FUN_180002320((longlong)(param_1 + 2),*(undefined8 **)(param_2[3] + 8),lVar12,param_4);
  *(longlong **)(*plVar11 + 8) = plVar8;
  param_1[4] = param_2[4];
  plVar8 = (longlong *)*plVar11;
  plVar5 = (longlong *)plVar8[1];
  if (*(char *)((longlong)plVar5 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar5 + 0x19);
    plVar6 = (longlong *)*plVar5;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar6 + 0x19);
      plVar5 = plVar6;
      plVar6 = (longlong *)*plVar6;
    }
    *plVar8 = (longlong)plVar5;
    lVar12 = *(longlong *)(*plVar11 + 8);
    lVar2 = *(longlong *)(lVar12 + 0x10);
    cVar1 = *(char *)(lVar2 + 0x19);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(longlong *)(lVar2 + 0x10) + 0x19);
      lVar12 = lVar2;
      lVar2 = *(longlong *)(lVar2 + 0x10);
    }
    *(longlong *)(*plVar11 + 0x10) = lVar12;
  }
  else {
    *plVar8 = (longlong)plVar8;
    *(longlong *)(*plVar11 + 0x10) = *plVar11;
  }
  *(char *)(param_1 + 5) = (char)param_2[5];
  puVar7 = *(undefined8 **)*param_1;
  plVar11 = *(longlong **)*plVar11;
  plVar8 = *(longlong **)param_2[3];
  if (plVar8 != (longlong *)param_2[3]) {
    do {
      plVar11[6] = (longlong)puVar7;
      plVar5 = (longlong *)param_2[3];
      if (plVar8 == plVar5) {
        puVar13 = (undefined8 *)*param_2;
      }
      else {
        puVar13 = (undefined8 *)plVar8[6];
      }
      plVar6 = (longlong *)plVar8[2];
      if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar6 + 0x19);
        plVar9 = plVar6;
        plVar3 = (longlong *)*plVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar3 + 0x19);
          plVar9 = plVar3;
          plVar3 = (longlong *)*plVar3;
        }
      }
      else {
        cVar1 = *(char *)(plVar8[1] + 0x19);
        plVar4 = (longlong *)plVar8[1];
        plVar3 = plVar8;
        while ((plVar9 = plVar4, cVar1 == '\0' && (plVar3 == (longlong *)plVar9[2]))) {
          cVar1 = *(char *)(plVar9[1] + 0x19);
          plVar4 = (longlong *)plVar9[1];
          plVar3 = plVar9;
        }
      }
      if (plVar9 == plVar5) {
        puVar10 = (undefined8 *)*param_2;
      }
      else {
        puVar10 = (undefined8 *)plVar9[6];
      }
      for (; puVar13 != puVar10; puVar13 = (undefined8 *)*puVar13) {
        puVar7 = (undefined8 *)*puVar7;
      }
      if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar6 + 0x19);
        plVar8 = plVar6;
        plVar6 = (longlong *)*plVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar6 + 0x19);
          plVar8 = plVar6;
          plVar6 = (longlong *)*plVar6;
        }
      }
      else {
        cVar1 = *(char *)(plVar8[1] + 0x19);
        plVar9 = (longlong *)plVar8[1];
        plVar6 = plVar8;
        while ((plVar8 = plVar9, cVar1 == '\0' && (plVar6 == (longlong *)plVar8[2]))) {
          cVar1 = *(char *)(plVar8[1] + 0x19);
          plVar9 = (longlong *)plVar8[1];
          plVar6 = plVar8;
        }
      }
      plVar6 = (longlong *)plVar11[2];
      if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar6 + 0x19);
        plVar11 = plVar6;
        plVar6 = (longlong *)*plVar6;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar6 + 0x19);
          plVar11 = plVar6;
          plVar6 = (longlong *)*plVar6;
        }
      }
      else {
        cVar1 = *(char *)(plVar11[1] + 0x19);
        plVar9 = (longlong *)plVar11[1];
        plVar6 = plVar11;
        while ((plVar11 = plVar9, cVar1 == '\0' && (plVar6 == (longlong *)plVar11[2]))) {
          cVar1 = *(char *)(plVar11[1] + 0x19);
          plVar9 = (longlong *)plVar11[1];
          plVar6 = plVar11;
        }
      }
    } while (plVar8 != plVar5);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180004240  FUN_180004240
 * SIG  undefined8 * FUN_180004240(undefined8 * param_1, longlong * param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x1d5
 * ============================================================ */

undefined8 *
FUN_180004240(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 uVar6;
  longlong lVar7;
  LPCRITICAL_SECTION lpCriticalSection;
  undefined8 *puVar8;
  undefined1 local_res20;
  undefined7 uStackX_21;
  longlong *local_58;
  undefined8 uStack_50;
  undefined1 local_48;
  longlong local_40;
  undefined8 local_38;
  undefined1 local_30;
  
  local_58 = (longlong *)0x0;
  uStack_50 = 0;
  local_58 = (longlong *)FUN_1800148d8(0x20);
  *local_58 = (longlong)local_58;
  local_58[1] = (longlong)local_58;
  local_48 = local_res20;
  local_40 = 0;
  local_38 = 0;
  local_40 = FUN_1800148d8(0x38);
  *(longlong *)local_40 = local_40;
  *(longlong *)(local_40 + 8) = local_40;
  *(longlong *)(local_40 + 0x10) = local_40;
  *(undefined2 *)(local_40 + 0x18) = 0x101;
  local_30 = local_res20;
  FUN_1800032b0(param_1,(longlong *)&local_58,param_2,param_4);
  FUN_1800023e0(&local_40,&local_40);
  *(undefined8 *)local_58[1] = 0;
  puVar8 = (undefined8 *)*local_58;
  while (puVar8 != (undefined8 *)0x0) {
    puVar4 = (undefined8 *)*puVar8;
    plVar5 = (longlong *)puVar8[3];
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar5 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 0x10))(plVar5);
        }
      }
    }
    free(puVar8);
    puVar8 = puVar4;
  }
  free(local_58);
  param_1[2] = **(undefined8 **)*param_1;
  lpCriticalSection = (LPCRITICAL_SECTION)FUN_1800148d8(0x28);
  if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
    lpCriticalSection = (LPCRITICAL_SECTION)0x0;
  }
  else {
    InitializeCriticalSection(lpCriticalSection);
  }
  param_1[3] = lpCriticalSection;
  param_1[4] = 0;
  puVar8 = FUN_180001d30((undefined8 *)&local_res20,lpCriticalSection);
  uVar6 = param_1[4];
  param_1[4] = *puVar8;
  *puVar8 = uVar6;
  plVar5 = (longlong *)CONCAT71(uStackX_21,local_res20);
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar5 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)(*plVar5 + 8))(plVar5);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 0x10))(plVar5);
      }
    }
  }
  FUN_18000c880();
  return param_1;
}


/* ============================================================
 * FUNC 180004420  FUN_180004420
 * SIG  uint * FUN_180004420(uint * param_1, uint * param_2)
 * SIZE 0x359
 * ============================================================ */

uint * FUN_180004420(uint *param_1,uint *param_2)

{
  uint uVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  
  uVar1 = *param_2;
  uVar4 = ~uVar1;
  if (-1 < (int)uVar1) {
    uVar4 = uVar1;
  }
  switch(uVar4) {
  case 0:
    *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
    lVar2 = *(longlong *)(param_2 + 4);
    *(longlong *)(param_1 + 4) = lVar2;
    if (lVar2 != 0) {
      LOCK();
      *(int *)(lVar2 + 8) = *(int *)(lVar2 + 8) + 1;
      UNLOCK();
    }
    break;
  case 1:
    uVar3 = (**(code **)(**(longlong **)(param_2 + 2) + 8))();
    *(undefined8 *)(param_1 + 2) = uVar3;
    break;
  case 2:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  }
  uVar1 = *param_2;
  uVar4 = ~uVar1;
  if (-1 < (int)uVar1) {
    uVar4 = uVar1;
  }
  *param_1 = uVar4;
  return param_1;
}


/* ============================================================
 * FUNC 1800047e0  FUN_1800047e0
 * SIG  uint * FUN_1800047e0(uint * param_1, uint * param_2)
 * SIZE 0x33f
 * ============================================================ */

uint * FUN_1800047e0(uint *param_1,uint *param_2)

{
  uint uVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  
  uVar1 = *param_2;
  uVar4 = ~uVar1;
  if (-1 < (int)uVar1) {
    uVar4 = uVar1;
  }
  switch(uVar4) {
  case 0:
  case 1:
    *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
    lVar2 = *(longlong *)(param_2 + 4);
    *(longlong *)(param_1 + 4) = lVar2;
    if (lVar2 != 0) {
      LOCK();
      *(int *)(lVar2 + 0xc) = *(int *)(lVar2 + 0xc) + 1;
      UNLOCK();
    }
    break;
  case 2:
    uVar3 = (**(code **)(**(longlong **)(param_2 + 2) + 0x18))();
    *(undefined8 *)(param_1 + 2) = uVar3;
    break;
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  }
  uVar1 = *param_2;
  uVar4 = ~uVar1;
  if (-1 < (int)uVar1) {
    uVar4 = uVar1;
  }
  *param_1 = uVar4;
  return param_1;
}


/* ============================================================
 * FUNC 180004b90  FUN_180004b90
 * SIG  undefined8 * FUN_180004b90(undefined8 * param_1, longlong param_2)
 * SIZE 0xb0
 * ============================================================ */

undefined8 * FUN_180004b90(undefined8 *param_1,longlong param_2)

{
  longlong *plVar1;
  
  *param_1 = boost::exception_detail::clone_base::vftable;
  param_1[1] = std::exception::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  __std_exception_copy(param_2 + 0x10);
  param_1[1] = boost::bad_any_cast::vftable;
  param_1[4] = boost::exception::vftable;
  plVar1 = *(longlong **)(param_2 + 0x28);
  param_1[5] = plVar1;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))();
  }
  param_1[6] = *(undefined8 *)(param_2 + 0x30);
  param_1[7] = *(undefined8 *)(param_2 + 0x38);
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_2 + 0x40);
  *(undefined4 *)((longlong)param_1 + 0x44) = *(undefined4 *)(param_2 + 0x44);
  *param_1 = boost::wrapexcept<boost::bad_any_cast>::vftable;
  param_1[1] = boost::wrapexcept<boost::bad_any_cast>::vftable;
  param_1[4] = boost::wrapexcept<boost::bad_any_cast>::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180004c40  FUN_180004c40
 * SIG  undefined8 * FUN_180004c40(undefined8 * param_1, longlong param_2)
 * SIZE 0x73
 * ============================================================ */

undefined8 * FUN_180004c40(undefined8 *param_1,longlong param_2)

{
  *param_1 = boost::exception_detail::clone_base::vftable;
  param_1[1] = std::exception::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  __std_exception_copy(param_2 + 8);
  param_1[8] = 0xffffffffffffffff;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  *param_1 = boost::wrapexcept<boost::bad_any_cast>::vftable;
  param_1[1] = boost::wrapexcept<boost::bad_any_cast>::vftable;
  param_1[4] = boost::wrapexcept<boost::bad_any_cast>::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180004cc0  FUN_180004cc0
 * SIG  undefined8 * FUN_180004cc0(undefined8 * param_1, longlong param_2)
 * SIZE 0xb0
 * ============================================================ */

undefined8 * FUN_180004cc0(undefined8 *param_1,longlong param_2)

{
  longlong *plVar1;
  
  *param_1 = boost::exception_detail::clone_base::vftable;
  param_1[1] = std::exception::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  __std_exception_copy(param_2 + 0x10);
  param_1[1] = boost::bad_function_call::vftable;
  param_1[4] = boost::exception::vftable;
  plVar1 = *(longlong **)(param_2 + 0x28);
  param_1[5] = plVar1;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))();
  }
  param_1[6] = *(undefined8 *)(param_2 + 0x30);
  param_1[7] = *(undefined8 *)(param_2 + 0x38);
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(param_2 + 0x40);
  *(undefined4 *)((longlong)param_1 + 0x44) = *(undefined4 *)(param_2 + 0x44);
  *param_1 = boost::wrapexcept<boost::bad_function_call>::vftable;
  param_1[1] = boost::wrapexcept<boost::bad_function_call>::vftable;
  param_1[4] = boost::wrapexcept<boost::bad_function_call>::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180004d70  FUN_180004d70
 * SIG  undefined8 * FUN_180004d70(undefined8 * param_1, longlong param_2)
 * SIZE 0x73
 * ============================================================ */

undefined8 * FUN_180004d70(undefined8 *param_1,longlong param_2)

{
  *param_1 = boost::exception_detail::clone_base::vftable;
  param_1[1] = std::exception::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  __std_exception_copy(param_2 + 8);
  param_1[8] = 0xffffffffffffffff;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  *param_1 = boost::wrapexcept<boost::bad_function_call>::vftable;
  param_1[1] = boost::wrapexcept<boost::bad_function_call>::vftable;
  param_1[4] = boost::wrapexcept<boost::bad_function_call>::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180004df0  PlacedArt
 * SIG  undefined PlacedArt(PlacedArt * this, PlacedArt * param_1, CloneStrategy * param_2)
 * SIZE 0x55
 * ============================================================ */

/* private: __cdecl DocumentPlacedArt::PlacedArt::PlacedArt(class DocumentPlacedArt::PlacedArt const
   & __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

PlacedArt * __thiscall
DocumentPlacedArt::PlacedArt::PlacedArt(PlacedArt *this,PlacedArt *param_1,CloneStrategy *param_2)

{
                    /* 0x4df0  5
                       ??0PlacedArt@DocumentPlacedArt@@AEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  ArtDoc::Group::Group((Group *)this,(Group *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined4 *)(this + 0x370) = *(undefined4 *)(param_1 + 0x370);
  *(undefined8 *)(this + 0x378) = 0;
  *(undefined8 *)(this + 0x380) = 0;
  return this;
}


/* ============================================================
 * FUNC 180004e50  PlacedArt
 * SIG  undefined PlacedArt(PlacedArt * this, shared_ptr<ArtPaint::FormPaint_const_> * param_1, PageBox * param_2)
 * SIZE 0x1c9
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArt::PlacedArt(class std::shared_ptr<class
   ArtPaint::FormPaint const > const & __ptr64,enum ArtDoc::PageBox const & __ptr64) __ptr64 */

PlacedArt * __thiscall
DocumentPlacedArt::PlacedArt::PlacedArt
          (PlacedArt *this,shared_ptr<ArtPaint::FormPaint_const_> *param_1,PageBox *param_2)

{
  int *piVar1;
  Path *pPVar2;
  undefined8 uVar3;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar4;
  undefined8 local_78;
  undefined8 uStack_70;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_68 [16];
  undefined1 local_58 [16];
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_48 [16];
  undefined1 local_38 [16];
  
                    /* 0x4e50  6
                       ??0PlacedArt@DocumentPlacedArt@@QEAA@AEBV?$shared_ptr@$$CBVFormPaint@ArtPaint@@@std@@AEBW4PageBox@ArtDoc@@@Z
                        */
  ArtDoc::Group::Group((Group *)this,0x8f);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(PageBox *)(this + 0x370) = *param_2;
  *(undefined8 *)(this + 0x378) = 0;
  *(undefined8 *)(this + 0x380) = 0;
  pPVar2 = (Path *)FUN_1800148d8(0x488);
  if (pPVar2 == (Path *)0x0) {
    pPVar2 = (Path *)0x0;
  }
  else {
    DocumentEdit::GetPageBox(*(FormPaint **)param_1,*(PageBox *)(this + 0x370));
    uVar3 = YAGL::GetRectangleCompound(local_68);
    pTVar4 = ArtPaint::FormPaint::GetFormTransformation(*(FormPaint **)param_1);
    uVar3 = YAGL::operator*(local_58,pTVar4,uVar3);
    ArtDoc::Path::Path(pPVar2,uVar3);
    *(undefined ***)pPVar2 = ArtDoc::Path::vftable;
    *(undefined ***)(pPVar2 + 0x20) = ArtDoc::Path::vftable;
  }
  ArtDoc::Path::SetClippingObject(pPVar2,true);
  ArtDoc::Group::AddOnTop((Group *)this,(ContentObject *)pPVar2);
  pPVar2 = (Path *)FUN_1800148d8(0x488);
  if (pPVar2 == (Path *)0x0) {
    pPVar2 = (Path *)0x0;
  }
  else {
    ArtPaint::FormPaint::GetFormBBox(*(FormPaint **)param_1);
    uVar3 = YAGL::GetRectangleCompound(local_48);
    pTVar4 = ArtPaint::FormPaint::GetFormTransformation(*(FormPaint **)param_1);
    uVar3 = YAGL::operator*(local_38,pTVar4,uVar3);
    ArtDoc::Path::Path(pPVar2,uVar3);
    *(undefined ***)pPVar2 = ArtDoc::Path::vftable;
    *(undefined ***)(pPVar2 + 0x20) = ArtDoc::Path::vftable;
  }
  if (*(longlong *)(param_1 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_78 = *(undefined8 *)param_1;
  uStack_70 = *(undefined8 *)(param_1 + 8);
  ArtDoc::Fillable::SetFillPaint((Fillable *)pPVar2,&local_78);
  ArtDoc::Group::AddOnTop((Group *)this,(ContentObject *)pPVar2);
  return this;
}


/* ============================================================
 * FUNC 180005020  PlacedArt
 * SIG  undefined PlacedArt(PlacedArt * this, PageBox * param_1)
 * SIZE 0x56
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArt::PlacedArt(enum ArtDoc::PageBox const & __ptr64)
   __ptr64 */

PlacedArt * __thiscall DocumentPlacedArt::PlacedArt::PlacedArt(PlacedArt *this,PageBox *param_1)

{
                    /* 0x5020  7  ??0PlacedArt@DocumentPlacedArt@@QEAA@AEBW4PageBox@ArtDoc@@@Z */
  ArtDoc::Group::Group((Group *)this,0x8f);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(PageBox *)(this + 0x370) = *param_1;
  *(undefined8 *)(this + 0x378) = 0;
  *(undefined8 *)(this + 0x380) = 0;
  return this;
}


/* ============================================================
 * FUNC 180005080  FUN_180005080
 * SIG  undefined8 * FUN_180005080(undefined8 * param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0xd5
 * ============================================================ */

undefined8 *
FUN_180005080(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  undefined8 *local_res8;
  longlong *local_res10;
  undefined8 *local_res18;
  undefined8 *local_res20;
  
  *param_1 = boost::signals2::
             signal<void___cdecl(ArtDoc::Content&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Content&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Content&___ptr64)>,boost::signals2::mutex>
             ::vftable;
  local_res8 = param_1;
  local_res18 = param_1;
  local_res20 = param_1 + 2;
  local_res10 = (longlong *)FUN_1800148d8(0x28);
  if (local_res10 == (longlong *)0x0) {
    puVar7 = (undefined8 *)0x0;
  }
  else {
    puVar7 = FUN_180004240(local_res10,(longlong *)&local_res8,&local_res8,param_4);
  }
  param_1[2] = puVar7;
  param_1[3] = 0;
  puVar7 = FUN_180001bb0(&local_res10,puVar7);
  plVar6 = local_res10;
  uVar4 = param_1[3];
  param_1[3] = *puVar7;
  *puVar7 = uVar4;
  if (local_res10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res10 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_res10 + 8))(local_res10);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 0x10))(plVar6);
      }
    }
  }
  FUN_18000c880();
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 180005160  FUN_180005160
 * SIG  undefined8 * FUN_180005160(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_180005160(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::bad_alloc::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 1800051a0  FUN_1800051a0
 * SIG  undefined8 * FUN_1800051a0(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_1800051a0(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = boost::bad_any_cast::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 1800051e0  FUN_1800051e0
 * SIG  undefined8 * FUN_1800051e0(undefined8 * param_1)
 * SIZE 0x21
 * ============================================================ */

undefined8 * FUN_1800051e0(undefined8 *param_1)

{
  param_1[2] = 0;
  param_1[1] = "bad cast";
  *param_1 = boost::bad_any_cast::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005210  FUN_180005210
 * SIG  undefined8 * FUN_180005210(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_180005210(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::bad_array_new_length::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005250  FUN_180005250
 * SIG  undefined8 * FUN_180005250(undefined8 * param_1)
 * SIZE 0x21
 * ============================================================ */

undefined8 * FUN_180005250(undefined8 *param_1)

{
  param_1[2] = 0;
  param_1[1] = "bad array new length";
  *param_1 = std::bad_array_new_length::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005280  FUN_180005280
 * SIG  undefined8 * FUN_180005280(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_180005280(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::bad_cast::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 1800052c0  FUN_1800052c0
 * SIG  undefined8 * FUN_1800052c0(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_1800052c0(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = boost::bad_function_call::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005300  FUN_180005300
 * SIG  undefined8 * FUN_180005300(undefined8 * param_1)
 * SIZE 0x4b
 * ============================================================ */

undefined8 * FUN_180005300(undefined8 *param_1)

{
  char *local_18;
  undefined1 local_10;
  
  local_10 = 1;
  *param_1 = std::exception::vftable;
  local_18 = "call to empty boost::function";
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(&local_18);
  *param_1 = boost::bad_function_call::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005360  FUN_180005360
 * SIG  undefined8 * FUN_180005360(undefined8 * param_1, longlong param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180005360(undefined8 *param_1,longlong param_2)

{
  longlong *plVar1;
  
  *param_1 = boost::exception::vftable;
  plVar1 = *(longlong **)(param_2 + 8);
  param_1[1] = plVar1;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))();
  }
  param_1[2] = *(undefined8 *)(param_2 + 0x10);
  param_1[3] = *(undefined8 *)(param_2 + 0x18);
  *(undefined4 *)(param_1 + 4) = *(undefined4 *)(param_2 + 0x20);
  *(undefined4 *)((longlong)param_1 + 0x24) = *(undefined4 *)(param_2 + 0x24);
  return param_1;
}


/* ============================================================
 * FUNC 1800053c0  FUN_1800053c0
 * SIG  undefined8 * FUN_1800053c0(undefined8 * param_1, longlong param_2)
 * SIZE 0x4d
 * ============================================================ */

undefined8 * FUN_1800053c0(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = boost::container::exception::vftable;
  param_1[3] = *(undefined8 *)(param_2 + 0x18);
  return param_1;
}


/* ============================================================
 * FUNC 180005410  exception
 * SIG  undefined exception(exception * this, exception * param_1)
 * SIZE 0x32
 * ============================================================ */

/* Library Function - Single Match
    public: __cdecl std::exception::exception(class std::exception const & __ptr64) __ptr64
   
   Library: Visual Studio 2019 Release */

exception * __thiscall std::exception::exception(exception *this,exception *param_1)

{
  *(undefined ***)this = vftable;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)(this + 0x10) = 0;
  __std_exception_copy(param_1 + 8);
  return this;
}


/* ============================================================
 * FUNC 180005450  FUN_180005450
 * SIG  undefined8 * FUN_180005450(undefined8 * param_1, longlong param_2)
 * SIZE 0x57
 * ============================================================ */

undefined8 * FUN_180005450(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = boost::container::exception::vftable;
  param_1[3] = *(undefined8 *)(param_2 + 0x18);
  *param_1 = boost::container::length_error::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 1800054b0  FUN_1800054b0
 * SIG  undefined8 * FUN_1800054b0(undefined8 * param_1, undefined8 param_2)
 * SIZE 0x19
 * ============================================================ */

undefined8 * FUN_1800054b0(undefined8 *param_1,undefined8 param_2)

{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = boost::container::length_error::vftable;
  param_1[3] = param_2;
  return param_1;
}


/* ============================================================
 * FUNC 1800054d0  FUN_1800054d0
 * SIG  undefined8 * FUN_1800054d0(undefined8 * param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

undefined8 * FUN_1800054d0(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::runtime_error::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180005510  FUN_180005510
 * SIG  undefined8 * FUN_180005510(undefined8 * param_1, longlong * param_2)
 * SIZE 0x125
 * ============================================================ */

undefined8 * FUN_180005510(undefined8 *param_1,longlong *param_2)

{
  ulonglong uVar1;
  uint *puVar2;
  ulonglong uVar3;
  longlong lVar4;
  uint *puVar5;
  uint *puVar6;
  
  puVar6 = (uint *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar3 = (param_2[1] - *param_2) / 0x18;
  if (uVar3 != 0) {
    if (0xaaaaaaaaaaaaaaa < uVar3) {
                    /* WARNING: Subroutine does not return */
      FUN_180008cc0();
    }
    uVar1 = uVar3 * 0x18;
    if (uVar1 < 0x1000) {
      if (uVar1 != 0) {
        puVar6 = (uint *)FUN_1800148d8(uVar1);
      }
    }
    else {
      if (uVar1 + 0x27 <= uVar1) {
                    /* WARNING: Subroutine does not return */
        FUN_180008ba0();
      }
      lVar4 = FUN_1800148d8(uVar1 + 0x27);
      if (lVar4 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      puVar6 = (uint *)(lVar4 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(puVar6 + -2) = lVar4;
    }
    *param_1 = puVar6;
    param_1[1] = puVar6;
    param_1[2] = puVar6 + uVar3 * 6;
    puVar2 = (uint *)param_2[1];
    for (puVar5 = (uint *)*param_2; puVar5 != puVar2; puVar5 = puVar5 + 6) {
      FUN_1800047e0(puVar6,puVar5);
      puVar6 = puVar6 + 6;
    }
    param_1[1] = puVar6;
  }
  return param_1;
}


/* ============================================================
 * FUNC 180005640  FUN_180005640
 * SIG  undefined FUN_180005640(longlong param_1)
 * SIZE 0x4b
 * ============================================================ */

void FUN_180005640(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180005690  ~ConstVisitor<DocumentPlacedArt::PlacedArt>
 * SIG  void ~ConstVisitor<DocumentPlacedArt::PlacedArt>(ConstVisitor<DocumentPlacedArt::PlacedArt> * this)
 * SIZE 0xb
 * ============================================================ */

/* protected: virtual __cdecl ArtDoc::ConstVisitor<class
   DocumentPlacedArt::PlacedArt>::~ConstVisitor<class DocumentPlacedArt::PlacedArt>(void) __ptr64 */

void __thiscall
ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::~ConstVisitor<DocumentPlacedArt::PlacedArt>
          (ConstVisitor<DocumentPlacedArt::PlacedArt> *this)

{
                    /* 0x5690  12  ??1?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@MEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return;
}


/* ============================================================
 * FUNC 1800056a0  ~Visitor<DocumentPlacedArt::PlacedArt>
 * SIG  void ~Visitor<DocumentPlacedArt::PlacedArt>(Visitor<DocumentPlacedArt::PlacedArt> * this)
 * SIZE 0xb
 * ============================================================ */

/* protected: virtual __cdecl ArtDoc::Visitor<class DocumentPlacedArt::PlacedArt>::~Visitor<class
   DocumentPlacedArt::PlacedArt>(void) __ptr64 */

void __thiscall
ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::~Visitor<DocumentPlacedArt::PlacedArt>
          (Visitor<DocumentPlacedArt::PlacedArt> *this)

{
                    /* 0x56a0  13  ??1?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


/* ============================================================
 * FUNC 1800056f0  FUN_1800056f0
 * SIG  undefined FUN_1800056f0(longlong param_1)
 * SIZE 0xa5
 * ============================================================ */

void FUN_1800056f0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 *_Memory;
  longlong lVar6;
  
  if (*(longlong *)(param_1 + 8) != 0) {
    *(undefined8 *)(*(longlong *)(param_1 + 0x18) + 8) = 0;
    **(undefined8 **)(param_1 + 0x10) = 0;
    _Memory = *(undefined8 **)(param_1 + 0x18);
    while (_Memory != (undefined8 *)0x0) {
      puVar4 = (undefined8 *)*_Memory;
      plVar5 = (longlong *)_Memory[3];
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar1 = plVar5 + 1;
        lVar6 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)(*plVar5 + 8))(plVar5);
          LOCK();
          piVar2 = (int *)((longlong)plVar5 + 0xc);
          iVar3 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar5 + 0x10))(plVar5);
          }
        }
      }
      free(_Memory);
      _Memory = puVar4;
    }
  }
  return;
}


/* ============================================================
 * FUNC 1800057d0  FUN_1800057d0
 * SIG  undefined FUN_1800057d0(undefined8 * param_1)
 * SIZE 0x32
 * ============================================================ */

void FUN_1800057d0(undefined8 *param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = (uint *)param_1[1];
  for (puVar2 = (uint *)*param_1; puVar2 != puVar1; puVar2 = puVar2 + 6) {
    FUN_180009ea0(puVar2);
  }
  return;
}


/* ============================================================
 * FUNC 180005810  FUN_180005810
 * SIG  undefined FUN_180005810(undefined8 * param_1)
 * SIZE 0x32
 * ============================================================ */

void FUN_180005810(undefined8 *param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = (uint *)param_1[1];
  for (puVar2 = (uint *)*param_1; puVar2 != puVar1; puVar2 = puVar2 + 6) {
    FUN_18000a260(puVar2);
  }
  return;
}


/* ============================================================
 * FUNC 180005860  FUN_180005860
 * SIG  undefined FUN_180005860(longlong * param_1)
 * SIZE 0x5e
 * ============================================================ */

void FUN_180005860(longlong *param_1)

{
  void *pvVar1;
  void *_Memory;
  
  if (0xf < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < param_1[3] + 1U) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return;
}


/* ============================================================
 * FUNC 1800058c0  FUN_1800058c0
 * SIG  undefined FUN_1800058c0(ulonglong * param_1)
 * SIZE 0x3e
 * ============================================================ */

void FUN_1800058c0(ulonglong *param_1)

{
  ulonglong uVar1;
  
  uVar1 = *param_1;
  if (uVar1 != 0) {
    if ((uVar1 & 1) == 0) {
      if (*(code **)(uVar1 & 0xfffffffffffffffe) != (code *)0x0) {
        (**(code **)(uVar1 & 0xfffffffffffffffe))(param_1 + 1,param_1 + 1,2);
      }
    }
    *param_1 = 0;
  }
  return;
}


/* ============================================================
 * FUNC 180005900  FUN_180005900
 * SIG  undefined FUN_180005900(ulonglong * param_1)
 * SIZE 0x3e
 * ============================================================ */

void FUN_180005900(ulonglong *param_1)

{
  ulonglong uVar1;
  
  uVar1 = *param_1;
  if (uVar1 != 0) {
    if ((uVar1 & 1) == 0) {
      if (*(code **)(uVar1 & 0xfffffffffffffffe) != (code *)0x0) {
        (**(code **)(uVar1 & 0xfffffffffffffffe))(param_1 + 1,param_1 + 1,2);
      }
    }
    *param_1 = 0;
  }
  return;
}


/* ============================================================
 * FUNC 180005940  FUN_180005940
 * SIG  undefined FUN_180005940(longlong * param_1)
 * SIZE 0x2c
 * ============================================================ */

void FUN_180005940(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 180005970  FUN_180005970
 * SIG  undefined FUN_180005970(longlong param_1)
 * SIZE 0x24
 * ============================================================ */

void FUN_180005970(longlong param_1)

{
  (**(code **)(**(longlong **)(param_1 + 0xb8) + 0x18))();
  FUN_180008d60(param_1);
  return;
}


/* ============================================================
 * FUNC 1800059a0  FUN_1800059a0
 * SIG  undefined FUN_1800059a0(longlong param_1)
 * SIZE 0x23
 * ============================================================ */

void FUN_1800059a0(longlong param_1)

{
  LeaveCriticalSection(*(LPCRITICAL_SECTION *)(param_1 + 0xb8));
  FUN_180008d60(param_1);
  return;
}


/* ============================================================
 * FUNC 1800059d0  FUN_1800059d0
 * SIG  undefined FUN_1800059d0(longlong * param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_1800059d0(longlong *param_1)

{
  FUN_1800023e0(param_1 + 3,param_1 + 3);
  FUN_180005a00(param_1);
  return;
}


/* ============================================================
 * FUNC 180005a00  FUN_180005a00
 * SIG  undefined FUN_180005a00(longlong * param_1)
 * SIZE 0xa3
 * ============================================================ */

void FUN_180005a00(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong lVar7;
  
  puVar4 = (undefined8 *)*param_1;
  *(undefined8 *)puVar4[1] = 0;
  puVar4 = (undefined8 *)*puVar4;
  while (puVar4 != (undefined8 *)0x0) {
    plVar5 = (longlong *)puVar4[3];
    puVar6 = (undefined8 *)*puVar4;
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar5 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 0x10))(plVar5);
        }
      }
    }
    free(puVar4);
    puVar4 = puVar6;
  }
  free((void *)*param_1);
  return;
}


/* ============================================================
 * FUNC 180005ab0  FUN_180005ab0
 * SIG  undefined FUN_180005ab0(char * param_1)
 * SIZE 0xf
 * ============================================================ */

void FUN_180005ab0(char *param_1)

{
  FUN_180003950(param_1);
  return;
}


/* ============================================================
 * FUNC 180005ac0  FUN_180005ac0
 * SIG  undefined FUN_180005ac0(longlong * param_1)
 * SIZE 0x28
 * ============================================================ */

void FUN_180005ac0(longlong *param_1)

{
  char cVar1;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)*param_1 + 0x20))();
    if (cVar1 != '\0') {
      *param_1 = 0;
    }
  }
  return;
}


/* ============================================================
 * FUNC 180005b20  FUN_180005b20
 * SIG  undefined FUN_180005b20(longlong * param_1)
 * SIZE 0x9e
 * ============================================================ */

void FUN_180005b20(longlong *param_1)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *_Memory;
  longlong *plVar3;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)param_1[1]) {
    do {
      puVar1 = (undefined8 *)plVar3[4];
      if (puVar1 != (undefined8 *)0x0) {
        (**(code **)*puVar1)(puVar1,1);
      }
      if (0xf < (ulonglong)plVar3[3]) {
        pvVar2 = (void *)*plVar3;
        _Memory = pvVar2;
        if ((0xfff < plVar3[3] + 1U) &&
           (_Memory = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(_Memory);
      }
      plVar3[2] = 0;
      plVar3[3] = 0xf;
      *(undefined1 *)plVar3 = 0;
      plVar3 = (longlong *)(*param_1 + 0x28);
      *param_1 = (longlong)plVar3;
    } while (plVar3 != (longlong *)param_1[1]);
  }
  return;
}


/* ============================================================
 * FUNC 180005bc0  FUN_180005bc0
 * SIG  undefined FUN_180005bc0(longlong param_1)
 * SIZE 0x4b
 * ============================================================ */

void FUN_180005bc0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180005c10  FUN_180005c10
 * SIG  undefined FUN_180005c10(longlong param_1)
 * SIZE 0x4c
 * ============================================================ */

void FUN_180005c10(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180005c60  FUN_180005c60
 * SIG  undefined FUN_180005c60(undefined8 * param_1)
 * SIZE 0x9b
 * ============================================================ */

void FUN_180005c60(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = boost::signals2::
             signal<void___cdecl(ArtDoc::Content&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Content&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Content&___ptr64)>,boost::signals2::mutex>
             ::vftable;
  plVar4 = (longlong *)param_1[3];
  if (plVar4 == (longlong *)0x0) {
    *param_1 = boost::signals2::signal_base::vftable;
    return;
  }
  LOCK();
  plVar1 = plVar4 + 1;
  lVar5 = *plVar1;
  *(int *)plVar1 = (int)*plVar1 + -1;
  UNLOCK();
  if ((int)lVar5 != 1) {
    *param_1 = boost::signals2::signal_base::vftable;
    return;
  }
  (**(code **)(*plVar4 + 8))(plVar4);
  LOCK();
  piVar2 = (int *)((longlong)plVar4 + 0xc);
  iVar3 = *piVar2;
  *piVar2 = *piVar2 + -1;
  UNLOCK();
  if (iVar3 == 1) {
    (**(code **)(*plVar4 + 0x10))(plVar4);
  }
  *param_1 = boost::signals2::signal_base::vftable;
  return;
}


/* ============================================================
 * FUNC 180005d00  FUN_180005d00
 * SIG  undefined FUN_180005d00(longlong * param_1)
 * SIZE 0x47
 * ============================================================ */

void FUN_180005d00(longlong *param_1)

{
  ulonglong uVar1;
  
  uVar1 = param_1[4];
  if (uVar1 != 0) {
    if ((uVar1 & 1) == 0) {
      if (*(code **)(uVar1 & 0xfffffffffffffffe) != (code *)0x0) {
        (**(code **)(uVar1 & 0xfffffffffffffffe))(param_1 + 5,param_1 + 5,2);
      }
    }
    param_1[4] = 0;
  }
  FUN_180008be0(param_1);
  return;
}


/* ============================================================
 * FUNC 180005d50  FUN_180005d50
 * SIG  undefined FUN_180005d50(char * param_1)
 * SIZE 0x3ab
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180005d50(char *param_1)

{
  int *piVar1;
  ulonglong uVar2;
  longlong *plVar3;
  int iVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong lVar7;
  size_t sVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  undefined1 auStack_128 [32];
  undefined1 local_108 [8];
  longlong *local_100;
  undefined8 local_f8 [20];
  ulonglong local_58;
  undefined8 *local_50;
  ulonglong local_48;
  longlong *local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_128;
  plVar5 = *(longlong **)(param_1 + 0x120);
  if (plVar5 != (longlong *)0x0) {
    local_58 = 10;
    local_50 = local_f8;
    puVar12 = (undefined8 *)0x0;
    local_48 = 0;
    local_40 = plVar5;
    (**(code **)(*plVar5 + 0x10))();
    plVar5 = *(longlong **)(param_1 + 0x120);
    piVar1 = (int *)((longlong)plVar5 + 0x1c);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      puVar6 = (undefined8 *)(**(code **)(*plVar5 + 0x20))(plVar5,local_108);
      if (local_48 == local_58) {
        uVar2 = local_48 + 1;
        if (local_58 < uVar2) {
          uVar13 = local_58 * 4;
          if (local_58 * 4 < uVar2) {
            uVar13 = uVar2;
          }
          if (uVar13 < 0xb) {
            puVar12 = local_f8;
          }
          else {
            if (0xfffffffffffffff < uVar13) {
LAB_1800060f8:
                    /* WARNING: Subroutine does not return */
              FUN_180008ba0();
            }
            sVar8 = uVar13 * 0x10;
            if (sVar8 < 0x1000) {
              if (sVar8 != 0) {
                puVar12 = (undefined8 *)FUN_1800148d8(sVar8);
              }
            }
            else {
              if (sVar8 + 0x27 <= sVar8) goto LAB_1800060f8;
              lVar7 = FUN_1800148d8(sVar8 + 0x27);
              if (lVar7 == 0) goto LAB_180005f80;
              puVar12 = (undefined8 *)(lVar7 + 0x27U & 0xffffffffffffffe0);
              puVar12[-1] = lVar7;
            }
          }
          puVar11 = local_50 + local_48 * 2;
          puVar10 = puVar12;
          for (puVar9 = local_50; puVar9 != puVar11; puVar9 = puVar9 + 2) {
            *puVar10 = *puVar9;
            lVar7 = puVar9[1];
            puVar10[1] = lVar7;
            if (lVar7 != 0) {
              LOCK();
              *(int *)(lVar7 + 8) = *(int *)(lVar7 + 8) + 1;
              UNLOCK();
            }
            puVar10 = puVar10 + 2;
          }
          if (local_50 != (undefined8 *)0x0) {
            if (local_48 != 0) {
              puVar10 = local_50 + local_48 * 2 + -2;
              puVar9 = puVar10 + local_48 * -2;
              for (; puVar9 < puVar10; puVar10 = puVar10 + -2) {
                plVar5 = (longlong *)puVar10[1];
                if (plVar5 != (longlong *)0x0) {
                  LOCK();
                  plVar3 = plVar5 + 1;
                  lVar7 = *plVar3;
                  *(int *)plVar3 = (int)*plVar3 + -1;
                  UNLOCK();
                  if ((int)lVar7 == 1) {
                    (**(code **)(*plVar5 + 8))(plVar5);
                    LOCK();
                    piVar1 = (int *)((longlong)plVar5 + 0xc);
                    iVar4 = *piVar1;
                    *piVar1 = *piVar1 + -1;
                    UNLOCK();
                    if (iVar4 == 1) {
                      (**(code **)(*plVar5 + 0x10))(plVar5);
                    }
                  }
                }
              }
            }
            if (10 < local_58) {
              puVar10 = local_50;
              if ((0xfff < local_58 << 4) &&
                 (puVar10 = (undefined8 *)local_50[-1],
                 0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar10)))) {
LAB_180005f80:
                    /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
              }
              free(puVar10);
            }
          }
          local_58 = uVar13;
          local_50 = puVar12;
        }
        uVar2 = local_48;
        puVar12 = local_50;
        local_50[local_48 * 2] = *puVar6;
        lVar7 = puVar6[1];
        puVar12[uVar2 * 2 + 1] = lVar7;
      }
      else {
        local_50[local_48 * 2] = *puVar6;
        lVar7 = puVar6[1];
        (local_50 + local_48 * 2)[1] = lVar7;
      }
      if (lVar7 != 0) {
        LOCK();
        *(int *)(lVar7 + 8) = *(int *)(lVar7 + 8) + 1;
        UNLOCK();
      }
      local_48 = local_48 + 1;
      if (local_100 != (longlong *)0x0) {
        LOCK();
        plVar5 = local_100 + 1;
        lVar7 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)(*local_100 + 8))(local_100);
          LOCK();
          piVar1 = (int *)((longlong)local_100 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*local_100 + 0x10))(local_100);
          }
        }
      }
    }
    (**(code **)(*local_40 + 0x18))();
    if (local_50 != (undefined8 *)0x0) {
      if (local_48 != 0) {
        puVar12 = local_50 + local_48 * 2 + -2;
        puVar6 = puVar12 + local_48 * -2;
        for (; puVar6 < puVar12; puVar12 = puVar12 + -2) {
          plVar5 = (longlong *)puVar12[1];
          if (plVar5 != (longlong *)0x0) {
            LOCK();
            plVar3 = plVar5 + 1;
            lVar7 = *plVar3;
            *(int *)plVar3 = (int)*plVar3 + -1;
            UNLOCK();
            if ((int)lVar7 == 1) {
              (**(code **)(*plVar5 + 8))(plVar5);
              LOCK();
              piVar1 = (int *)((longlong)plVar5 + 0xc);
              iVar4 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar4 == 1) {
                (**(code **)(*plVar5 + 0x10))(plVar5);
              }
            }
          }
        }
      }
      if (10 < local_58) {
        puVar12 = local_50;
        if ((0xfff < local_58 << 4) &&
           (puVar12 = (undefined8 *)local_50[-1],
           0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(puVar12);
      }
    }
  }
  FUN_180008e60((longlong)(param_1 + 8));
  if (*param_1 != '\0') {
    *param_1 = '\0';
  }
  return;
}


/* ============================================================
 * FUNC 180006110  FUN_180006110
 * SIG  undefined FUN_180006110(undefined8 * param_1)
 * SIZE 0x53
 * ============================================================ */

void FUN_180006110(undefined8 *param_1)

{
  char cVar1;
  
  param_1[4] = boost::exception::vftable;
  if ((longlong *)param_1[5] != (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)param_1[5] + 0x20))();
    if (cVar1 != '\0') {
      param_1[5] = 0;
    }
  }
  param_1[1] = std::exception::vftable;
  __std_exception_destroy(param_1 + 2);
  *param_1 = boost::exception_detail::clone_base::vftable;
  return;
}


/* ============================================================
 * FUNC 180006170  ~PlacedArt
 * SIG  void ~PlacedArt(PlacedArt * this)
 * SIZE 0x5a
 * ============================================================ */

/* public: virtual __cdecl DocumentPlacedArt::PlacedArt::~PlacedArt(void) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::~PlacedArt(PlacedArt *this)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  
                    /* 0x6170  14  ??1PlacedArt@DocumentPlacedArt@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_18000a5e0((undefined8 *)(this + 0x378));
  plVar3 = *(longlong **)(this + 0x380);
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    piVar1 = (int *)((longlong)plVar3 + 0xc);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(*plVar3 + 0x10))();
    }
  }
                    /* WARNING: Could not recover jumptable at 0x0001800061c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Group::~Group((Group *)this);
  return;
}


/* ============================================================
 * FUNC 1800062a0  FUN_1800062a0
 * SIG  undefined FUN_1800062a0(longlong * param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x28
 * ============================================================ */

void FUN_1800062a0(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  if (*(uint *)(*param_1 + 0x118) < *(uint *)(*param_1 + 0x11c)) {
    FUN_18000ab60((undefined8 *)param_1[1],param_1[2],param_3,param_4);
  }
  return;
}


/* ============================================================
 * FUNC 1800062d0  FUN_1800062d0
 * SIG  undefined FUN_1800062d0(longlong * param_1)
 * SIZE 0x4b
 * ============================================================ */

void FUN_1800062d0(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)*param_1;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180006340  _guard_check_icall
 * SIG  void _guard_check_icall(void * this, PlacedArt * param_1)
 * SIZE 0x3
 * ============================================================ */

void __thiscall _guard_check_icall(void *this,PlacedArt *param_1)

{
                    /* 0x6340  36
                       ?EndVisit@?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@UEAAXAEBVPlacedArt@DocumentPlacedArt@@@Z
                       0x6340  37
                       ?EndVisit@?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@UEAAXAEAVPlacedArt@DocumentPlacedArt@@@Z
                        */
  return;
}


/* ============================================================
 * FUNC 180006350  operator=
 * SIG  ConstVisitor<class_DocumentPlacedArt::PlacedArt> * operator=(ConstVisitor<DocumentPlacedArt::PlacedArt> * this, ConstVisitor<class_DocumentPlacedArt::PlacedArt> * param_1)
 * SIZE 0x4
 * ============================================================ */

/* public: class ArtDoc::ConstVisitor<class DocumentPlacedArt::PlacedArt> & __ptr64 __cdecl
   ArtDoc::ConstVisitor<class DocumentPlacedArt::PlacedArt>::operator=(class
   ArtDoc::ConstVisitor<class DocumentPlacedArt::PlacedArt> const & __ptr64) __ptr64 */

ConstVisitor<class_DocumentPlacedArt::PlacedArt> * __thiscall
ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::operator=
          (ConstVisitor<DocumentPlacedArt::PlacedArt> *this,
          ConstVisitor<class_DocumentPlacedArt::PlacedArt> *param_1)

{
                    /* 0x6350  17
                       ??4?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAAAEAV01@AEBV01@@Z
                       0x6350  18
                       ??4?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@QEAAAEAV01@AEBV01@@Z */
  return (ConstVisitor<class_DocumentPlacedArt::PlacedArt> *)this;
}


/* ============================================================
 * FUNC 180006360  FUN_180006360
 * SIG  longlong * FUN_180006360(longlong * param_1, longlong * param_2)
 * SIZE 0x8b
 * ============================================================ */

longlong * FUN_180006360(longlong *param_1,longlong *param_2)

{
  void *pvVar1;
  longlong lVar2;
  void *_Memory;
  
  if (param_1 != param_2) {
    if (0xf < (ulonglong)param_1[3]) {
      pvVar1 = (void *)*param_1;
      _Memory = pvVar1;
      if ((0xfff < param_1[3] + 1U) &&
         (_Memory = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory);
    }
    param_1[3] = 0xf;
    param_1[2] = 0;
    *(undefined1 *)param_1 = 0;
    lVar2 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = lVar2;
    lVar2 = param_2[3];
    param_1[2] = param_2[2];
    param_1[3] = lVar2;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800063f0  FUN_1800063f0
 * SIG  undefined8 * FUN_1800063f0(undefined8 * param_1, undefined8 * param_2)
 * SIZE 0x80
 * ============================================================ */

undefined8 * FUN_1800063f0(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  
  uVar4 = *param_2;
  uVar5 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  plVar6 = (longlong *)param_1[1];
  *param_1 = uVar4;
  param_1[1] = uVar5;
  if (plVar6 == (longlong *)0x0) {
    return param_1;
  }
  LOCK();
  plVar1 = plVar6 + 1;
  lVar7 = *plVar1;
  *(int *)plVar1 = (int)*plVar1 + -1;
  UNLOCK();
  if ((int)lVar7 == 1) {
    (**(code **)(*plVar6 + 8))(plVar6);
    LOCK();
    piVar2 = (int *)((longlong)plVar6 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*plVar6 + 0x10))(plVar6);
    }
  }
  return param_1;
}


/* ============================================================
 * FUNC 180006470  FUN_180006470
 * SIG  undefined * FUN_180006470(void)
 * SIZE 0x8
 * ============================================================ */

undefined * FUN_180006470(void)

{
  return PTR_DAT_180027000;
}


/* ============================================================
 * FUNC 180006480  FUN_180006480
 * SIG  undefined8 FUN_180006480(undefined8 * param_1)
 * SIZE 0x4
 * ============================================================ */

undefined8 FUN_180006480(undefined8 *param_1)

{
  return *param_1;
}


/* ============================================================
 * FUNC 180006490  FUN_180006490
 * SIG  longlong FUN_180006490(longlong * param_1)
 * SIZE 0x8
 * ============================================================ */

longlong FUN_180006490(longlong *param_1)

{
  return *param_1 + 0x10;
}


/* ============================================================
 * FUNC 1800064a0  FUN_1800064a0
 * SIG  undefined FUN_1800064a0(longlong * param_1, Content * param_2)
 * SIZE 0x2d7
 * ============================================================ */

void FUN_1800064a0(longlong *param_1,Content *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  FormPaint *this;
  longlong *plVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  longlong lVar9;
  Path *this_00;
  shared_ptr<ArtPaint::Paint_const_> *psVar10;
  Content *pCVar11;
  undefined8 uVar12;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar13;
  double *pdVar14;
  shared_ptr<YAGL::Compound_const_> *psVar15;
  double local_138;
  double dStack_130;
  double local_128;
  double dStack_120;
  undefined8 local_118;
  double dStack_110;
  undefined8 local_108;
  double dStack_100;
  undefined8 local_f8;
  double dStack_f0;
  FormPaint *local_e8;
  longlong *local_e0;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_d8 [16];
  undefined1 local_c8 [8];
  longlong *local_c0;
  undefined8 local_b8;
  double dStack_b0;
  undefined8 local_a8;
  double dStack_a0;
  Transformable local_98 [112];
  
  this_00 = DocumentPlacedArt::PlacedArt::GetFormInstance((PlacedArt *)*param_1);
  if (this_00 != (Path *)0x0) {
    psVar10 = ArtDoc::Fillable::GetFillPaint((Fillable *)this_00);
    this = *(FormPaint **)psVar10;
    if (*(longlong *)(psVar10 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar10 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar4 = *(longlong **)(psVar10 + 8);
    local_e8 = this;
    local_e0 = plVar4;
    if (this != (FormPaint *)0x0) {
      pCVar11 = ArtPaint::FormPaint::GetContent(this);
      if (param_2 == pCVar11) {
        DocumentEdit::GetPageBox(this,*(PageBox *)(*param_1 + 0x370));
        uVar12 = YAGL::GetRectangleCompound(local_d8);
        pTVar13 = ArtPaint::FormPaint::GetFormTransformation(this);
        pdVar14 = (double *)ArtDoc::GetAbsoluteTransformation(local_98);
        dVar7 = *pdVar14;
        dVar8 = pdVar14[1];
        dVar5 = pdVar14[2];
        dVar6 = pdVar14[3];
        local_138 = dVar7 * *(double *)pTVar13 + dVar5 * *(double *)(pTVar13 + 8);
        dStack_130 = dVar8 * *(double *)pTVar13 + dVar6 * *(double *)(pTVar13 + 8);
        local_128 = dVar5 * *(double *)(pTVar13 + 0x18) + dVar7 * *(double *)(pTVar13 + 0x10);
        dStack_120 = dVar6 * *(double *)(pTVar13 + 0x18) + dVar8 * *(double *)(pTVar13 + 0x10);
        local_b8 = *(undefined8 *)(pTVar13 + 0x30);
        dStack_b0 = *(double *)(pTVar13 + 0x38);
        local_118 = *(undefined8 *)(pTVar13 + 0x20);
        dStack_f0 = *(double *)(pTVar13 + 0x28) * dVar7;
        dStack_110 = dStack_b0 * dVar5 + dStack_f0 + pdVar14[5];
        local_a8 = *(undefined8 *)(pTVar13 + 0x30);
        dStack_a0 = *(double *)(pTVar13 + 0x38);
        local_108 = *(undefined8 *)(pTVar13 + 0x20);
        dVar5 = dStack_a0 * dVar6 + *(double *)(pTVar13 + 0x28) * dVar8;
        dStack_100 = dVar5 + pdVar14[7];
        local_f8 = local_118;
        psVar15 = (shared_ptr<YAGL::Compound_const_> *)
                  YAGL::operator*(local_c8,&local_138,uVar12,SUB84(dVar7,0),local_108,
                                  *(double *)(pTVar13 + 0x28) * dVar8,(int)local_108,dVar5);
        DocumentPlacedArt::SetClippingCompound((PlacedArt *)*param_1,psVar15);
        if (local_c0 != (longlong *)0x0) {
          LOCK();
          plVar2 = local_c0 + 1;
          lVar9 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar9 == 1) {
            (**(code **)*local_c0)(local_c0);
            LOCK();
            piVar1 = (int *)((longlong)local_c0 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*local_c0 + 8))(local_c0);
            }
          }
        }
      }
    }
    if (local_e0 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar9 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180006780  FUN_180006780
 * SIG  undefined8 FUN_180006780(void)
 * SIZE 0x30d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_180006780(void)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  uint *puVar6;
  char cVar7;
  signal<void___cdecl(ArtDoc::Document&___ptr64),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Document&___ptr64)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Document&___ptr64)>,boost::signals2::dummy_mutex>
  *psVar8;
  undefined8 *puVar9;
  undefined8 *extraout_RAX;
  uint *puVar10;
  undefined8 *puVar11;
  undefined1 auStackY_1d8 [32];
  longlong local_198;
  longlong *local_190;
  uint *local_188;
  uint *puStack_180;
  longlong local_178;
  undefined8 *local_168;
  undefined1 local_160 [40];
  ulonglong local_138;
  undefined1 local_130 [32];
  ulonglong local_110;
  undefined1 local_108 [32];
  undefined8 local_e8 [20];
  ulonglong local_48;
  undefined8 *local_40;
  longlong local_38;
  longlong local_30;
  ulonglong local_28;
  
  local_28 = DAT_1800270c0 ^ (ulonglong)auStackY_1d8;
  psVar8 = ArtDoc::GetOnDocumentCreated();
  local_188 = (uint *)0x0;
  puStack_180 = (uint *)0x0;
  local_178 = 0;
  local_168 = (undefined8 *)0x0;
  cVar7 = FUN_18000af30();
  if (cVar7 == '\0') {
    local_110 = 0x180018849;
  }
  else {
    local_110 = 0;
  }
  local_138 = 0;
  FUN_18000bbd0(&local_138,&local_110);
  FUN_18000bbd0(&local_110,(ulonglong *)&local_168);
  FUN_18000bbd0((ulonglong *)&local_168,&local_138);
  if (local_138 != 0) {
    if (((local_138 & 1) == 0) && (*(code **)(local_138 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)(local_138 & 0xfffffffffffffffe))(local_130,local_130,2);
    }
    local_138 = 0;
  }
  if (((local_110 != 0) && ((local_110 & 1) == 0)) &&
     (*(code **)(local_110 & 0xfffffffffffffffe) != (code *)0x0)) {
    (**(code **)(local_110 & 0xfffffffffffffffe))(local_108,local_108,2);
  }
  local_30 = (*(longlong **)(psVar8 + 0x10))[3];
  local_48 = 10;
  local_40 = local_e8;
  local_38 = 0;
  FUN_18000c170(*(longlong **)(psVar8 + 0x10),&local_198,local_e8,(longlong *)&local_188,0);
  if (local_40 != (undefined8 *)0x0) {
    if (local_38 != 0) {
      puVar9 = local_40 + local_38 * 2 + -2;
      puVar11 = puVar9 + local_38 * -2;
      for (; puVar11 < puVar9; puVar9 = puVar9 + -2) {
        plVar4 = (longlong *)puVar9[1];
        if (plVar4 != (longlong *)0x0) {
          LOCK();
          plVar1 = plVar4 + 1;
          lVar5 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
            LOCK();
            piVar2 = (int *)((longlong)plVar4 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar4 + 0x10))(plVar4);
            }
          }
        }
      }
    }
    if (10 < local_48) {
      puVar9 = local_40;
      if ((0xfff < local_48 << 4) &&
         (puVar9 = (undefined8 *)local_40[-1],
         0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)puVar9)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar9);
    }
  }
  if (local_190 != (longlong *)0x0) {
    LOCK();
    piVar2 = (int *)((longlong)local_190 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*local_190 + 0x10))();
    }
  }
  puVar9 = local_168;
  if (local_168 != (undefined8 *)0x0) {
    if (((ulonglong)local_168 & 1) == 0) {
      puVar9 = (undefined8 *)((ulonglong)local_168 & 0xfffffffffffffffe);
      if ((code *)*puVar9 != (code *)0x0) {
        puVar9 = (undefined8 *)(*(code *)*puVar9)(local_160,local_160,2);
      }
    }
    local_168 = (undefined8 *)0x0;
  }
  puVar6 = puStack_180;
  puVar10 = local_188;
  if (local_188 != (uint *)0x0) {
    for (; puVar10 != puVar6; puVar10 = puVar10 + 6) {
      FUN_18000a260(puVar10);
    }
    puVar10 = local_188;
    if ((0xfff < (ulonglong)(((local_178 - (longlong)local_188) / 0x18) * 0x18)) &&
       (puVar10 = *(uint **)(local_188 + -2),
       0x1f < (ulonglong)((longlong)local_188 + (-8 - (longlong)puVar10)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar10);
    puVar9 = extraout_RAX;
  }
  return CONCAT71((int7)((ulonglong)puVar9 >> 8),1);
}


/* ============================================================
 * FUNC 180006a90  FUN_180006a90
 * SIG  undefined FUN_180006a90(longlong * param_1, undefined8 param_2, undefined8 param_3, longlong * param_4)
 * SIZE 0x316
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180006a90(longlong *param_1,undefined8 param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  undefined1 auStackY_308 [32];
  longlong local_2c8;
  longlong local_2c0;
  longlong lStack_2b8;
  char *local_2b0;
  longlong lStack_2a8;
  longlong local_2a0;
  longlong *plStack_298;
  char *local_290;
  longlong *plStack_288;
  char *local_280;
  longlong *local_278;
  longlong *local_270;
  longlong local_268;
  longlong lStack_260;
  char *local_258;
  longlong lStack_250;
  longlong local_248;
  longlong *plStack_240;
  char *local_238;
  longlong *plStack_230;
  undefined8 local_228 [20];
  ulonglong local_188;
  undefined8 *local_180;
  longlong local_178;
  LPCRITICAL_SECTION local_170;
  char local_168 [8];
  undefined1 local_160 [240];
  undefined8 local_70;
  undefined1 *local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStackY_308;
  local_170 = (LPCRITICAL_SECTION)param_1[3];
  local_188 = 10;
  local_180 = local_228;
  local_178 = 0;
  EnterCriticalSection(local_170);
  if ((param_1[1] != 0) && (*(int *)(param_1[1] + 8) == 1)) {
    local_2c8 = param_1[2];
    if ((longlong *)local_2c8 == (longlong *)**(longlong **)*param_1) {
      local_2c8 = *(longlong *)**(longlong **)*param_1;
    }
    param_4 = &local_2c8;
    FUN_18000bc70(param_1,local_228,'\0',param_4,1);
  }
  plVar3 = (longlong *)*param_1;
  plVar4 = (longlong *)param_1[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
  }
  LeaveCriticalSection(local_170);
  if (local_180 != (undefined8 *)0x0) {
    if (local_178 != 0) {
      puVar7 = local_180 + local_178 * 2 + -2;
      puVar9 = puVar7 + local_178 * -2;
      for (; puVar9 < puVar7; puVar7 = puVar7 + -2) {
        plVar8 = (longlong *)puVar7[1];
        if (plVar8 != (longlong *)0x0) {
          LOCK();
          plVar5 = plVar8 + 1;
          lVar6 = *plVar5;
          *(int *)plVar5 = (int)*plVar5 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)(*plVar8 + 8))(plVar8);
            LOCK();
            piVar1 = (int *)((longlong)plVar8 + 0xc);
            iVar2 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*plVar8 + 0x10))(plVar8);
            }
          }
        }
      }
    }
    if (10 < local_188) {
      puVar7 = local_180;
      if ((0xfff < local_188 << 4) &&
         (puVar7 = (undefined8 *)local_180[-1],
         0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar7)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar7);
    }
  }
  local_168[0] = '\0';
  local_70 = 10;
  local_68 = local_160;
  local_60 = 0;
  local_50 = 0;
  local_48 = 0;
  plVar5 = (longlong *)*plVar3;
  local_280 = local_168;
  local_2c0 = *plVar5;
  local_2b0 = local_168;
  lStack_2b8 = local_2c0;
  lStack_2a8 = local_2c0;
  local_278 = param_1;
  local_270 = plVar5;
  local_58 = param_2;
  FUN_18000afe0(&local_2c0);
  plStack_298 = *(longlong **)*plVar3;
  local_2a0 = *plStack_298;
  local_290 = local_168;
  plStack_288 = plStack_298;
  FUN_18000afe0(&local_2a0);
  local_268 = local_2c0;
  lStack_260 = lStack_2b8;
  local_258 = local_2b0;
  lStack_250 = lStack_2a8;
  local_248 = local_2a0;
  plStack_240 = plStack_298;
  local_238 = local_290;
  plStack_230 = plStack_288;
  plVar8 = &local_268;
  FUN_180001fb0(plVar3[2],&local_248,plVar8);
  if ((uint)local_50 < local_50._4_4_) {
    FUN_18000ab60(param_1,(longlong)plVar5,plVar8,param_4);
  }
  FUN_180005d50(local_168);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar3 = plVar4 + 1;
    lVar6 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 0x10))();
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180006db0  FUN_180006db0
 * SIG  undefined8 * FUN_180006db0(undefined8 * param_1, uint param_2)
 * SIZE 0x89
 * ============================================================ */

undefined8 * FUN_180006db0(undefined8 *param_1,uint param_2)

{
  if ((param_2 & 2) == 0) {
    *param_1 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::_vftable_;
    if ((param_2 & 1) != 0) {
      free(param_1);
    }
    return param_1;
  }
  _eh_vector_destructor_iterator_
            (param_1,8,param_1[-1],
             ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::
             ~ConstVisitor<DocumentPlacedArt::PlacedArt>);
  if ((param_2 & 1) != 0) {
    free(param_1 + -1);
  }
  return param_1 + -1;
}


/* ============================================================
 * FUNC 180006e40  FUN_180006e40
 * SIG  undefined8 * FUN_180006e40(undefined8 * param_1, uint param_2)
 * SIZE 0x89
 * ============================================================ */

undefined8 * FUN_180006e40(undefined8 *param_1,uint param_2)

{
  if ((param_2 & 2) == 0) {
    *param_1 = ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::_vftable_;
    if ((param_2 & 1) != 0) {
      free(param_1);
    }
    return param_1;
  }
  _eh_vector_destructor_iterator_
            (param_1,8,param_1[-1],
             ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::~Visitor<DocumentPlacedArt::PlacedArt>);
  if ((param_2 & 1) != 0) {
    free(param_1 + -1);
  }
  return param_1 + -1;
}


/* ============================================================
 * FUNC 180006ecc  FUN_180006ecc
 * SIG  undefined FUN_180006ecc(longlong param_1, ulonglong param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_180006ecc(longlong param_1,ulonglong param_2)

{
  FUN_180007520((undefined8 *)(param_1 + -8),param_2);
  return;
}


/* ============================================================
 * FUNC 180006ed8  FUN_180006ed8
 * SIG  undefined FUN_180006ed8(longlong param_1, ulonglong param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_180006ed8(longlong param_1,ulonglong param_2)

{
  FUN_180007520((undefined8 *)(param_1 + -0x20),param_2);
  return;
}


/* ============================================================
 * FUNC 180006ee4  FUN_180006ee4
 * SIG  undefined FUN_180006ee4(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_180006ee4(longlong param_1,uint param_2)

{
  FUN_1800075a0((Path *)(param_1 + -0x20),param_2);
  return;
}


/* ============================================================
 * FUNC 180006ef0  FUN_180006ef0
 * SIG  PlacedArt * FUN_180006ef0(PlacedArt * param_1, uint param_2)
 * SIZE 0x87
 * ============================================================ */

PlacedArt * FUN_180006ef0(PlacedArt *param_1,uint param_2)

{
  if ((param_2 & 2) == 0) {
    DocumentPlacedArt::PlacedArt::~PlacedArt(param_1);
    if ((param_2 & 1) != 0) {
      free(param_1);
    }
    return param_1;
  }
  _eh_vector_destructor_iterator_
            (param_1,0x388,*(__uint64 *)(param_1 + -8),DocumentPlacedArt::PlacedArt::~PlacedArt);
  if ((param_2 & 1) != 0) {
    free(param_1 + -8);
  }
  return param_1 + -8;
}


/* ============================================================
 * FUNC 180006f78  FUN_180006f78
 * SIG  undefined FUN_180006f78(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_180006f78(longlong param_1,uint param_2)

{
  FUN_180006ef0((PlacedArt *)(param_1 + -0x20),param_2);
  return;
}


/* ============================================================
 * FUNC 180006f90  FUN_180006f90
 * SIG  undefined8 * FUN_180006f90(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180006f90(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<_anon_48C04A40::RegenerationHUB>::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180006fc0  FUN_180006fc0
 * SIG  undefined8 * FUN_180006fc0(undefined8 * param_1, ulonglong param_2)
 * SIZE 0xdc
 * ============================================================ */

undefined8 * FUN_180006fc0(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool),boost::function<void___cdecl(ArtDoc::ChangeCollector&___ptr64,bool)>_>,boost::signals2::dummy_mutex>
             ::vftable;
  plVar4 = (longlong *)param_1[7];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  plVar4 = (longlong *)param_1[5];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  *param_1 = boost::signals2::detail::connection_body_base::vftable;
  plVar4 = (longlong *)param_1[2];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    piVar2 = (int *)((longlong)plVar4 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*plVar4 + 0x10))();
    }
  }
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800070a0  FUN_1800070a0
 * SIG  undefined8 * FUN_1800070a0(undefined8 * param_1, ulonglong param_2)
 * SIZE 0xdc
 * ============================================================ */

undefined8 * FUN_1800070a0(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Content&___ptr64),boost::function<void___cdecl(ArtDoc::Content&___ptr64)>_>,boost::signals2::mutex>
             ::vftable;
  plVar4 = (longlong *)param_1[7];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  plVar4 = (longlong *)param_1[5];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  *param_1 = boost::signals2::detail::connection_body_base::vftable;
  plVar4 = (longlong *)param_1[2];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    piVar2 = (int *)((longlong)plVar4 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*plVar4 + 0x10))();
    }
  }
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007180  FUN_180007180
 * SIG  undefined8 * FUN_180007180(undefined8 * param_1, ulonglong param_2)
 * SIZE 0xdc
 * ============================================================ */

undefined8 * FUN_180007180(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = boost::signals2::detail::
             connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(ArtDoc::Document&___ptr64),boost::function<void___cdecl(ArtDoc::Document&___ptr64)>_>,boost::signals2::dummy_mutex>
             ::vftable;
  plVar4 = (longlong *)param_1[7];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  plVar4 = (longlong *)param_1[5];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  *param_1 = boost::signals2::detail::connection_body_base::vftable;
  plVar4 = (longlong *)param_1[2];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    piVar2 = (int *)((longlong)plVar4 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*plVar4 + 0x10))();
    }
  }
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007260  FUN_180007260
 * SIG  undefined8 * FUN_180007260(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x84
 * ============================================================ */

undefined8 * FUN_180007260(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)param_1[2];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  *param_1 = boost::anys::detail::placeholder::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800072f0  FUN_1800072f0
 * SIG  longlong * FUN_1800072f0(longlong * param_1, uint param_2)
 * SIZE 0x92
 * ============================================================ */

longlong * FUN_1800072f0(longlong *param_1,uint param_2)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *_Memory;
  
  puVar1 = (undefined8 *)param_1[4];
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  if (0xf < (ulonglong)param_1[3]) {
    pvVar2 = (void *)*param_1;
    _Memory = pvVar2;
    if ((0xfff < param_1[3] + 1U) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007390  FUN_180007390
 * SIG  void * FUN_180007390(void * param_1, ulonglong param_2)
 * SIZE 0x7b
 * ============================================================ */

void * FUN_180007390(void *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)((longlong)param_1 + 8);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 8))(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 0x10))(plVar4);
      }
    }
  }
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007410  FUN_180007410
 * SIG  undefined8 * FUN_180007410(undefined8 * param_1, uint param_2)
 * SIZE 0x34
 * ============================================================ */

undefined8 * FUN_180007410(undefined8 *param_1,uint param_2)

{
  FUN_180005c60(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007450  FUN_180007450
 * SIG  undefined8 * FUN_180007450(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180007450(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = boost::detail::sp_counted_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007480  FUN_180007480
 * SIG  undefined8 * FUN_180007480(undefined8 * param_1, uint param_2)
 * SIZE 0x50
 * ============================================================ */

undefined8 * FUN_180007480(undefined8 *param_1,uint param_2)

{
  if (*(char *)(param_1 + 3) != '\0') {
    (**(code **)param_1[4])(param_1 + 4,0);
    *(undefined1 *)(param_1 + 3) = 0;
  }
  *param_1 = boost::detail::sp_counted_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800074d0  FUN_1800074d0
 * SIG  undefined8 * FUN_1800074d0(undefined8 * param_1, uint param_2)
 * SIZE 0x42
 * ============================================================ */

undefined8 * FUN_1800074d0(undefined8 *param_1,uint param_2)

{
  FUN_180009de0((char *)(param_1 + 3));
  *param_1 = boost::detail::sp_counted_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007520  FUN_180007520
 * SIG  undefined8 * FUN_180007520(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x74
 * ============================================================ */

undefined8 * FUN_180007520(undefined8 *param_1,ulonglong param_2)

{
  char cVar1;
  
  param_1[4] = boost::exception::vftable;
  if ((longlong *)param_1[5] != (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)param_1[5] + 0x20))();
    if (cVar1 != '\0') {
      param_1[5] = 0;
    }
  }
  param_1[1] = std::exception::vftable;
  __std_exception_destroy(param_1 + 2);
  *param_1 = boost::exception_detail::clone_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800075a0  FUN_1800075a0
 * SIG  Path * FUN_1800075a0(Path * param_1, uint param_2)
 * SIZE 0x35
 * ============================================================ */

Path * FUN_1800075a0(Path *param_1,uint param_2)

{
  ArtDoc::Path::~Path(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800075e0  FUN_1800075e0
 * SIG  VisitorBase * FUN_1800075e0(VisitorBase * param_1, uint param_2)
 * SIZE 0x35
 * ============================================================ */

VisitorBase * FUN_1800075e0(VisitorBase *param_1,uint param_2)

{
  ArtDoc::VisitorBase::~VisitorBase(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007620  FUN_180007620
 * SIG  undefined8 * FUN_180007620(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x42
 * ============================================================ */

undefined8 * FUN_180007620(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007670  FUN_180007670
 * SIG  undefined8 * FUN_180007670(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180007670(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = boost::exception_detail::clone_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800076a0  FUN_1800076a0
 * SIG  undefined8 * FUN_1800076a0(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x58
 * ============================================================ */

undefined8 * FUN_1800076a0(undefined8 *param_1,ulonglong param_2)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  
  *param_1 = boost::signals2::detail::connection_body_base::vftable;
  plVar3 = (longlong *)param_1[2];
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    piVar1 = (int *)((longlong)plVar3 + 0xc);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(*plVar3 + 0x10))();
    }
  }
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007700  FUN_180007700
 * SIG  undefined8 * FUN_180007700(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x42
 * ============================================================ */

undefined8 * FUN_180007700(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007750  FUN_180007750
 * SIG  undefined8 * FUN_180007750(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180007750(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = boost::anys::detail::placeholder::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180007780  FUN_180007780
 * SIG  undefined8 * FUN_180007780(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180007780(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = boost::signals2::signal_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800077b0  FUN_1800077b0
 * SIG  undefined8 * FUN_1800077b0(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_1800077b0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = boost::detail::sp_counted_base::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800077e0  Accept
 * SIG  void Accept(PlacedArt * this, VisitorBase * param_1)
 * SIZE 0xad
 * ============================================================ */

/* public: virtual void __cdecl DocumentPlacedArt::PlacedArt::Accept(class ArtDoc::VisitorBase &
   __ptr64) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::Accept(PlacedArt *this,VisitorBase *param_1)

{
  char cVar1;
  longlong *plVar2;
  
                    /* 0x77e0  29
                       ?Accept@PlacedArt@DocumentPlacedArt@@UEAAXAEAVVisitorBase@ArtDoc@@@Z */
  plVar2 = (longlong *)
           __RTDynamicCast(param_1,0,&ArtDoc::VisitorBase::RTTI_Type_Descriptor,
                           &ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::RTTI_Type_Descriptor,0);
  if (plVar2 == (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)param_1 + 0x18))(param_1,this + -0x20);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x20))(this,param_1);
    }
    (**(code **)(*(longlong *)param_1 + 0xb0))(param_1,this + -0x20);
  }
  else {
    cVar1 = (**(code **)*plVar2)(plVar2);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x20))(this,param_1);
    }
    (**(code **)(*plVar2 + 8))(plVar2,this + -0x20);
  }
  return;
}


/* ============================================================
 * FUNC 180007890  Accept
 * SIG  void Accept(PlacedArt * this, ConstVisitorBase * param_1)
 * SIZE 0xad
 * ============================================================ */

/* public: virtual void __cdecl DocumentPlacedArt::PlacedArt::Accept(class ArtDoc::ConstVisitorBase
   & __ptr64)const __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::Accept(PlacedArt *this,ConstVisitorBase *param_1)

{
  char cVar1;
  longlong *plVar2;
  
                    /* 0x7890  30
                       ?Accept@PlacedArt@DocumentPlacedArt@@UEBAXAEAVConstVisitorBase@ArtDoc@@@Z */
  plVar2 = (longlong *)
           __RTDynamicCast(param_1,0,&ArtDoc::ConstVisitorBase::RTTI_Type_Descriptor,
                           &ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::RTTI_Type_Descriptor
                           ,0);
  if (plVar2 == (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)param_1 + 0x18))(param_1,this + -0x20);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x18))(this,param_1);
    }
    (**(code **)(*(longlong *)param_1 + 0xb0))(param_1,this + -0x20);
  }
  else {
    cVar1 = (**(code **)*plVar2)(plVar2);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x18))(this,param_1);
    }
    (**(code **)(*plVar2 + 8))(plVar2,this + -0x20);
  }
  return;
}


/* ============================================================
 * FUNC 180007940  FUN_180007940
 * SIG  undefined FUN_180007940(Document * param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x37f
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180007940(Document *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  uint *puVar6;
  ChangeCollector *pCVar7;
  Properties *pPVar8;
  undefined8 *puVar9;
  uint *puVar10;
  undefined8 *puVar11;
  undefined1 auStackY_1b8 [32];
  longlong *local_188;
  longlong *plStack_180;
  longlong *local_178;
  longlong *local_170;
  longlong *local_168;
  longlong *local_160;
  longlong local_158;
  longlong *local_150;
  uint *local_148;
  uint *puStack_140;
  longlong local_138;
  undefined **local_128;
  undefined1 local_120 [40];
  undefined8 local_f8 [20];
  ulonglong local_58;
  undefined8 *local_50;
  longlong local_48;
  longlong local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStackY_1b8;
  local_170 = (longlong *)FUN_1800148d8(0x38);
  local_188 = local_170;
  if (local_170 == (longlong *)0x0) {
    local_170 = (longlong *)0x0;
  }
  else {
    *local_170 = 0;
    local_170[1] = 0;
    *(undefined4 *)(local_170 + 1) = 1;
    *(undefined4 *)((longlong)local_170 + 0xc) = 1;
    *local_170 = (longlong)std::_Ref_count_obj2<_anon_48C04A40::RegenerationHUB>::vftable;
    local_170[2] = 0;
    local_170[3] = 0;
    local_170[4] = 0;
    local_170[5] = 0;
    local_170[6] = 0;
    FUN_180005080(local_170 + 2,param_2,param_3,param_4);
  }
  local_178 = local_170 + 2;
  pCVar7 = ArtDoc::Document::GetChangeCollector(param_1);
  if (local_170 != (longlong *)0x0) {
    LOCK();
    *(int *)(local_170 + 1) = (int)local_170[1] + 1;
    UNLOCK();
  }
  local_168 = local_178;
  local_160 = local_170;
  local_148 = (uint *)0x0;
  puStack_140 = (uint *)0x0;
  local_138 = 0;
  local_128 = (undefined **)0x0;
  if (local_170 != (longlong *)0x0) {
    LOCK();
    *(int *)(local_170 + 1) = (int)local_170[1] + 1;
    UNLOCK();
  }
  local_188 = local_178;
  plStack_180 = local_170;
  FUN_180001d90(&local_128,&local_188);
  local_40 = (*(longlong **)(pCVar7 + 0x30))[3];
  local_58 = 10;
  local_50 = local_f8;
  local_48 = 0;
  FUN_18000bf90(*(longlong **)(pCVar7 + 0x30),&local_158,local_f8,(longlong *)&local_148,0);
  if (local_50 != (undefined8 *)0x0) {
    if (local_48 != 0) {
      puVar9 = local_50 + local_48 * 2 + -2;
      puVar11 = puVar9 + local_48 * -2;
      for (; puVar11 < puVar9; puVar9 = puVar9 + -2) {
        plVar4 = (longlong *)puVar9[1];
        if (plVar4 != (longlong *)0x0) {
          LOCK();
          plVar1 = plVar4 + 1;
          lVar5 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
            LOCK();
            piVar2 = (int *)((longlong)plVar4 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar4 + 0x10))(plVar4);
            }
          }
        }
      }
    }
    if (10 < local_58) {
      puVar9 = local_50;
      if ((0xfff < local_58 << 4) &&
         (puVar9 = (undefined8 *)local_50[-1],
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar9)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar9);
    }
  }
  if (local_150 != (longlong *)0x0) {
    LOCK();
    piVar2 = (int *)((longlong)local_150 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*local_150 + 0x10))();
    }
  }
  if (local_128 != (undefined **)0x0) {
    if ((((ulonglong)local_128 & 1) == 0) &&
       (*(code **)((ulonglong)local_128 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)((ulonglong)local_128 & 0xfffffffffffffffe))(local_120,local_120,2);
    }
    local_128 = (undefined **)0x0;
  }
  puVar6 = puStack_140;
  puVar10 = local_148;
  if (local_148 != (uint *)0x0) {
    for (; puVar10 != puVar6; puVar10 = puVar10 + 6) {
      FUN_18000a260(puVar10);
    }
    puVar10 = local_148;
    if ((0xfff < (ulonglong)(((local_138 - (longlong)local_148) / 0x18) * 0x18)) &&
       (puVar10 = *(uint **)(local_148 + -2),
       0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)puVar10)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar10);
    local_148 = (uint *)0x0;
    puStack_140 = (uint *)0x0;
    local_138 = 0;
  }
  plVar4 = local_160;
  if (local_160 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_160 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_160)(local_160);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_160 + 8))();
      }
    }
  }
  pPVar8 = ArtDoc::Document::GetProperties(param_1);
  FUN_180002020((longlong *)pPVar8,&PTR_s_DocumentPlacedArt_PlacedArtRege_180017dc0,&local_178);
  plVar4 = local_170;
  if (local_170 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_170 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_170)(local_170);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180007cd0  Clone
 * SIG  PlacedArt * Clone(PlacedArt * this, CloneStrategy * param_1)
 * SIZE 0x97
 * ============================================================ */

/* public: virtual class DocumentPlacedArt::PlacedArt * __ptr64 __cdecl
   DocumentPlacedArt::PlacedArt::Clone(class ArtDoc::CloneStrategy & __ptr64)const __ptr64 */

PlacedArt * __thiscall DocumentPlacedArt::PlacedArt::Clone(PlacedArt *this,CloneStrategy *param_1)

{
  Group *this_00;
  
                    /* 0x7cd0  31
                       ?Clone@PlacedArt@DocumentPlacedArt@@UEBAPEAV12@AEAVCloneStrategy@ArtDoc@@@Z
                        */
  this_00 = (Group *)FUN_1800148d8(0x388);
  if (this_00 == (Group *)0x0) {
    return (PlacedArt *)0x0;
  }
  ArtDoc::Group::Group(this_00,(Group *)this,param_1);
  *(undefined ***)this_00 = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this_00 + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined4 *)(this_00 + 0x370) = *(undefined4 *)(this + 0x370);
  *(undefined8 *)(this_00 + 0x378) = 0;
  *(undefined8 *)(this_00 + 0x380) = 0;
  return (PlacedArt *)this_00;
}


/* ============================================================
 * FUNC 180007d70  ContentChangedSelf
 * SIG  void ContentChangedSelf(PlacedArt * this, Content * param_1, Content * param_2)
 * SIZE 0x311
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* protected: virtual void __cdecl DocumentPlacedArt::PlacedArt::ContentChangedSelf(class
   ArtDoc::Content * __ptr64,class ArtDoc::Content * __ptr64) __ptr64 */

void __thiscall
DocumentPlacedArt::PlacedArt::ContentChangedSelf(PlacedArt *this,Content *param_1,Content *param_2)

{
  int *piVar1;
  undefined8 *puVar2;
  longlong lVar3;
  undefined *_Buf1;
  uint *puVar4;
  char cVar5;
  int iVar6;
  Document *this_00;
  Properties *pPVar7;
  TypeDescriptor *pTVar8;
  longlong *plVar9;
  undefined8 *_Buf2;
  undefined8 *puVar10;
  uint *puVar11;
  undefined1 auStack_108 [32];
  PlacedArt *local_e8;
  longlong local_e0;
  longlong *local_d8;
  ulonglong local_d0;
  PlacedArt *local_c8 [4];
  uint *local_a8;
  uint *puStack_a0;
  longlong local_98;
  ulonglong local_88;
  undefined1 local_80 [40];
  ulonglong local_58;
  undefined1 local_50 [32];
  ulonglong local_30;
  
                    /* 0x7d70  33
                       ?ContentChangedSelf@PlacedArt@DocumentPlacedArt@@MEAAXPEAVContent@ArtDoc@@0@Z
                        */
  local_30 = DAT_1800270c0 ^ (ulonglong)auStack_108;
  ArtDoc::Group::ContentChangedSelf((Group *)this,param_1,param_2);
  if (param_1 != (Content *)0x0) {
    FUN_18000a5e0((undefined8 *)(this + 0x378));
  }
  if (param_2 == (Content *)0x0) {
    return;
  }
  this_00 = ArtDoc::Content::GetDocument(param_2);
  pPVar7 = ArtDoc::Document::GetProperties(this_00);
  _Buf1 = PTR_s_DocumentPlacedArt_PlacedArtRege_180017dc0;
  puVar10 = *(undefined8 **)pPVar7;
  puVar2 = puVar10 + *(longlong *)(pPVar7 + 8) * 5;
  if (puVar10 != puVar2) {
    do {
      _Buf2 = puVar10;
      if (0xf < (ulonglong)puVar10[3]) {
        _Buf2 = (undefined8 *)*puVar10;
      }
    } while (((puVar10[2] != 0x2b) || (iVar6 = memcmp(_Buf1,_Buf2,0x2b), iVar6 != 0)) &&
            (puVar10 = puVar10 + 5, puVar10 != puVar2));
    if ((puVar10 != puVar2) && (plVar9 = puVar10 + 4, plVar9 != (longlong *)0x0)) {
      if ((longlong *)*plVar9 == (longlong *)0x0) {
        pTVar8 = &.X::RTTI_Type_Descriptor;
      }
      else {
        pTVar8 = (TypeDescriptor *)(**(code **)(*(longlong *)*plVar9 + 8))();
      }
      iVar6 = __std_type_info_compare(&pTVar8->spare,0x180027ce8);
      if (iVar6 == 0) {
        plVar9 = (longlong *)(*plVar9 + 8);
        goto LAB_180007e61;
      }
    }
  }
  plVar9 = (longlong *)0x0;
LAB_180007e61:
  lVar3 = *plVar9;
  local_a8 = (uint *)0x0;
  puStack_a0 = (uint *)0x0;
  local_98 = 0;
  local_88 = 0;
  local_e8 = this;
  cVar5 = FUN_18000af30();
  if (cVar5 == '\0') {
    local_c8[0] = local_e8;
    local_d0 = 0x180018859;
  }
  else {
    local_d0 = 0;
  }
  local_58 = 0;
  FUN_18000bbd0(&local_58,&local_d0);
  FUN_18000bbd0(&local_d0,&local_88);
  FUN_18000bbd0(&local_88,&local_58);
  if (local_58 != 0) {
    if (((local_58 & 1) == 0) && (*(code **)(local_58 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)(local_58 & 0xfffffffffffffffe))(local_50,local_50,2);
    }
    local_58 = 0;
  }
  if (local_d0 != 0) {
    if (((local_d0 & 1) == 0) && (*(code **)(local_d0 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)(local_d0 & 0xfffffffffffffffe))(local_c8,local_c8,2);
    }
    local_d0 = 0;
  }
  FUN_180009060(*(undefined8 **)(lVar3 + 0x10),&local_e0,(longlong *)&local_a8,0);
  if ((PlacedArt *)&local_e0 != this + 0x378) {
    *(longlong *)(this + 0x378) = local_e0;
    plVar9 = *(longlong **)(this + 0x380);
    *(longlong **)(this + 0x380) = local_d8;
    if (plVar9 != (longlong *)0x0) {
      LOCK();
      piVar1 = (int *)((longlong)plVar9 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar9 + 0x10))();
      }
    }
    local_d8 = (longlong *)0x0;
  }
  if (local_d8 != (longlong *)0x0) {
    LOCK();
    piVar1 = (int *)((longlong)local_d8 + 0xc);
    iVar6 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (**(code **)(*local_d8 + 0x10))();
    }
  }
  if (local_88 != 0) {
    if (((local_88 & 1) == 0) && (*(code **)(local_88 & 0xfffffffffffffffe) != (code *)0x0)) {
      (**(code **)(local_88 & 0xfffffffffffffffe))(local_80,local_80,2);
    }
    local_88 = 0;
  }
  puVar4 = puStack_a0;
  puVar11 = local_a8;
  if (local_a8 != (uint *)0x0) {
    for (; puVar11 != puVar4; puVar11 = puVar11 + 6) {
      FUN_18000a260(puVar11);
    }
    puVar11 = local_a8;
    if ((0xfff < (ulonglong)(((local_98 - (longlong)local_a8) / 0x18) * 0x18)) &&
       (puVar11 = *(uint **)(local_a8 + -2),
       0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)puVar11)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar11);
  }
  return;
}


/* ============================================================
 * FUNC 180008090  DumpInfo
 * SIG  pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_> DumpInfo(PlacedArt * this)
 * SIZE 0x67
 * ============================================================ */

/* public: virtual struct std::pair<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> >,class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > > __cdecl DocumentPlacedArt::PlacedArt::DumpInfo(void)const __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::DumpInfo(PlacedArt *this)

{
  undefined8 *in_RDX;
  
                    /* 0x8090  35
                       ?DumpInfo@PlacedArt@DocumentPlacedArt@@UEBA?AU?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0;
  FUN_180002210(in_RDX,"PlacedArt",9);
  in_RDX[4] = 0;
  in_RDX[5] = 0;
  in_RDX[6] = 0;
  in_RDX[7] = 0;
  FUN_180002210(in_RDX + 4,"embedded\n",9);
  return;
}


/* ============================================================
 * FUNC 180008100  GetClippingObject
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
 * FUNC 180008140  GetClippingPageBox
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
 * FUNC 180008150  GetFormInstance
 * SIG  Path * GetFormInstance(PlacedArt * this)
 * SIZE 0x89
 * ============================================================ */

/* public: class ArtDoc::Path * __ptr64 __cdecl DocumentPlacedArt::PlacedArt::GetFormInstance(void)
   __ptr64 */

Path * __thiscall DocumentPlacedArt::PlacedArt::GetFormInstance(PlacedArt *this)

{
  longlong lVar1;
  Type TVar2;
  Fillable *this_00;
  shared_ptr<ArtPaint::Paint_const_> *psVar3;
  
                    /* 0x8150  41
                       ?GetFormInstance@PlacedArt@DocumentPlacedArt@@QEAAPEAVPath@ArtDoc@@XZ
                       0x8150  42
                       ?GetFormInstance@PlacedArt@DocumentPlacedArt@@QEBAPEBVPath@ArtDoc@@XZ */
  lVar1 = *(longlong *)(this + 0x360);
  do {
    if (lVar1 == 0) {
      return (Path *)0x0;
    }
    this_00 = (Fillable *)
              __RTDynamicCast(lVar1,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                              &ArtDoc::Path::RTTI_Type_Descriptor,0);
    if (this_00 != (Fillable *)0x0) {
      psVar3 = ArtDoc::Fillable::GetFillPaint(this_00);
      TVar2 = ArtPaint::GetType(psVar3);
      if (TVar2 == 10) {
        return (Path *)this_00;
      }
    }
    lVar1 = *(longlong *)(lVar1 + 8);
  } while( true );
}


/* ============================================================
 * FUNC 1800081e0  GetSeparationInfo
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
 * FUNC 180008360  SetClippingPageBox
 * SIG  void SetClippingPageBox(PlacedArt * this, PageBox * param_1)
 * SIZE 0x9
 * ============================================================ */

/* public: void __cdecl DocumentPlacedArt::PlacedArt::SetClippingPageBox(enum ArtDoc::PageBox const
   & __ptr64) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::SetClippingPageBox(PlacedArt *this,PageBox *param_1)

{
                    /* 0x8360  50
                       ?SetClippingPageBox@PlacedArt@DocumentPlacedArt@@QEAAXAEBW4PageBox@ArtDoc@@@Z
                        */
  *(PageBox *)(this + 0x370) = *param_1;
  return;
}


/* ============================================================
 * FUNC 180008370  Visit
 * SIG  bool Visit(ConstVisitor<DocumentPlacedArt::PlacedArt> * this, PlacedArt * param_1)
 * SIZE 0x3
 * ============================================================ */

/* public: virtual bool __cdecl ArtDoc::ConstVisitor<class
   DocumentPlacedArt::PlacedArt>::Visit(class DocumentPlacedArt::PlacedArt const & __ptr64) __ptr64
    */

bool __thiscall
ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit
          (ConstVisitor<DocumentPlacedArt::PlacedArt> *this,PlacedArt *param_1)

{
                    /* 0x8370  51
                       ?Visit@?$ConstVisitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@UEAA_NAEBVPlacedArt@DocumentPlacedArt@@@Z
                       0x8370  52
                       ?Visit@?$Visitor@VPlacedArt@DocumentPlacedArt@@@ArtDoc@@UEAA_NAEAVPlacedArt@DocumentPlacedArt@@@Z
                        */
  return true;
}


/* ============================================================
 * FUNC 180008380  FUN_180008380
 * SIG  ulonglong FUN_180008380(longlong param_1, Content * param_2, function<bool___cdecl(ArtDoc::ContentTracker::Value_const&___ptr64)> * param_3, longlong * param_4)
 * SIZE 0x9e
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_180008380(longlong param_1,Content *param_2,
                       function<bool___cdecl(ArtDoc::ContentTracker::Value_const&___ptr64)> *param_3
                       ,longlong *param_4)

{
  longlong lVar1;
  Document *pDVar2;
  ulonglong uVar3;
  undefined1 auStack_78 [32];
  undefined **local_58 [7];
  undefined ***local_20;
  ulonglong local_18;
  
  local_18 = DAT_1800270c0 ^ (ulonglong)auStack_78;
  lVar1 = *(longlong *)(param_1 + 8);
  if (*(char *)(lVar1 + 0x20) == '\0') {
    local_58[0] = std::
                  _Func_impl_no_alloc<`public:_void___cdecl__anon_48C04A40::RegenerationHUB::EmitOnContentPropertiesChanged(ArtDoc::Content&___ptr64)___ptr64'::`5'::<lambda_1>,bool,ArtDoc::ContentTracker::Value_const&___ptr64>
                  ::vftable;
    local_20 = local_58;
    pDVar2 = ArtDoc::Content::GetDocument(param_2);
    param_3 = (function<bool___cdecl(ArtDoc::ContentTracker::Value_const&___ptr64)> *)local_58;
    ArtDoc::VisitContent(pDVar2,true,param_3);
    if (local_20 != (undefined ***)0x0) {
      (*(code *)(*local_20)[4])
                (local_20,CONCAT71((int7)((ulonglong)local_58 >> 8),local_20 != local_58));
    }
    *(undefined1 *)(lVar1 + 0x20) = 1;
  }
  uVar3 = FUN_180006a90(*(longlong **)(lVar1 + 0x10),param_2,param_3,param_4);
  return uVar3 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180008420  FUN_180008420
 * SIG  undefined8 * FUN_180008420(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

undefined8 * FUN_180008420(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<`public:_void___cdecl__anon_48C04A40::RegenerationHUB::EmitOnContentPropertiesChanged(ArtDoc::Content&___ptr64)___ptr64'::`5'::<lambda_1>,bool,ArtDoc::ContentTracker::Value_const&___ptr64>
             ::vftable;
  return param_2;
}


/* ============================================================
 * FUNC 180008430  FUN_180008430
 * SIG  undefined FUN_180008430(undefined8 param_1, void * param_2, longlong param_3)
 * SIZE 0x3e
 * ============================================================ */

void FUN_180008430(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < param_3 + 1U) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 180008470  FUN_180008470
 * SIG  undefined FUN_180008470(void * param_1, char param_2)
 * SIZE 0xf
 * ============================================================ */

void FUN_180008470(void *param_1,char param_2)

{
  if (param_2 == '\0') {
    return;
  }
  free(param_1);
  return;
}


/* ============================================================
 * FUNC 180008480  FUN_180008480
 * SIG  undefined FUN_180008480(longlong * param_1)
 * SIZE 0x12
 * ============================================================ */

void FUN_180008480(longlong *param_1)

{
  if (param_1 == (longlong *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00018000848d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x10))(param_1,1);
  return;
}


/* ============================================================
 * FUNC 1800084a0  FUN_1800084a0
 * SIG  undefined FUN_1800084a0(longlong param_1)
 * SIZE 0x9
 * ============================================================ */

void FUN_1800084a0(longlong param_1)

{
  FUN_180005c60((undefined8 *)(param_1 + 0x10));
  return;
}


/* ============================================================
 * FUNC 1800084b0  FUN_1800084b0
 * SIG  longlong * FUN_1800084b0(longlong * param_1, longlong * param_2)
 * SIZE 0x395
 * ============================================================ */

longlong * FUN_1800084b0(longlong *param_1,longlong *param_2)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  
  plVar3 = (longlong *)param_2[2];
  plVar5 = param_2 + 2;
  if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar3 + 0x19);
    plVar4 = (longlong *)*plVar3;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar4 + 0x19);
      plVar3 = plVar4;
      plVar4 = (longlong *)*plVar4;
    }
  }
  else {
    cVar1 = *(char *)(param_2[1] + 0x19);
    plVar6 = (longlong *)param_2[1];
    plVar4 = param_2;
    while ((plVar3 = plVar6, cVar1 == '\0' && (plVar4 == (longlong *)plVar3[2]))) {
      cVar1 = *(char *)(plVar3[1] + 0x19);
      plVar6 = (longlong *)plVar3[1];
      plVar4 = plVar3;
    }
  }
  plVar7 = param_2 + 1;
  plVar4 = (longlong *)*param_2;
  plVar6 = (longlong *)*plVar5;
  if (*(char *)((longlong)plVar4 + 0x19) == '\0') {
    if (*(char *)(*plVar5 + 0x19) == '\0') {
      plVar6 = (longlong *)plVar3[2];
      if (plVar3 != param_2) {
        plVar4[1] = (longlong)plVar3;
        *plVar3 = *param_2;
        if (plVar3 == (longlong *)*plVar5) {
          plVar4 = plVar3;
        }
        else {
          plVar4 = (longlong *)plVar3[1];
          if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
            plVar6[1] = (longlong)plVar4;
          }
          *plVar4 = (longlong)plVar6;
          plVar3[2] = *plVar5;
          *(longlong **)(*plVar5 + 8) = plVar3;
        }
        if (*(longlong **)(*param_1 + 8) == param_2) {
          *(longlong **)(*param_1 + 8) = plVar3;
        }
        else {
          plVar5 = (longlong *)*plVar7;
          if ((longlong *)*plVar5 == param_2) {
            *plVar5 = (longlong)plVar3;
          }
          else {
            plVar5[2] = (longlong)plVar3;
          }
        }
        lVar2 = plVar3[3];
        plVar3[1] = *plVar7;
        *(char *)(plVar3 + 3) = (char)param_2[3];
        *(char *)(param_2 + 3) = (char)lVar2;
        goto LAB_18000864d;
      }
    }
    else {
      plVar6 = plVar4;
    }
  }
  plVar4 = (longlong *)*plVar7;
  if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
    plVar6[1] = (longlong)plVar4;
  }
  if (*(longlong **)(*param_1 + 8) == param_2) {
    *(longlong **)(*param_1 + 8) = plVar6;
  }
  else if ((longlong *)*plVar4 == param_2) {
    *plVar4 = (longlong)plVar6;
  }
  else {
    plVar4[2] = (longlong)plVar6;
  }
  if (*(longlong **)*param_1 == param_2) {
    if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
      cVar1 = *(char *)(*plVar6 + 0x19);
      plVar5 = (longlong *)*plVar6;
      plVar3 = plVar6;
      while (plVar7 = plVar5, cVar1 == '\0') {
        plVar5 = (longlong *)*plVar7;
        cVar1 = *(char *)((longlong)plVar5 + 0x19);
        plVar3 = plVar7;
      }
    }
    else {
      plVar3 = plVar4;
    }
    *(longlong **)*param_1 = plVar3;
  }
  lVar2 = *param_1;
  if (*(longlong **)(lVar2 + 0x10) == param_2) {
    if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
      cVar1 = *(char *)(plVar6[2] + 0x19);
      plVar5 = (longlong *)plVar6[2];
      plVar3 = plVar6;
      while (plVar7 = plVar5, cVar1 == '\0') {
        plVar5 = (longlong *)plVar7[2];
        cVar1 = *(char *)((longlong)plVar5 + 0x19);
        plVar3 = plVar7;
      }
      *(longlong **)(lVar2 + 0x10) = plVar3;
    }
    else {
      *(longlong **)(lVar2 + 0x10) = plVar4;
    }
  }
LAB_18000864d:
  if ((char)param_2[3] == '\x01') {
    if (plVar6 != *(longlong **)(*param_1 + 8)) {
      do {
        plVar5 = plVar4;
        if ((char)plVar6[3] != '\x01') break;
        plVar3 = (longlong *)*plVar5;
        if (plVar6 == plVar3) {
          plVar3 = (longlong *)plVar5[2];
          if ((char)plVar3[3] == '\0') {
            *(undefined1 *)(plVar3 + 3) = 1;
            plVar3 = (longlong *)plVar5[2];
            *(undefined1 *)(plVar5 + 3) = 0;
            plVar5[2] = *plVar3;
            if (*(char *)(*plVar3 + 0x19) == '\0') {
              *(longlong **)(*plVar3 + 8) = plVar5;
            }
            plVar3[1] = plVar5[1];
            if (plVar5 == *(longlong **)(*param_1 + 8)) {
              *(longlong **)(*param_1 + 8) = plVar3;
            }
            else {
              plVar4 = (longlong *)plVar5[1];
              if (plVar5 == (longlong *)*plVar4) {
                *plVar4 = (longlong)plVar3;
              }
              else {
                plVar4[2] = (longlong)plVar3;
              }
            }
            *plVar3 = (longlong)plVar5;
            plVar5[1] = (longlong)plVar3;
            plVar3 = (longlong *)plVar5[2];
          }
          if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
            if ((*(char *)(*plVar3 + 0x18) == '\x01') && (*(char *)(plVar3[2] + 0x18) == '\x01'))
            goto LAB_1800087c2;
            if (*(char *)(plVar3[2] + 0x18) == '\x01') {
              *(undefined1 *)(*plVar3 + 0x18) = 1;
              *(undefined1 *)(plVar3 + 3) = 0;
              FUN_180008b30(param_1,plVar3);
              plVar3 = (longlong *)plVar5[2];
            }
            *(char *)(plVar3 + 3) = (char)plVar5[3];
            *(undefined1 *)(plVar5 + 3) = 1;
            *(undefined1 *)(plVar3[2] + 0x18) = 1;
            FUN_180008ad0(param_1,(longlong)plVar5);
            break;
          }
        }
        else {
          if ((char)plVar3[3] == '\0') {
            *(undefined1 *)(plVar3 + 3) = 1;
            lVar2 = *plVar5;
            *(undefined1 *)(plVar5 + 3) = 0;
            *plVar5 = *(longlong *)(lVar2 + 0x10);
            if (*(char *)(*(longlong *)(lVar2 + 0x10) + 0x19) == '\0') {
              *(longlong **)(*(longlong *)(lVar2 + 0x10) + 8) = plVar5;
            }
            *(longlong *)(lVar2 + 8) = plVar5[1];
            if (plVar5 == *(longlong **)(*param_1 + 8)) {
              *(longlong *)(*param_1 + 8) = lVar2;
            }
            else {
              plVar3 = (longlong *)plVar5[1];
              if (plVar5 == (longlong *)plVar3[2]) {
                plVar3[2] = lVar2;
              }
              else {
                *plVar3 = lVar2;
              }
            }
            *(longlong **)(lVar2 + 0x10) = plVar5;
            plVar5[1] = lVar2;
            plVar3 = (longlong *)*plVar5;
          }
          if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
            if ((*(char *)(plVar3[2] + 0x18) != '\x01') || (*(char *)(*plVar3 + 0x18) != '\x01')) {
              if (*(char *)(*plVar3 + 0x18) == '\x01') {
                *(undefined1 *)(plVar3[2] + 0x18) = 1;
                *(undefined1 *)(plVar3 + 3) = 0;
                FUN_180008ad0(param_1,(longlong)plVar3);
                plVar3 = (longlong *)*plVar5;
              }
              *(char *)(plVar3 + 3) = (char)plVar5[3];
              *(undefined1 *)(plVar5 + 3) = 1;
              *(undefined1 *)(*plVar3 + 0x18) = 1;
              FUN_180008b30(param_1,plVar5);
              break;
            }
LAB_1800087c2:
            *(undefined1 *)(plVar3 + 3) = 0;
          }
        }
        plVar4 = (longlong *)plVar5[1];
        plVar6 = plVar5;
      } while (plVar5 != *(longlong **)(*param_1 + 8));
    }
    *(undefined1 *)(plVar6 + 3) = 1;
  }
  if (param_1[1] != 0) {
    param_1[1] = param_1[1] + -1;
  }
  return param_2;
}


/* ============================================================
 * FUNC 180008850  FUN_180008850
 * SIG  longlong FUN_180008850(longlong param_1)
 * SIZE 0x5
 * ============================================================ */

longlong FUN_180008850(longlong param_1)

{
  return param_1 + 8;
}


/* ============================================================
 * FUNC 180008860  FUN_180008860
 * SIG  undefined8 FUN_180008860(void)
 * SIZE 0x3
 * ============================================================ */

undefined8 FUN_180008860(void)

{
  return 0;
}


/* ============================================================
 * FUNC 180008870  FUN_180008870
 * SIG  longlong * FUN_180008870(longlong * param_1, longlong * param_2, longlong * param_3)
 * SIZE 0x25b
 * ============================================================ */

longlong * FUN_180008870(longlong *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  param_1[1] = param_1[1] + 1;
  plVar2 = (longlong *)*param_1;
  plVar6 = (longlong *)*param_2;
  param_3[1] = (longlong)plVar6;
  if (plVar6 == plVar2) {
    *plVar2 = (longlong)param_3;
    plVar2[1] = (longlong)param_3;
    plVar2[2] = (longlong)param_3;
    *(undefined1 *)(param_3 + 3) = 1;
    return param_3;
  }
  if ((int)param_2[1] == 0) {
    plVar6[2] = (longlong)param_3;
    if (plVar6 == (longlong *)plVar2[2]) {
      plVar2[2] = (longlong)param_3;
    }
  }
  else {
    *plVar6 = (longlong)param_3;
    if (plVar6 == (longlong *)*plVar2) {
      *plVar2 = (longlong)param_3;
    }
  }
  cVar1 = *(char *)(param_3[1] + 0x18);
  plVar6 = param_3;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(plVar2[1] + 0x18) = 1;
      return param_3;
    }
    plVar7 = (longlong *)plVar6[1];
    lVar3 = *(longlong *)plVar7[1];
    if (plVar7 == (longlong *)lVar3) {
      lVar3 = ((longlong *)plVar7[1])[2];
      if (*(char *)(lVar3 + 0x18) == '\0') {
        *(undefined1 *)(plVar7 + 3) = 1;
        *(undefined1 *)(lVar3 + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar6 = *(longlong **)(plVar6[1] + 8);
      }
      else {
        plVar8 = (longlong *)plVar7[2];
        if (plVar6 == plVar8) {
          plVar7[2] = *plVar8;
          if (*(char *)(*plVar8 + 0x19) == '\0') {
            *(longlong **)(*plVar8 + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            plVar6 = (longlong *)plVar7[1];
            if (plVar7 == (longlong *)*plVar6) {
              *plVar6 = (longlong)plVar8;
            }
            else {
              plVar6[2] = (longlong)plVar8;
            }
          }
          *plVar8 = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)*plVar7;
        *plVar7 = plVar8[2];
        if (*(char *)(plVar8[2] + 0x19) == '\0') {
          *(longlong **)(plVar8[2] + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
          plVar8[2] = (longlong)plVar7;
        }
        else {
          plVar4 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar4[2]) {
            plVar4[2] = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
          else {
            *plVar4 = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
        }
LAB_180008aad:
        plVar7[1] = (longlong)plVar8;
      }
    }
    else {
      if (*(char *)(lVar3 + 0x18) != '\0') {
        plVar8 = (longlong *)*plVar7;
        if (plVar6 == plVar8) {
          *plVar7 = plVar8[2];
          if (*(char *)(plVar8[2] + 0x19) == '\0') {
            *(longlong **)(plVar8[2] + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == *(longlong **)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            puVar5 = (undefined8 *)plVar7[1];
            if (plVar7 == (longlong *)puVar5[2]) {
              puVar5[2] = plVar8;
            }
            else {
              *puVar5 = plVar8;
            }
          }
          plVar8[2] = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)plVar7[2];
        plVar7[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x19) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
        }
        else {
          puVar5 = (undefined8 *)plVar7[1];
          if (plVar7 == (longlong *)*puVar5) {
            *puVar5 = plVar8;
          }
          else {
            puVar5[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar7;
        goto LAB_180008aad;
      }
      *(undefined1 *)(plVar7 + 3) = 1;
      *(undefined1 *)(lVar3 + 0x18) = 1;
      *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
      plVar6 = *(longlong **)(plVar6[1] + 8);
    }
    cVar1 = *(char *)(plVar6[1] + 0x18);
  } while( true );
}


/* ============================================================
 * FUNC 180008ad0  FUN_180008ad0
 * SIG  undefined FUN_180008ad0(longlong * param_1, longlong param_2)
 * SIZE 0x55
 * ============================================================ */

void FUN_180008ad0(longlong *param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = *plVar1;
  if (*(char *)(*plVar1 + 0x19) == '\0') {
    *(longlong *)(*plVar1 + 8) = param_2;
  }
  plVar1[1] = *(longlong *)(param_2 + 8);
  if (param_2 == *(longlong *)(*param_1 + 8)) {
    *(longlong **)(*param_1 + 8) = plVar1;
    *plVar1 = param_2;
    *(longlong **)(param_2 + 8) = plVar1;
    return;
  }
  plVar2 = *(longlong **)(param_2 + 8);
  if (param_2 == *plVar2) {
    *plVar2 = (longlong)plVar1;
    *plVar1 = param_2;
    *(longlong **)(param_2 + 8) = plVar1;
    return;
  }
  plVar2[2] = (longlong)plVar1;
  *plVar1 = param_2;
  *(longlong **)(param_2 + 8) = plVar1;
  return;
}


/* ============================================================
 * FUNC 180008b30  FUN_180008b30
 * SIG  undefined FUN_180008b30(longlong * param_1, longlong * param_2)
 * SIZE 0x59
 * ============================================================ */

void FUN_180008b30(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *param_2;
  *param_2 = *(longlong *)(lVar1 + 0x10);
  if (*(char *)(*(longlong *)(lVar1 + 0x10) + 0x19) == '\0') {
    *(longlong **)(*(longlong *)(lVar1 + 0x10) + 8) = param_2;
  }
  *(longlong *)(lVar1 + 8) = param_2[1];
  if (param_2 == *(longlong **)(*param_1 + 8)) {
    *(longlong *)(*param_1 + 8) = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  plVar2 = (longlong *)param_2[1];
  if (param_2 == (longlong *)plVar2[2]) {
    plVar2[2] = lVar1;
    *(longlong **)(lVar1 + 0x10) = param_2;
    param_2[1] = lVar1;
    return;
  }
  *plVar2 = lVar1;
  *(longlong **)(lVar1 + 0x10) = param_2;
  param_2[1] = lVar1;
  return;
}


/* ============================================================
 * FUNC 180008b90  FUN_180008b90
 * SIG  TypeDescriptor * FUN_180008b90(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_180008b90(void)

{
  return &`public:_void___cdecl__anon_48C04A40::RegenerationHUB::EmitOnContentPropertiesChanged(ArtDoc::Content&___ptr64)___ptr64'
          ::__l5::<lambda_1>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 180008ba0  FUN_180008ba0
 * SIG  undefined FUN_180008ba0(void)
 * SIZE 0x1f
 * ============================================================ */

void FUN_180008ba0(void)

{
  undefined8 local_28 [5];
  
  FUN_180005250(local_28);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_28,(ThrowInfo *)&DAT_18001f960);
}


/* ============================================================
 * FUNC 180008bc0  FUN_180008bc0
 * SIG  undefined FUN_180008bc0(void)
 * SIZE 0x10
 * ============================================================ */

void FUN_180008bc0(void)

{
                    /* WARNING: Subroutine does not return */
  std::_Xlength_error("map/set too long");
}


/* ============================================================
 * FUNC 180008be0  FUN_180008be0
 * SIG  undefined FUN_180008be0(longlong * param_1)
 * SIZE 0xb1
 * ============================================================ */

void FUN_180008be0(longlong *param_1)

{
  uint *puVar1;
  void *pvVar2;
  uint *puVar3;
  void *_Memory;
  
  puVar3 = (uint *)*param_1;
  if (puVar3 != (uint *)0x0) {
    puVar1 = (uint *)param_1[1];
    for (; puVar3 != puVar1; puVar3 = puVar3 + 6) {
      FUN_18000a260(puVar3);
    }
    pvVar2 = (void *)*param_1;
    _Memory = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x18) * 0x18)) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 180008ca0  FUN_180008ca0
 * SIG  undefined FUN_180008ca0(void)
 * SIZE 0x10
 * ============================================================ */

void FUN_180008ca0(void)

{
                    /* WARNING: Subroutine does not return */
  std::_Xlength_error("string too long");
}


/* ============================================================
 * FUNC 180008cc0  FUN_180008cc0
 * SIG  undefined FUN_180008cc0(void)
 * SIZE 0x10
 * ============================================================ */

void FUN_180008cc0(void)

{
                    /* WARNING: Subroutine does not return */
  std::_Xlength_error("vector too long");
}


/* ============================================================
 * FUNC 180008ce0  FUN_180008ce0
 * SIG  ulonglong FUN_180008ce0(undefined8 param_1, ulonglong param_2)
 * SIZE 0x72
 * ============================================================ */

ulonglong FUN_180008ce0(undefined8 param_1,ulonglong param_2)

{
  size_t sVar1;
  longlong lVar2;
  ulonglong uVar3;
  
  if (param_2 < 0xaaaaaaaaaaaaaab) {
    sVar1 = param_2 * 0x18;
    if (sVar1 < 0x1000) {
      if (sVar1 == 0) {
        return 0;
      }
      uVar3 = FUN_1800148d8(sVar1);
      return uVar3;
    }
    if (sVar1 < sVar1 + 0x27) {
      lVar2 = FUN_1800148d8(sVar1 + 0x27);
      if (lVar2 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      uVar3 = lVar2 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(uVar3 - 8) = lVar2;
      return uVar3;
    }
  }
                    /* WARNING: Subroutine does not return */
  FUN_180008ba0();
}


/* ============================================================
 * FUNC 180008d60  FUN_180008d60
 * SIG  undefined FUN_180008d60(longlong param_1)
 * SIZE 0xf0
 * ============================================================ */

void FUN_180008d60(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  void *pvVar6;
  void *_Memory;
  ulonglong uVar7;
  ulonglong uVar8;
  
  if (*(longlong *)(param_1 + 0xa8) != 0) {
    lVar4 = *(longlong *)(param_1 + 0xb0);
    if (lVar4 != 0) {
      uVar8 = *(longlong *)(param_1 + 0xa8) + -0x10 + lVar4 * 0x10;
      uVar7 = uVar8 + lVar4 * -0x10;
      for (; uVar7 < uVar8; uVar8 = uVar8 - 0x10) {
        plVar5 = *(longlong **)(uVar8 + 8);
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar1 = plVar5 + 1;
          lVar4 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
            LOCK();
            piVar2 = (int *)((longlong)plVar5 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar5 + 0x10))(plVar5);
            }
          }
        }
      }
    }
    if (10 < *(ulonglong *)(param_1 + 0xa0)) {
      pvVar6 = *(void **)(param_1 + 0xa8);
      _Memory = pvVar6;
      if ((0xfff < *(ulonglong *)(param_1 + 0xa0) << 4) &&
         (_Memory = *(void **)((longlong)pvVar6 + -8),
         0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory);
      return;
    }
  }
  return;
}


/* ============================================================
 * FUNC 180008e60  FUN_180008e60
 * SIG  undefined FUN_180008e60(longlong param_1)
 * SIZE 0xbe
 * ============================================================ */

void FUN_180008e60(longlong param_1)

{
  longlong lVar1;
  void *pvVar2;
  void *_Memory;
  uint *puVar3;
  uint *puVar4;
  
  if (*(longlong *)(param_1 + 0xf8) != 0) {
    lVar1 = *(longlong *)(param_1 + 0x100);
    if (lVar1 != 0) {
      puVar3 = (uint *)(*(longlong *)(param_1 + 0xf8) + -0x18 + lVar1 * 0x18);
      puVar4 = puVar3 + lVar1 * -6;
      for (; puVar4 < puVar3; puVar3 = puVar3 + -6) {
        FUN_180009ea0(puVar3);
      }
    }
    if (10 < *(ulonglong *)(param_1 + 0xf0)) {
      pvVar2 = *(void **)(param_1 + 0xf8);
      _Memory = pvVar2;
      if ((0xfff < *(ulonglong *)(param_1 + 0xf0) * 0x18) &&
         (_Memory = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory);
      return;
    }
  }
  return;
}


/* ============================================================
 * FUNC 180008f20  FUN_180008f20
 * SIG  undefined FUN_180008f20(longlong param_1)
 * SIZE 0x60
 * ============================================================ */

void FUN_180008f20(longlong param_1)

{
  int *piVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1800148d8(0x18);
  if (puVar2 == (undefined8 *)0x0) {
    return;
  }
  *puVar2 = boost::any::holder<std::shared_ptr<_anon_48C04A40::RegenerationHUB>_>::vftable;
  puVar2[1] = 0;
  puVar2[2] = 0;
  if (*(longlong *)(param_1 + 0x10) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x10) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  puVar2[1] = *(undefined8 *)(param_1 + 8);
  puVar2[2] = *(undefined8 *)(param_1 + 0x10);
  return;
}


/* ============================================================
 * FUNC 180008f80  FUN_180008f80
 * SIG  undefined8 * FUN_180008f80(longlong param_1)
 * SIZE 0x6f
 * ============================================================ */

undefined8 * FUN_180008f80(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  puVar1 = (undefined8 *)FUN_1800148d8(0x48);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    puVar1 = FUN_180004b90(puVar1,param_1);
  }
  lVar3 = param_1 + 0x20;
  if (param_1 == 0) {
    lVar3 = 0;
  }
  puVar2 = puVar1 + 4;
  if (puVar1 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  FUN_180009a90((longlong)puVar2,lVar3);
  return puVar1;
}


/* ============================================================
 * FUNC 180008ff0  FUN_180008ff0
 * SIG  undefined8 * FUN_180008ff0(longlong param_1)
 * SIZE 0x6f
 * ============================================================ */

undefined8 * FUN_180008ff0(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  puVar1 = (undefined8 *)FUN_1800148d8(0x48);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    puVar1 = FUN_180004cc0(puVar1,param_1);
  }
  lVar3 = param_1 + 0x20;
  if (param_1 == 0) {
    lVar3 = 0;
  }
  puVar2 = puVar1 + 4;
  if (puVar1 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  FUN_180009a90((longlong)puVar2,lVar3);
  return puVar1;
}


/* ============================================================
 * FUNC 180009060  FUN_180009060
 * SIG  longlong * FUN_180009060(undefined8 * param_1, longlong * param_2, longlong * param_3, int param_4)
 * SIZE 0x22d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong * FUN_180009060(undefined8 *param_1,longlong *param_2,longlong *param_3,int param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined1 auStack_148 [32];
  longlong local_128;
  longlong *local_120;
  longlong *local_118;
  undefined4 local_110;
  undefined1 local_10c;
  undefined7 uStack_10b;
  undefined8 local_f8 [20];
  ulonglong local_58;
  undefined8 *local_50;
  longlong local_48;
  LPCRITICAL_SECTION local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_148;
  local_40 = (LPCRITICAL_SECTION)param_1[3];
  local_58 = 10;
  local_50 = local_f8;
  local_48 = 0;
  local_118 = param_2;
  EnterCriticalSection(local_40);
  FUN_180009b50(param_1,&local_128,local_f8,param_3);
  local_10c = 0;
  local_118 = (longlong *)(*(longlong **)*param_1)[3];
  if (param_4 == 0) {
    local_110 = 2;
  }
  else {
    local_110 = 0;
    local_118 = (longlong *)*local_118;
  }
  FUN_18000b730(*(longlong **)*param_1,(longlong *)&local_118,(longlong *)&local_110,&local_128);
  plVar4 = local_120;
  *(undefined4 *)(local_128 + 0x40) = local_110;
  *(ulonglong *)(local_128 + 0x44) = CONCAT71(uStack_10b,local_10c);
  if (local_120 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)local_120 + 0xc) = *(int *)((longlong)local_120 + 0xc) + 1;
    UNLOCK();
  }
  *param_2 = local_128;
  param_2[1] = (longlong)local_120;
  if (local_120 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)local_120 + 0xc) = *(int *)((longlong)local_120 + 0xc) + 1;
    UNLOCK();
    if (local_120 != (longlong *)0x0) {
      LOCK();
      piVar1 = (int *)((longlong)local_120 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_120 + 0x10))(local_120);
      }
    }
  }
  plVar2 = local_120;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar4 = plVar4 + 1;
    lVar5 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_120 + 8))(local_120);
      LOCK();
      piVar1 = (int *)((longlong)plVar2 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_120 + 0x10))();
      }
    }
  }
  LeaveCriticalSection(local_40);
  if (local_50 != (undefined8 *)0x0) {
    if (local_48 != 0) {
      puVar6 = local_50 + local_48 * 2 + -2;
      puVar7 = puVar6 + local_48 * -2;
      for (; puVar7 < puVar6; puVar6 = puVar6 + -2) {
        plVar4 = (longlong *)puVar6[1];
        if (plVar4 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar4 + 1;
          lVar5 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
            LOCK();
            piVar1 = (int *)((longlong)plVar4 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar4 + 0x10))(plVar4);
            }
          }
        }
      }
    }
    if (10 < local_58) {
      puVar6 = local_50;
      if ((0xfff < local_58 << 4) &&
         (puVar6 = (undefined8 *)local_50[-1],
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar6)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar6);
    }
  }
  return param_2;
}


/* ============================================================
 * FUNC 180009290  FUN_180009290
 * SIG  undefined1 FUN_180009290(longlong * param_1)
 * SIZE 0x3ec
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 FUN_180009290(longlong *param_1)

{
  ulonglong uVar1;
  longlong *plVar2;
  int *piVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  longlong lVar9;
  size_t sVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  uint *puVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  ulonglong uVar16;
  undefined1 auStack_148 [32];
  longlong local_128;
  undefined1 local_120 [8];
  longlong *local_118;
  undefined8 local_108 [20];
  ulonglong local_68;
  undefined8 *local_60;
  ulonglong local_58;
  longlong local_50;
  uint local_48 [6];
  ulonglong local_30;
  
  local_30 = DAT_1800270c0 ^ (ulonglong)auStack_148;
  puVar14 = (undefined8 *)0x0;
  local_68 = 10;
  local_60 = local_108;
  local_58 = 0;
  local_50 = param_1[6];
  plVar5 = (longlong *)param_1[4];
  if ((plVar5 != (longlong *)0x0) && (puVar13 = (uint *)*plVar5, puVar13 != (uint *)plVar5[1])) {
    do {
      FUN_180002830(puVar13,local_48,&local_128);
      uVar7 = FUN_1800024c0(puVar13);
      if ((char)uVar7 != '\0') {
        if ((char)param_1[3] == '\0') goto LAB_18000958d;
        *(undefined1 *)(param_1 + 3) = 0;
        piVar3 = (int *)((longlong)param_1 + 0x1c);
        *piVar3 = *piVar3 + -1;
        if (*piVar3 != 0) goto LAB_18000958d;
        puVar8 = (undefined8 *)(**(code **)(*param_1 + 0x20))(param_1,local_120);
        if (local_58 != local_68) {
          local_60[local_58 * 2] = *puVar8;
          lVar9 = puVar8[1];
          (local_60 + local_58 * 2)[1] = lVar9;
          goto LAB_180009545;
        }
        uVar1 = local_58 + 1;
        if (uVar1 <= local_68) goto LAB_180009531;
        uVar16 = local_68 * 4;
        if (local_68 * 4 < uVar1) {
          uVar16 = uVar1;
        }
        if (uVar16 < 0xb) {
          puVar14 = local_108;
        }
        else {
          if (0xfffffffffffffff < uVar16) {
LAB_180009679:
                    /* WARNING: Subroutine does not return */
            FUN_180008ba0();
          }
          sVar10 = uVar16 * 0x10;
          if (sVar10 < 0x1000) {
            if (sVar10 != 0) {
              puVar14 = (undefined8 *)FUN_1800148d8(sVar10);
            }
          }
          else {
            if (sVar10 + 0x27 <= sVar10) goto LAB_180009679;
            lVar9 = FUN_1800148d8(sVar10 + 0x27);
            if (lVar9 == 0) goto LAB_180009510;
            puVar14 = (undefined8 *)(lVar9 + 0x27U & 0xffffffffffffffe0);
            puVar14[-1] = lVar9;
          }
        }
        puVar15 = local_60 + local_58 * 2;
        puVar12 = puVar14;
        for (puVar11 = local_60; puVar11 != puVar15; puVar11 = puVar11 + 2) {
          *puVar12 = *puVar11;
          lVar9 = puVar11[1];
          puVar12[1] = lVar9;
          if (lVar9 != 0) {
            LOCK();
            *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
            UNLOCK();
          }
          puVar12 = puVar12 + 2;
        }
        if (local_60 != (undefined8 *)0x0) {
          if (local_58 != 0) {
            puVar12 = local_60 + local_58 * 2 + -2;
            puVar11 = puVar12 + local_58 * -2;
            for (; puVar11 < puVar12; puVar12 = puVar12 + -2) {
              plVar5 = (longlong *)puVar12[1];
              if (plVar5 != (longlong *)0x0) {
                LOCK();
                plVar2 = plVar5 + 1;
                lVar9 = *plVar2;
                *(int *)plVar2 = (int)*plVar2 + -1;
                UNLOCK();
                if ((int)lVar9 == 1) {
                  (**(code **)(*plVar5 + 8))(plVar5);
                  LOCK();
                  piVar3 = (int *)((longlong)plVar5 + 0xc);
                  iVar4 = *piVar3;
                  *piVar3 = *piVar3 + -1;
                  UNLOCK();
                  if (iVar4 == 1) {
                    (**(code **)(*plVar5 + 0x10))(plVar5);
                  }
                }
              }
            }
          }
          if (10 < local_68) {
            puVar12 = local_60;
            if ((0xfff < local_68 << 4) &&
               (puVar12 = (undefined8 *)local_60[-1],
               0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar12)))) {
LAB_180009510:
                    /* WARNING: Subroutine does not return */
              _invalid_parameter_noinfo_noreturn();
            }
            free(puVar12);
          }
        }
        local_68 = uVar16;
        local_60 = puVar14;
LAB_180009531:
        uVar1 = local_58;
        puVar14 = local_60;
        local_60[local_58 * 2] = *puVar8;
        lVar9 = puVar8[1];
        puVar14[uVar1 * 2 + 1] = lVar9;
LAB_180009545:
        if (lVar9 != 0) {
          LOCK();
          *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
          UNLOCK();
        }
        local_58 = local_58 + 1;
        if (local_118 != (longlong *)0x0) {
          LOCK();
          plVar5 = local_118 + 1;
          lVar9 = *plVar5;
          *(int *)plVar5 = (int)*plVar5 + -1;
          UNLOCK();
          if ((int)lVar9 == 1) {
            (**(code **)(*local_118 + 8))(local_118);
            LOCK();
            piVar3 = (int *)((longlong)local_118 + 0xc);
            iVar4 = *piVar3;
            *piVar3 = *piVar3 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*local_118 + 0x10))(local_118);
            }
          }
        }
LAB_18000958d:
        FUN_180009ea0(local_48);
        break;
      }
      FUN_180009ea0(local_48);
      puVar13 = puVar13 + 6;
    } while (puVar13 != *(uint **)(param_1[4] + 8));
  }
  lVar9 = param_1[3];
  if (local_60 != (undefined8 *)0x0) {
    if (local_58 != 0) {
      puVar14 = local_60 + local_58 * 2 + -2;
      puVar8 = puVar14 + local_58 * -2;
      for (; puVar8 < puVar14; puVar14 = puVar14 + -2) {
        plVar5 = (longlong *)puVar14[1];
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar5 + 1;
          lVar6 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
            LOCK();
            piVar3 = (int *)((longlong)plVar5 + 0xc);
            iVar4 = *piVar3;
            *piVar3 = *piVar3 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plVar5 + 0x10))(plVar5);
            }
          }
        }
      }
    }
    if (10 < local_68) {
      puVar14 = local_60;
      if ((0xfff < local_68 << 4) &&
         (puVar14 = (undefined8 *)local_60[-1],
         0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar14)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar14);
    }
  }
  return (char)lVar9;
}


/* ============================================================
 * FUNC 180009680  FUN_180009680
 * SIG  undefined1 FUN_180009680(longlong * param_1)
 * SIZE 0x406
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined1 FUN_180009680(longlong *param_1)

{
  ulonglong uVar1;
  longlong *plVar2;
  int *piVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  longlong lVar9;
  size_t sVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  uint *puVar13;
  undefined8 *puVar14;
  ulonglong uVar15;
  undefined8 *puVar16;
  undefined1 auStack_148 [32];
  longlong local_128;
  undefined1 local_120 [8];
  longlong *local_118;
  undefined8 local_108 [20];
  ulonglong local_68;
  undefined8 *local_60;
  ulonglong local_58;
  LPCRITICAL_SECTION local_50;
  uint local_48 [6];
  ulonglong local_30;
  
  local_30 = DAT_1800270c0 ^ (ulonglong)auStack_148;
  puVar16 = (undefined8 *)0x0;
  local_50 = (LPCRITICAL_SECTION)param_1[6];
  local_68 = 10;
  local_60 = local_108;
  local_58 = 0;
  EnterCriticalSection(local_50);
  plVar5 = (longlong *)param_1[4];
  if ((plVar5 != (longlong *)0x0) && (puVar13 = (uint *)*plVar5, puVar13 != (uint *)plVar5[1])) {
    do {
      FUN_180002830(puVar13,local_48,&local_128);
      uVar7 = FUN_1800024c0(puVar13);
      if ((char)uVar7 != '\0') {
        if ((char)param_1[3] == '\0') goto LAB_18000998d;
        *(undefined1 *)(param_1 + 3) = 0;
        piVar3 = (int *)((longlong)param_1 + 0x1c);
        *piVar3 = *piVar3 + -1;
        if (*piVar3 != 0) goto LAB_18000998d;
        puVar8 = (undefined8 *)(**(code **)(*param_1 + 0x20))(param_1,local_120);
        if (local_58 != local_68) {
          local_60[local_58 * 2] = *puVar8;
          lVar9 = puVar8[1];
          (local_60 + local_58 * 2)[1] = lVar9;
          goto LAB_180009945;
        }
        uVar1 = local_58 + 1;
        if (uVar1 <= local_68) goto LAB_180009931;
        uVar15 = local_68 * 4;
        if (local_68 * 4 < uVar1) {
          uVar15 = uVar1;
        }
        if (uVar15 < 0xb) {
          puVar16 = local_108;
        }
        else {
          if (0xfffffffffffffff < uVar15) {
LAB_180009a83:
                    /* WARNING: Subroutine does not return */
            FUN_180008ba0();
          }
          sVar10 = uVar15 * 0x10;
          if (sVar10 < 0x1000) {
            if (sVar10 != 0) {
              puVar16 = (undefined8 *)FUN_1800148d8(sVar10);
            }
          }
          else {
            if (sVar10 + 0x27 <= sVar10) goto LAB_180009a83;
            lVar9 = FUN_1800148d8(sVar10 + 0x27);
            if (lVar9 == 0) goto LAB_180009910;
            puVar16 = (undefined8 *)(lVar9 + 0x27U & 0xffffffffffffffe0);
            puVar16[-1] = lVar9;
          }
        }
        puVar14 = local_60 + local_58 * 2;
        puVar12 = puVar16;
        for (puVar11 = local_60; puVar11 != puVar14; puVar11 = puVar11 + 2) {
          *puVar12 = *puVar11;
          lVar9 = puVar11[1];
          puVar12[1] = lVar9;
          if (lVar9 != 0) {
            LOCK();
            *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
            UNLOCK();
          }
          puVar12 = puVar12 + 2;
        }
        if (local_60 != (undefined8 *)0x0) {
          if (local_58 != 0) {
            puVar12 = local_60 + local_58 * 2 + -2;
            puVar11 = puVar12 + local_58 * -2;
            for (; puVar11 < puVar12; puVar12 = puVar12 + -2) {
              plVar5 = (longlong *)puVar12[1];
              if (plVar5 != (longlong *)0x0) {
                LOCK();
                plVar2 = plVar5 + 1;
                lVar9 = *plVar2;
                *(int *)plVar2 = (int)*plVar2 + -1;
                UNLOCK();
                if ((int)lVar9 == 1) {
                  (**(code **)(*plVar5 + 8))(plVar5);
                  LOCK();
                  piVar3 = (int *)((longlong)plVar5 + 0xc);
                  iVar4 = *piVar3;
                  *piVar3 = *piVar3 + -1;
                  UNLOCK();
                  if (iVar4 == 1) {
                    (**(code **)(*plVar5 + 0x10))(plVar5);
                  }
                }
              }
            }
          }
          if (10 < local_68) {
            puVar12 = local_60;
            if ((0xfff < local_68 << 4) &&
               (puVar12 = (undefined8 *)local_60[-1],
               0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar12)))) {
LAB_180009910:
                    /* WARNING: Subroutine does not return */
              _invalid_parameter_noinfo_noreturn();
            }
            free(puVar12);
          }
        }
        local_68 = uVar15;
        local_60 = puVar16;
LAB_180009931:
        uVar1 = local_58;
        puVar16 = local_60;
        local_60[local_58 * 2] = *puVar8;
        lVar9 = puVar8[1];
        puVar16[uVar1 * 2 + 1] = lVar9;
LAB_180009945:
        if (lVar9 != 0) {
          LOCK();
          *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
          UNLOCK();
        }
        local_58 = local_58 + 1;
        if (local_118 != (longlong *)0x0) {
          LOCK();
          plVar5 = local_118 + 1;
          lVar9 = *plVar5;
          *(int *)plVar5 = (int)*plVar5 + -1;
          UNLOCK();
          if ((int)lVar9 == 1) {
            (**(code **)(*local_118 + 8))(local_118);
            LOCK();
            piVar3 = (int *)((longlong)local_118 + 0xc);
            iVar4 = *piVar3;
            *piVar3 = *piVar3 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*local_118 + 0x10))(local_118);
            }
          }
        }
LAB_18000998d:
        FUN_180009ea0(local_48);
        break;
      }
      FUN_180009ea0(local_48);
      puVar13 = puVar13 + 6;
    } while (puVar13 != *(uint **)(param_1[4] + 8));
  }
  lVar9 = param_1[3];
  LeaveCriticalSection(local_50);
  if (local_60 != (undefined8 *)0x0) {
    if (local_58 != 0) {
      puVar16 = local_60 + local_58 * 2 + -2;
      puVar8 = puVar16 + local_58 * -2;
      for (; puVar8 < puVar16; puVar16 = puVar16 + -2) {
        plVar5 = (longlong *)puVar16[1];
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar5 + 1;
          lVar6 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
            LOCK();
            piVar3 = (int *)((longlong)plVar5 + 0xc);
            iVar4 = *piVar3;
            *piVar3 = *piVar3 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plVar5 + 0x10))(plVar5);
            }
          }
        }
      }
    }
    if (10 < local_68) {
      puVar16 = local_60;
      if ((0xfff < local_68 << 4) &&
         (puVar16 = (undefined8 *)local_60[-1],
         0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar16)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar16);
    }
  }
  return (char)lVar9;
}


/* ============================================================
 * FUNC 180009a90  FUN_180009a90
 * SIG  undefined FUN_180009a90(longlong param_1, longlong param_2)
 * SIZE 0xb6
 * ============================================================ */

void FUN_180009a90(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *local_res8;
  longlong *local_res10;
  
  plVar2 = (longlong *)0x0;
  local_res10 = (longlong *)0x0;
  plVar1 = *(longlong **)(param_2 + 8);
  if (plVar1 != (longlong *)0x0) {
    plVar2 = (longlong *)(**(code **)(*plVar1 + 0x28))(plVar1,&local_res8);
    plVar2 = (longlong *)*plVar2;
    local_res10 = plVar2;
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x18))(plVar2);
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)(*local_res8 + 0x20))();
    }
  }
  *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(param_2 + 0x18);
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_2 + 0x20);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_2 + 0x24);
  if (*(longlong **)(param_1 + 8) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 8) + 0x20))();
  }
  *(longlong **)(param_1 + 8) = plVar2;
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x18))(plVar2);
    (**(code **)(*plVar2 + 0x20))(plVar2);
  }
  return;
}


/* ============================================================
 * FUNC 180009b50  FUN_180009b50
 * SIG  undefined8 * FUN_180009b50(undefined8 * param_1, undefined8 * param_2, undefined8 * param_3, longlong * param_4)
 * SIZE 0x1b4
 * ============================================================ */

undefined8 *
FUN_180009b50(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,longlong *param_4)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  longlong *plVar6;
  undefined8 **ppuVar7;
  undefined8 *local_res8;
  undefined8 *local_res10;
  uint uVar8;
  longlong *local_48;
  undefined8 local_40;
  longlong *local_38;
  
  puVar5 = (undefined1 *)0x0;
  if (param_1[1] == 0) {
    puVar4 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar4;
  }
  else {
    puVar4 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar4;
    if (*(int *)(param_1[1] + 8) == 1) {
      local_res10 = (undefined8 *)param_1[2];
      if (local_res10 == (longlong *)*plVar6) {
        local_res10 = *(undefined8 **)*plVar6;
      }
      uVar8 = 2;
      ppuVar7 = &local_res10;
      goto LAB_180009c2f;
    }
  }
  local_res10 = param_2;
  puVar4 = FUN_180003180(&local_40,(longlong)puVar4,plVar6,param_4);
  FUN_1800063f0(param_1,puVar4);
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_38 + 1;
    lVar3 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)(*local_38 + 8))(local_38);
      LOCK();
      piVar1 = (int *)((longlong)local_38 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_38 + 0x10))(local_38);
      }
    }
  }
  local_res8 = *(undefined8 **)**(undefined8 **)*param_1;
  uVar8 = 0;
  ppuVar7 = &local_res8;
LAB_180009c2f:
  FUN_18000bc70(param_1,param_3,'\x01',(longlong *)ppuVar7,uVar8);
  FUN_1800017c0(&local_48,0);
  FUN_18000c880();
  if (local_48 != (longlong *)0x0) {
    puVar5 = (undefined1 *)(**(code **)(*local_48 + 0x28))();
  }
  FUN_180003bf0((undefined8 *)(puVar5 + 8),param_4,param_1 + 3);
  *puVar5 = 1;
  FUN_18000c880();
  *param_2 = puVar5 + 8;
  param_2[1] = local_48;
  if (local_48 != (longlong *)0x0) {
    LOCK();
    *(int *)(local_48 + 1) = (int)local_48[1] + 1;
    UNLOCK();
    LOCK();
    plVar6 = local_48 + 1;
    lVar3 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)(*local_48 + 8))(local_48);
      LOCK();
      piVar1 = (int *)((longlong)local_48 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_48 + 0x10))(local_48);
      }
    }
  }
  return param_2;
}


/* ============================================================
 * FUNC 180009d10  FUN_180009d10
 * SIG  undefined FUN_180009d10(undefined8 param_1, void * param_2, ulonglong param_3)
 * SIZE 0x4d
 * ============================================================ */

void FUN_180009d10(undefined8 param_1,void *param_2,ulonglong param_3)

{
  void *_Memory;
  
  if (param_3 < 0xb) {
    return;
  }
  _Memory = param_2;
  if ((0xfff < param_3 * 0x18) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 180009d60  FUN_180009d60
 * SIG  longlong FUN_180009d60(longlong * param_1)
 * SIZE 0x71
 * ============================================================ */

longlong FUN_180009d60(longlong *param_1)

{
  char *pcVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  undefined8 local_28 [4];
  
  pcVar1 = (char *)param_1[2];
  if (*pcVar1 == '\0') {
    lVar2 = *(longlong *)(*(longlong *)(*param_1 + 0x10) + 0x20);
    uVar3 = *(ulonglong *)(lVar2 + 0x20);
    if (uVar3 == 0) {
      puVar4 = FUN_180005300(local_28);
                    /* WARNING: Subroutine does not return */
      FUN_1800039b0((longlong)puVar4);
    }
    (**(code **)((uVar3 & 0xfffffffffffffffe) + 8))(lVar2 + 0x28,*(undefined8 *)(pcVar1 + 0x110));
    if (*pcVar1 == '\0') {
      *pcVar1 = '\x01';
    }
  }
  return param_1[2] + 1;
}


/* ============================================================
 * FUNC 180009de0  FUN_180009de0
 * SIG  undefined FUN_180009de0(char * param_1)
 * SIZE 0x98
 * ============================================================ */

void FUN_180009de0(char *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  if (*param_1 != '\0') {
    plVar4 = *(longlong **)(param_1 + 0x20);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 0x10))(plVar4);
        }
      }
    }
    plVar4 = *(longlong **)(param_1 + 0x10);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 0x10))(plVar4);
        }
      }
    }
    *param_1 = '\0';
  }
  return;
}


/* ============================================================
 * FUNC 180009e80  FUN_180009e80
 * SIG  undefined FUN_180009e80(undefined8 * param_1)
 * SIZE 0x11
 * ============================================================ */

void FUN_180009e80(undefined8 *param_1)

{
  if (param_1 == (undefined8 *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x000180009e8d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*param_1)(param_1,1);
  return;
}


/* ============================================================
 * FUNC 180009ea0  FUN_180009ea0
 * SIG  undefined FUN_180009ea0(uint * param_1)
 * SIZE 0x352
 * ============================================================ */

void FUN_180009ea0(uint *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong lVar7;
  uint uVar8;
  
  uVar4 = *param_1;
  uVar8 = ~uVar4;
  if (-1 < (int)uVar4) {
    uVar8 = uVar4;
  }
  switch(uVar8) {
  case 0:
    plVar5 = *(longlong **)(param_1 + 4);
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar5 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 0x10))(plVar5);
        }
      }
    }
    break;
  case 1:
    puVar6 = *(undefined8 **)(param_1 + 2);
    if (puVar6 != (undefined8 *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000180009f42. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)*puVar6)(puVar6,1);
      return;
    }
    break;
  case 2:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  }
  return;
}


/* ============================================================
 * FUNC 18000a260  FUN_18000a260
 * SIG  undefined FUN_18000a260(uint * param_1)
 * SIZE 0x317
 * ============================================================ */

void FUN_18000a260(uint *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  uint uVar6;
  
  uVar3 = *param_1;
  uVar6 = ~uVar3;
  if (-1 < (int)uVar3) {
    uVar6 = uVar3;
  }
  switch(uVar6) {
  case 0:
  case 1:
    plVar4 = *(longlong **)(param_1 + 4);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 0x10))();
      }
    }
    break;
  case 2:
    puVar5 = *(undefined8 **)(param_1 + 2);
    if (puVar5 != (undefined8 *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00018000a2ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)*puVar5)(puVar5,1);
      return;
    }
    break;
  case 3:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 4:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 5:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 6:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 7:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 8:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 9:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xb:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xc:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xd:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xe:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0xf:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x10:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x11:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x12:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  case 0x13:
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  default:
    FUN_180006470();
                    /* WARNING: Subroutine does not return */
    FUN_180003a60();
  }
  return;
}


/* ============================================================
 * FUNC 18000a5e0  FUN_18000a5e0
 * SIG  undefined FUN_18000a5e0(undefined8 * param_1)
 * SIZE 0xbe
 * ============================================================ */

void FUN_18000a5e0(undefined8 *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  int iVar5;
  longlong *plVar6;
  longlong *local_10;
  
  plVar6 = (longlong *)0x0;
  local_10 = (longlong *)param_1[1];
  if (local_10 != (longlong *)0x0) {
    iVar5 = (int)local_10[1];
    do {
      iVar3 = iVar5;
      if (iVar3 == 0) goto LAB_18000a621;
      LOCK();
      iVar2 = (int)local_10[1];
      if (iVar3 == iVar2) {
        *(int *)(local_10 + 1) = iVar3 + 1;
        iVar5 = iVar3;
      }
      else {
        iVar5 = iVar2;
      }
      UNLOCK();
    } while (iVar3 != iVar2);
    if (iVar3 == 0) {
LAB_18000a621:
      local_10 = (longlong *)0x0;
      plVar6 = (longlong *)0x0;
    }
    else {
      plVar6 = (longlong *)0x0;
      if (local_10 != (longlong *)0x0) {
        plVar6 = (longlong *)*param_1;
      }
    }
  }
  if (plVar6 != (longlong *)0x0) {
    FUN_18000a6a0(plVar6);
  }
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_10 + 1;
    lVar4 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_10 + 8))(local_10);
      LOCK();
      piVar1 = (int *)((longlong)local_10 + 0xc);
      iVar5 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*local_10 + 0x10))();
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 18000a6a0  FUN_18000a6a0
 * SIG  undefined FUN_18000a6a0(longlong * param_1)
 * SIZE 0x381
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_18000a6a0(longlong *param_1)

{
  int *piVar1;
  ulonglong uVar2;
  longlong *plVar3;
  int iVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong lVar7;
  size_t sVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  undefined1 auStack_128 [32];
  undefined1 local_108 [8];
  longlong *local_100;
  undefined8 local_f8 [20];
  ulonglong local_58;
  undefined8 *local_50;
  ulonglong local_48;
  longlong *local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_128;
  local_58 = 10;
  local_50 = local_f8;
  puVar12 = (undefined8 *)0x0;
  local_48 = 0;
  local_40 = param_1;
  (**(code **)(*param_1 + 0x10))();
  if ((char)param_1[3] != '\0') {
    *(undefined1 *)(param_1 + 3) = 0;
    piVar1 = (int *)((longlong)param_1 + 0x1c);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 != 0) goto LAB_18000a93e;
    puVar6 = (undefined8 *)(**(code **)(*param_1 + 0x20))(param_1,local_108);
    if (local_48 == local_58) {
      uVar2 = local_48 + 1;
      if (local_58 < uVar2) {
        uVar13 = local_58 * 4;
        if (local_58 * 4 < uVar2) {
          uVar13 = uVar2;
        }
        if (uVar13 < 0xb) {
          puVar12 = local_f8;
        }
        else {
          if (0xfffffffffffffff < uVar13) {
LAB_18000aa1e:
                    /* WARNING: Subroutine does not return */
            FUN_180008ba0();
          }
          sVar8 = uVar13 * 0x10;
          if (sVar8 < 0x1000) {
            if (sVar8 != 0) {
              puVar12 = (undefined8 *)FUN_1800148d8(sVar8);
            }
          }
          else {
            if (sVar8 + 0x27 <= sVar8) goto LAB_18000aa1e;
            lVar7 = FUN_1800148d8(sVar8 + 0x27);
            if (lVar7 == 0) goto LAB_18000a8c0;
            puVar12 = (undefined8 *)(lVar7 + 0x27U & 0xffffffffffffffe0);
            puVar12[-1] = lVar7;
          }
        }
        puVar11 = local_50 + local_48 * 2;
        puVar10 = puVar12;
        for (puVar9 = local_50; puVar9 != puVar11; puVar9 = puVar9 + 2) {
          *puVar10 = *puVar9;
          lVar7 = puVar9[1];
          puVar10[1] = lVar7;
          if (lVar7 != 0) {
            LOCK();
            *(int *)(lVar7 + 8) = *(int *)(lVar7 + 8) + 1;
            UNLOCK();
          }
          puVar10 = puVar10 + 2;
        }
        if (local_50 != (undefined8 *)0x0) {
          if (local_48 != 0) {
            puVar10 = local_50 + local_48 * 2 + -2;
            puVar9 = puVar10 + local_48 * -2;
            for (; puVar9 < puVar10; puVar10 = puVar10 + -2) {
              plVar5 = (longlong *)puVar10[1];
              if (plVar5 != (longlong *)0x0) {
                LOCK();
                plVar3 = plVar5 + 1;
                lVar7 = *plVar3;
                *(int *)plVar3 = (int)*plVar3 + -1;
                UNLOCK();
                if ((int)lVar7 == 1) {
                  (**(code **)(*plVar5 + 8))(plVar5);
                  LOCK();
                  piVar1 = (int *)((longlong)plVar5 + 0xc);
                  iVar4 = *piVar1;
                  *piVar1 = *piVar1 + -1;
                  UNLOCK();
                  if (iVar4 == 1) {
                    (**(code **)(*plVar5 + 0x10))(plVar5);
                  }
                }
              }
            }
          }
          if (10 < local_58) {
            puVar10 = local_50;
            if ((0xfff < local_58 << 4) &&
               (puVar10 = (undefined8 *)local_50[-1],
               0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar10)))) {
LAB_18000a8c0:
                    /* WARNING: Subroutine does not return */
              _invalid_parameter_noinfo_noreturn();
            }
            free(puVar10);
          }
        }
        local_58 = uVar13;
        local_50 = puVar12;
      }
      uVar2 = local_48;
      puVar12 = local_50;
      local_50[local_48 * 2] = *puVar6;
      lVar7 = puVar6[1];
      puVar12[uVar2 * 2 + 1] = lVar7;
    }
    else {
      local_50[local_48 * 2] = *puVar6;
      lVar7 = puVar6[1];
      (local_50 + local_48 * 2)[1] = lVar7;
    }
    if (lVar7 != 0) {
      LOCK();
      *(int *)(lVar7 + 8) = *(int *)(lVar7 + 8) + 1;
      UNLOCK();
    }
    local_48 = local_48 + 1;
    if (local_100 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_100 + 1;
      lVar7 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)(*local_100 + 8))(local_100);
        LOCK();
        piVar1 = (int *)((longlong)local_100 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_100 + 0x10))(local_100);
        }
      }
    }
  }
LAB_18000a93e:
  (**(code **)(*local_40 + 0x18))();
  if (local_50 != (undefined8 *)0x0) {
    if (local_48 != 0) {
      puVar12 = local_50 + local_48 * 2 + -2;
      puVar6 = puVar12 + local_48 * -2;
      for (; puVar6 < puVar12; puVar12 = puVar12 + -2) {
        plVar5 = (longlong *)puVar12[1];
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar3 = plVar5 + 1;
          lVar7 = *plVar3;
          *(int *)plVar3 = (int)*plVar3 + -1;
          UNLOCK();
          if ((int)lVar7 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
            LOCK();
            piVar1 = (int *)((longlong)plVar5 + 0xc);
            iVar4 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plVar5 + 0x10))(plVar5);
            }
          }
        }
      }
    }
    if (10 < local_58) {
      puVar12 = local_50;
      if ((0xfff < local_58 << 4) &&
         (puVar12 = (undefined8 *)local_50[-1],
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar12);
    }
  }
  return;
}


/* ============================================================
 * FUNC 18000aa30  FUN_18000aa30
 * SIG  undefined FUN_18000aa30(longlong param_1)
 * SIZE 0x3b
 * ============================================================ */

void FUN_18000aa30(longlong param_1)

{
  longlong *_Memory;
  
  _Memory = *(longlong **)(param_1 + 0x10);
  if (_Memory == (longlong *)0x0) {
    return;
  }
  FUN_1800023e0(_Memory + 3,_Memory + 3);
  FUN_180005a00(_Memory);
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 18000aa70  FUN_18000aa70
 * SIG  undefined FUN_18000aa70(longlong param_1)
 * SIZE 0xe
 * ============================================================ */

void FUN_18000aa70(longlong param_1)

{
  free(*(void **)(param_1 + 0x10));
  return;
}


/* ============================================================
 * FUNC 18000aa80  FUN_18000aa80
 * SIG  undefined FUN_18000aa80(longlong param_1)
 * SIZE 0x9
 * ============================================================ */

void FUN_18000aa80(longlong param_1)

{
  FUN_180002e30(*(void **)(param_1 + 0x10));
  return;
}


/* ============================================================
 * FUNC 18000aa90  FUN_18000aa90
 * SIG  undefined FUN_18000aa90(longlong param_1)
 * SIZE 0x60
 * ============================================================ */

void FUN_18000aa90(longlong param_1)

{
  longlong *_Memory;
  ulonglong uVar1;
  
  _Memory = *(longlong **)(param_1 + 0x10);
  if (_Memory == (longlong *)0x0) {
    return;
  }
  uVar1 = _Memory[4];
  if (uVar1 != 0) {
    if ((uVar1 & 1) == 0) {
      if (*(code **)(uVar1 & 0xfffffffffffffffe) != (code *)0x0) {
        (**(code **)(uVar1 & 0xfffffffffffffffe))(_Memory + 5,_Memory + 5,2);
      }
    }
    _Memory[4] = 0;
  }
  FUN_180008be0(_Memory);
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 18000aaf0  FUN_18000aaf0
 * SIG  undefined FUN_18000aaf0(longlong param_1)
 * SIZE 0x30
 * ============================================================ */

void FUN_18000aaf0(longlong param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  
  lpCriticalSection = *(LPCRITICAL_SECTION *)(param_1 + 0x10);
  if (lpCriticalSection == (LPCRITICAL_SECTION)0x0) {
    return;
  }
  DeleteCriticalSection(lpCriticalSection);
  free(lpCriticalSection);
  return;
}


/* ============================================================
 * FUNC 18000ab20  FUN_18000ab20
 * SIG  undefined FUN_18000ab20(longlong param_1)
 * SIZE 0x25
 * ============================================================ */

void FUN_18000ab20(longlong param_1)

{
  if (*(char *)(param_1 + 0x18) != '\0') {
    (*(code *)**(undefined8 **)(param_1 + 0x20))(param_1 + 0x20,0);
    *(undefined1 *)(param_1 + 0x18) = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000ab50  FUN_18000ab50
 * SIG  undefined FUN_18000ab50(longlong param_1)
 * SIZE 0x9
 * ============================================================ */

void FUN_18000ab50(longlong param_1)

{
  FUN_180009de0((char *)(param_1 + 0x18));
  return;
}


/* ============================================================
 * FUNC 18000ab60  FUN_18000ab60
 * SIG  undefined FUN_18000ab60(undefined8 * param_1, longlong param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x1de
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_18000ab60(undefined8 *param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  undefined1 auStackY_128 [32];
  longlong local_f8;
  undefined8 local_f0;
  longlong *local_e8;
  undefined8 local_d8 [20];
  ulonglong local_38;
  undefined8 *local_30;
  longlong local_28;
  LPCRITICAL_SECTION local_20;
  ulonglong local_18;
  
  local_18 = DAT_1800270c0 ^ (ulonglong)auStackY_128;
  local_20 = (LPCRITICAL_SECTION)param_1[3];
  local_38 = 10;
  local_30 = local_d8;
  local_28 = 0;
  EnterCriticalSection(local_20);
  plVar6 = (longlong *)*param_1;
  if (*plVar6 == param_2) {
    if ((param_1[1] == 0) || (plVar6 = (longlong *)*param_1, *(int *)(param_1[1] + 8) != 1)) {
      puVar5 = FUN_180003180(&local_f0,(longlong)plVar6,(longlong *)*plVar6,param_4);
      FUN_1800063f0(param_1,puVar5);
      if (local_e8 != (longlong *)0x0) {
        LOCK();
        plVar6 = local_e8 + 1;
        lVar4 = *plVar6;
        *(int *)plVar6 = (int)*plVar6 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)(*local_e8 + 8))(local_e8);
          LOCK();
          piVar1 = (int *)((longlong)local_e8 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_e8 + 0x10))(local_e8);
          }
        }
      }
    }
    local_f8 = *(longlong *)**(undefined8 **)*param_1;
    FUN_18000bc70(param_1,local_d8,'\0',&local_f8,0);
  }
  LeaveCriticalSection(local_20);
  if (local_30 != (undefined8 *)0x0) {
    if (local_28 != 0) {
      puVar5 = local_30 + local_28 * 2 + -2;
      puVar7 = puVar5 + local_28 * -2;
      for (; puVar7 < puVar5; puVar5 = puVar5 + -2) {
        plVar6 = (longlong *)puVar5[1];
        if (plVar6 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar6 + 1;
          lVar4 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)(*plVar6 + 8))(plVar6);
            LOCK();
            piVar1 = (int *)((longlong)plVar6 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar6 + 0x10))(plVar6);
            }
          }
        }
      }
    }
    if (10 < local_38) {
      puVar5 = local_30;
      if ((0xfff < local_38 << 4) &&
         (puVar5 = (undefined8 *)local_30[-1],
         0x1f < (ulonglong)((longlong)local_30 + (-8 - (longlong)puVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar5);
    }
  }
  return;
}


/* ============================================================
 * FUNC 18000ad40  FUN_18000ad40
 * SIG  longlong FUN_18000ad40(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000ad40(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000ad70  FUN_18000ad70
 * SIG  longlong FUN_18000ad70(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000ad70(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000ada0  FUN_18000ada0
 * SIG  longlong FUN_18000ada0(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000ada0(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000add0  FUN_18000add0
 * SIG  longlong FUN_18000add0(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000add0(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000ae00  FUN_18000ae00
 * SIG  longlong FUN_18000ae00(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000ae00(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000ae30  FUN_18000ae30
 * SIG  longlong FUN_18000ae30(longlong param_1, longlong param_2)
 * SIZE 0x2e
 * ============================================================ */

longlong FUN_18000ae30(longlong param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = __std_type_info_compare(param_2 + 8);
  lVar2 = param_1 + 0x18;
  if (iVar1 != 0) {
    lVar2 = 0;
  }
  return lVar2;
}


/* ============================================================
 * FUNC 18000ae60  FUN_18000ae60
 * SIG  undefined8 FUN_18000ae60(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000ae60(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x180027838);
  return 0;
}


/* ============================================================
 * FUNC 18000ae80  FUN_18000ae80
 * SIG  undefined8 FUN_18000ae80(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000ae80(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x180027aa8);
  return 0;
}


/* ============================================================
 * FUNC 18000aea0  FUN_18000aea0
 * SIG  undefined8 FUN_18000aea0(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000aea0(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x180027bc8);
  return 0;
}


/* ============================================================
 * FUNC 18000aec0  FUN_18000aec0
 * SIG  undefined8 FUN_18000aec0(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000aec0(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x180027578);
  return 0;
}


/* ============================================================
 * FUNC 18000aee0  FUN_18000aee0
 * SIG  undefined8 FUN_18000aee0(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000aee0(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x180027968);
  return 0;
}


/* ============================================================
 * FUNC 18000af00  FUN_18000af00
 * SIG  undefined8 FUN_18000af00(undefined8 param_1, longlong param_2)
 * SIZE 0x1b
 * ============================================================ */

undefined8 FUN_18000af00(undefined8 param_1,longlong param_2)

{
  __std_type_info_compare(param_2 + 8,0x1800276e8);
  return 0;
}


/* ============================================================
 * FUNC 18000af20  FUN_18000af20
 * SIG  longlong FUN_18000af20(longlong param_1)
 * SIZE 0x5
 * ============================================================ */

longlong FUN_18000af20(longlong param_1)

{
  return param_1 + 0x18;
}


/* ============================================================
 * FUNC 18000af30  FUN_18000af30
 * SIG  undefined1 FUN_18000af30(void)
 * SIZE 0x17
 * ============================================================ */

undefined1 FUN_18000af30(void)

{
  return 0;
}


/* ============================================================
 * FUNC 18000af70  FUN_18000af70
 * SIG  undefined FUN_18000af70(undefined8 * param_1, ChangeCollector * param_2)
 * SIZE 0x57
 * ============================================================ */

void FUN_18000af70(undefined8 *param_1,ChangeCollector *param_2)

{
  undefined8 uVar1;
  undefined **local_18;
  undefined8 local_10;
  
  uVar1 = *param_1;
  ArtDoc::VisitorBase::VisitorBase((VisitorBase *)&local_18);
  local_18 = _anon_48C04A40::RegenerationNotifier::vftable;
  local_10 = uVar1;
  ArtDoc::ChangeCollector::AcceptOnChangedContent(param_2,(VisitorBase *)&local_18,2);
  ArtDoc::VisitorBase::~VisitorBase((VisitorBase *)&local_18);
  return;
}


/* ============================================================
 * FUNC 18000afd0  FUN_18000afd0
 * SIG  undefined FUN_18000afd0(longlong param_1)
 * SIZE 0xb
 * ============================================================ */

void FUN_18000afd0(longlong param_1)

{
                    /* WARNING: Could not recover jumptable at 0x00018000afd4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  EnterCriticalSection(*(LPCRITICAL_SECTION *)(param_1 + 0x30));
  return;
}


/* ============================================================
 * FUNC 18000afe0  FUN_18000afe0
 * SIG  undefined FUN_18000afe0(longlong * param_1)
 * SIZE 0x70e
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_18000afe0(longlong *param_1)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  uint *puVar8;
  longlong lVar9;
  undefined8 *puVar10;
  size_t sVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  uint *puVar14;
  uint *puVar15;
  uint *puVar16;
  uint *puVar17;
  longlong *plVar18;
  undefined8 *puVar19;
  ulonglong uVar20;
  undefined8 *puVar21;
  ulonglong uVar22;
  undefined1 auStack_268 [32];
  longlong local_248;
  longlong *local_240;
  longlong *local_238;
  longlong local_230;
  uint *local_228;
  uint *local_220;
  char local_218 [8];
  uint *local_210;
  code *local_208;
  uint *local_200;
  ulonglong local_1f8;
  undefined1 local_1f0 [8];
  longlong *local_1e8;
  undefined1 local_1e0 [8];
  longlong local_1d8;
  uint local_1d0 [6];
  undefined8 local_1b8 [20];
  ulonglong local_118;
  undefined8 *local_110;
  ulonglong local_108;
  longlong *local_100;
  undefined8 local_f8 [20];
  ulonglong local_58;
  undefined8 *local_50;
  longlong local_48;
  longlong *local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_268;
  if (*param_1 != param_1[3]) {
    local_238 = param_1;
    if (*param_1 != param_1[1]) {
      do {
        lVar9 = param_1[2];
        lVar4 = *(longlong *)(lVar9 + 0x108);
        if (lVar4 != 0) {
          puVar14 = (uint *)(lVar4 * 0x18 + -0x18 + *(longlong *)(lVar9 + 0x100));
          puVar15 = puVar14 + lVar4 * -6;
          for (; puVar15 < puVar14; puVar14 = puVar14 + -6) {
            FUN_180009ea0(puVar14);
          }
          *(longlong *)(lVar9 + 0x108) = *(longlong *)(lVar9 + 0x108) - lVar4;
        }
        local_100 = *(longlong **)(*param_1 + 0x10);
        local_118 = 10;
        local_110 = local_1b8;
        local_108 = 0;
        (**(code **)(*local_100 + 0x10))();
        plVar18 = *(longlong **)(*param_1 + 0x10);
        lVar9 = param_1[2];
        puVar14 = (uint *)(lVar9 + 8);
        plVar5 = (longlong *)plVar18[4];
        local_240 = plVar18;
        if (plVar5 != (longlong *)0x0) {
          puVar15 = (uint *)*plVar5;
          if (puVar15 != (uint *)plVar5[1]) {
LAB_18000b0e2:
            FUN_180002830(puVar15,local_1d0,&local_248);
            uVar6 = FUN_1800024c0(puVar15);
            if ((char)uVar6 == '\0') goto code_r0x00018000b109;
            if ((char)plVar18[3] == '\0') goto LAB_18000b48a;
            *(undefined1 *)(plVar18 + 3) = 0;
            piVar1 = (int *)((longlong)plVar18 + 0x1c);
            *piVar1 = *piVar1 + -1;
            if (*piVar1 != 0) goto LAB_18000b48a;
            puVar10 = (undefined8 *)(**(code **)(*plVar18 + 0x20))(plVar18,local_1f0);
            if (local_108 != local_118) {
              local_110[local_108 * 2] = *puVar10;
              lVar9 = puVar10[1];
              (local_110 + local_108 * 2)[1] = lVar9;
              goto LAB_18000b443;
            }
            uVar7 = local_108 + 1;
            if (uVar7 <= local_118) goto LAB_18000b42e;
            uVar22 = local_118 * 4;
            if (local_118 * 4 < uVar7) {
              uVar22 = uVar7;
            }
            if (uVar22 < 0xb) {
              puVar21 = local_1b8;
            }
            else {
              if (0xfffffffffffffff < uVar22) {
LAB_18000b6eb:
                    /* WARNING: Subroutine does not return */
                FUN_180008ba0();
              }
              sVar11 = uVar22 * 0x10;
              if (sVar11 < 0x1000) {
                if (sVar11 == 0) {
                  puVar21 = (undefined8 *)0x0;
                }
                else {
                  puVar21 = (undefined8 *)FUN_1800148d8(sVar11);
                }
              }
              else {
                if (sVar11 + 0x27 <= sVar11) goto LAB_18000b6eb;
                lVar9 = FUN_1800148d8(sVar11 + 0x27);
                if (lVar9 == 0) goto LAB_18000b501;
                puVar21 = (undefined8 *)(lVar9 + 0x27U & 0xffffffffffffffe0);
                puVar21[-1] = lVar9;
              }
            }
            puVar19 = local_110 + local_108 * 2;
            puVar13 = puVar21;
            for (puVar12 = local_110; puVar12 != puVar19; puVar12 = puVar12 + 2) {
              *puVar13 = *puVar12;
              lVar9 = puVar12[1];
              puVar13[1] = lVar9;
              if (lVar9 != 0) {
                LOCK();
                *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
                UNLOCK();
              }
              puVar13 = puVar13 + 2;
            }
            if (local_110 != (undefined8 *)0x0) {
              if (local_108 != 0) {
                puVar13 = local_110 + local_108 * 2 + -2;
                puVar12 = puVar13 + local_108 * -2;
                for (; puVar12 < puVar13; puVar13 = puVar13 + -2) {
                  plVar18 = (longlong *)puVar13[1];
                  if (plVar18 != (longlong *)0x0) {
                    LOCK();
                    plVar5 = plVar18 + 1;
                    lVar9 = *plVar5;
                    *(int *)plVar5 = (int)*plVar5 + -1;
                    UNLOCK();
                    if ((int)lVar9 == 1) {
                      (**(code **)(*plVar18 + 8))(plVar18);
                      LOCK();
                      piVar1 = (int *)((longlong)plVar18 + 0xc);
                      iVar3 = *piVar1;
                      *piVar1 = *piVar1 + -1;
                      UNLOCK();
                      if (iVar3 == 1) {
                        (**(code **)(*plVar18 + 0x10))(plVar18);
                      }
                    }
                  }
                }
              }
              if (10 < local_118) {
                puVar13 = local_110;
                if ((0xfff < local_118 << 4) &&
                   (puVar13 = (undefined8 *)local_110[-1],
                   0x1f < (ulonglong)((longlong)local_110 + (-8 - (longlong)puVar13)))) {
LAB_18000b501:
                    /* WARNING: Subroutine does not return */
                  _invalid_parameter_noinfo_noreturn();
                }
                free(puVar13);
              }
            }
            local_118 = uVar22;
            local_110 = puVar21;
LAB_18000b42e:
            uVar7 = local_108;
            puVar21 = local_110;
            local_110[local_108 * 2] = *puVar10;
            lVar9 = puVar10[1];
            puVar21[uVar7 * 2 + 1] = lVar9;
LAB_18000b443:
            plVar18 = local_1e8;
            if (lVar9 != 0) {
              LOCK();
              *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + 1;
              UNLOCK();
            }
            local_108 = local_108 + 1;
            if (local_1e8 != (longlong *)0x0) {
              LOCK();
              plVar5 = local_1e8 + 1;
              lVar9 = *plVar5;
              *(int *)plVar5 = (int)*plVar5 + -1;
              UNLOCK();
              if ((int)lVar9 == 1) {
                (**(code **)(*local_1e8 + 8))(local_1e8);
                LOCK();
                piVar1 = (int *)((longlong)plVar18 + 0xc);
                iVar3 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar3 == 1) {
                  (**(code **)(*plVar18 + 0x10))(plVar18);
                }
              }
            }
LAB_18000b48a:
            FUN_180009ea0(local_1d0);
LAB_18000b493:
            param_1 = local_238;
          }
        }
        if (*(char *)(*(longlong *)(*param_1 + 0x10) + 0x18) == '\0') {
          piVar1 = (int *)(param_1[2] + 0x11c);
          *piVar1 = *piVar1 + 1;
        }
        else {
          piVar1 = (int *)(param_1[2] + 0x118);
          *piVar1 = *piVar1 + 1;
        }
        if ((*(char *)(*(longlong *)(*param_1 + 0x10) + 0x18) != '\0') &&
           ((lVar9 = *(longlong *)(*(longlong *)(*param_1 + 0x10) + 0x10), lVar9 == 0 ||
            (*(int *)(lVar9 + 8) == 0)))) {
          lVar9 = *param_1;
          param_1[3] = lVar9;
          lVar4 = param_1[2];
          plVar18 = *(longlong **)(lVar4 + 0x120);
          if (lVar9 == param_1[1]) {
            if (plVar18 != (longlong *)0x0) {
              FUN_180002f70(plVar18,local_1b8);
            }
            *(undefined8 *)(lVar4 + 0x120) = 0;
          }
          else {
            lVar9 = *(longlong *)(lVar9 + 0x10);
            if (plVar18 != (longlong *)0x0) {
              piVar1 = (int *)((longlong)plVar18 + 0x1c);
              *piVar1 = *piVar1 + -1;
              if (*piVar1 == 0) {
                puVar10 = (undefined8 *)(**(code **)(*plVar18 + 0x20))(plVar18,&local_238);
                FUN_18000c5f0(local_1b8,puVar10);
                FUN_1800062d0(&local_230);
              }
            }
            *(longlong *)(lVar4 + 0x120) = lVar9;
            if (lVar9 != 0) {
              *(int *)(lVar9 + 0x1c) = *(int *)(lVar9 + 0x1c) + 1;
            }
          }
          (**(code **)(*local_100 + 0x18))();
          FUN_180008d60((longlong)local_1b8);
          break;
        }
        (**(code **)(*local_100 + 0x18))();
        FUN_180008d60((longlong)local_1b8);
        lVar9 = *(longlong *)*param_1;
        *param_1 = lVar9;
      } while (lVar9 != param_1[1]);
    }
    if ((*param_1 == param_1[1]) && (param_1[3] != param_1[1])) {
      local_40 = *(longlong **)(param_1[3] + 0x10);
      local_58 = 10;
      local_50 = local_f8;
      local_48 = 0;
      (**(code **)(*local_40 + 0x10))();
      param_1[3] = param_1[1];
      lVar9 = param_1[2];
      plVar18 = *(longlong **)(lVar9 + 0x120);
      if (plVar18 != (longlong *)0x0) {
        piVar1 = (int *)((longlong)plVar18 + 0x1c);
        *piVar1 = *piVar1 + -1;
        if (*piVar1 == 0) {
          puVar10 = (undefined8 *)(**(code **)(*plVar18 + 0x20))(plVar18,local_1e0);
          FUN_18000c5f0(local_f8,puVar10);
          FUN_1800062d0(&local_1d8);
        }
      }
      *(undefined8 *)(lVar9 + 0x120) = 0;
      (**(code **)(*local_40 + 0x18))();
      if (local_50 != (undefined8 *)0x0) {
        if (local_48 != 0) {
          puVar10 = local_50 + local_48 * 2 + -2;
          puVar21 = puVar10 + local_48 * -2;
          for (; puVar21 < puVar10; puVar10 = puVar10 + -2) {
            FUN_180007390(puVar10,0);
          }
        }
        if (10 < local_58) {
          puVar10 = local_50;
          if ((0xfff < local_58 << 4) &&
             (puVar10 = (undefined8 *)local_50[-1],
             0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar10)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(puVar10);
        }
      }
    }
  }
  return;
code_r0x00018000b109:
  uVar7 = *(ulonglong *)(lVar9 + 0x108);
  uVar22 = *(ulonglong *)(lVar9 + 0xf8);
  if (uVar7 == uVar22) {
    uVar7 = uVar7 + 1;
    if (uVar22 < uVar7) {
      uVar20 = uVar22 * 4;
      if (uVar22 * 4 < uVar7) {
        uVar20 = uVar7;
      }
      if (uVar20 < 0xb) {
        puVar8 = puVar14;
      }
      else {
        puVar8 = (uint *)FUN_180008ce0(puVar14,uVar20);
      }
      local_218[0] = '\0';
      local_208 = FUN_180009d10;
      puVar17 = *(uint **)(lVar9 + 0x100);
      puVar2 = puVar17 + *(longlong *)(lVar9 + 0x108) * 6;
      local_210 = puVar14;
      local_1f8 = uVar20;
      puVar16 = puVar8;
      local_228 = puVar8;
      local_200 = puVar8;
      for (; local_220 = puVar16, puVar17 != puVar2; puVar17 = puVar17 + 6) {
        FUN_180004420(puVar16,puVar17);
        puVar16 = puVar16 + 6;
      }
      local_218[0] = '\x01';
      local_228 = puVar16;
      FUN_180003950(local_218);
      FUN_180008e60((longlong)puVar14);
      *(uint **)(lVar9 + 0x100) = puVar8;
      *(ulonglong *)(lVar9 + 0xf8) = uVar20;
      plVar18 = local_240;
    }
    uVar7 = *(ulonglong *)(lVar9 + 0x108);
  }
  FUN_180004420((uint *)(*(longlong *)(lVar9 + 0x100) + uVar7 * 0x18),local_1d0);
  *(longlong *)(lVar9 + 0x108) = *(longlong *)(lVar9 + 0x108) + 1;
  FUN_180009ea0(local_1d0);
  puVar15 = puVar15 + 6;
  if (puVar15 == *(uint **)(plVar18[4] + 8)) goto LAB_18000b493;
  goto LAB_18000b0e2;
}


/* ============================================================
 * FUNC 18000b700  FUN_18000b700
 * SIG  undefined8 * FUN_18000b700(longlong param_1, undefined8 * param_2)
 * SIZE 0x24
 * ============================================================ */

undefined8 * FUN_18000b700(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  
  *param_2 = *(undefined8 *)(param_1 + 0x10);
  lVar1 = *(longlong *)(param_1 + 0x18);
  param_2[1] = lVar1;
  if (lVar1 != 0) {
    LOCK();
    *(int *)(lVar1 + 8) = *(int *)(lVar1 + 8) + 1;
    UNLOCK();
  }
  return param_2;
}


/* ============================================================
 * FUNC 18000b730  FUN_18000b730
 * SIG  undefined FUN_18000b730(longlong * param_1, longlong * param_2, longlong * param_3, longlong * param_4)
 * SIZE 0x2c7
 * ============================================================ */

void FUN_18000b730(longlong *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  longlong *plVar10;
  longlong *plVar11;
  bool bVar12;
  longlong *local_68;
  undefined8 uStack_60;
  longlong local_58;
  int iStack_50;
  undefined4 uStack_4c;
  longlong *local_48;
  longlong *local_40;
  undefined4 uStack_38;
  undefined4 uStack_34;
  
  plVar6 = param_1 + 3;
  if (*param_2 == *plVar6) {
    lVar9 = *param_1;
  }
  else {
    lVar9 = *(longlong *)(*param_2 + 0x30);
  }
  if (param_1[1] == 0x7ffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    std::_Xlength_error("list too long");
  }
  uStack_60 = 0;
  local_68 = param_1;
  local_48 = (longlong *)FUN_1800148d8(0x20);
  local_48[2] = *param_4;
  lVar2 = param_4[1];
  local_48[3] = lVar2;
  if (lVar2 != 0) {
    LOCK();
    *(int *)(lVar2 + 8) = *(int *)(lVar2 + 8) + 1;
    UNLOCK();
  }
  param_1[1] = param_1[1] + 1;
  plVar5 = *(longlong **)(lVar9 + 8);
  *local_48 = lVar9;
  local_48[1] = (longlong)plVar5;
  *(longlong **)(lVar9 + 8) = local_48;
  *plVar5 = (longlong)local_48;
  plVar5 = (longlong *)*param_2;
  if (plVar5 != (longlong *)*plVar6) {
    iVar1 = (int)*param_3;
    iVar4 = (int)plVar5[4];
    bVar12 = SBORROW4(iVar1,iVar4);
    iVar3 = iVar1 - iVar4;
    if (iVar1 == iVar4) {
      if (iVar1 == 1) {
        bVar12 = SBORROW4((int)param_3[1],(int)plVar5[5]);
        iVar3 = (int)param_3[1] - (int)plVar5[5];
        goto LAB_18000b7ed;
      }
    }
    else {
LAB_18000b7ed:
      if (bVar12 != iVar3 < 0) goto LAB_18000b825;
    }
    bVar12 = SBORROW4(iVar4,iVar1);
    iVar3 = iVar4 - iVar1;
    if (iVar4 == iVar1) {
      if (iVar4 == 1) {
        bVar12 = SBORROW4((int)plVar5[5],(int)param_3[1]);
        iVar3 = (int)plVar5[5] - (int)param_3[1];
        goto LAB_18000b806;
      }
    }
    else {
LAB_18000b806:
      if (bVar12 != iVar3 < 0) goto LAB_18000b825;
    }
    plVar5 = FUN_1800084b0(plVar6,plVar5);
    free(plVar5);
  }
LAB_18000b825:
  plVar5 = (longlong *)*plVar6;
  local_40 = (longlong *)plVar5[1];
  plVar10 = plVar5;
  if (*(char *)((longlong)local_40 + 0x19) == '\0') {
    iVar1 = (int)*param_3;
    plVar7 = local_40;
    plVar11 = plVar5;
    do {
      iVar4 = (int)plVar7[4];
      bVar12 = SBORROW4(iVar4,iVar1);
      iVar3 = iVar4 - iVar1;
      if (iVar4 == iVar1) {
        if (iVar4 == 1) {
          bVar12 = SBORROW4((int)plVar7[5],(int)param_3[1]);
          iVar3 = (int)plVar7[5] - (int)param_3[1];
          goto LAB_18000b857;
        }
LAB_18000b864:
        plVar8 = (longlong *)*plVar7;
        plVar11 = plVar7;
      }
      else {
LAB_18000b857:
        if (bVar12 == iVar3 < 0) goto LAB_18000b864;
        plVar8 = (longlong *)plVar7[2];
      }
      plVar7 = plVar8;
    } while (*(char *)((longlong)plVar8 + 0x19) == '\0');
    if (plVar11 == plVar5) goto LAB_18000b8de;
    iVar4 = (int)plVar11[4];
    bVar12 = SBORROW4(iVar4,iVar1);
    iVar3 = iVar4 - iVar1;
    if (iVar4 == iVar1) {
      if (iVar4 == 1) {
        bVar12 = SBORROW4((int)plVar11[5],(int)param_3[1]);
        iVar3 = (int)plVar11[5] - (int)param_3[1];
        goto LAB_18000b88a;
      }
LAB_18000b8bb:
      bVar12 = SBORROW4(iVar1,iVar4);
      iVar3 = iVar1 - iVar4;
      if (iVar1 == iVar4) {
        if (iVar1 != 1) {
          return;
        }
        bVar12 = SBORROW4((int)param_3[1],(int)plVar11[5]);
        iVar3 = (int)param_3[1] - (int)plVar11[5];
      }
      if (bVar12 == iVar3 < 0) {
        return;
      }
    }
    else {
LAB_18000b88a:
      if (bVar12 == iVar3 < 0) goto LAB_18000b8bb;
    }
    local_58 = *param_3;
    iStack_50 = (int)param_3[1];
  }
  else {
LAB_18000b8de:
    local_58 = *param_3;
    iStack_50 = (int)param_3[1];
    uStack_38 = 0;
    if (*(char *)((longlong)local_40 + 0x19) != '\0') {
      goto LAB_18000b94d;
    }
  }
  plVar7 = local_40;
  do {
    local_40 = plVar7;
    iVar1 = (int)local_40[4];
    bVar12 = SBORROW4(iVar1,(int)local_58);
    iVar4 = iVar1 - (int)local_58;
    if (iVar1 == (int)local_58) {
      if (iVar1 == 1) {
        bVar12 = SBORROW4((int)local_40[5],iStack_50);
        iVar4 = (int)local_40[5] - iStack_50;
        goto LAB_18000b924;
      }
LAB_18000b935:
      uStack_38 = 1;
      plVar7 = (longlong *)*local_40;
      plVar10 = local_40;
    }
    else {
LAB_18000b924:
      if (bVar12 == iVar4 < 0) goto LAB_18000b935;
      uStack_38 = 0;
      plVar7 = (longlong *)local_40[2];
    }
  } while (*(char *)((longlong)plVar7 + 0x19) == '\0');
LAB_18000b94d:
  if (*(char *)((longlong)plVar10 + 0x19) == '\0') {
    iVar1 = (int)plVar10[4];
    bVar12 = SBORROW4((int)local_58,iVar1);
    iVar4 = (int)local_58 - iVar1;
    if ((int)local_58 == iVar1) {
      if ((int)local_58 != 1) {
        return;
      }
      bVar12 = SBORROW4(iStack_50,(int)plVar10[5]);
      iVar4 = iStack_50 - (int)plVar10[5];
    }
    if (bVar12 == iVar4 < 0) {
      return;
    }
  }
  if (param_1[4] == 0x492492492492492) {
                    /* WARNING: Subroutine does not return */
    FUN_180008bc0();
  }
  uStack_60 = 0;
  local_68 = plVar6;
  plVar6 = (longlong *)FUN_1800148d8(0x38);
  plVar6[4] = local_58;
  plVar6[5] = CONCAT44(uStack_4c,iStack_50);
  plVar6[6] = (longlong)local_48;
  *plVar6 = (longlong)plVar5;
  plVar6[1] = (longlong)plVar5;
  plVar6[2] = (longlong)plVar5;
  *(undefined2 *)(plVar6 + 3) = 0;
  uStack_60 = CONCAT44(uStack_34,uStack_38);
  local_68 = local_40;
  FUN_180008870(param_1 + 3,(longlong *)&local_68,plVar6);
  return;
}


/* ============================================================
 * FUNC 18000ba00  FUN_18000ba00
 * SIG  undefined FUN_18000ba00(longlong param_1, longlong * param_2, uint param_3)
 * SIZE 0x66
 * ============================================================ */

void FUN_18000ba00(longlong param_1,longlong *param_2,uint param_3)

{
  int iVar1;
  
  if (param_3 != 4) {
    if (param_3 < 3) {
      return;
    }
    if (param_3 == 3) {
      iVar1 = __std_type_info_compare(*param_2 + 8,0x180027db8);
      if (iVar1 != 0) {
        param_1 = 0;
      }
      *param_2 = param_1;
      return;
    }
  }
  *(undefined2 *)(param_2 + 1) = 0;
  *param_2 = (longlong)
             &`public:___cdecl__anon_48C04A40::<lambda_3>::operator()(void)const___ptr64'::__l2::
              <lambda_1>::RTTI_Type_Descriptor;
  return;
}


/* ============================================================
 * FUNC 18000ba70  FUN_18000ba70
 * SIG  undefined FUN_18000ba70(longlong * param_1, longlong * param_2, uint param_3)
 * SIZE 0xdc
 * ============================================================ */

void FUN_18000ba70(longlong *param_1,longlong *param_2,uint param_3)

{
  longlong *plVar1;
  int *piVar2;
  longlong lVar3;
  int iVar4;
  longlong *plVar5;
  
  if (param_3 == 4) {
LAB_18000bac7:
    *(undefined2 *)(param_2 + 1) = 0;
    *param_2 = (longlong)
               &`void___cdecl__anon_48C04A40::AddRegenerationHUB(ArtDoc::Document&___ptr64)'::__l2::
                <lambda_1>::RTTI_Type_Descriptor;
    return;
  }
  if (param_3 < 2) {
    *param_2 = 0;
    param_2[1] = 0;
    if (param_1[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_1[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    *param_2 = *param_1;
    param_2[1] = param_1[1];
    if (param_3 != 1) {
      return;
    }
    plVar5 = (longlong *)param_1[1];
  }
  else {
    if (param_3 != 2) {
      if (param_3 == 3) {
        iVar4 = __std_type_info_compare(*param_2 + 8,0x180027e08);
        if (iVar4 != 0) {
          param_1 = (longlong *)0x0;
        }
        *param_2 = (longlong)param_1;
        return;
      }
      goto LAB_18000bac7;
    }
    plVar5 = (longlong *)param_2[1];
  }
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar5 + 1;
    lVar3 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 18000bb50  FUN_18000bb50
 * SIG  undefined FUN_18000bb50(longlong * param_1, longlong * param_2, uint param_3)
 * SIZE 0x7d
 * ============================================================ */

void FUN_18000bb50(longlong *param_1,longlong *param_2,uint param_3)

{
  int iVar1;
  
  if (param_3 == 4) {
LAB_18000bb66:
    *(undefined2 *)(param_2 + 1) = 0;
    *param_2 = (longlong)
               &`protected:_virtual_void___cdecl_DocumentPlacedArt::PlacedArt::ContentChangedSelf(ArtDoc::Content*___ptr64,ArtDoc::Content*___ptr64)___ptr64'
                ::__l8::<lambda_1>::RTTI_Type_Descriptor;
    return;
  }
  if (param_3 < 2) {
    *param_2 = *param_1;
  }
  else if (param_3 != 2) {
    if (param_3 == 3) {
      iVar1 = __std_type_info_compare(*param_2 + 8,0x180027d38);
      if (iVar1 != 0) {
        param_1 = (longlong *)0x0;
      }
      *param_2 = (longlong)param_1;
      return;
    }
    goto LAB_18000bb66;
  }
  return;
}


/* ============================================================
 * FUNC 18000bbd0  FUN_18000bbd0
 * SIG  undefined FUN_18000bbd0(ulonglong * param_1, ulonglong * param_2)
 * SIZE 0x9e
 * ============================================================ */

void FUN_18000bbd0(ulonglong *param_1,ulonglong *param_2)

{
  ulonglong uVar1;
  
  if (param_2 != param_1) {
    uVar1 = *param_2;
    if (uVar1 == 0) {
      uVar1 = *param_1;
      if (uVar1 != 0) {
        if ((uVar1 & 1) == 0) {
          if (*(code **)(uVar1 & 0xfffffffffffffffe) != (code *)0x0) {
            (**(code **)(uVar1 & 0xfffffffffffffffe))(param_1 + 1,param_1 + 1,2);
          }
        }
        *param_1 = 0;
      }
    }
    else {
      *param_1 = uVar1;
      if ((uVar1 & 1) == 0) {
        (**(code **)(uVar1 & 0xfffffffffffffffe))(param_2 + 1,param_1 + 1,1);
        *param_2 = 0;
      }
      else {
        uVar1 = param_2[2];
        param_1[1] = param_2[1];
        param_1[2] = uVar1;
        uVar1 = param_2[4];
        param_1[3] = param_2[3];
        param_1[4] = uVar1;
        *param_2 = 0;
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 18000bc70  FUN_18000bc70
 * SIG  undefined FUN_18000bc70(undefined8 * param_1, undefined8 * param_2, char param_3, longlong * param_4, uint param_5)
 * SIZE 0x310
 * ============================================================ */

void FUN_18000bc70(undefined8 *param_1,undefined8 *param_2,char param_3,longlong *param_4,
                  uint param_5)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *plVar7;
  longlong lVar8;
  int iVar9;
  undefined8 uVar10;
  longlong *plVar11;
  longlong *plVar12;
  longlong lVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong *plVar16;
  longlong *plVar17;
  uint *puVar18;
  longlong *_Memory;
  uint uVar19;
  bool bVar20;
  longlong *local_68;
  undefined8 uStack_60;
  longlong *local_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  
  plVar16 = (longlong *)*param_4;
  uVar19 = 0;
  _Memory = plVar16;
  if (plVar16 != (longlong *)**(longlong **)*param_1) {
    while ((param_5 == 0 || (plVar16 = _Memory, uVar19 < param_5))) {
      if (param_3 != '\0') {
        plVar16 = (longlong *)_Memory[2];
        plVar5 = (longlong *)plVar16[4];
        if ((plVar5 != (longlong *)0x0) && (puVar18 = (uint *)*plVar5, puVar18 != (uint *)plVar5[1])
           ) {
          do {
            uVar10 = FUN_1800024c0(puVar18);
            if ((char)uVar10 != '\0') {
              FUN_1800035e0(plVar16,param_2);
              break;
            }
            puVar18 = puVar18 + 6;
          } while (puVar18 != (uint *)plVar5[1]);
        }
      }
      lVar6 = _Memory[2];
      if (*(char *)(lVar6 + 0x18) == '\0') {
        plVar5 = *(longlong **)*param_1;
        plVar16 = plVar5 + 3;
        plVar7 = (longlong *)*plVar16;
        plVar14 = (longlong *)plVar7[1];
        cVar2 = *(char *)((longlong)plVar14 + 0x19);
        plVar15 = plVar7;
        if (cVar2 == '\0') {
          iVar3 = *(int *)(lVar6 + 0x40);
          plVar11 = plVar14;
          do {
            iVar4 = (int)plVar11[4];
            bVar20 = SBORROW4(iVar4,iVar3);
            iVar9 = iVar4 - iVar3;
            if (iVar4 == iVar3) {
              if (iVar4 == 1) {
                bVar20 = SBORROW4((int)plVar11[5],*(int *)(lVar6 + 0x48));
                iVar9 = (int)plVar11[5] - *(int *)(lVar6 + 0x48);
                goto LAB_18000bd53;
              }
LAB_18000bd60:
              plVar12 = (longlong *)*plVar11;
              plVar15 = plVar11;
            }
            else {
LAB_18000bd53:
              if (bVar20 == iVar9 < 0) goto LAB_18000bd60;
              plVar12 = (longlong *)plVar11[2];
            }
            plVar11 = plVar12;
          } while (*(char *)((longlong)plVar12 + 0x19) == '\0');
        }
        if ((longlong *)plVar15[6] == _Memory) {
          lVar8 = *_Memory;
          if (cVar2 == '\0') {
            iVar3 = *(int *)(lVar6 + 0x40);
            plVar11 = plVar14;
            plVar12 = plVar7;
            do {
              iVar4 = (int)plVar11[4];
              bVar20 = SBORROW4(iVar3,iVar4);
              iVar9 = iVar3 - iVar4;
              if (iVar3 == iVar4) {
                if (iVar3 == 1) {
                  bVar20 = SBORROW4(*(int *)(lVar6 + 0x48),(int)plVar11[5]);
                  iVar9 = *(int *)(lVar6 + 0x48) - (int)plVar11[5];
                  goto LAB_18000bd9a;
                }
LAB_18000bda9:
                plVar17 = (longlong *)plVar11[2];
              }
              else {
LAB_18000bd9a:
                if (bVar20 == iVar9 < 0) goto LAB_18000bda9;
                plVar17 = (longlong *)*plVar11;
                plVar12 = plVar11;
              }
              plVar11 = plVar17;
            } while (*(char *)((longlong)plVar17 + 0x19) == '\0');
            if (plVar12 == plVar7) goto LAB_18000bdbe;
            lVar13 = plVar12[6];
          }
          else {
LAB_18000bdbe:
            lVar13 = *plVar5;
          }
          if (lVar8 == lVar13) {
            plVar16 = FUN_1800084b0(plVar16,plVar15);
            free(plVar16);
          }
          else {
            uStack_50 = 0;
            plVar15 = plVar7;
            local_58 = plVar14;
            if (cVar2 == '\0') {
              iVar3 = *(int *)(lVar6 + 0x40);
              do {
                local_58 = plVar14;
                iVar4 = (int)local_58[4];
                bVar20 = SBORROW4(iVar4,iVar3);
                iVar9 = iVar4 - iVar3;
                if (iVar4 == iVar3) {
                  if (iVar4 == 1) {
                    bVar20 = SBORROW4((int)local_58[5],*(int *)(lVar6 + 0x48));
                    iVar9 = (int)local_58[5] - *(int *)(lVar6 + 0x48);
                    goto LAB_18000bdf9;
                  }
LAB_18000be0b:
                  uStack_50 = 1;
                  plVar14 = (longlong *)*local_58;
                  plVar15 = local_58;
                }
                else {
LAB_18000bdf9:
                  if (bVar20 == iVar9 < 0) goto LAB_18000be0b;
                  uStack_50 = 0;
                  plVar14 = (longlong *)local_58[2];
                }
              } while (*(char *)((longlong)plVar14 + 0x19) == '\0');
            }
            if (*(char *)((longlong)plVar15 + 0x19) == '\0') {
              iVar4 = *(int *)(lVar6 + 0x40);
              iVar3 = (int)plVar15[4];
              bVar20 = SBORROW4(iVar4,iVar3);
              iVar9 = iVar4 - iVar3;
              if (iVar4 == iVar3) {
                if (iVar4 == 1) {
                  bVar20 = SBORROW4(*(int *)(lVar6 + 0x48),(int)plVar15[5]);
                  iVar9 = *(int *)(lVar6 + 0x48) - (int)plVar15[5];
                  goto LAB_18000be3e;
                }
              }
              else {
LAB_18000be3e:
                if (bVar20 != iVar9 < 0) goto LAB_18000be45;
              }
            }
            else {
LAB_18000be45:
              if (plVar5[4] == 0x492492492492492) {
                    /* WARNING: Subroutine does not return */
                FUN_180008bc0();
              }
              plVar14 = (longlong *)FUN_1800148d8(0x38);
              plVar14[4] = *(longlong *)(lVar6 + 0x40);
              *(undefined4 *)(plVar14 + 5) = *(undefined4 *)(lVar6 + 0x48);
              plVar14[6] = 0;
              *plVar14 = (longlong)plVar7;
              plVar14[1] = (longlong)plVar7;
              plVar14[2] = (longlong)plVar7;
              *(undefined2 *)(plVar14 + 3) = 0;
              uStack_60 = CONCAT44(uStack_4c,uStack_50);
              local_68 = local_58;
              plVar15 = FUN_180008870(plVar16,(longlong *)&local_68,plVar14);
            }
            plVar15[6] = lVar8;
          }
        }
        plVar16 = (longlong *)*_Memory;
        *(longlong **)_Memory[1] = plVar16;
        *(longlong *)(*_Memory + 8) = _Memory[1];
        plVar5[1] = plVar5[1] + -1;
        plVar5 = (longlong *)_Memory[3];
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar7 = plVar5 + 1;
          lVar6 = *plVar7;
          *(int *)plVar7 = (int)*plVar7 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
            LOCK();
            piVar1 = (int *)((longlong)plVar5 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar5 + 0x10))(plVar5);
            }
          }
        }
        free(_Memory);
      }
      else {
        plVar16 = (longlong *)*_Memory;
      }
      uVar19 = uVar19 + 1;
      if (plVar16 == (longlong *)**(undefined8 **)*param_1) break;
      _Memory = plVar16;
    }
  }
  param_1[2] = plVar16;
  return;
}


/* ============================================================
 * FUNC 18000bf90  FUN_18000bf90
 * SIG  longlong * FUN_18000bf90(longlong * param_1, longlong * param_2, undefined8 * param_3, longlong * param_4, int param_5)
 * SIZE 0x1d3
 * ============================================================ */

longlong *
FUN_18000bf90(longlong *param_1,longlong *param_2,undefined8 *param_3,longlong *param_4,int param_5)

{
  undefined8 *puVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined1 *puVar5;
  longlong **pplVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *local_res8;
  longlong *local_res10;
  undefined4 local_60;
  undefined1 local_5c;
  undefined7 uStack_5b;
  undefined8 *local_50;
  longlong *local_48;
  undefined8 local_40;
  longlong *local_38 [2];
  
  local_res10 = param_2;
  FUN_18000c350(param_1,param_3,param_3,param_4);
  local_40 = 0;
  FUN_180001760(local_38,0);
  FUN_18000c880();
  if (local_38[0] == (longlong *)0x0) {
    puVar5 = (undefined1 *)0x0;
  }
  else {
    puVar5 = (undefined1 *)(**(code **)(*local_38[0] + 0x28))();
  }
  puVar1 = (undefined8 *)(puVar5 + 8);
  FUN_180003aa0(puVar1,param_4,param_1 + 3);
  *puVar5 = 1;
  FUN_18000c880();
  local_48 = local_38[0];
  local_50 = puVar1;
  if (local_38[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_38[0] + 1) = (int)local_38[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar8 = local_38[0] + 1;
    lVar4 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_38[0] + 8))(local_38[0]);
      LOCK();
      piVar2 = (int *)((longlong)local_38[0] + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_38[0] + 0x10))(local_38[0]);
      }
    }
  }
  plVar7 = local_48;
  local_5c = 0;
  plVar8 = (longlong *)(*(longlong **)*param_1)[3];
  if (param_5 == 0) {
    local_60 = 2;
    pplVar6 = &local_res10;
    local_res10 = plVar8;
  }
  else {
    local_60 = 0;
    local_res8 = (longlong *)*plVar8;
    pplVar6 = &local_res8;
  }
  FUN_18000b730(*(longlong **)*param_1,(longlong *)pplVar6,(longlong *)&local_60,
                (longlong *)&local_50);
  *(undefined4 *)(puVar5 + 0x48) = local_60;
  *(ulonglong *)(puVar5 + 0x4c) = CONCAT71(uStack_5b,local_5c);
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)plVar7 + 0xc) = *(int *)((longlong)plVar7 + 0xc) + 1;
    UNLOCK();
    plVar7 = local_48;
  }
  *param_2 = (longlong)puVar1;
  param_2[1] = (longlong)plVar7;
  plVar8 = (longlong *)0x0;
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)plVar7 + 0xc) = *(int *)((longlong)plVar7 + 0xc) + 1;
    UNLOCK();
    plVar8 = local_48;
    if (local_48 != (longlong *)0x0) {
      LOCK();
      piVar2 = (int *)((longlong)local_48 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_48 + 0x10))(local_48);
      }
    }
  }
  plVar7 = local_48;
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    plVar8 = plVar8 + 1;
    lVar4 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_48 + 8))(local_48);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_48 + 0x10))();
      }
    }
  }
  return param_2;
}


/* ============================================================
 * FUNC 18000c170  FUN_18000c170
 * SIG  longlong * FUN_18000c170(longlong * param_1, longlong * param_2, undefined8 * param_3, longlong * param_4, int param_5)
 * SIZE 0x1d3
 * ============================================================ */

longlong *
FUN_18000c170(longlong *param_1,longlong *param_2,undefined8 *param_3,longlong *param_4,int param_5)

{
  undefined8 *puVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined1 *puVar5;
  longlong **pplVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *local_res8;
  longlong *local_res10;
  undefined4 local_60;
  undefined1 local_5c;
  undefined7 uStack_5b;
  undefined8 *local_50;
  longlong *local_48;
  undefined8 local_40;
  longlong *local_38 [2];
  
  local_res10 = param_2;
  FUN_18000c4a0(param_1,param_3,param_3,param_4);
  local_40 = 0;
  FUN_180001820(local_38,0);
  FUN_18000c880();
  if (local_38[0] == (longlong *)0x0) {
    puVar5 = (undefined1 *)0x0;
  }
  else {
    puVar5 = (undefined1 *)(**(code **)(*local_38[0] + 0x28))();
  }
  puVar1 = (undefined8 *)(puVar5 + 8);
  FUN_180003d40(puVar1,param_4,param_1 + 3);
  *puVar5 = 1;
  FUN_18000c880();
  local_48 = local_38[0];
  local_50 = puVar1;
  if (local_38[0] != (longlong *)0x0) {
    LOCK();
    *(int *)(local_38[0] + 1) = (int)local_38[0][1] + 1;
    UNLOCK();
    LOCK();
    plVar8 = local_38[0] + 1;
    lVar4 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_38[0] + 8))(local_38[0]);
      LOCK();
      piVar2 = (int *)((longlong)local_38[0] + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_38[0] + 0x10))(local_38[0]);
      }
    }
  }
  plVar7 = local_48;
  local_5c = 0;
  plVar8 = (longlong *)(*(longlong **)*param_1)[3];
  if (param_5 == 0) {
    local_60 = 2;
    pplVar6 = &local_res10;
    local_res10 = plVar8;
  }
  else {
    local_60 = 0;
    local_res8 = (longlong *)*plVar8;
    pplVar6 = &local_res8;
  }
  FUN_18000b730(*(longlong **)*param_1,(longlong *)pplVar6,(longlong *)&local_60,
                (longlong *)&local_50);
  *(undefined4 *)(puVar5 + 0x48) = local_60;
  *(ulonglong *)(puVar5 + 0x4c) = CONCAT71(uStack_5b,local_5c);
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)plVar7 + 0xc) = *(int *)((longlong)plVar7 + 0xc) + 1;
    UNLOCK();
    plVar7 = local_48;
  }
  *param_2 = (longlong)puVar1;
  param_2[1] = (longlong)plVar7;
  plVar8 = (longlong *)0x0;
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    *(int *)((longlong)plVar7 + 0xc) = *(int *)((longlong)plVar7 + 0xc) + 1;
    UNLOCK();
    plVar8 = local_48;
    if (local_48 != (longlong *)0x0) {
      LOCK();
      piVar2 = (int *)((longlong)local_48 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_48 + 0x10))(local_48);
      }
    }
  }
  plVar7 = local_48;
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    plVar8 = plVar8 + 1;
    lVar4 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_48 + 8))(local_48);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_48 + 0x10))();
      }
    }
  }
  return param_2;
}


/* ============================================================
 * FUNC 18000c350  FUN_18000c350
 * SIG  undefined FUN_18000c350(longlong * param_1, undefined8 * param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x144
 * ============================================================ */

void FUN_18000c350(longlong *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong local_res8;
  longlong local_18;
  longlong *local_10;
  
  if (param_1[1] == 0) {
    puVar7 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar7;
  }
  else {
    puVar7 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar7;
    if (*(int *)(param_1[1] + 8) == 1) {
      local_res8 = param_1[2];
      if ((longlong *)local_res8 == (longlong *)*plVar6) {
        local_res8 = *(longlong *)*plVar6;
      }
      FUN_18000bc70(param_1,param_2,'\x01',&local_res8,2);
      return;
    }
  }
  plVar6 = FUN_180002ff0(&local_18,(longlong)puVar7,plVar6,param_4);
  lVar4 = *plVar6;
  lVar5 = plVar6[1];
  plVar6[1] = 0;
  *plVar6 = 0;
  plVar6 = (longlong *)param_1[1];
  *param_1 = lVar4;
  param_1[1] = lVar5;
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar6 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*plVar6 + 8))(plVar6);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 0x10))(plVar6);
      }
    }
  }
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_10 + 1;
    lVar4 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_10 + 8))(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 0x10))(local_10);
      }
    }
  }
  local_res8 = *(longlong *)**(undefined8 **)*param_1;
  FUN_18000bc70(param_1,param_2,'\x01',&local_res8,0);
  return;
}


/* ============================================================
 * FUNC 18000c4a0  FUN_18000c4a0
 * SIG  undefined FUN_18000c4a0(longlong * param_1, undefined8 * param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x144
 * ============================================================ */

void FUN_18000c4a0(longlong *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong local_res8;
  longlong local_18;
  longlong *local_10;
  
  if (param_1[1] == 0) {
    puVar7 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar7;
  }
  else {
    puVar7 = (undefined8 *)*param_1;
    plVar6 = (longlong *)*puVar7;
    if (*(int *)(param_1[1] + 8) == 1) {
      local_res8 = param_1[2];
      if ((longlong *)local_res8 == (longlong *)*plVar6) {
        local_res8 = *(longlong *)*plVar6;
      }
      FUN_18000bc70(param_1,param_2,'\x01',&local_res8,2);
      return;
    }
  }
  plVar6 = FUN_180003450(&local_18,(longlong)puVar7,plVar6,param_4);
  lVar4 = *plVar6;
  lVar5 = plVar6[1];
  plVar6[1] = 0;
  *plVar6 = 0;
  plVar6 = (longlong *)param_1[1];
  *param_1 = lVar4;
  param_1[1] = lVar5;
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar6 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*plVar6 + 8))(plVar6);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 0x10))(plVar6);
      }
    }
  }
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_10 + 1;
    lVar4 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*local_10 + 8))(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 0x10))(local_10);
      }
    }
  }
  local_res8 = *(longlong *)**(undefined8 **)*param_1;
  FUN_18000bc70(param_1,param_2,'\x01',&local_res8,0);
  return;
}


/* ============================================================
 * FUNC 18000c5f0  FUN_18000c5f0
 * SIG  undefined FUN_18000c5f0(undefined8 * param_1, undefined8 * param_2)
 * SIZE 0x18f
 * ============================================================ */

void FUN_18000c5f0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  longlong lVar3;
  size_t sVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  
  uVar2 = param_1[0x14];
  puVar1 = param_1 + 0x16;
  uVar9 = *puVar1;
  if (uVar9 == uVar2) {
    uVar9 = uVar9 + 1;
    if (uVar2 < uVar9) {
      uVar7 = uVar2 * 4;
      if (uVar2 * 4 < uVar9) {
        uVar7 = uVar9;
      }
      if (uVar7 < 0xb) {
        puVar8 = param_1;
      }
      else {
        if (0xfffffffffffffff < uVar7) {
LAB_18000c77b:
                    /* WARNING: Subroutine does not return */
          FUN_180008ba0();
        }
        sVar4 = uVar7 * 0x10;
        if (sVar4 < 0x1000) {
          if (sVar4 == 0) {
            puVar8 = (undefined8 *)0x0;
          }
          else {
            puVar8 = (undefined8 *)FUN_1800148d8(sVar4);
          }
        }
        else {
          if (sVar4 + 0x27 <= sVar4) goto LAB_18000c77b;
          lVar3 = FUN_1800148d8(sVar4 + 0x27);
          if (lVar3 == 0) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          puVar8 = (undefined8 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
          puVar8[-1] = lVar3;
        }
      }
      puVar5 = (undefined8 *)param_1[0x15];
      puVar10 = puVar5 + *puVar1 * 2;
      puVar6 = puVar8;
      for (; puVar5 != puVar10; puVar5 = puVar5 + 2) {
        *puVar6 = *puVar5;
        lVar3 = puVar5[1];
        puVar6[1] = lVar3;
        if (lVar3 != 0) {
          LOCK();
          *(int *)(lVar3 + 8) = *(int *)(lVar3 + 8) + 1;
          UNLOCK();
        }
        puVar6 = puVar6 + 2;
      }
      FUN_180008d60((longlong)param_1);
      param_1[0x15] = puVar8;
      param_1[0x14] = uVar7;
    }
    puVar8 = (undefined8 *)(*puVar1 * 0x10 + param_1[0x15]);
    *puVar8 = *param_2;
    lVar3 = param_2[1];
    puVar8[1] = lVar3;
    if (lVar3 != 0) {
      LOCK();
      *(int *)(lVar3 + 8) = *(int *)(lVar3 + 8) + 1;
      UNLOCK();
    }
    param_1[0x16] = param_1[0x16] + 1;
  }
  else {
    puVar8 = (undefined8 *)(uVar9 * 0x10 + param_1[0x15]);
    *puVar8 = *param_2;
    lVar3 = param_2[1];
    puVar8[1] = lVar3;
    if (lVar3 != 0) {
      LOCK();
      *(int *)(lVar3 + 8) = *(int *)(lVar3 + 8) + 1;
      UNLOCK();
    }
    *puVar1 = *puVar1 + 1;
  }
  return;
}


/* ============================================================
 * FUNC 18000c790  FUN_18000c790
 * SIG  undefined8 * FUN_18000c790(longlong param_1, undefined8 * param_2)
 * SIZE 0x8b
 * ============================================================ */

undefined8 * FUN_18000c790(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  
  *param_2 = *(undefined8 *)(param_1 + 0x20);
  lVar4 = *(longlong *)(param_1 + 0x28);
  param_2[1] = lVar4;
  if (lVar4 != 0) {
    LOCK();
    *(int *)(lVar4 + 8) = *(int *)(lVar4 + 8) + 1;
    UNLOCK();
  }
  plVar5 = *(longlong **)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  if (plVar5 == (longlong *)0x0) {
    return param_2;
  }
  LOCK();
  plVar1 = plVar5 + 1;
  lVar4 = *plVar1;
  *(int *)plVar1 = (int)*plVar1 + -1;
  UNLOCK();
  if ((int)lVar4 == 1) {
    (**(code **)(*plVar5 + 8))(plVar5);
    LOCK();
    piVar2 = (int *)((longlong)plVar5 + 0xc);
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (**(code **)(*plVar5 + 0x10))(plVar5);
    }
  }
  return param_2;
}


/* ============================================================
 * FUNC 18000c820  FUN_18000c820
 * SIG  undefined FUN_18000c820(longlong param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_18000c820(longlong param_1)

{
  undefined8 local_58 [11];
  
  FUN_180004b90(local_58,param_1);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_18001fb48);
}


/* ============================================================
 * FUNC 18000c850  FUN_18000c850
 * SIG  undefined FUN_18000c850(longlong param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_18000c850(longlong param_1)

{
  undefined8 local_58 [11];
  
  FUN_180004cc0(local_58,param_1);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_18001fc18);
}


/* ============================================================
 * FUNC 18000c880  FUN_18000c880
 * SIG  undefined FUN_18000c880(void)
 * SIZE 0x15
 * ============================================================ */

void FUN_18000c880(void)

{
  return;
}


/* ============================================================
 * FUNC 18000c8a0  FUN_18000c8a0
 * SIG  undefined FUN_18000c8a0(undefined8 param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_18000c8a0(undefined8 param_1)

{
  undefined8 local_28 [5];
  
  FUN_1800054b0(local_28,param_1);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_28,(ThrowInfo *)&DAT_18001fa40);
}


/* ============================================================
 * FUNC 18000c8d0  FUN_18000c8d0
 * SIG  TypeDescriptor * FUN_18000c8d0(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000c8d0(void)

{
  return &std::shared_ptr<_anon_48C04A40::RegenerationHUB>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000c8e0  FUN_18000c8e0
 * SIG  undefined FUN_18000c8e0(longlong param_1)
 * SIZE 0xb
 * ============================================================ */

void FUN_18000c8e0(longlong param_1)

{
                    /* WARNING: Could not recover jumptable at 0x00018000c8e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection(*(LPCRITICAL_SECTION *)(param_1 + 0x30));
  return;
}


/* ============================================================
 * FUNC 18000c8f0  FUN_18000c8f0
 * SIG  char * FUN_18000c8f0(void)
 * SIZE 0x8
 * ============================================================ */

char * FUN_18000c8f0(void)

{
  return "boost::bad_any_cast: failed conversion using boost::any_cast";
}


/* ============================================================
 * FUNC 18000c900  FUN_18000c900
 * SIG  char * FUN_18000c900(longlong param_1)
 * SIZE 0x13
 * ============================================================ */

char * FUN_18000c900(longlong param_1)

{
  char *pcVar1;
  
  pcVar1 = "unknown boost::container exception";
  if (*(char **)(param_1 + 0x18) != (char *)0x0) {
    pcVar1 = *(char **)(param_1 + 0x18);
  }
  return pcVar1;
}


/* ============================================================
 * FUNC 18000c920  FUN_18000c920
 * SIG  char * FUN_18000c920(longlong param_1)
 * SIZE 0x13
 * ============================================================ */

char * FUN_18000c920(longlong param_1)

{
  char *pcVar1;
  
  pcVar1 = "Unknown exception";
  if (*(char **)(param_1 + 8) != (char *)0x0) {
    pcVar1 = *(char **)(param_1 + 8);
  }
  return pcVar1;
}


/* ============================================================
 * FUNC 18000c940  FUN_18000c940
 * SIG  undefined8 * FUN_18000c940(undefined8 * param_1, undefined8 * param_2)
 * SIZE 0x12d
 * ============================================================ */

undefined8 * FUN_18000c940(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  void *_Dst;
  ulonglong uVar4;
  size_t sVar5;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = param_2[2];
  if (7 < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (0x7ffffffffffffffe < uVar1) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 7;
  if (uVar1 < 8) {
    param_1[2] = uVar1;
    uVar2 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar2;
    return param_1;
  }
  uVar4 = uVar1 | 7;
  if (uVar4 < 0x7fffffffffffffff) {
    if (uVar4 < 10) {
      uVar4 = 10;
    }
    if (0x7fffffffffffffff < uVar4 + 1) goto LAB_18000ca6a;
    sVar5 = (uVar4 + 1) * 2;
    if (sVar5 < 0x1000) {
      if (sVar5 != 0) {
        _Dst = (void *)FUN_1800148d8(sVar5);
      }
      goto LAB_18000ca2e;
    }
  }
  else {
    sVar5 = 0xfffffffffffffffe;
    uVar4 = 0x7ffffffffffffffe;
  }
  if (sVar5 < sVar5 + 0x27) {
    lVar3 = FUN_1800148d8(sVar5 + 0x27);
    if (lVar3 == 0) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    _Dst = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar3;
LAB_18000ca2e:
    *param_1 = _Dst;
    param_1[2] = uVar1;
    param_1[3] = uVar4;
    memcpy(_Dst,param_2,uVar1 * 2 + 2);
    return param_1;
  }
LAB_18000ca6a:
                    /* WARNING: Subroutine does not return */
  FUN_180008ba0();
}


/* ============================================================
 * FUNC 18000ca70  FUN_18000ca70
 * SIG  undefined FUN_18000ca70(undefined8 * param_1)
 * SIZE 0x2e
 * ============================================================ */

void FUN_18000ca70(undefined8 *param_1)

{
  PlacedArt *this;
  
  this = (PlacedArt *)*param_1;
  if (this == (PlacedArt *)0x0) {
    return;
  }
  DocumentPlacedArt::PlacedArt::~PlacedArt(this);
  free(this);
  return;
}


/* ============================================================
 * FUNC 18000caa8  FUN_18000caa8
 * SIG  undefined FUN_18000caa8(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_18000caa8(longlong param_1,uint param_2)

{
  FUN_18000cac0((Group *)(param_1 + -0x20),param_2);
  return;
}


/* ============================================================
 * FUNC 18000cac0  FUN_18000cac0
 * SIG  Group * FUN_18000cac0(Group * param_1, uint param_2)
 * SIZE 0x35
 * ============================================================ */

Group * FUN_18000cac0(Group *param_1,uint param_2)

{
  ArtDoc::Group::~Group(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000cb00  FUN_18000cb00
 * SIG  MarkReader * FUN_18000cb00(MarkReader * param_1, uint param_2)
 * SIZE 0x35
 * ============================================================ */

MarkReader * FUN_18000cb00(MarkReader *param_1,uint param_2)

{
  ArtDoc::MarkReader::~MarkReader(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000cb40  FUN_18000cb40
 * SIG  PieceInfoWriter * FUN_18000cb40(PieceInfoWriter * param_1, uint param_2)
 * SIZE 0x41
 * ============================================================ */

PieceInfoWriter * FUN_18000cb40(PieceInfoWriter *param_1,uint param_2)

{
  FUN_18000d160((longlong *)(param_1 + 0x10));
  ArtDoc::PieceInfoWriter::~PieceInfoWriter(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000cb90  FUN_18000cb90
 * SIG  bool FUN_18000cb90(undefined8 param_1)
 * SIZE 0x2c
 * ============================================================ */

bool FUN_18000cb90(undefined8 param_1)

{
  longlong lVar1;
  
  lVar1 = __RTDynamicCast(param_1,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                          &DocumentPlacedArt::PlacedArt::RTTI_Type_Descriptor,0);
  return lVar1 != 0;
}


/* ============================================================
 * FUNC 18000cbc0  FUN_18000cbc0
 * SIG  undefined8 * FUN_18000cbc0(undefined8 * param_1, GAObject * param_2)
 * SIZE 0x61
 * ============================================================ */

undefined8 * FUN_18000cbc0(undefined8 *param_1,GAObject *param_2)

{
  MarkReader *this;
  
  this = (MarkReader *)FUN_1800148d8(0x28);
  if (this == (MarkReader *)0x0) {
    this = (MarkReader *)0x0;
  }
  else {
    ArtDoc::MarkReader::MarkReader(this,param_2);
    *(undefined ***)this = _anon_2E5FBCBA::PlacedArtReader::vftable;
  }
  *param_1 = this;
  return param_1;
}


/* ============================================================
 * FUNC 18000cc30  FUN_18000cc30
 * SIG  undefined8 * FUN_18000cc30(undefined8 * param_1, undefined8 param_2, longlong * param_3)
 * SIZE 0x88
 * ============================================================ */

undefined8 * FUN_18000cc30(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  PieceInfoWriter *this;
  undefined8 *puVar1;
  
  this = (PieceInfoWriter *)FUN_1800148d8(0x30);
  if (this == (PieceInfoWriter *)0x0) {
    this = (PieceInfoWriter *)0x0;
  }
  else {
    ArtDoc::PieceInfoWriter::PieceInfoWriter(this);
    *(undefined ***)this = _anon_2E5FBCBA::PlacedArtWriter::vftable;
    *(undefined8 *)(this + 8) = param_2;
    puVar1 = (undefined8 *)(**(code **)(*param_3 + 8))(param_3);
    FUN_18000c940((undefined8 *)(this + 0x10),puVar1);
  }
  *param_1 = this;
  return param_1;
}


/* ============================================================
 * FUNC 18000ccc0  FUN_18000ccc0
 * SIG  undefined8 * FUN_18000ccc0(MarkReader * param_1, undefined8 * param_2)
 * SIZE 0x145
 * ============================================================ */

undefined8 * FUN_18000ccc0(MarkReader *param_1,undefined8 *param_2)

{
  bool bVar1;
  GADict *pGVar2;
  GAName *this;
  undefined8 uVar3;
  PageBox local_res18 [2];
  PlacedArt *local_res20;
  GName local_30 [8];
  GADict local_28 [8];
  char *local_20;
  
  uVar3 = 0;
  pGVar2 = (GADict *)ArtDoc::MarkReader::GetProperties(param_1);
  pGVar2 = (GADict *)GADict::GetDict(pGVar2,local_30);
  this = (GAName *)GADict::GetName(pGVar2,(GName *)&local_res20);
  bVar1 = GAName::operator==(this,"MediaBox");
  if (bVar1) {
    local_res18[0] = 0;
  }
  else {
    bVar1 = GAName::operator==(this,"TrimBox");
    if (bVar1) {
      local_res18[0] = 3;
    }
    else {
      bVar1 = GAName::operator==(this,"CropBox");
      if (bVar1) {
        local_res18[0] = 1;
      }
      else {
        bVar1 = GAName::operator==(this,"BleedBox");
        if (bVar1) {
          local_res18[0] = 2;
        }
        else {
          bVar1 = GAName::operator==(this,"ArtBox");
          if (!bVar1) {
            local_20 = "Unrecognized page box";
                    /* WARNING: Subroutine does not return */
            _CxxThrowException(&local_20,(ThrowInfo *)&DAT_18001fcc0);
          }
          local_res18[0] = 4;
        }
      }
    }
  }
  GAName::~GAName((GAName *)&local_res20);
  GADict::~GADict((GADict *)local_30);
  GADict::~GADict(local_28);
  local_res20 = (PlacedArt *)FUN_1800148d8(0x388);
  if (local_res20 != (PlacedArt *)0x0) {
    uVar3 = DocumentPlacedArt::PlacedArt::PlacedArt(local_res20,local_res18);
  }
  *param_2 = uVar3;
  return param_2;
}


/* ============================================================
 * FUNC 18000ce10  FUN_18000ce10
 * SIG  undefined8 * FUN_18000ce10(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_18000ce10(undefined8 param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = _UNK_1800188f0;
  *param_2 = PTR_s_Esko_PlacedArt_1800188e8;
  param_2[1] = uVar1;
  return param_2;
}


/* ============================================================
 * FUNC 18000ce20  FUN_18000ce20
 * SIG  undefined FUN_18000ce20(void)
 * SIZE 0x9a
 * ============================================================ */

void FUN_18000ce20(void)

{
  undefined **local_88;
  code *local_80;
  undefined ***local_50;
  undefined **local_48;
  code *local_40;
  undefined ***local_10;
  
  local_88 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
             ::vftable;
  local_80 = FUN_18000cbc0;
  local_50 = &local_88;
  ArtDoc::RegisterPieceInfoReader(&PTR_s_Esko_PlacedArt_1800188e8,&local_88);
  local_88 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<_anon_2E5FBCBA::PlacedArtWriter_const_,std::default_delete<_anon_2E5FBCBA::PlacedArtWriter_const_>_>_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64),std::unique_ptr<ArtDoc::PieceInfoWriter_const_,std::default_delete<ArtDoc::PieceInfoWriter_const_>_>,ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64>
             ::vftable;
  local_80 = FUN_18000cc30;
  local_50 = &local_88;
  local_48 = std::
             _Func_impl_no_alloc<bool_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64),bool,ArtDoc::ContentObject_const&___ptr64>
             ::vftable;
  local_40 = FUN_18000cb90;
  local_10 = &local_48;
  ArtDoc::RegisterPieceInfoWriter(&local_48,&local_88);
  return;
}


/* ============================================================
 * FUNC 18000cec0  FUN_18000cec0
 * SIG  undefined FUN_18000cec0(longlong param_1, GAObject * param_2)
 * SIZE 0x17f
 * ============================================================ */

void FUN_18000cec0(longlong param_1,GAObject *param_2)

{
  GAPersistenceType GVar1;
  PageBox PVar2;
  GADict *pGVar3;
  PlacedArt *this;
  GAObject *pGVar4;
  char *pcVar5;
  GADoc local_res8 [8];
  GADict local_res18 [8];
  GAName local_res20 [8];
  GBuffer local_18 [16];
  
  GAObject::GetDoc(param_2);
  GVar1 = GAObject::GetPersistenceType(param_2);
  pGVar3 = (GADict *)GADict::GADict(local_res18,local_res8,GVar1);
  GADict::operator=((GADict *)param_2,pGVar3);
  GADict::~GADict(local_res18);
  GADoc::DelayedUpdateLastModified(local_res8,(GADict *)param_2,(GName *)&DAT_18002b7e0);
  this = (PlacedArt *)
         __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,&ArtDoc::ContentObject::RTTI_Type_Descriptor
                         ,&DocumentPlacedArt::PlacedArt::RTTI_Type_Descriptor,0);
  if (this == (PlacedArt *)0x0) goto LAB_18000d029;
  GADict::GADict(local_res18,local_res8,0);
  GADict::Put((GADict *)param_2,(GName *)&DAT_18002b7e8,(GAObject *)local_res18);
  PVar2 = DocumentPlacedArt::PlacedArt::GetClippingPageBox(this);
  if (PVar2 == 0) {
LAB_18000cfc3:
    pcVar5 = "MediaBox";
  }
  else if (PVar2 == 1) {
    pcVar5 = "CropBox";
  }
  else if (PVar2 == 2) {
    pcVar5 = "BleedBox";
  }
  else if (PVar2 == 3) {
    pcVar5 = "TrimBox";
  }
  else {
    if (PVar2 != 4) goto LAB_18000cfc3;
    pcVar5 = "ArtBox";
  }
  GBuffer::GBuffer(local_18,pcVar5);
  pGVar4 = (GAObject *)GAName::GAName(local_res20,local_res8,local_18,0);
  GADict::Put(local_res18,(GName *)&DAT_18002b7f0,pGVar4);
  GAName::~GAName(local_res20);
  GBuffer::~GBuffer(local_18);
  GADict::~GADict(local_res18);
LAB_18000d029:
  GADoc::~GADoc(local_res8);
  return;
}


/* ============================================================
 * FUNC 18000d040  FUN_18000d040
 * SIG  undefined8 * FUN_18000d040(longlong param_1, undefined8 * param_2)
 * SIZE 0x16
 * ============================================================ */

undefined8 * FUN_18000d040(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<_anon_2E5FBCBA::PlacedArtWriter_const_,std::default_delete<_anon_2E5FBCBA::PlacedArtWriter_const_>_>_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64),std::unique_ptr<ArtDoc::PieceInfoWriter_const_,std::default_delete<ArtDoc::PieceInfoWriter_const_>_>,ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64>
             ::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* ============================================================
 * FUNC 18000d060  FUN_18000d060
 * SIG  undefined8 * FUN_18000d060(longlong param_1, undefined8 * param_2)
 * SIZE 0x16
 * ============================================================ */

undefined8 * FUN_18000d060(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
             ::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* ============================================================
 * FUNC 18000d080  FUN_18000d080
 * SIG  undefined8 * FUN_18000d080(longlong param_1, undefined8 * param_2)
 * SIZE 0x16
 * ============================================================ */

undefined8 * FUN_18000d080(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<bool_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64),bool,ArtDoc::ContentObject_const&___ptr64>
             ::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* ============================================================
 * FUNC 18000d0a0  FUN_18000d0a0
 * SIG  undefined8 * FUN_18000d0a0(longlong param_1, undefined8 * param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x32
 * ============================================================ */

undefined8 *
FUN_18000d0a0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *local_res10 [3];
  
  local_res10[0] = param_2;
  (**(code **)(param_1 + 8))(local_res10,param_3,param_4);
  *param_2 = local_res10[0];
  return param_2;
}


/* ============================================================
 * FUNC 18000d0e0  FUN_18000d0e0
 * SIG  undefined8 FUN_18000d0e0(longlong param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4, undefined8 param_5, undefined8 param_6)
 * SIZE 0x40
 * ============================================================ */

undefined8
FUN_18000d0e0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             undefined8 param_5,undefined8 param_6)

{
  (**(code **)(param_1 + 8))(param_2,param_3,param_4,param_5,param_6);
  return param_2;
}


/* ============================================================
 * FUNC 18000d120  FUN_18000d120
 * SIG  undefined FUN_18000d120(longlong param_1, undefined8 param_2)
 * SIZE 0xa
 * ============================================================ */

void FUN_18000d120(longlong param_1,undefined8 param_2)

{
                    /* WARNING: Could not recover jumptable at 0x00018000d127. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(param_1 + 8))(param_2);
  return;
}


/* ============================================================
 * FUNC 18000d130  FUN_18000d130
 * SIG  TypeDescriptor * FUN_18000d130(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000d130(void)

{
  return &.P6A?AV?$unique_ptr@$$CBVPlacedArtWriter@?A0x2e5fbcba@@U?$default_delete@$$CBVPlacedArtWriter@?A0x2e5fbcba@@@std@@@std@@AEBVContentObject@ArtDoc@@AEAVWriteContext@3@@Z
          ::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000d140  FUN_18000d140
 * SIG  TypeDescriptor * FUN_18000d140(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000d140(void)

{
  return &.P6A?AV?$unique_ptr@VMarkReader@ArtDoc@@U?$default_delete@VMarkReader@ArtDoc@@@std@@@std@@AEBVGAObject@@AEBV?$RectangleBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEAVDocument@ArtDoc@@AEAVReadContext@6@@Z
          ::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000d150  FUN_18000d150
 * SIG  TypeDescriptor * FUN_18000d150(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000d150(void)

{
  return &.P6A_NAEBVContentObject@ArtDoc@@@Z::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000d160  FUN_18000d160
 * SIG  undefined FUN_18000d160(longlong * param_1)
 * SIZE 0x61
 * ============================================================ */

void FUN_18000d160(longlong *param_1)

{
  void *pvVar1;
  void *_Memory;
  
  if (7 < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < param_1[3] * 2 + 2U) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  param_1[3] = 7;
  param_1[2] = 0;
  *(undefined2 *)param_1 = 0;
  return;
}


/* ============================================================
 * FUNC 18000d1d0  PlacedArtModule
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
 * FUNC 18000d260  ~PlacedArtModule
 * SIG  void ~PlacedArtModule(PlacedArtModule * this)
 * SIZE 0x26
 * ============================================================ */

/* public: virtual __cdecl DocumentPlacedArt::PlacedArtModule::~PlacedArtModule(void) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArtModule::~PlacedArtModule(PlacedArtModule *this)

{
                    /* 0xd260  16  ??1PlacedArtModule@DocumentPlacedArt@@UEAA@XZ */
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x10) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x14) =
       *(int *)(*(longlong *)(this + -0x10) + 4) + -0x10;
  return;
}


/* ============================================================
 * FUNC 18000d290  `vbase_destructor'
 * SIG  void `vbase_destructor'(PlacedArtModule * this)
 * SIZE 0x2d
 * ============================================================ */

/* public: void __cdecl DocumentPlacedArt::PlacedArtModule::`vbase destructor'(void) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArtModule::_vbase_destructor_(PlacedArtModule *this)

{
                    /* 0xd290  28  ??_DPlacedArtModule@DocumentPlacedArt@@QEAAXXZ */
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x10;
                    /* WARNING: Could not recover jumptable at 0x00018000d2b6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Module::~Module((Module *)(this + 0x10));
  return;
}


/* ============================================================
 * FUNC 18000d2c0  FUN_18000d2c0
 * SIG  undefined FUN_18000d2c0(longlong param_1, uint param_2)
 * SIZE 0xc
 * ============================================================ */

void FUN_18000d2c0(longlong param_1,uint param_2)

{
  FUN_18000d2d0((Module *)(param_1 - *(int *)(param_1 + -4)),param_2);
  return;
}


/* ============================================================
 * FUNC 18000d2d0  FUN_18000d2d0
 * SIG  Module * FUN_18000d2d0(Module * param_1, uint param_2)
 * SIZE 0xb8
 * ============================================================ */

Module * FUN_18000d2d0(Module *param_1,uint param_2)

{
  Module *_Memory;
  Module *_Memory_00;
  
  _Memory = param_1 + -0x10;
  if ((param_2 & 2) == 0) {
    *(undefined ***)(param_1 + (longlong)*(int *)(*(longlong *)_Memory + 4) + -0x10) =
         DocumentPlacedArt::PlacedArtModule::_vftable_;
    *(int *)(param_1 + (longlong)*(int *)(*(longlong *)_Memory + 4) + -0x14) =
         *(int *)(*(longlong *)_Memory + 4) + -0x10;
    ArtDoc::Module::~Module(param_1);
    if ((param_2 & 1) != 0) {
      free(_Memory);
    }
    return _Memory;
  }
  _Memory_00 = param_1 + -0x18;
  _eh_vector_destructor_iterator_
            (_Memory,0x18,*(__uint64 *)_Memory_00,
             DocumentPlacedArt::PlacedArtModule::_vbase_destructor_);
  if ((param_2 & 1) != 0) {
    free(_Memory_00);
  }
  return _Memory_00;
}


/* ============================================================
 * FUNC 18000d390  Create
 * SIG  unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void)
 * SIZE 0xc8
 * ============================================================ */

/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentPlacedArt::PlacedArtModule::Create(void) */

void __cdecl DocumentPlacedArt::PlacedArtModule::Create(void)

{
  longlong *plVar1;
  LinksCategory *pLVar2;
  longlong *in_RCX;
  
                    /* 0xd390  34
                       ?Create@PlacedArtModule@DocumentPlacedArt@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  plVar1 = (longlong *)FUN_1800148d8(0x18);
  if (plVar1 == (longlong *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    *plVar1 = (longlong)&_vbtable_;
    ArtDoc::Module::Module((Module *)(plVar1 + 2));
    *(undefined ***)((longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1) = _vftable_;
    *(int *)((longlong)*(int *)(*plVar1 + 4) + -4 + (longlong)plVar1) =
         *(int *)(*plVar1 + 4) + -0x10;
    FUN_18000ce20();
    pLVar2 = ArtDoc::GetLinksCategory();
    FUN_1800128d0(pLVar2);
    pLVar2 = ArtDoc::GetLinksCategory();
    VariableEngine::CCategoryPool::RegisterCategory((CDataCategory *)pLVar2,true);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}


/* ============================================================
 * FUNC 18000d458  FUN_18000d458
 * SIG  undefined FUN_18000d458(longlong param_1)
 * SIZE 0xc
 * ============================================================ */

void FUN_18000d458(longlong param_1)

{
  DocumentPlacedArt::PlacedArtModule::GetName((PlacedArtModule *)(param_1 - *(int *)(param_1 + -4)))
  ;
  return;
}


/* ============================================================
 * FUNC 18000d470  GetName
 * SIG  basic_string<char,std::char_traits<char>,std::allocator<char>_> GetName(PlacedArtModule * this)
 * SIZE 0x59
 * ============================================================ */

/* public: virtual class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > __cdecl DocumentPlacedArt::PlacedArtModule::GetName(void)const __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArtModule::GetName(PlacedArtModule *this)

{
  undefined8 uVar1;
  char *pcVar2;
  undefined8 *in_RDX;
  
                    /* 0xd470  43
                       ?GetName@PlacedArtModule@DocumentPlacedArt@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0xf;
  pcVar2 = (char *)FUN_1800148d8(0x20);
  *in_RDX = pcVar2;
  in_RDX[2] = 0x11;
  in_RDX[3] = 0x1f;
  uVar1 = s_Placed_Art_module_180018b40._8_8_;
  *(undefined8 *)pcVar2 = s_Placed_Art_module_180018b40._0_8_;
  *(undefined8 *)(pcVar2 + 8) = uVar1;
  pcVar2[0x10] = s_Placed_Art_module_180018b40[0x10];
  pcVar2[0x11] = '\0';
  return;
}


/* ============================================================
 * FUNC 18000d4d0  FUN_18000d4d0
 * SIG  Action * FUN_18000d4d0(undefined8 * param_1)
 * SIZE 0x71
 * ============================================================ */

Action * FUN_18000d4d0(undefined8 *param_1)

{
  ContentAction *this;
  ActionList *pAVar1;
  Action *pAVar2;
  undefined8 local_res10;
  
  pAVar1 = ArtDoc::Action::GetActionList((Action *)*param_1);
  local_res10 = *param_1;
  *param_1 = 0;
  pAVar2 = ArtDoc::ActionList::DoAction(pAVar1,&local_res10);
  this = (ContentAction *)*param_1;
  if (this != (ContentAction *)0x0) {
    ArtSys::Core::Error::~Error((Error *)(this + 0x60));
    ArtDoc::ContentAction::~ContentAction(this);
    free(this);
  }
  return pAVar2;
}


/* ============================================================
 * FUNC 18000d550  PlacedArtActionError
 * SIG  undefined PlacedArtActionError(PlacedArtActionError * this, PlacedArtActionError * param_1)
 * SIZE 0x34
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArtActionError::PlacedArtActionError(class
   DocumentPlacedArt::PlacedArtActionError && __ptr64) __ptr64 */

PlacedArtActionError * __thiscall
DocumentPlacedArt::PlacedArtActionError::PlacedArtActionError
          (PlacedArtActionError *this,PlacedArtActionError *param_1)

{
                    /* 0xd550  8  ??0PlacedArtActionError@DocumentPlacedArt@@QEAA@$$QEAV01@@Z
                       0xd550  9  ??0PlacedArtActionError@DocumentPlacedArt@@QEAA@AEBV01@@Z */
  ArtSys::Core::Error::Error((Error *)this,(Error *)param_1);
  *(undefined ***)this = _vftable_;
  *(undefined4 *)(this + 0x38) = *(undefined4 *)(param_1 + 0x38);
  return this;
}


/* ============================================================
 * FUNC 18000d590  PlacedArtActionError
 * SIG  undefined PlacedArtActionError(PlacedArtActionError * this, Type param_1)
 * SIZE 0x5a
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArtActionError::PlacedArtActionError(enum
   DocumentPlacedArt::PlacedArtActionError::Type) __ptr64 */

PlacedArtActionError * __thiscall
DocumentPlacedArt::PlacedArtActionError::PlacedArtActionError
          (PlacedArtActionError *this,Type param_1)

{
  Severity SVar1;
  
                    /* 0xd590  10  ??0PlacedArtActionError@DocumentPlacedArt@@QEAA@W4Type@01@@Z */
  SVar1 = 3;
  ArtSys::Core::Error::Error((Error *)this,3);
  *(undefined ***)this = _vftable_;
  *(Type *)(this + 0x38) = param_1;
  if ((param_1 == 0) || (param_1 == 1)) {
    SVar1 = 2;
  }
  ArtSys::Core::Error::SetSeverity((Error *)this,SVar1);
  return this;
}


/* ============================================================
 * FUNC 18000d5f0  FUN_18000d5f0
 * SIG  undefined FUN_18000d5f0(undefined8 * param_1)
 * SIZE 0x39
 * ============================================================ */

void FUN_18000d5f0(undefined8 *param_1)

{
  ContentAction *this;
  
  this = (ContentAction *)*param_1;
  if (this == (ContentAction *)0x0) {
    return;
  }
  ArtSys::Core::Error::~Error((Error *)(this + 0x60));
  ArtDoc::ContentAction::~ContentAction(this);
  free(this);
  return;
}


/* ============================================================
 * FUNC 18000d630  ~PlacedArtActionError
 * SIG  void ~PlacedArtActionError(PlacedArtActionError * this)
 * SIZE 0x7
 * ============================================================ */

/* public: virtual __cdecl DocumentPlacedArt::PlacedArtActionError::~PlacedArtActionError(void)
   __ptr64 */

void __thiscall
DocumentPlacedArt::PlacedArtActionError::~PlacedArtActionError(PlacedArtActionError *this)

{
                    /* WARNING: Could not recover jumptable at 0x00018000d630. Too many branches */
                    /* WARNING: Treating indirect jump as call */
                    /* 0xd630  15  ??1PlacedArtActionError@DocumentPlacedArt@@UEAA@XZ */
  ArtSys::Core::Error::~Error((Error *)this);
  return;
}


/* ============================================================
 * FUNC 18000d640  operator=
 * SIG  PlacedArtActionError * operator=(PlacedArtActionError * this, PlacedArtActionError * param_1)
 * SIZE 0x2a
 * ============================================================ */

/* public: class DocumentPlacedArt::PlacedArtActionError & __ptr64 __cdecl
   DocumentPlacedArt::PlacedArtActionError::operator=(class DocumentPlacedArt::PlacedArtActionError
   && __ptr64) __ptr64 */

PlacedArtActionError * __thiscall
DocumentPlacedArt::PlacedArtActionError::operator=
          (PlacedArtActionError *this,PlacedArtActionError *param_1)

{
                    /* 0xd640  19  ??4PlacedArtActionError@DocumentPlacedArt@@QEAAAEAV01@$$QEAV01@@Z
                       0xd640  20  ??4PlacedArtActionError@DocumentPlacedArt@@QEAAAEAV01@AEBV01@@Z
                        */
  ArtSys::Core::Error::operator=((Error *)this,(Error *)param_1);
  *(undefined4 *)(this + 0x38) = *(undefined4 *)(param_1 + 0x38);
  return this;
}


/* ============================================================
 * FUNC 18000d670  FUN_18000d670
 * SIG  Error * FUN_18000d670(Error * param_1, uint param_2)
 * SIZE 0x88
 * ============================================================ */

Error * FUN_18000d670(Error *param_1,uint param_2)

{
  if ((param_2 & 2) == 0) {
    ArtSys::Core::Error::~Error(param_1);
    if ((param_2 & 1) != 0) {
      free(param_1);
    }
    return param_1;
  }
  _eh_vector_destructor_iterator_
            (param_1,0x40,*(__uint64 *)(param_1 + -8),
             DocumentPlacedArt::PlacedArtActionError::~PlacedArtActionError);
  if ((param_2 & 1) != 0) {
    free(param_1 + -8);
  }
  return param_1 + -8;
}


/* ============================================================
 * FUNC 18000d700  FUN_18000d700
 * SIG  ContentAction * FUN_18000d700(ContentAction * param_1, uint param_2)
 * SIZE 0x42
 * ============================================================ */

ContentAction * FUN_18000d700(ContentAction *param_1,uint param_2)

{
  ArtSys::Core::Error::~Error((Error *)(param_1 + 0x60));
  ArtDoc::ContentAction::~ContentAction(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000d750  Clone
 * SIG  PlacedArtActionError * Clone(PlacedArtActionError * this)
 * SIZE 0x81
 * ============================================================ */

/* public: virtual class DocumentPlacedArt::PlacedArtActionError * __ptr64 __cdecl
   DocumentPlacedArt::PlacedArtActionError::Clone(void)const __ptr64 */

PlacedArtActionError * __thiscall
DocumentPlacedArt::PlacedArtActionError::Clone(PlacedArtActionError *this)

{
  int iVar1;
  Error *this_00;
  Severity SVar2;
  
                    /* 0xd750  32  ?Clone@PlacedArtActionError@DocumentPlacedArt@@UEBAPEAV12@XZ */
  this_00 = (Error *)FUN_1800148d8(0x40);
  if (this_00 == (Error *)0x0) {
    return (PlacedArtActionError *)0x0;
  }
  iVar1 = *(int *)(this + 0x38);
  SVar2 = 3;
  ArtSys::Core::Error::Error(this_00,3);
  *(undefined ***)this_00 = _vftable_;
  *(int *)(this_00 + 0x38) = iVar1;
  if ((iVar1 == 0) || (iVar1 == 1)) {
    SVar2 = 2;
  }
  ArtSys::Core::Error::SetSeverity(this_00,SVar2);
  return (PlacedArtActionError *)this_00;
}


/* ============================================================
 * FUNC 18000d7e0  FUN_18000d7e0
 * SIG  undefined FUN_18000d7e0(Action * param_1)
 * SIZE 0x22
 * ============================================================ */

void FUN_18000d7e0(Action *param_1)

{
  ErrorReporter *pEVar1;
  
  pEVar1 = ArtDoc::Action::GetErrorReporter(param_1);
                    /* WARNING: Could not recover jumptable at 0x00018000d7fe. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)pEVar1 + 0x10))(pEVar1,param_1 + 0x60);
  return;
}


/* ============================================================
 * FUNC 18000d810  GetErrorType
 * SIG  Type GetErrorType(PlacedArtActionError * this)
 * SIZE 0x4
 * ============================================================ */

/* public: enum DocumentPlacedArt::PlacedArtActionError::Type __cdecl
   DocumentPlacedArt::PlacedArtActionError::GetErrorType(void)const __ptr64 */

Type __thiscall DocumentPlacedArt::PlacedArtActionError::GetErrorType(PlacedArtActionError *this)

{
                    /* 0xd810  40
                       ?GetErrorType@PlacedArtActionError@DocumentPlacedArt@@QEBA?AW4Type@12@XZ */
  return *(Type *)(this + 0x38);
}


/* ============================================================
 * FUNC 18000d820  ReportPlacedArtActionError
 * SIG  void ReportPlacedArtActionError(ContentObject * param_1, PlacedArtActionError * param_2)
 * SIZE 0x9e
 * ============================================================ */

/* void __cdecl DocumentPlacedArt::ReportPlacedArtActionError(class ArtDoc::ContentObject const &
   __ptr64,class DocumentPlacedArt::PlacedArtActionError const & __ptr64) */

void __cdecl
DocumentPlacedArt::ReportPlacedArtActionError(ContentObject *param_1,PlacedArtActionError *param_2)

{
  Content *pCVar1;
  ContentAction *local_res18;
  ContentAction *local_res20;
  
                    /* 0xd820  46
                       ?ReportPlacedArtActionError@DocumentPlacedArt@@YAXAEBVContentObject@ArtDoc@@AEBVPlacedArtActionError@1@@Z
                        */
  local_res18 = (ContentAction *)FUN_1800148d8(0xa0);
  local_res20 = local_res18;
  if (local_res18 == (ContentAction *)0x0) {
    local_res18 = (ContentAction *)0x0;
  }
  else {
    pCVar1 = ArtDoc::ContentObject::GetContent(param_1);
    ArtDoc::ContentAction::ContentAction(local_res18,pCVar1,0x10);
    *(undefined ***)local_res18 = _anon_DFF7525A::PlacedArtActionErrorReporter::vftable;
    ArtSys::Core::Error::Error((Error *)(local_res18 + 0x60),(Error *)param_2);
    *(undefined ***)(local_res18 + 0x60) = PlacedArtActionError::_vftable_;
    *(undefined4 *)(local_res18 + 0x98) = *(undefined4 *)(param_2 + 0x38);
    ArtDoc::AssociateObjectWithError((Error *)(local_res18 + 0x60),param_1);
  }
  FUN_18000d4d0(&local_res18);
  return;
}


/* ============================================================
 * FUNC 18000d8c0  ReportPlacedArtActionError
 * SIG  void ReportPlacedArtActionError(ContentObject * param_1, Type param_2)
 * SIZE 0xc5
 * ============================================================ */

/* void __cdecl DocumentPlacedArt::ReportPlacedArtActionError(class ArtDoc::ContentObject const &
   __ptr64,enum DocumentPlacedArt::PlacedArtActionError::Type) */

void __cdecl DocumentPlacedArt::ReportPlacedArtActionError(ContentObject *param_1,Type param_2)

{
  ContentAction *pCVar1;
  Content *pCVar2;
  Severity SVar3;
  ContentAction *local_res18;
  ContentAction *local_res20;
  
                    /* 0xd8c0  47
                       ?ReportPlacedArtActionError@DocumentPlacedArt@@YAXAEBVContentObject@ArtDoc@@W4Type@PlacedArtActionError@1@@Z
                        */
  pCVar1 = (ContentAction *)FUN_1800148d8(0xa0);
  local_res20 = pCVar1;
  if (pCVar1 == (ContentAction *)0x0) {
    local_res18 = (ContentAction *)0x0;
  }
  else {
    pCVar2 = ArtDoc::ContentObject::GetContent(param_1);
    ArtDoc::ContentAction::ContentAction(pCVar1,pCVar2,0x10);
    *(undefined ***)pCVar1 = _anon_DFF7525A::PlacedArtActionErrorReporter::vftable;
    SVar3 = 3;
    ArtSys::Core::Error::Error((Error *)(pCVar1 + 0x60),3);
    *(undefined ***)(pCVar1 + 0x60) = PlacedArtActionError::_vftable_;
    *(Type *)(pCVar1 + 0x98) = param_2;
    if ((param_2 == 0) || (param_2 == 1)) {
      SVar3 = 2;
    }
    ArtSys::Core::Error::SetSeverity((Error *)(pCVar1 + 0x60),SVar3);
    ArtDoc::AssociateObjectWithError((Error *)(pCVar1 + 0x60),param_1);
    local_res18 = pCVar1;
  }
  FUN_18000d4d0(&local_res18);
  return;
}


/* ============================================================
 * FUNC 18000d990  FUN_18000d990
 * SIG  undefined8 * FUN_18000d990(longlong * param_1, void * param_2, undefined8 * param_3)
 * SIZE 0x19f
 * ============================================================ */

undefined8 * FUN_18000d990(longlong *param_1,void *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  longlong lVar2;
  void *pvVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined8 *_Dst;
  void *_Memory;
  undefined8 *_Dst_00;
  size_t _Size;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  
  lVar2 = *param_1;
  lVar6 = param_1[1] - lVar2 >> 4;
  if (lVar6 == 0xfffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180008cc0();
  }
  uVar7 = lVar6 + 1;
  uVar5 = param_1[2] - lVar2 >> 4;
  if (0xfffffffffffffff - (uVar5 >> 1) < uVar5) {
LAB_18000db26:
                    /* WARNING: Subroutine does not return */
    FUN_180008ba0();
  }
  uVar5 = (uVar5 >> 1) + uVar5;
  uVar8 = uVar7;
  if (uVar7 <= uVar5) {
    uVar8 = uVar5;
  }
  if (0xfffffffffffffff < uVar8) goto LAB_18000db26;
  uVar5 = uVar8 * 0x10;
  if (uVar5 < 0x1000) {
    if (uVar5 == 0) {
      _Dst_00 = (undefined8 *)0x0;
    }
    else {
      _Dst_00 = (undefined8 *)FUN_1800148d8(uVar5);
    }
  }
  else {
    if (uVar5 + 0x27 <= uVar5) goto LAB_18000db26;
    lVar6 = FUN_1800148d8(uVar5 + 0x27);
    if (lVar6 == 0) goto LAB_18000db1f;
    _Dst_00 = (undefined8 *)(lVar6 + 0x27U & 0xffffffffffffffe0);
    _Dst_00[-1] = lVar6;
  }
  puVar1 = (undefined8 *)(((longlong)param_2 - lVar2 & 0xfffffffffffffff0U) + (longlong)_Dst_00);
  uVar4 = param_3[1];
  *puVar1 = *param_3;
  puVar1[1] = uVar4;
  pvVar3 = (void *)*param_1;
  if (param_2 == (void *)param_1[1]) {
    _Size = param_1[1] - (longlong)pvVar3;
    _Dst = _Dst_00;
    param_2 = pvVar3;
  }
  else {
    memmove(_Dst_00,pvVar3,(longlong)param_2 - (longlong)pvVar3);
    _Dst = puVar1 + 2;
    _Size = param_1[1] - (longlong)param_2;
  }
  memmove(_Dst,param_2,_Size);
  pvVar3 = (void *)*param_1;
  if (pvVar3 != (void *)0x0) {
    _Memory = pvVar3;
    if ((0xfff < (param_1[2] - (longlong)pvVar3 & 0xfffffffffffffff0U)) &&
       (_Memory = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)_Memory)))) {
LAB_18000db1f:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = (longlong)_Dst_00;
  param_1[1] = (longlong)(_Dst_00 + uVar7 * 2);
  param_1[2] = (longlong)(_Dst_00 + uVar8 * 2);
  return puVar1;
}


/* ============================================================
 * FUNC 18000db40  FUN_18000db40
 * SIG  undefined8 * FUN_18000db40(longlong * param_1, void * param_2, undefined8 * param_3)
 * SIZE 0x19d
 * ============================================================ */

undefined8 * FUN_18000db40(longlong *param_1,void *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  void *pvVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined8 *_Dst;
  void *_Memory;
  undefined8 *_Dst_00;
  size_t _Size;
  ulonglong uVar7;
  
  lVar3 = *param_1;
  lVar5 = param_1[1] - lVar3 >> 3;
  if (lVar5 == 0x1fffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180008cc0();
  }
  uVar1 = lVar5 + 1;
  uVar6 = param_1[2] - lVar3 >> 3;
  if (0x1fffffffffffffff - (uVar6 >> 1) < uVar6) {
LAB_18000dcd4:
                    /* WARNING: Subroutine does not return */
    FUN_180008ba0();
  }
  uVar6 = (uVar6 >> 1) + uVar6;
  uVar7 = uVar1;
  if (uVar1 <= uVar6) {
    uVar7 = uVar6;
  }
  if (0x1fffffffffffffff < uVar7) goto LAB_18000dcd4;
  uVar6 = uVar7 * 8;
  if (uVar6 < 0x1000) {
    if (uVar6 == 0) {
      _Dst_00 = (undefined8 *)0x0;
    }
    else {
      _Dst_00 = (undefined8 *)FUN_1800148d8(uVar6);
    }
  }
  else {
    if (uVar6 + 0x27 <= uVar6) goto LAB_18000dcd4;
    lVar5 = FUN_1800148d8(uVar6 + 0x27);
    if (lVar5 == 0) goto LAB_18000dccd;
    _Dst_00 = (undefined8 *)(lVar5 + 0x27U & 0xffffffffffffffe0);
    _Dst_00[-1] = lVar5;
  }
  puVar2 = _Dst_00 + ((longlong)param_2 - lVar3 >> 3);
  *puVar2 = *param_3;
  pvVar4 = (void *)*param_1;
  if (param_2 == (void *)param_1[1]) {
    _Size = param_1[1] - (longlong)pvVar4;
    _Dst = _Dst_00;
    param_2 = pvVar4;
  }
  else {
    memmove(_Dst_00,pvVar4,(longlong)param_2 - (longlong)pvVar4);
    _Dst = puVar2 + 1;
    _Size = param_1[1] - (longlong)param_2;
  }
  memmove(_Dst,param_2,_Size);
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    _Memory = pvVar4;
    if ((0xfff < (param_1[2] - (longlong)pvVar4 & 0xfffffffffffffff8U)) &&
       (_Memory = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)_Memory)))) {
LAB_18000dccd:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = (longlong)_Dst_00;
  param_1[1] = (longlong)(_Dst_00 + uVar1);
  param_1[2] = (longlong)(_Dst_00 + uVar7);
  return puVar2;
}


/* ============================================================
 * FUNC 18000dce0  FUN_18000dce0
 * SIG  ContentAction * FUN_18000dce0(ContentAction * param_1, longlong * param_2, longlong * param_3, longlong * param_4, longlong * param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8)
 * SIZE 0x214
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ContentAction *
FUN_18000dce0(ContentAction *param_1,longlong *param_2,longlong *param_3,longlong *param_4,
             longlong *param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined8 uVar3;
  ContentObject *pCVar4;
  undefined8 *puVar5;
  undefined1 auStack_138 [32];
  ContentAction *local_118;
  undefined **local_110;
  ContentAction *local_108;
  longlong *local_100;
  longlong *local_f8;
  undefined ***local_d8;
  ContentAction *local_d0;
  longlong *local_c8;
  longlong *local_c0;
  longlong *local_b8;
  undefined **local_a8;
  undefined **local_a0;
  undefined **local_98 [7];
  undefined ***local_60;
  ulonglong local_58;
  
  local_58 = DAT_1800270c0 ^ (ulonglong)auStack_138;
  local_c8 = param_5;
  local_d0 = param_1;
  local_c0 = param_3;
  local_b8 = param_4;
  ArtDoc::ContentAction::ContentAction(param_1,param_2,param_7);
  *(undefined ***)param_1 =
       DocumentEdit::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>::vftable;
  *(undefined8 *)(param_1 + 0x60) = 0;
  *(undefined8 *)(param_1 + 0x68) = 0;
  *(undefined8 *)(param_1 + 0x70) = 0;
  local_118 = param_1 + 0x78;
  *(undefined8 *)(param_1 + 0xb0) = 0;
  puVar1 = (undefined8 *)param_5[7];
  if (puVar1 != (undefined8 *)0x0) {
    uVar3 = (**(code **)*puVar1)(puVar1,local_118);
    *(undefined8 *)(param_1 + 0xb0) = uVar3;
  }
  *(undefined4 *)(param_1 + 0xb8) = param_6;
  *(undefined4 *)(param_1 + 0xbc) = param_8;
  local_110 = std::
              _Func_impl_no_alloc<`public:___cdecl_DocumentEdit::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>,std::function<enum_ArtDoc::PageBox___cdecl(DocumentPlacedArt::PlacedArt*___ptr64)>,std::function<void___cdecl(DocumentPlacedArt::PlacedArt*___ptr64,ArtDoc::PageBox)>,ArtDoc::PageBox,ArtSys::Core::Flags<ArtDoc::Security::Permission>,ArtDoc::ContentChanges::WhatFlags)___ptr64'::`2'::<lambda_1>,bool,DocumentPlacedArt::PlacedArt&___ptr64>
              ::vftable;
  local_d8 = &local_110;
  local_108 = param_1;
  local_100 = param_3;
  local_f8 = param_4;
  ArtDoc::VisitorBase::VisitorBase((VisitorBase *)&local_a8);
  local_a8 = ArtDoc::SimpleVisitor<DocumentPlacedArt::PlacedArt>::vftable;
  local_a0 = ArtDoc::SimpleVisitor<DocumentPlacedArt::PlacedArt>::vftable;
  local_60 = (undefined ***)0x0;
  if (local_d8 != (undefined ***)0x0) {
    if (local_d8 == &local_110) {
      local_60 = (undefined ***)(*(code *)(*local_d8)[1])(local_d8,local_98);
      if (local_d8 == (undefined ***)0x0) goto LAB_18000de15;
      (*(code *)(*local_d8)[4])
                (local_d8,CONCAT71((int7)((ulonglong)&local_110 >> 8),local_d8 != &local_110));
    }
    else {
      local_60 = local_d8;
    }
    local_d8 = (undefined ***)0x0;
  }
LAB_18000de15:
  pCVar4 = (ContentObject *)&local_a8;
  (**(code **)(*param_2 + 0x10))(param_2,pCVar4);
  puVar1 = *(undefined8 **)(param_1 + 0x68);
  for (puVar5 = *(undefined8 **)(param_1 + 0x60); puVar5 != puVar1; puVar5 = puVar5 + 2) {
    pCVar4 = (ContentObject *)*puVar5;
    ArtDoc::ContentAction::InvalidateObject(param_1,pCVar4,*(WhatFlags *)(param_1 + 0xbc));
  }
  if (local_60 != (undefined ***)0x0) {
    pCVar4 = (ContentObject *)CONCAT71((int7)((ulonglong)local_98 >> 8),local_60 != local_98);
    (*(code *)(*local_60)[4])(local_60,pCVar4);
    local_60 = (undefined ***)0x0;
  }
  local_a0 = ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::_vftable_;
  ArtDoc::VisitorBase::~VisitorBase((VisitorBase *)&local_a8);
  plVar2 = (longlong *)param_3[7];
  if (plVar2 != (longlong *)0x0) {
    pCVar4 = (ContentObject *)(CONCAT71((int7)((ulonglong)pCVar4 >> 8),plVar2 == param_3) ^ 1);
    (**(code **)(*plVar2 + 0x20))(plVar2,pCVar4);
    param_3[7] = 0;
  }
  plVar2 = (longlong *)param_4[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))
              (plVar2,CONCAT71((int7)((ulonglong)pCVar4 >> 8),plVar2 == param_4) ^ 1);
    param_4[7] = 0;
  }
  plVar2 = (longlong *)param_5[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_5);
    param_5[7] = 0;
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000df00  FUN_18000df00
 * SIG  undefined FUN_18000df00(VisitorBase * param_1)
 * SIZE 0x4d
 * ============================================================ */

void FUN_18000df00(VisitorBase *param_1)

{
  VisitorBase *pVVar1;
  
  pVVar1 = *(VisitorBase **)(param_1 + 0x48);
  if (pVVar1 != (VisitorBase *)0x0) {
    (**(code **)(*(longlong *)pVVar1 + 0x20))(pVVar1,pVVar1 != param_1 + 0x10);
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  *(undefined ***)(param_1 + 8) = ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::_vftable_;
                    /* WARNING: Could not recover jumptable at 0x00018000df46. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::VisitorBase::~VisitorBase(param_1);
  return;
}


/* ============================================================
 * FUNC 18000df50  FUN_18000df50
 * SIG  undefined FUN_18000df50(longlong * param_1)
 * SIZE 0x5b
 * ============================================================ */

void FUN_18000df50(longlong *param_1)

{
  void *pvVar1;
  void *_Memory;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    _Memory = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff0U)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000dfb0  FID_conflict:~vector<CHN*___ptr64,std::allocator<CHN*___ptr64>_>
 * SIG  void FID_conflict:~vector<CHN*___ptr64,std::allocator<CHN*___ptr64>_>(void * this)
 * SIZE 0x5b
 * ============================================================ */

/* Library Function - Multiple Matches With Different Base Names
    public: __cdecl std::priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
   std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void>
   >::~priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
   std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void> >(void) __ptr64
    public: __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64>
   >::~vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64> >(void) __ptr64
    public: __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
   __int64> >::~vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned __int64> >(void)
   __ptr64
    public: __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
   >::~vector<unsigned __int64,class std::allocator<unsigned __int64> >(void) __ptr64
     7 names - too many to list
   
   Library: Visual Studio 2019 Release */

void __thiscall FID_conflict__vector<CHN*___ptr64,std::allocator<CHN*___ptr64>_>(void *this)

{
  void *pvVar1;
  void *_Memory;
  
  pvVar1 = *(void **)this;
  if (pvVar1 != (void *)0x0) {
    _Memory = pvVar1;
    if ((0xfff < (*(longlong *)((longlong)this + 0x10) - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *(undefined8 *)this = 0;
    *(undefined8 *)((longlong)this + 8) = 0;
    *(undefined8 *)((longlong)this + 0x10) = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000e00c  FUN_18000e00c
 * SIG  undefined FUN_18000e00c(longlong param_1, ulonglong param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_18000e00c(longlong param_1,ulonglong param_2)

{
  FUN_18000e0f0((VisitorBase *)(param_1 + -8),param_2);
  return;
}


/* ============================================================
 * FUNC 18000e020  FUN_18000e020
 * SIG  ContentAction * FUN_18000e020(ContentAction * param_1, ulonglong param_2)
 * SIZE 0xc2
 * ============================================================ */

ContentAction * FUN_18000e020(ContentAction *param_1,ulonglong param_2)

{
  ContentAction *pCVar1;
  void *pvVar2;
  void *_Memory;
  
  *(undefined ***)param_1 =
       DocumentEdit::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>::vftable;
  pCVar1 = *(ContentAction **)(param_1 + 0xb0);
  if (pCVar1 != (ContentAction *)0x0) {
    (**(code **)(*(longlong *)pCVar1 + 0x20))(pCVar1,pCVar1 != param_1 + 0x78);
    *(undefined8 *)(param_1 + 0xb0) = 0;
  }
  pvVar2 = *(void **)(param_1 + 0x60);
  if (pvVar2 != (void *)0x0) {
    _Memory = pvVar2;
    if ((0xfff < (*(longlong *)(param_1 + 0x70) - (longlong)pvVar2 & 0xfffffffffffffff0U)) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *(undefined8 *)(param_1 + 0x60) = 0;
    *(undefined8 *)(param_1 + 0x68) = 0;
    *(undefined8 *)(param_1 + 0x70) = 0;
  }
  ArtDoc::ContentAction::~ContentAction(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000e0f0  FUN_18000e0f0
 * SIG  VisitorBase * FUN_18000e0f0(VisitorBase * param_1, ulonglong param_2)
 * SIZE 0x6f
 * ============================================================ */

VisitorBase * FUN_18000e0f0(VisitorBase *param_1,ulonglong param_2)

{
  VisitorBase *pVVar1;
  
  pVVar1 = *(VisitorBase **)(param_1 + 0x48);
  if (pVVar1 != (VisitorBase *)0x0) {
    (**(code **)(*(longlong *)pVVar1 + 0x20))(pVVar1,pVVar1 != param_1 + 0x10);
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  *(undefined ***)(param_1 + 8) = ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::_vftable_;
  ArtDoc::VisitorBase::~VisitorBase(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000e160  FUN_18000e160
 * SIG  undefined FUN_18000e160(ContentAction * param_1)
 * SIZE 0xa1
 * ============================================================ */

void FUN_18000e160(ContentAction *param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined4 local_res8 [2];
  undefined8 local_res10;
  
  puVar2 = *(undefined8 **)(param_1 + 0x60);
  puVar3 = *(undefined8 **)(param_1 + 0x68);
  while( true ) {
    if (puVar2 == puVar3) {
      puVar2 = *(undefined8 **)(param_1 + 0x68);
      for (puVar3 = *(undefined8 **)(param_1 + 0x60); puVar3 != puVar2; puVar3 = puVar3 + 2) {
        ArtDoc::ContentAction::InvalidateObject
                  (param_1,(ContentObject *)*puVar3,*(WhatFlags *)(param_1 + 0xbc));
      }
      return;
    }
    local_res8[0] = *(undefined4 *)(param_1 + 0xb8);
    plVar1 = *(longlong **)(param_1 + 0xb0);
    local_res10 = *puVar2;
    if (plVar1 == (longlong *)0x0) break;
    (**(code **)(*plVar1 + 0x10))(plVar1,&local_res10,local_res8);
    puVar2 = puVar2 + 2;
  }
                    /* WARNING: Subroutine does not return */
  std::_Xbad_function_call();
}


/* ============================================================
 * FUNC 18000e210  FUN_18000e210
 * SIG  undefined FUN_18000e210(longlong param_1)
 * SIZE 0x6c
 * ============================================================ */

void FUN_18000e210(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined4 local_res8 [2];
  undefined8 local_res10;
  
  puVar3 = *(undefined8 **)(param_1 + 0x60);
  puVar1 = *(undefined8 **)(param_1 + 0x68);
  while( true ) {
    if (puVar3 == puVar1) {
      return;
    }
    local_res8[0] = *(undefined4 *)(param_1 + 0xb8);
    plVar2 = *(longlong **)(param_1 + 0xb0);
    local_res10 = *puVar3;
    if (plVar2 == (longlong *)0x0) break;
    (**(code **)(*plVar2 + 0x10))(plVar2,&local_res10,local_res8);
    puVar3 = puVar3 + 2;
  }
                    /* WARNING: Subroutine does not return */
  std::_Xbad_function_call();
}


/* ============================================================
 * FUNC 18000e280  SetClippingCompound
 * SIG  void SetClippingCompound(PlacedArt * param_1, shared_ptr<YAGL::Compound_const_> * param_2)
 * SIZE 0x105
 * ============================================================ */

/* void __cdecl DocumentPlacedArt::SetClippingCompound(class DocumentPlacedArt::PlacedArt &
   __ptr64,class std::shared_ptr<class YAGL::Compound const > const & __ptr64) */

void __cdecl
DocumentPlacedArt::SetClippingCompound
          (PlacedArt *param_1,shared_ptr<YAGL::Compound_const_> *param_2)

{
  int *piVar1;
  longlong *plVar2;
  char cVar3;
  Path *pPVar4;
  undefined8 local_28;
  undefined8 uStack_20;
  
                    /* 0xe280  48
                       ?SetClippingCompound@DocumentPlacedArt@@YAXAEAVPlacedArt@1@AEBV?$shared_ptr@$$CBVCompound@YAGL@@@std@@@Z
                        */
  plVar2 = *(longlong **)(param_1 + 0x360);
  while( true ) {
    if (plVar2 == (longlong *)0x0) {
      pPVar4 = (Path *)FUN_1800148d8(0x488);
      if (pPVar4 == (Path *)0x0) {
        pPVar4 = (Path *)0x0;
      }
      else {
        if (*(longlong *)(param_2 + 8) != 0) {
          LOCK();
          piVar1 = (int *)(*(longlong *)(param_2 + 8) + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        local_28 = *(undefined8 *)param_2;
        uStack_20 = *(undefined8 *)(param_2 + 8);
        ArtDoc::Path::Path(pPVar4,&local_28);
        *(undefined ***)pPVar4 = ArtDoc::Path::vftable;
        *(undefined ***)(pPVar4 + 0x20) = ArtDoc::Path::vftable;
      }
      ArtDoc::Path::SetClippingObject(pPVar4,true);
      DocumentEdit::InsertNewObjectOnTop((ContentObject *)pPVar4,(Group *)param_1,true);
      return;
    }
    cVar3 = (**(code **)(*plVar2 + 0x20))(plVar2);
    if (cVar3 != '\0') break;
    plVar2 = (longlong *)plVar2[1];
  }
  pPVar4 = (Path *)__RTDynamicCast(plVar2,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                                   &ArtDoc::Path::RTTI_Type_Descriptor,0);
  if (pPVar4 == (Path *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00018000e355. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DocumentEdit::SetTransformedOutlines(pPVar4,param_2,false);
  return;
}


/* ============================================================
 * FUNC 18000e390  SetClippingPageBox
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
 * FUNC 18000e830  FUN_18000e830
 * SIG  undefined FUN_18000e830(longlong param_1)
 * SIZE 0x6e
 * ============================================================ */

void FUN_18000e830(longlong param_1)

{
  undefined4 *puVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  undefined4 local_res8 [2];
  undefined4 local_res10;
  undefined4 uStackX_14;
  
  puVar3 = *(undefined4 **)(param_1 + 0x60);
  puVar1 = *(undefined4 **)(param_1 + 0x68);
  while( true ) {
    if (puVar3 == puVar1) {
      return;
    }
    local_res10 = *puVar3;
    uStackX_14 = puVar3[1];
    plVar2 = *(longlong **)(param_1 + 0xb0);
    local_res8[0] = (undefined4)*(undefined8 *)(puVar3 + 2);
    if (plVar2 == (longlong *)0x0) break;
    (**(code **)(*plVar2 + 0x10))(plVar2,&local_res10,local_res8);
    puVar3 = puVar3 + 4;
  }
                    /* WARNING: Subroutine does not return */
  std::_Xbad_function_call();
}


/* ============================================================
 * FUNC 18000e8a0  FUN_18000e8a0
 * SIG  undefined FUN_18000e8a0(longlong param_1)
 * SIZE 0x1d
 * ============================================================ */

void FUN_18000e8a0(longlong param_1)

{
  if (*(longlong **)(param_1 + 0x40) == (longlong *)0x0) {
                    /* WARNING: Subroutine does not return */
    std::_Xbad_function_call();
  }
                    /* WARNING: Could not recover jumptable at 0x00018000e8b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0x40) + 0x10))();
  return;
}


/* ============================================================
 * FUNC 18000e8c0  FUN_18000e8c0
 * SIG  undefined8 * FUN_18000e8c0(longlong param_1, undefined8 * param_2)
 * SIZE 0x20
 * ============================================================ */

undefined8 * FUN_18000e8c0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::
             _Func_impl_no_alloc<`public:___cdecl_DocumentEdit::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>,std::function<enum_ArtDoc::PageBox___cdecl(DocumentPlacedArt::PlacedArt*___ptr64)>,std::function<void___cdecl(DocumentPlacedArt::PlacedArt*___ptr64,ArtDoc::PageBox)>,ArtDoc::PageBox,ArtSys::Core::Flags<ArtDoc::Security::Permission>,ArtDoc::ContentChanges::WhatFlags)___ptr64'::`2'::<lambda_1>,bool,DocumentPlacedArt::PlacedArt&___ptr64>
             ::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* ============================================================
 * FUNC 18000e8e0  FUN_18000e8e0
 * SIG  undefined8 * FUN_18000e8e0(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

undefined8 * FUN_18000e8e0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'::`2'::<lambda_1>,ArtDoc::PageBox,DocumentPlacedArt::PlacedArt*___ptr64>
             ::vftable;
  return param_2;
}


/* ============================================================
 * FUNC 18000e8f0  FUN_18000e8f0
 * SIG  undefined8 * FUN_18000e8f0(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

undefined8 * FUN_18000e8f0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'::`2'::<lambda_2>,void,DocumentPlacedArt::PlacedArt*___ptr64,ArtDoc::PageBox>
             ::vftable;
  return param_2;
}


/* ============================================================
 * FUNC 18000e900  FUN_18000e900
 * SIG  undefined FUN_18000e900(void * param_1, char param_2)
 * SIZE 0xf
 * ============================================================ */

void FUN_18000e900(void *param_1,char param_2)

{
  if (param_2 == '\0') {
    return;
  }
  free(param_1);
  return;
}


/* ============================================================
 * FUNC 18000e910  FUN_18000e910
 * SIG  undefined8 FUN_18000e910(longlong param_1, undefined8 param_2)
 * SIZE 0xad
 * ============================================================ */

undefined8 FUN_18000e910(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  undefined8 local_res8;
  undefined8 local_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 0x10) + 0x38);
  if (plVar1 == (longlong *)0x0) {
                    /* WARNING: Subroutine does not return */
    std::_Xbad_function_call();
  }
  puVar3 = (undefined8 *)(**(code **)(*plVar1 + 0x10))();
  if ((char)puVar3 != '\0') {
    lVar2 = *(longlong *)(param_1 + 8);
    plVar1 = *(longlong **)(*(longlong *)(param_1 + 0x18) + 0x38);
    local_res8 = param_2;
    if (plVar1 == (longlong *)0x0) {
                    /* WARNING: Subroutine does not return */
      std::_Xbad_function_call();
    }
    local_18 = param_2;
    uVar4 = (**(code **)(*plVar1 + 0x10))(plVar1,&local_res8);
    puVar3 = *(undefined8 **)(lVar2 + 0x68);
    uStack_10 = (undefined4)uVar4;
    if (puVar3 != *(undefined8 **)(lVar2 + 0x70)) {
      *puVar3 = local_18;
      puVar3[1] = CONCAT44(uStack_c,uStack_10);
      *(longlong *)(lVar2 + 0x68) = *(longlong *)(lVar2 + 0x68) + 0x10;
      return CONCAT71((int7)((ulonglong)uVar4 >> 8),1);
    }
    puVar3 = FUN_18000d990((longlong *)(lVar2 + 0x60),puVar3,&local_18);
  }
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}


/* ============================================================
 * FUNC 18000e9c0  FUN_18000e9c0
 * SIG  undefined FUN_18000e9c0(undefined8 param_1, undefined8 * param_2)
 * SIZE 0x8
 * ============================================================ */

void FUN_18000e9c0(undefined8 param_1,undefined8 *param_2)

{
  DocumentPlacedArt::PlacedArt::GetClippingPageBox((PlacedArt *)*param_2);
  return;
}


/* ============================================================
 * FUNC 18000e9d0  FUN_18000e9d0
 * SIG  undefined FUN_18000e9d0(undefined8 param_1, undefined8 * param_2, PageBox * param_3)
 * SIZE 0xb
 * ============================================================ */

void FUN_18000e9d0(undefined8 param_1,undefined8 *param_2,PageBox *param_3)

{
  DocumentPlacedArt::PlacedArt::SetClippingPageBox((PlacedArt *)*param_2,param_3);
  return;
}


/* ============================================================
 * FUNC 18000e9e0  FUN_18000e9e0
 * SIG  TypeDescriptor * FUN_18000e9e0(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000e9e0(void)

{
  return &`public:___cdecl_DocumentEdit::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>::SimpleAction<DocumentPlacedArt::PlacedArt,ArtDoc::PageBox>(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>,std::function<enum_ArtDoc::PageBox___cdecl(DocumentPlacedArt::PlacedArt*___ptr64)>,std::function<void___cdecl(DocumentPlacedArt::PlacedArt*___ptr64,ArtDoc::PageBox)>,ArtDoc::PageBox,ArtSys::Core::Flags<ArtDoc::Security::Permission>,ArtDoc::ContentChanges::WhatFlags)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000e9f0  FUN_18000e9f0
 * SIG  TypeDescriptor * FUN_18000e9f0(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000e9f0(void)

{
  return &`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000ea00  FUN_18000ea00
 * SIG  TypeDescriptor * FUN_18000ea00(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_18000ea00(void)

{
  return &`class_std::vector<unsigned___int64,std::allocator<unsigned___int64>_>___cdecl_DocumentPlacedArt::SetClippingPageBox(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentPlacedArt::PlacedArt_const&___ptr64)>_const&___ptr64,ArtDoc::PageBox)'
          ::__l2::<lambda_2>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 18000ea10  FUN_18000ea10
 * SIG  undefined FUN_18000ea10(undefined8 param_1, void * param_2, longlong param_3)
 * SIZE 0x41
 * ============================================================ */

void FUN_18000ea10(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < (ulonglong)(param_3 << 4)) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 18000ea60  deallocate
 * SIG  undefined deallocate(undefined8 param_1, void * param_2, longlong param_3)
 * SIZE 0x42
 * ============================================================ */

/* Library Function - Multiple Matches With Same Base Name
    public: void __cdecl std::_Parallelism_allocator<unsigned __int64>::deallocate(unsigned __int64
   * __ptr64 const,unsigned __int64) __ptr64
    public: void __cdecl std::allocator<struct CHN * __ptr64>::deallocate(struct CHN * __ptr64 *
   __ptr64 const,unsigned __int64) __ptr64
    public: void __cdecl std::allocator<struct `void __cdecl
   phmap::container_internal::Deallocate<8,class std::allocator<struct std::pair<unsigned long const
   ,struct TPI1::PRECEX * __ptr64> > >(class std::allocator<struct std::pair<unsigned long const
   ,struct TPI1::PRECEX * __ptr64> > * __ptr64,void * __ptr64,unsigned
   __int64)'::`2'::M>::deallocate(struct `void __cdecl phmap::container_internal::Deallocate<8,class
   std::allocator<struct std::pair<unsigned long const ,struct TPI1::PRECEX * __ptr64> > >(class
   std::allocator<struct std::pair<unsigned long const ,struct TPI1::PRECEX * __ptr64> > *
   __ptr64,void * __ptr64,unsigned __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
    public: void __cdecl std::allocator<struct `void __cdecl
   phmap::container_internal::Deallocate<8,class std::allocator<struct std::pair<unsigned long const
   ,struct TYPTYPE * __ptr64> > >(class std::allocator<struct std::pair<unsigned long const ,struct
   TYPTYPE * __ptr64> > * __ptr64,void * __ptr64,unsigned __int64)'::`2'::M>::deallocate(struct
   `void __cdecl phmap::container_internal::Deallocate<8,class std::allocator<struct
   std::pair<unsigned long const ,struct TYPTYPE * __ptr64> > >(class std::allocator<struct
   std::pair<unsigned long const ,struct TYPTYPE * __ptr64> > * __ptr64,void * __ptr64,unsigned
   __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
     16 names - too many to list
   
   Library: Visual Studio 2019 Release */

void deallocate(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < (ulonglong)(param_3 * 8)) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 18000eab0  FUN_18000eab0
 * SIG  ulonglong FUN_18000eab0(undefined8 param_1, ulonglong * param_2)
 * SIZE 0x6d
 * ============================================================ */

ulonglong FUN_18000eab0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x800000000000000) {
    sVar3 = *param_2 * 0x20;
    if (sVar3 < 0x1000) {
      if (sVar3 == 0) {
        return 0;
      }
      uVar2 = FUN_1800148d8(sVar3);
      return uVar2;
    }
    if (sVar3 < sVar3 + 0x27) {
      lVar1 = FUN_1800148d8(sVar3 + 0x27);
      if (lVar1 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(uVar2 - 8) = lVar1;
      return uVar2;
    }
  }
                    /* WARNING: Subroutine does not return */
  FUN_180008ba0();
}


/* ============================================================
 * FUNC 18000eb20  FUN_18000eb20
 * SIG  undefined FUN_18000eb20(longlong * param_1, longlong * param_2)
 * SIZE 0x84
 * ============================================================ */

void FUN_18000eb20(longlong *param_1,longlong *param_2)

{
  void *pvVar1;
  void *_Memory;
  
  if (param_1 != param_2) {
    do {
      if (0xf < (ulonglong)param_1[3]) {
        pvVar1 = (void *)*param_1;
        _Memory = pvVar1;
        if ((0xfff < param_1[3] + 1U) &&
           (_Memory = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(_Memory);
      }
      param_1[2] = 0;
      param_1[3] = 0xf;
      *(undefined1 *)param_1 = 0;
      param_1 = param_1 + 4;
    } while (param_1 != param_2);
  }
  return;
}


/* ============================================================
 * FUNC 18000ebb0  FUN_18000ebb0
 * SIG  undefined8 * FUN_18000ebb0(longlong * param_1, longlong * param_2, undefined8 * param_3)
 * SIZE 0x17f
 * ============================================================ */

undefined8 * FUN_18000ebb0(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  longlong lVar3;
  ulonglong uVar4;
  size_t sVar5;
  longlong *plVar6;
  longlong *plVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  
  lVar2 = *param_1;
  lVar3 = param_1[1] - lVar2 >> 5;
  if (lVar3 == 0x7ffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180008cc0();
  }
  uVar1 = lVar3 + 1;
  uVar4 = param_1[2] - lVar2 >> 5;
  if (uVar4 <= 0x7ffffffffffffff - (uVar4 >> 1)) {
    uVar4 = (uVar4 >> 1) + uVar4;
    uVar8 = uVar1;
    if (uVar1 <= uVar4) {
      uVar8 = uVar4;
    }
    if (uVar8 < 0x800000000000000) {
      sVar5 = uVar8 * 0x20;
      if (sVar5 < 0x1000) {
        if (sVar5 == 0) {
          plVar7 = (longlong *)0x0;
        }
        else {
          plVar7 = (longlong *)FUN_1800148d8(sVar5);
        }
      }
      else {
        if (sVar5 + 0x27 <= sVar5) goto LAB_18000ed26;
        lVar3 = FUN_1800148d8(sVar5 + 0x27);
        if (lVar3 == 0) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        plVar7 = (longlong *)(lVar3 + 0x27U & 0xffffffffffffffe0);
        plVar7[-1] = lVar3;
      }
      puVar9 = (undefined8 *)(((longlong)param_2 - lVar2 & 0xffffffffffffffe0U) + (longlong)plVar7);
      plVar10 = puVar9 + 4;
      FUN_18000ee80(puVar9,param_3);
      plVar6 = (longlong *)param_1[1];
      if (param_2 == plVar6) {
        param_2 = (longlong *)*param_1;
        plVar10 = plVar7;
      }
      else {
        FUN_18000ee00((longlong *)*param_1,param_2,plVar7);
        plVar6 = (longlong *)param_1[1];
      }
      FUN_18000ee00(param_2,plVar6,plVar10);
      FUN_180010260(param_1,(longlong)plVar7,uVar1,uVar8);
      return puVar9;
    }
  }
LAB_18000ed26:
                    /* WARNING: Subroutine does not return */
  FUN_180008ba0();
}


/* ============================================================
 * FUNC 18000ed40  FUN_18000ed40
 * SIG  undefined FUN_18000ed40(longlong * param_1, ulonglong * param_2)
 * SIZE 0xbc
 * ============================================================ */

void FUN_18000ed40(longlong *param_1,ulonglong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *pvVar4;
  longlong *plVar5;
  void *_Memory;
  
  lVar1 = param_1[1];
  lVar2 = *param_1;
  plVar5 = (longlong *)FUN_18000eab0(param_1,param_2);
  FUN_18000ee00((longlong *)*param_1,(longlong *)param_1[1],plVar5);
  uVar3 = *param_2;
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_18000eb20((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar4 = (void *)*param_1;
    _Memory = pvVar4;
    if ((0xfff < (param_1[2] - (longlong)pvVar4 & 0xffffffffffffffe0U)) &&
       (_Memory = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = (longlong)plVar5;
  param_1[1] = (lVar1 - lVar2 & 0xffffffffffffffe0U) + (longlong)plVar5;
  param_1[2] = (longlong)(plVar5 + uVar3 * 4);
  return;
}


/* ============================================================
 * FUNC 18000ee00  FUN_18000ee00
 * SIG  longlong * FUN_18000ee00(longlong * param_1, longlong * param_2, longlong * param_3)
 * SIZE 0x79
 * ============================================================ */

longlong * FUN_18000ee00(longlong *param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  
  if (param_1 != param_2) {
    lVar3 = (longlong)param_3 - (longlong)param_1;
    plVar4 = param_1 + 3;
    do {
      *param_3 = 0;
      param_3[1] = 0;
      *(undefined8 *)(lVar3 + -0x28 + (longlong)(plVar4 + 4)) = 0;
      plVar1 = plVar4 + 1;
      *(undefined8 *)((longlong)plVar4 + lVar3) = 0;
      lVar2 = plVar4[-2];
      *param_3 = plVar4[-3];
      param_3[1] = lVar2;
      lVar2 = *plVar4;
      param_3[2] = plVar4[-1];
      param_3[3] = lVar2;
      plVar4[-1] = 0;
      param_3 = param_3 + 4;
      *plVar4 = 0xf;
      *(undefined1 *)(plVar4 + -3) = 0;
      plVar4 = plVar4 + 4;
    } while (plVar1 != param_2);
  }
  FUN_18000eb20(param_3,param_3);
  return param_3;
}


/* ============================================================
 * FUNC 18000ee80  FUN_18000ee80
 * SIG  undefined8 * FUN_18000ee80(undefined8 * param_1, undefined8 * param_2)
 * SIZE 0x116
 * ============================================================ */

undefined8 * FUN_18000ee80(undefined8 *param_1,undefined8 *param_2)

{
  size_t sVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  longlong lVar5;
  void *_Dst;
  ulonglong uVar6;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar2 = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (0x7fffffffffffffff < uVar2) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 0xf;
  if (uVar2 < 0x10) {
    param_1[2] = uVar2;
    uVar3 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar3;
    return param_1;
  }
  uVar6 = uVar2 | 0xf;
  if (uVar6 < 0x8000000000000000) {
    if (uVar6 < 0x16) {
      uVar6 = 0x16;
    }
    sVar1 = uVar6 + 1;
    if (sVar1 < 0x1000) {
      if (sVar1 != 0) {
        _Dst = (void *)FUN_1800148d8(sVar1);
      }
      goto LAB_18000ef5a;
    }
    uVar4 = uVar6 + 0x28;
    if (uVar4 <= sVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_180008ba0();
    }
  }
  else {
    uVar4 = 0x8000000000000027;
    uVar6 = 0x7fffffffffffffff;
  }
  lVar5 = FUN_1800148d8(uVar4);
  if (lVar5 == 0) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar5 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar5;
LAB_18000ef5a:
  *param_1 = _Dst;
  param_1[2] = uVar2;
  param_1[3] = uVar6;
  memcpy(_Dst,param_2,uVar2 + 1);
  return param_1;
}


/* ============================================================
 * FUNC 18000efa0  FUN_18000efa0
 * SIG  undefined8 * FUN_18000efa0(undefined8 * param_1, longlong * param_2)
 * SIZE 0x127
 * ============================================================ */

undefined8 * FUN_18000efa0(undefined8 *param_1,longlong *param_2)

{
  Entry *pEVar1;
  longlong lVar2;
  ulonglong uVar3;
  Entry *pEVar4;
  Entry *this;
  
  this = (Entry *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  lVar2 = SUB168(SEXT816(-0x7777777777777777) * SEXT816(param_2[1] - *param_2),8) +
          (param_2[1] - *param_2);
  uVar3 = (lVar2 >> 7) - (lVar2 >> 0x3f);
  if (uVar3 != 0) {
    if (0x111111111111111 < uVar3) {
                    /* WARNING: Subroutine does not return */
      FUN_180008cc0();
    }
    uVar3 = uVar3 * 0xf0;
    if (uVar3 < 0x1000) {
      if (uVar3 != 0) {
        this = (Entry *)FUN_1800148d8(uVar3);
      }
    }
    else {
      if (uVar3 + 0x27 <= uVar3) {
                    /* WARNING: Subroutine does not return */
        FUN_180008ba0();
      }
      lVar2 = FUN_1800148d8(uVar3 + 0x27);
      if (lVar2 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      this = (Entry *)(lVar2 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(this + -8) = lVar2;
    }
    *param_1 = this;
    param_1[1] = this;
    param_1[2] = this + uVar3;
    pEVar1 = (Entry *)param_2[1];
    for (pEVar4 = (Entry *)*param_2; pEVar4 != pEVar1; pEVar4 = pEVar4 + 0xf0) {
      ArtDoc::Separation::Entry::Entry(this,pEVar4);
      this = this + 0xf0;
    }
    param_1[1] = this;
  }
  return param_1;
}


/* ============================================================
 * FUNC 18000f0e0  FUN_18000f0e0
 * SIG  undefined FUN_18000f0e0(undefined8 * param_1)
 * SIZE 0x36
 * ============================================================ */

void FUN_18000f0e0(undefined8 *param_1)

{
  Entry *pEVar1;
  Entry *this;
  
  pEVar1 = (Entry *)param_1[1];
  for (this = (Entry *)*param_1; this != pEVar1; this = this + 0xf0) {
    ArtDoc::Separation::Entry::~Entry(this);
  }
  return;
}


/* ============================================================
 * FUNC 18000f130  FUN_18000f130
 * SIG  undefined FUN_18000f130(longlong * param_1)
 * SIZE 0x6a
 * ============================================================ */

void FUN_18000f130(longlong *param_1)

{
  void *pvVar1;
  void *_Memory;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_18000eb20((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffffe0U)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000f1a0  FUN_18000f1a0
 * SIG  undefined FUN_18000f1a0(longlong * param_1)
 * SIZE 0xcd
 * ============================================================ */

void FUN_18000f1a0(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  void *pvVar6;
  longlong lVar7;
  void *_Memory;
  longlong lVar8;
  
  lVar8 = *param_1;
  if (lVar8 != 0) {
    lVar4 = param_1[1];
    for (; lVar8 != lVar4; lVar8 = lVar8 + 0x10) {
      plVar5 = *(longlong **)(lVar8 + 8);
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar1 = plVar5 + 1;
        lVar7 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar2 = (int *)((longlong)plVar5 + 0xc);
          iVar3 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
    }
    pvVar6 = (void *)*param_1;
    _Memory = pvVar6;
    if ((0xfff < (param_1[2] - (longlong)pvVar6 & 0xfffffffffffffff0U)) &&
       (_Memory = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000f280  FUN_18000f280
 * SIG  undefined FUN_18000f280(longlong param_1)
 * SIZE 0x100
 * ============================================================ */

void FUN_18000f280(longlong param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  longlong *plVar4;
  
  plVar4 = *(longlong **)(param_1 + 0x10);
  if (plVar4 != (longlong *)0x0) {
    plVar1 = *(longlong **)(param_1 + 0x18);
    for (; plVar4 != plVar1; plVar4 = plVar4 + 6) {
      if (0xf < (ulonglong)plVar4[3]) {
        pvVar2 = (void *)*plVar4;
        pvVar3 = pvVar2;
        if ((0xfff < plVar4[3] + 1U) &&
           (pvVar3 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_18000f37a;
        free(pvVar3);
      }
      plVar4[2] = 0;
      plVar4[3] = 0xf;
      *(undefined1 *)plVar4 = 0;
    }
    pvVar2 = *(void **)(param_1 + 0x10);
    pvVar3 = pvVar2;
    if ((0xfff < (ulonglong)(((*(longlong *)(param_1 + 0x20) - (longlong)pvVar2) / 0x30) * 0x30)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_18000f37a:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar3);
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
  }
  return;
}


/* ============================================================
 * FUNC 18000f390  PlaceDocument
 * SIG  PlacedArt * PlaceDocument(Content * param_1, Layer * param_2, path * param_3, __uint64 param_4, PlaceParameters * param_5, Anchor param_6, TransformationBase<YAGL::MilliPointCoordinateSystem> * param_7)
 * SIZE 0xe6d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class DocumentPlacedArt::PlacedArt const * __ptr64 __cdecl DocumentPlacedArt::PlaceDocument(class
   ArtDoc::Content & __ptr64,class ArtDoc::Layer * __ptr64,class boost::filesystem::path const &
   __ptr64,unsigned __int64,struct DocumentPlacedArt::PlaceParameters const & __ptr64,enum
   YAGL::Anchor,class YAGL::TransformationBase<struct YAGL::MilliPointCoordinateSystem> const &
   __ptr64) */

PlacedArt * __cdecl
DocumentPlacedArt::PlaceDocument
          (Content *param_1,Layer *param_2,path *param_3,__uint64 param_4,PlaceParameters *param_5,
          Anchor param_6,TransformationBase<YAGL::MilliPointCoordinateSystem> *param_7)

{
  int *piVar1;
  longlong *plVar2;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar3;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar4;
  Entry *pEVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  longlong lVar12;
  longlong *plVar13;
  int iVar14;
  Document *pDVar15;
  longlong *plVar16;
  PlacedArt *this;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar17;
  undefined8 uVar18;
  Content *pCVar19;
  undefined8 *puVar20;
  ContentObject *this_00;
  Separations *this_01;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *_Buf2;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *_Buf1;
  ErrorReporter *pEVar21;
  longlong *plVar22;
  void *pvVar23;
  Entry *this_02;
  void *pvVar24;
  Entry *this_03;
  undefined4 uVar25;
  undefined4 uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  undefined1 auStack_5d8 [32];
  PlaceParameters local_5b8;
  PlaceParameters *local_5a8;
  double dStack_5a0;
  FormPaint *local_598;
  longlong *plStack_590;
  longlong *local_588;
  longlong *plStack_580;
  longlong *local_578;
  Document *local_570;
  double dStack_560;
  undefined8 uStack_550;
  undefined1 local_538 [8];
  undefined4 local_530;
  undefined4 uStack_52c;
  double dStack_528;
  undefined4 local_520;
  undefined4 uStack_51c;
  undefined4 uStack_518;
  undefined4 uStack_514;
  double local_508;
  double local_4f8;
  Layer *local_4e8;
  Content *local_4e0;
  Layer *local_4d8;
  void *local_4d0;
  void *pvStack_4c8;
  longlong local_4c0;
  Content *local_4b8;
  longlong *local_4b0;
  Entry *local_4a8;
  Entry *local_4a0;
  char local_490;
  void *local_488;
  undefined8 local_480;
  longlong lStack_478;
  double local_470;
  double dStack_468;
  double local_460;
  double dStack_458;
  double dStack_448;
  double dStack_438;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_430 [24];
  FormPaint local_418 [24];
  char local_400;
  undefined1 local_3f8 [16];
  undefined4 local_3e8;
  undefined4 uStack_3e4;
  double dStack_3e0;
  undefined1 local_3d8 [16];
  undefined4 local_3c8;
  undefined4 uStack_3c4;
  double dStack_3c0;
  ActionGroupCreator local_388 [16];
  undefined4 local_378;
  undefined4 uStack_374;
  double dStack_370;
  undefined4 local_368;
  undefined4 uStack_364;
  double dStack_360;
  undefined4 local_358;
  undefined4 uStack_354;
  double dStack_350;
  longlong local_348 [3];
  undefined1 local_330 [16];
  undefined1 local_320 [16];
  undefined4 local_310;
  undefined4 uStack_30c;
  double dStack_308;
  undefined4 local_300;
  undefined4 uStack_2fc;
  double dStack_2f8;
  undefined4 local_2f0;
  undefined4 uStack_2ec;
  double dStack_2e8;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_2e0 [24];
  undefined8 local_2c8 [3];
  undefined8 local_2b0 [3];
  Document local_298 [8];
  longlong *local_290;
  undefined4 local_280;
  undefined4 uStack_27c;
  double dStack_278;
  undefined4 local_270;
  undefined4 uStack_26c;
  double dStack_268;
  undefined4 local_260;
  undefined4 uStack_25c;
  double dStack_258;
  undefined4 local_250;
  undefined4 uStack_24c;
  double dStack_248;
  double dStack_238;
  undefined4 local_230;
  undefined4 uStack_22c;
  double dStack_228;
  undefined1 local_210 [16];
  undefined4 local_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 local_1e0;
  undefined4 uStack_1dc;
  double dStack_1d8;
  undefined1 local_1c0 [16];
  undefined1 local_1b0 [16];
  undefined4 local_1a0;
  undefined4 uStack_19c;
  double dStack_198;
  undefined4 local_190;
  undefined4 uStack_18c;
  double dStack_188;
  undefined1 local_180 [16];
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  PlacedArtActionError local_158 [64];
  undefined1 local_118 [16];
  longlong *local_108;
  longlong *plStack_100;
  longlong local_f8;
  longlong local_e8 [7];
  longlong *local_b0;
  ulonglong local_a8;
  
                    /* 0xf390  45
                       ?PlaceDocument@DocumentPlacedArt@@YAPEBVPlacedArt@1@AEAVContent@ArtDoc@@PEAVLayer@4@AEBVpath@filesystem@boost@@_KAEBUPlaceParameters@1@W4Anchor@YAGL@@AEBV?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  local_a8 = DAT_1800270c0 ^ (ulonglong)auStack_5d8;
  local_5a8 = param_5;
  local_4e8 = param_2;
  local_4e0 = param_1;
  local_4d8 = param_2;
  local_4b8 = param_1;
  pDVar15 = ArtDoc::Content::GetDocument(param_1);
  local_598 = (FormPaint *)0x0;
  plStack_590 = (longlong *)0x0;
  local_5b8 = param_5[4];
  local_570 = pDVar15;
  plVar16 = (longlong *)
            DocumentEdit::MakeReferencePage
                      (local_298,(path *)pDVar15,(__uint64)param_3,SUB81(param_4,0));
  plVar2 = plStack_590;
  local_598 = (FormPaint *)*plVar16;
  plVar22 = (longlong *)plVar16[1];
  *plVar16 = 0;
  plVar16[1] = 0;
  if (plStack_590 != (longlong *)0x0) {
    LOCK();
    plVar16 = plStack_590 + 1;
    lVar12 = *plVar16;
    *(int *)plVar16 = (int)*plVar16 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      puVar20 = (undefined8 *)*plStack_590;
      plStack_590 = plVar22;
      (*(code *)*puVar20)(plVar2);
      LOCK();
      piVar1 = (int *)((longlong)plVar2 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      plVar22 = plStack_590;
      if (iVar14 == 1) {
        (**(code **)(*plVar2 + 8))(plVar2);
        plVar22 = plStack_590;
      }
    }
  }
  plStack_590 = plVar22;
  if (local_290 != (longlong *)0x0) {
    LOCK();
    plVar22 = local_290 + 1;
    lVar12 = *plVar22;
    *(int *)plVar22 = (int)*plVar22 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      (**(code **)*local_290)(local_290);
      LOCK();
      piVar1 = (int *)((longlong)local_290 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        (**(code **)(*local_290 + 8))(local_290);
      }
    }
  }
  if (local_598 == (FormPaint *)0x0) {
    PlacedArtActionError::PlacedArtActionError(local_158,1);
    pDVar15 = ArtDoc::Content::GetDocument(param_1);
    pEVar21 = ArtDoc::Document::GetErrorReporter(pDVar15);
    (**(code **)(*(longlong *)pEVar21 + 0x10))(pEVar21,local_158);
    ArtSys::Core::Error::~Error((Error *)local_158);
    plVar22 = plStack_590;
    if (plStack_590 != (longlong *)0x0) {
      LOCK();
      plVar2 = plStack_590 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 == 1) {
        (**(code **)*plStack_590)(plStack_590);
        LOCK();
        piVar1 = (int *)((longlong)plVar22 + 0xc);
        iVar14 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar22 + 8))(plVar22);
        }
      }
    }
    return (PlacedArt *)0x0;
  }
  local_4d8 = (Layer *)FUN_1800148d8(0x388);
  if (local_4d8 == (Layer *)0x0) {
    this = (PlacedArt *)0x0;
  }
  else {
    this = (PlacedArt *)
           PlacedArt::PlacedArt
                     ((PlacedArt *)local_4d8,(shared_ptr<ArtPaint::FormPaint_const_> *)&local_598,
                      (PageBox *)param_5);
  }
  local_570 = (Document *)this;
  ArtDoc::ActionGroupCreator::ActionGroupCreator(local_388,pDVar15,false,false);
  DocumentEdit::GetHalftoneSets((FormPaint *)&local_4d0);
  pvVar23 = pvStack_4c8;
  for (pvVar24 = local_4d0; pvVar24 != pvVar23; pvVar24 = (void *)((longlong)pvVar24 + 0x10)) {
    DocumentEdit::AddHalftoneSet((shared_ptr<class_ArtDoc::HalftoneSet> *)&local_4b8);
    plVar22 = local_4b0;
    if (local_4b0 != (longlong *)0x0) {
      LOCK();
      plVar2 = local_4b0 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 == 1) {
        (**(code **)*local_4b0)(local_4b0);
        LOCK();
        piVar1 = (int *)((longlong)plVar22 + 0xc);
        iVar14 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar22 + 8))(plVar22);
        }
      }
    }
  }
  DocumentEdit::GetSeparationInfo(local_418);
  if (local_400 != '\0') {
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    FUN_18000efa0((undefined8 *)local_430,(longlong *)pvVar17);
    uVar18 = ArtDoc::Separation::MergeSeparationInfo(local_2e0,local_430);
    ArtDoc::Document::SetSeparationInfo(pDVar15,uVar18);
    pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
    ArtDoc::Content::Cache(pCVar19);
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    FUN_18000efa0(local_348,(longlong *)pvVar17);
    puVar20 = FUN_18000efa0(local_2c8,(longlong *)local_430);
    ArtDoc::Document::SetSeparationInfo(pDVar15,puVar20);
    puVar20 = FUN_18000efa0(local_2b0,local_348);
    DocumentEdit::SetSeparationInfo(pDVar15,puVar20);
    FUN_180010300(local_348);
    FUN_180010300((longlong *)local_430);
  }
  if (local_400 != '\0') {
    FUN_180010300((longlong *)local_418);
  }
  this_00 = PlacedArt::GetClippingObject(this);
  ArtDoc::ContentObject::GetBoundingBox(this_00,(BoxKind)local_538);
  dStack_560 = 0.0;
  uStack_550 = 0.0;
  switch(param_6) {
  case 0:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518) + local_4f8;
    dStack_238 = dStack_528;
    local_2f0 = local_520;
    uStack_2ec = uStack_51c;
    local_230 = local_520;
    uStack_22c = uStack_51c;
    dStack_560 = dStack_528;
    dStack_2e8 = uStack_550;
    dStack_228 = uStack_550;
    break;
  case 1:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518) + local_4f8;
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_310 = local_530;
    uStack_30c = uStack_52c;
    local_260 = local_530;
    uStack_25c = uStack_52c;
    local_300 = local_520;
    uStack_2fc = uStack_51c;
    local_250 = local_520;
    uStack_24c = uStack_51c;
    dStack_308 = dStack_560;
    dStack_2f8 = uStack_550;
    dStack_258 = dStack_560;
    dStack_248 = uStack_550;
    break;
  case 2:
    uVar18 = CONCAT44(uStack_51c,local_520);
    auVar10._8_4_ = uStack_518;
    auVar10._0_8_ = uVar18;
    auVar10._12_4_ = uStack_514;
    uStack_550 = auVar10._8_8_ + local_4f8;
    uVar26 = (undefined4)((ulonglong)uStack_550 >> 0x20);
    dStack_528 = dStack_528 + local_508;
    uVar25 = (undefined4)((ulonglong)dStack_528 >> 0x20);
    local_330._8_4_ = SUB84(dStack_528,0);
    local_330._0_8_ = CONCAT44(uStack_52c,local_530);
    local_330._12_4_ = uVar25;
    local_1c0._8_4_ = SUB84(dStack_528,0);
    local_1c0._0_8_ = CONCAT44(uStack_52c,local_530);
    local_1c0._12_4_ = uVar25;
    local_320._8_4_ = SUB84(uStack_550,0);
    local_320._0_8_ = uVar18;
    local_320._12_4_ = uVar26;
    local_1b0._8_4_ = SUB84(uStack_550,0);
    local_1b0._0_8_ = uVar18;
    local_1b0._12_4_ = uVar26;
    goto LAB_18000f825;
  case 3:
    uVar18 = CONCAT44(uStack_51c,local_520);
    auVar11._8_4_ = uStack_518;
    auVar11._0_8_ = uVar18;
    auVar11._12_4_ = uStack_514;
    uStack_550 = local_4f8 * _DAT_180018e08 + auVar11._8_8_;
    uVar25 = (undefined4)((ulonglong)uStack_550 >> 0x20);
    local_3f8._8_4_ = SUB84(uStack_550,0);
    local_3f8._0_8_ = uVar18;
    local_3f8._12_4_ = uVar25;
    local_210._8_4_ = SUB84(uStack_550,0);
    local_210._0_8_ = uVar18;
    local_210._12_4_ = uVar25;
LAB_18000f825:
    dStack_560 = dStack_528;
    break;
  case 4:
    uStack_550 = local_4f8 * _DAT_180018e08 + (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_3c8 = local_530;
    uStack_3c4 = uStack_52c;
    local_1a0 = local_530;
    uStack_19c = uStack_52c;
    local_378 = local_520;
    uStack_374 = uStack_51c;
    local_190 = local_520;
    uStack_18c = uStack_51c;
    dStack_3c0 = dStack_560;
    dStack_370 = uStack_550;
    dStack_198 = dStack_560;
    dStack_188 = uStack_550;
    break;
  case 5:
    uStack_550 = local_4f8 * _DAT_180018e08 + (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = dStack_528 + local_508;
    local_368 = local_530;
    uStack_364 = uStack_52c;
    local_280 = local_530;
    uStack_27c = uStack_52c;
    local_358 = local_520;
    uStack_354 = uStack_51c;
    local_270 = local_520;
    uStack_26c = uStack_51c;
    dStack_360 = dStack_560;
    dStack_350 = uStack_550;
    dStack_278 = dStack_560;
    dStack_268 = uStack_550;
    break;
  case 6:
    local_1f0 = local_520;
    uStack_1ec = uStack_51c;
    uStack_1e8 = uStack_518;
    uStack_1e4 = uStack_514;
    goto LAB_18000f998;
  case 7:
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_3e8 = local_530;
    uStack_3e4 = uStack_52c;
    local_1e0 = local_530;
    uStack_1dc = uStack_52c;
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518);
    dStack_3e0 = dStack_560;
    dStack_1d8 = dStack_560;
    break;
  case 8:
    dStack_528 = dStack_528 + local_508;
    uVar25 = (undefined4)((ulonglong)dStack_528 >> 0x20);
    local_3d8._8_4_ = SUB84(dStack_528,0);
    local_3d8._0_8_ = CONCAT44(uStack_52c,local_530);
    local_3d8._12_4_ = uVar25;
    local_180._8_4_ = SUB84(dStack_528,0);
    local_180._0_8_ = CONCAT44(uStack_52c,local_530);
    local_180._12_4_ = uVar25;
    local_170 = local_520;
    uStack_16c = uStack_51c;
    uStack_168 = uStack_518;
    uStack_164 = uStack_514;
LAB_18000f998:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = dStack_528;
  }
  uVar27 = SUB84(uStack_550,0) ^ _DAT_180018e10;
  uVar28 = (uint)((ulonglong)uStack_550 >> 0x20) ^ _UNK_180018e14;
  uVar29 = SUB84(dStack_560,0) ^ _DAT_180018e10;
  uVar30 = (uint)((ulonglong)dStack_560 >> 0x20) ^ _UNK_180018e14;
  dVar6 = *(double *)param_7;
  dVar7 = *(double *)(param_7 + 8);
  dVar8 = *(double *)(param_7 + 0x10);
  dVar9 = *(double *)(param_7 + 0x18);
  local_470 = dVar8 * 0.0 + dVar6;
  dStack_468 = dVar9 * 0.0 + dVar7;
  local_460 = dVar6 * 0.0 + dVar8;
  dStack_458 = dVar7 * 0.0 + dVar9;
  dStack_448 = *(double *)(param_7 + 0x28) +
               (double)CONCAT44(uVar28,uVar27) * dVar8 + (double)CONCAT44(uVar30,uVar29) * dVar6;
  dStack_5a0 = (double)CONCAT44(uVar28,uVar27) * dVar9 + (double)CONCAT44(uVar30,uVar29) * dVar7;
  dStack_438 = dStack_5a0 + *(double *)(param_7 + 0x38);
  ArtDoc::Transformable::SetTransformation
            ((Transformable *)this,
             (TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_470,7);
  local_570 = (Document *)0x0;
  if (local_4e8 == (Layer *)0x0) {
    DocumentEdit::InsertNewObjectOnTop((ContentObject *)this,local_4e0,true);
  }
  else {
    DocumentEdit::InsertNewObjectOnTop((ContentObject *)this,(Group *)local_4e8,true);
  }
  pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
  this_01 = ArtDoc::Content::GetSeparations(pCVar19);
  ArtDoc::Separations::GetList(this_01,SUB81(local_118,0));
  local_588 = (longlong *)0x0;
  plStack_580 = (longlong *)0x0;
  local_578 = (longlong *)0x0;
  local_5a8 = (PlaceParameters *)(((longlong)plStack_100 - (longlong)local_108) / 0x30);
  plVar22 = plStack_580;
  plVar2 = local_108;
  plVar16 = plStack_100;
  if (local_5a8 != (PlaceParameters *)0x0) {
    if ((PlaceParameters *)0x7ffffffffffffff < local_5a8) {
                    /* WARNING: Subroutine does not return */
      FUN_180008cc0();
    }
    FUN_18000ed40((longlong *)&local_588,(ulonglong *)&local_5a8);
    plVar22 = plStack_580;
    plVar2 = local_108;
    plVar16 = plStack_100;
  }
  for (; plVar13 = plStack_100, plVar2 != plStack_100; plVar2 = plVar2 + 6) {
    plStack_100 = plVar16;
    if (((*(uint *)(plVar2 + 5) | *(uint *)((longlong)plVar2 + 0x24) | *(uint *)(plVar2 + 4)) &
        0xfffffffd) == 0) {
      if (plVar22 == local_578) {
        FUN_18000ebb0((longlong *)&local_588,plVar22,plVar2);
        plVar22 = plStack_580;
      }
      else {
        FUN_18000ee80(plVar22,plVar2);
        plStack_580 = plStack_580 + 4;
        plVar22 = plStack_580;
      }
    }
    plVar16 = plStack_100;
    plStack_100 = plVar13;
  }
  plStack_100 = plVar16;
  if (local_588 != plVar22) {
    local_b0 = (longlong *)0x0;
    pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
    DocumentEditSeparations::RemoveSeparations
              ((Content *)&local_488,
               (vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>
                *)pCVar19,(function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> *)&local_588
              );
    if (local_488 != (void *)0x0) {
      pvVar24 = local_488;
      if ((0xfff < (lStack_478 - (longlong)local_488 & 0xfffffffffffffff0U)) &&
         (pvVar24 = *(void **)((longlong)local_488 + -8),
         0x1f < (ulonglong)((longlong)local_488 + (-8 - (longlong)pvVar24)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar24);
      local_488 = (void *)0x0;
      local_480 = 0;
      lStack_478 = 0;
    }
    if (local_b0 != (longlong *)0x0) {
      (**(code **)(*local_b0 + 0x20))
                (local_b0,CONCAT71((int7)((ulonglong)local_e8 >> 8),local_b0 != local_e8));
    }
  }
  DocumentEdit::GetSeparationInfo((FormPaint *)&local_4a8);
  if (local_490 != '\0') {
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    pEVar5 = *(Entry **)(pvVar17 + 8);
    this_02 = local_4a8;
    for (this_03 = *(Entry **)pvVar17; this_03 != pEVar5; this_03 = this_03 + 0xf0) {
      if (this_02 == local_4a0) goto LAB_18000ff10;
      _Buf2 = ArtDoc::Separation::Entry::GetName(this_02);
      _Buf1 = ArtDoc::Separation::Entry::GetName(this_03);
      pbVar3 = _Buf2 + 0x10;
      if (0xf < *(ulonglong *)(_Buf2 + 0x18)) {
        _Buf2 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)_Buf2;
      }
      pbVar4 = _Buf1 + 0x10;
      if (0xf < *(ulonglong *)(_Buf1 + 0x18)) {
        _Buf1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)_Buf1;
      }
      if ((*(size_t *)pbVar4 == *(size_t *)pbVar3) &&
         (iVar14 = memcmp(_Buf1,_Buf2,*(size_t *)pbVar4), iVar14 == 0)) {
        this_02 = this_02 + 0xf0;
      }
    }
    if (this_02 != local_4a0) {
      ReportPlacedArtActionError((ContentObject *)this,0);
    }
  }
LAB_18000ff10:
  if (local_490 != '\0') {
    FUN_180010300((longlong *)&local_4a8);
  }
  if (local_588 != (longlong *)0x0) {
    FUN_18000eb20(local_588,plStack_580);
    plVar22 = local_588;
    if ((0xfff < ((longlong)local_578 - (longlong)local_588 & 0xffffffffffffffe0U)) &&
       (plVar22 = (longlong *)local_588[-1],
       0x1f < (ulonglong)((longlong)local_588 + (-8 - (longlong)plVar22)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar22);
    local_588 = (longlong *)0x0;
    plStack_580 = (longlong *)0x0;
    local_578 = (longlong *)0x0;
  }
  if (local_108 != (longlong *)0x0) {
    plVar22 = local_108;
    if (local_108 != plStack_100) {
      do {
        if (0xf < (ulonglong)plVar22[3]) {
          pvVar24 = (void *)*plVar22;
          pvVar23 = pvVar24;
          if ((0xfff < plVar22[3] + 1U) &&
             (pvVar23 = *(void **)((longlong)pvVar24 + -8),
             0x1f < (ulonglong)((longlong)pvVar24 + (-8 - (longlong)pvVar23)))) goto LAB_18001004e;
          free(pvVar23);
        }
        plVar22[2] = 0;
        plVar22[3] = 0xf;
        *(undefined1 *)plVar22 = 0;
        plVar22 = plVar22 + 6;
      } while (plVar22 != plStack_100);
    }
    plVar22 = local_108;
    if ((0xfff < (ulonglong)(((local_f8 - (longlong)local_108) / 0x30) * 0x30)) &&
       (plVar22 = (longlong *)local_108[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_108 + (-8 - (longlong)plVar22)))) {
LAB_18001004e:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar22);
    local_108 = (longlong *)0x0;
    plStack_100 = (longlong *)0x0;
    local_f8 = 0;
  }
  if (local_4d0 != (void *)0x0) {
    pvVar24 = local_4d0;
    if (local_4d0 != pvStack_4c8) {
      do {
        plVar22 = *(longlong **)((longlong)pvVar24 + 8);
        if (plVar22 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar22 + 1;
          lVar12 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar12 == 1) {
            (**(code **)*plVar22)(plVar22);
            LOCK();
            piVar1 = (int *)((longlong)plVar22 + 0xc);
            iVar14 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar14 == 1) {
              (**(code **)(*plVar22 + 8))(plVar22);
            }
          }
        }
        pvVar24 = (void *)((longlong)pvVar24 + 0x10);
      } while (pvVar24 != pvStack_4c8);
    }
    pvVar24 = local_4d0;
    if ((0xfff < (local_4c0 - (longlong)local_4d0 & 0xfffffffffffffff0U)) &&
       (pvVar24 = *(void **)((longlong)local_4d0 + -8),
       0x1f < (ulonglong)((longlong)local_4d0 + (-8 - (longlong)pvVar24)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar24);
    local_4d0 = (void *)0x0;
    pvStack_4c8 = (void *)0x0;
    local_4c0 = 0;
  }
  ArtDoc::ActionGroupCreator::~ActionGroupCreator(local_388);
  plVar22 = plStack_590;
  if (plStack_590 != (longlong *)0x0) {
    LOCK();
    plVar2 = plStack_590 + 1;
    lVar12 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      (**(code **)*plStack_590)(plStack_590);
      LOCK();
      piVar1 = (int *)((longlong)plVar22 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        (**(code **)(*plVar22 + 8))(plVar22);
      }
    }
  }
  return this;
}


/* ============================================================
 * FUNC 180010260  FUN_180010260
 * SIG  undefined FUN_180010260(longlong * param_1, longlong param_2, longlong param_3, longlong param_4)
 * SIZE 0x9c
 * ============================================================ */

void FUN_180010260(longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  void *pvVar1;
  void *_Memory;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_18000eb20((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffffe0U)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = param_2;
  param_1[1] = param_3 * 0x20 + param_2;
  param_1[2] = param_4 * 0x20 + param_2;
  return;
}


/* ============================================================
 * FUNC 180010300  FUN_180010300
 * SIG  undefined FUN_180010300(longlong * param_1)
 * SIZE 0xb7
 * ============================================================ */

void FUN_180010300(longlong *param_1)

{
  Entry *pEVar1;
  void *pvVar2;
  longlong lVar3;
  Entry *this;
  void *_Memory;
  
  this = (Entry *)*param_1;
  if (this != (Entry *)0x0) {
    pEVar1 = (Entry *)param_1[1];
    for (; this != pEVar1; this = this + 0xf0) {
      ArtDoc::Separation::Entry::~Entry(this);
    }
    pvVar2 = (void *)*param_1;
    lVar3 = SUB168(SEXT816(-0x7777777777777777) * SEXT816(param_1[2] - (longlong)pvVar2),8) +
            (param_1[2] - (longlong)pvVar2);
    _Memory = pvVar2;
    if ((0xfff < (ulonglong)(((lVar3 >> 7) - (lVar3 >> 0x3f)) * 0xf0)) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 1800103c0  FUN_1800103c0
 * SIG  undefined FUN_1800103c0(undefined8 param_1, void * param_2, longlong param_3)
 * SIZE 0x41
 * ============================================================ */

void FUN_1800103c0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < (ulonglong)(param_3 << 5)) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


/* ============================================================
 * FUNC 180010410  FUN_180010410
 * SIG  undefined8 FUN_180010410(undefined8 param_1)
 * SIZE 0x16c
 * ============================================================ */

undefined8 FUN_180010410(undefined8 param_1)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  Type TVar6;
  ulonglong uVar7;
  Fillable *this;
  shared_ptr<ArtPaint::Paint_const_> *psVar8;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  FormPaint local_128 [280];
  char local_10;
  
  uVar7 = __RTDynamicCast(param_1,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                          &ArtDoc::Image::RTTI_Type_Descriptor,0);
  if (uVar7 == 0) {
    uVar7 = __RTDynamicCast(param_1,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                            &DocumentPlacedArt::PlacedArt::RTTI_Type_Descriptor,0);
    if (uVar7 == 0) {
      this = (Fillable *)
             __RTDynamicCast(param_1,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                             &ArtDoc::Path::RTTI_Type_Descriptor,0);
      uVar7 = 0;
      if (this != (Fillable *)0x0) {
        psVar8 = ArtDoc::Fillable::GetFillPaint(this);
        TVar6 = ArtPaint::GetType(psVar8);
        uVar7 = CONCAT44(extraout_var,TVar6);
        if (TVar6 == 10) {
          psVar8 = ArtDoc::Fillable::GetFillPaint(this);
          if (*(longlong *)(psVar8 + 8) != 0) {
            LOCK();
            piVar1 = (int *)(*(longlong *)(psVar8 + 8) + 8);
            *piVar1 = *piVar1 + 1;
            UNLOCK();
          }
          plVar5 = *(longlong **)(psVar8 + 8);
          uVar7 = DocumentEdit::GetLink(local_128);
          if (local_10 != '\0') {
            DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
            uVar7 = extraout_RAX;
            if (plVar5 != (longlong *)0x0) {
              LOCK();
              puVar2 = (uint *)(plVar5 + 1);
              uVar3 = *puVar2;
              uVar7 = (ulonglong)uVar3;
              *puVar2 = *puVar2 - 1;
              UNLOCK();
              if (uVar3 == 1) {
                uVar7 = (**(code **)*plVar5)(plVar5);
                LOCK();
                piVar1 = (int *)((longlong)plVar5 + 0xc);
                iVar4 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar4 == 1) {
                  uVar7 = (**(code **)(*plVar5 + 8))(plVar5);
                }
              }
            }
            goto LAB_180010525;
          }
          if (plVar5 != (longlong *)0x0) {
            LOCK();
            puVar2 = (uint *)(plVar5 + 1);
            uVar3 = *puVar2;
            uVar7 = (ulonglong)uVar3;
            *puVar2 = *puVar2 - 1;
            UNLOCK();
            if (uVar3 == 1) {
              uVar7 = (**(code **)*plVar5)(plVar5);
              LOCK();
              piVar1 = (int *)((longlong)plVar5 + 0xc);
              iVar4 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar4 == 1) {
                uVar7 = (**(code **)(*plVar5 + 8))(plVar5);
              }
            }
          }
        }
      }
      return uVar7 & 0xffffffffffffff00;
    }
  }
LAB_180010525:
  return CONCAT71((int7)(uVar7 >> 8),1);
}


/* ============================================================
 * FUNC 180010580  FUN_180010580
 * SIG  undefined8 * FUN_180010580(undefined8 * param_1, void * param_2, void * param_3)
 * SIZE 0x137
 * ============================================================ */

undefined8 * FUN_180010580(undefined8 *param_1,void *param_2,void *param_3)

{
  size_t sVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  ulonglong _Size;
  void *_Dst;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_2 == param_3) {
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  _Size = (longlong)param_3 - (longlong)param_2;
  if (0x7fffffffffffffff < _Size) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 0xf;
  if (_Size < 0x10) {
    param_1[2] = _Size;
    memcpy(param_1,param_2,_Size);
    *(undefined1 *)(_Size + (longlong)param_1) = 0;
    return param_1;
  }
  uVar2 = _Size | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    sVar1 = uVar2 + 1;
    if (sVar1 < 0x1000) {
      if (sVar1 != 0) {
        _Dst = (void *)FUN_1800148d8(sVar1);
      }
      goto LAB_180010672;
    }
    uVar3 = uVar2 + 0x28;
    if (uVar3 <= sVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_180008ba0();
    }
  }
  else {
    uVar3 = 0x8000000000000027;
    uVar2 = 0x7fffffffffffffff;
  }
  lVar4 = FUN_1800148d8(uVar3);
  if (lVar4 == 0) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar4;
LAB_180010672:
  *param_1 = _Dst;
  param_1[2] = _Size;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,_Size);
  *(undefined1 *)((longlong)_Dst + _Size) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 1800106c0  FUN_1800106c0
 * SIG  undefined FUN_1800106c0(undefined8 * param_1, void * param_2, ulonglong param_3)
 * SIZE 0x12d
 * ============================================================ */

void FUN_1800106c0(undefined8 *param_1,void *param_2,ulonglong param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  size_t sVar3;
  void *_Dst;
  
  if (0x7ffffffffffffffe < param_3) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 7;
  if (param_3 < 8) {
    param_1[2] = param_3;
    memcpy(param_1,param_2,param_3 * 2);
    *(undefined2 *)(param_3 * 2 + (longlong)param_1) = 0;
    return;
  }
  uVar1 = param_3 | 7;
  if (uVar1 < 0x7fffffffffffffff) {
    if (uVar1 < 10) {
      uVar1 = 10;
    }
    if (0x7fffffffffffffff < uVar1 + 1) goto LAB_1800107ea;
    sVar3 = (uVar1 + 1) * 2;
    if (sVar3 < 0x1000) {
      if (sVar3 == 0) {
        _Dst = (void *)0x0;
      }
      else {
        _Dst = (void *)FUN_1800148d8(sVar3);
      }
      goto LAB_1800107ab;
    }
  }
  else {
    sVar3 = 0xfffffffffffffffe;
    uVar1 = 0x7ffffffffffffffe;
  }
  if (sVar3 < sVar3 + 0x27) {
    lVar2 = FUN_1800148d8(sVar3 + 0x27);
    if (lVar2 == 0) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar2;
LAB_1800107ab:
    param_1[2] = param_3;
    *param_1 = _Dst;
    param_1[3] = uVar1;
    memcpy(_Dst,param_2,param_3 * 2);
    *(undefined2 *)(param_3 * 2 + (longlong)_Dst) = 0;
    return;
  }
LAB_1800107ea:
                    /* WARNING: Subroutine does not return */
  FUN_180008ba0();
}


/* ============================================================
 * FUNC 1800107f0  FUN_1800107f0
 * SIG  undefined FUN_1800107f0(longlong * param_1, longlong * param_2)
 * SIZE 0x31
 * ============================================================ */

void FUN_1800107f0(longlong *param_1,longlong *param_2)

{
  if (param_1 != param_2) {
    do {
      FUN_18000d160(param_1);
      param_1 = param_1 + 4;
    } while (param_1 != param_2);
  }
  return;
}


/* ============================================================
 * FUNC 180010830  FUN_180010830
 * SIG  undefined8 * FUN_180010830(longlong * param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x1ee
 * ============================================================ */

undefined8 * FUN_180010830(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  longlong lVar2;
  longlong *plVar3;
  void *pvVar4;
  ulonglong uVar5;
  void *_Memory;
  undefined8 *puVar6;
  ulonglong uVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  longlong lVar11;
  ulonglong uVar12;
  
  lVar2 = *param_1;
  lVar11 = param_1[1] - lVar2 >> 5;
  if (lVar11 == 0x7ffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180008cc0();
  }
  uVar12 = lVar11 + 1;
  uVar5 = param_1[2] - lVar2 >> 5;
  if (0x7ffffffffffffff - (uVar5 >> 1) < uVar5) {
LAB_180010a15:
                    /* WARNING: Subroutine does not return */
    FUN_180008ba0();
  }
  uVar5 = (uVar5 >> 1) + uVar5;
  uVar7 = uVar12;
  if (uVar12 <= uVar5) {
    uVar7 = uVar5;
  }
  if (0x7ffffffffffffff < uVar7) goto LAB_180010a15;
  uVar5 = uVar7 * 0x20;
  if (uVar5 < 0x1000) {
    if (uVar5 == 0) {
      puVar10 = (undefined8 *)0x0;
    }
    else {
      puVar10 = (undefined8 *)FUN_1800148d8(uVar5);
    }
  }
  else {
    if (uVar5 + 0x27 <= uVar5) goto LAB_180010a15;
    lVar11 = FUN_1800148d8(uVar5 + 0x27);
    if (lVar11 == 0) goto LAB_180010a0e;
    puVar10 = (undefined8 *)(lVar11 + 0x27U & 0xffffffffffffffe0);
    puVar10[-1] = lVar11;
  }
  puVar1 = (undefined8 *)(((longlong)param_2 - lVar2 & 0xffffffffffffffe0U) + (longlong)puVar10);
  puVar8 = puVar1 + 4;
  FUN_18000c940(puVar1,param_3);
  puVar6 = (undefined8 *)param_1[1];
  if (param_2 == puVar6) {
    param_2 = (undefined8 *)*param_1;
    puVar8 = puVar10;
  }
  else {
    FUN_1800111c0((undefined8 *)*param_1,param_2,puVar10);
    puVar6 = (undefined8 *)param_1[1];
  }
  FUN_1800111c0(param_2,puVar6,puVar8);
  plVar9 = (longlong *)*param_1;
  if (plVar9 != (longlong *)0x0) {
    plVar3 = (longlong *)param_1[1];
    for (; plVar9 != plVar3; plVar9 = plVar9 + 4) {
      FUN_18000d160(plVar9);
    }
    pvVar4 = (void *)*param_1;
    _Memory = pvVar4;
    if ((0xfff < (param_1[2] - (longlong)pvVar4 & 0xffffffffffffffe0U)) &&
       (_Memory = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)_Memory)))) {
LAB_180010a0e:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = (longlong)puVar10;
  param_1[1] = (longlong)(puVar10 + uVar12 * 4);
  param_1[2] = (longlong)(puVar10 + uVar7 * 4);
  return puVar1;
}


/* ============================================================
 * FUNC 180010a30  FUN_180010a30
 * SIG  undefined FUN_180010a30(undefined8 param_1, undefined8 param_2, longlong * param_3)
 * SIZE 0x76
 * ============================================================ */

void FUN_180010a30(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_180010a30(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_1800113d0(param_3 + 4);
    free(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}


/* ============================================================
 * FUNC 180010ab0  FUN_180010ab0
 * SIG  longlong * FUN_180010ab0(longlong * param_1, longlong * param_2, longlong * param_3, undefined8 * param_4)
 * SIZE 0x2fd
 * ============================================================ */

longlong * FUN_180010ab0(longlong *param_1,longlong *param_2,longlong *param_3,undefined8 *param_4)

{
  char cVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  int iVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong lVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  undefined8 *_Buf2;
  longlong *plVar10;
  ulonglong _Size;
  undefined8 *puVar11;
  longlong *local_res8;
  undefined8 *local_48;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  
  plVar6 = (longlong *)*param_1;
  if (*(char *)((longlong)param_3 + 0x19) == '\0') {
    if (param_3 == (longlong *)*plVar6) {
      lVar5 = FUN_1800116e0(param_1,param_4,param_3 + 4);
      if ((char)lVar5 != '\0') {
        *param_2 = (longlong)param_3;
        *(undefined4 *)(param_2 + 1) = 1;
        *(undefined1 *)(param_2 + 2) = 0;
        return param_2;
      }
    }
    else {
      lVar5 = FUN_1800116e0(param_1,param_4,param_3 + 4);
      if ((char)lVar5 == '\0') {
        lVar5 = FUN_1800116e0(param_1,param_3 + 4,param_4);
        if ((char)lVar5 == '\0') {
          *param_2 = (longlong)param_3;
          *(undefined1 *)(param_2 + 2) = 1;
          *(undefined4 *)(param_2 + 1) = 0;
          return param_2;
        }
        local_res8 = param_3;
        plVar6 = FUN_180011670((longlong *)&local_res8);
        lVar5 = *plVar6;
        if ((*(char *)(lVar5 + 0x19) != '\0') ||
           (lVar7 = FUN_1800116e0(param_1,param_4,(undefined8 *)(lVar5 + 0x20)), (char)lVar7 != '\0'
           )) {
          cVar1 = *(char *)(param_3[2] + 0x19);
          *(undefined1 *)(param_2 + 2) = 0;
          if (cVar1 == '\0') {
            *param_2 = lVar5;
            *(undefined4 *)(param_2 + 1) = 1;
            return param_2;
          }
          *param_2 = (longlong)param_3;
          *(undefined4 *)(param_2 + 1) = 0;
          return param_2;
        }
      }
      else {
        plVar6 = (longlong *)*param_3;
        if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
          cVar1 = *(char *)(plVar6[2] + 0x19);
          plVar8 = (longlong *)plVar6[2];
          while (cVar1 == '\0') {
            cVar1 = *(char *)(plVar8[2] + 0x19);
            plVar6 = plVar8;
            plVar8 = (longlong *)plVar8[2];
          }
        }
        else {
          plVar6 = (longlong *)param_3[1];
          plVar8 = param_3;
          if (*(char *)((longlong)plVar6 + 0x19) == '\0') {
            do {
              plVar10 = plVar6;
              plVar6 = plVar10;
              if (plVar8 != (longlong *)*plVar10) break;
              plVar6 = (longlong *)plVar10[1];
              plVar8 = plVar10;
            } while (*(char *)((longlong)plVar6 + 0x19) == '\0');
          }
          if (*(char *)((longlong)plVar8 + 0x19) != '\0') {
            plVar6 = plVar8;
          }
        }
        lVar5 = FUN_1800116e0(param_1,plVar6 + 4,param_4);
        if ((char)lVar5 != '\0') {
          cVar1 = *(char *)(plVar6[2] + 0x19);
          *(undefined1 *)(param_2 + 2) = 0;
          if (cVar1 == '\0') {
            *param_2 = (longlong)param_3;
            *(undefined4 *)(param_2 + 1) = 1;
            return param_2;
          }
          *param_2 = (longlong)plVar6;
          *(undefined4 *)(param_2 + 1) = 0;
          return param_2;
        }
      }
    }
  }
  else if ((*(char *)(plVar6[1] + 0x19) != '\0') ||
          (lVar5 = FUN_1800116e0(param_1,(undefined8 *)(plVar6[2] + 0x20),param_4),
          (char)lVar5 != '\0')) {
    *param_2 = plVar6[2];
    *(undefined4 *)(param_2 + 1) = 0;
    *(undefined1 *)(param_2 + 2) = 0;
    return param_2;
  }
  puVar11 = (undefined8 *)*param_1;
  uStack_40 = 0;
  local_48 = (undefined8 *)puVar11[1];
  if (*(char *)((longlong)local_48 + 0x19) == '\0') {
    uVar2 = param_4[2];
    puVar9 = local_48;
    do {
      local_48 = puVar9;
      puVar9 = local_48 + 4;
      _Buf2 = param_4;
      if (0xf < (ulonglong)param_4[3]) {
        _Buf2 = (undefined8 *)*param_4;
      }
      uVar3 = local_48[6];
      if (0xf < (ulonglong)local_48[7]) {
        puVar9 = (undefined8 *)*puVar9;
      }
      _Size = uVar3;
      if (uVar2 < uVar3) {
        _Size = uVar2;
      }
      iVar4 = memcmp(puVar9,_Buf2,_Size);
      if (iVar4 == 0) {
        if (uVar3 < uVar2) goto LAB_180010d3d;
LAB_180010cd9:
        uStack_40 = 1;
        puVar9 = (undefined8 *)*local_48;
        puVar11 = local_48;
      }
      else {
        if (-1 < iVar4) goto LAB_180010cd9;
LAB_180010d3d:
        puVar9 = (undefined8 *)local_48[2];
        uStack_40 = 0;
      }
    } while (*(char *)((longlong)puVar9 + 0x19) == '\0');
  }
  if ((*(char *)((longlong)puVar11 + 0x19) == '\0') &&
     (lVar5 = FUN_1800116e0(param_1,param_4,puVar11 + 4), (char)lVar5 == '\0')) {
    *param_2 = (longlong)puVar11;
    *(undefined4 *)(param_2 + 1) = 2;
    *(undefined1 *)(param_2 + 2) = 1;
  }
  else {
    *(undefined1 *)(param_2 + 2) = 0;
    *param_2 = (longlong)local_48;
    param_2[1] = CONCAT44(uStack_3c,uStack_40);
  }
  return param_2;
}


/* ============================================================
 * FUNC 180010db0  FUN_180010db0
 * SIG  longlong * FUN_180010db0(longlong * param_1, longlong * param_2, undefined8 * param_3)
 * SIZE 0xc3
 * ============================================================ */

longlong * FUN_180010db0(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 *_Buf1;
  undefined8 *_Buf2;
  undefined8 *puVar7;
  ulonglong _Size;
  
  lVar1 = *param_1;
  *(undefined4 *)(param_2 + 1) = 0;
  param_2[2] = lVar1;
  puVar7 = *(undefined8 **)(lVar1 + 8);
  *param_2 = (longlong)puVar7;
  if (*(char *)((longlong)puVar7 + 0x19) == '\0') {
    uVar2 = param_3[2];
    uVar3 = param_3[3];
    do {
      *param_2 = (longlong)puVar7;
      _Buf1 = puVar7 + 4;
      _Buf2 = param_3;
      if (0xf < uVar3) {
        _Buf2 = (undefined8 *)*param_3;
      }
      uVar4 = puVar7[6];
      if (0xf < (ulonglong)puVar7[7]) {
        _Buf1 = (undefined8 *)*_Buf1;
      }
      _Size = uVar4;
      if (uVar2 < uVar4) {
        _Size = uVar2;
      }
      iVar5 = memcmp(_Buf1,_Buf2,_Size);
      if (iVar5 == 0) {
        if (uVar2 <= uVar4) goto LAB_180010e36;
LAB_180010e6b:
        puVar7 = (undefined8 *)puVar7[2];
        uVar6 = 0;
      }
      else {
        if (iVar5 < 0) goto LAB_180010e6b;
LAB_180010e36:
        param_2[2] = (longlong)puVar7;
        uVar6 = 1;
        puVar7 = (undefined8 *)*puVar7;
      }
      *(undefined4 *)(param_2 + 1) = uVar6;
    } while (*(char *)((longlong)puVar7 + 0x19) == '\0');
  }
  return param_2;
}


/* ============================================================
 * FUNC 180010e80  FUN_180010e80
 * SIG  undefined8 * FUN_180010e80(undefined8 * param_1, ulonglong param_2, undefined8 param_3, size_t param_4, char param_5)
 * SIZE 0x189
 * ============================================================ */

undefined8 *
FUN_180010e80(undefined8 *param_1,ulonglong param_2,undefined8 param_3,size_t param_4,char param_5)

{
  ulonglong uVar1;
  size_t _Size;
  ulonglong uVar2;
  void *_Src;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  void *pvVar6;
  void *_Dst;
  
  _Size = param_1[2];
  uVar5 = 0x7fffffffffffffff;
  if (0x7fffffffffffffff - _Size < param_2) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  uVar4 = _Size + param_2 | 0xf;
  uVar2 = param_1[3];
  if ((uVar4 < 0x8000000000000000) && (uVar2 <= 0x7fffffffffffffff - (uVar2 >> 1))) {
    uVar1 = (uVar2 >> 1) + uVar2;
    uVar5 = uVar4;
    if (uVar4 < uVar1) {
      uVar5 = uVar1;
    }
    uVar1 = uVar5 + 1;
    if (0xfff < uVar1) {
      uVar4 = uVar5 + 0x28;
      if (uVar4 <= uVar1) {
                    /* WARNING: Subroutine does not return */
        FUN_180008ba0();
      }
      goto LAB_180010f1e;
    }
    if (uVar1 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      _Dst = (void *)FUN_1800148d8(uVar1);
    }
  }
  else {
    uVar4 = 0x8000000000000027;
LAB_180010f1e:
    lVar3 = FUN_1800148d8(uVar4);
    if (lVar3 == 0) goto LAB_180010fb9;
    _Dst = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar3;
  }
  param_1[2] = _Size + param_2;
  pvVar6 = (void *)(_Size + (longlong)_Dst);
  param_1[3] = uVar5;
  if (uVar2 < 0x10) {
    memcpy(_Dst,param_1,_Size);
    memset(pvVar6,(int)param_5,param_4);
    *(undefined1 *)(param_4 + (longlong)pvVar6) = 0;
  }
  else {
    _Src = (void *)*param_1;
    memcpy(_Dst,_Src,_Size);
    memset(pvVar6,(int)param_5,param_4);
    *(undefined1 *)(param_4 + (longlong)pvVar6) = 0;
    pvVar6 = _Src;
    if ((0xfff < uVar2 + 1) &&
       (pvVar6 = *(void **)((longlong)_Src + -8),
       0x1f < (ulonglong)((longlong)_Src + (-8 - (longlong)pvVar6)))) {
LAB_180010fb9:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar6);
  }
  *param_1 = _Dst;
  return param_1;
}


/* ============================================================
 * FUNC 180011010  FUN_180011010
 * SIG  undefined8 * FUN_180011010(undefined8 * param_1, ulonglong param_2, undefined8 param_3, undefined2 param_4)
 * SIZE 0x1a2
 * ============================================================ */

undefined8 *
FUN_180011010(undefined8 *param_1,ulonglong param_2,undefined8 param_3,undefined2 param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *_Src;
  longlong lVar4;
  size_t sVar5;
  ulonglong uVar6;
  void *_Dst;
  ulonglong uVar7;
  void *_Memory;
  
  lVar2 = param_1[2];
  uVar7 = 0x7ffffffffffffffe;
  if (0x7ffffffffffffffeU - lVar2 < param_2) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  uVar3 = param_1[3];
  uVar6 = lVar2 + param_2 | 7;
  if (uVar6 < 0x7fffffffffffffff) {
    if (0x7ffffffffffffffe - (uVar3 >> 1) < uVar3) {
      sVar5 = 0xfffffffffffffffe;
      goto LAB_1800110cc;
    }
    uVar1 = (uVar3 >> 1) + uVar3;
    uVar7 = uVar6;
    if (uVar6 < uVar1) {
      uVar7 = uVar1;
    }
    if (0x7fffffffffffffff < uVar7 + 1) goto LAB_1800111af;
    sVar5 = (uVar7 + 1) * 2;
    if (0xfff < sVar5) goto LAB_1800110cc;
    if (sVar5 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      _Dst = (void *)FUN_1800148d8(sVar5);
    }
  }
  else {
    sVar5 = 0xfffffffffffffffe;
LAB_1800110cc:
    if (sVar5 + 0x27 <= sVar5) {
LAB_1800111af:
                    /* WARNING: Subroutine does not return */
      FUN_180008ba0();
    }
    lVar4 = FUN_1800148d8(sVar5 + 0x27);
    if (lVar4 == 0) goto LAB_18001116a;
    _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar4;
  }
  sVar5 = lVar2 * 2;
  param_1[2] = lVar2 + param_2;
  param_1[3] = uVar7;
  if (uVar3 < 8) {
    memcpy(_Dst,param_1,sVar5);
    *(undefined2 *)(sVar5 + (longlong)_Dst) = param_4;
    *(undefined2 *)(sVar5 + 2 + (longlong)_Dst) = 0;
  }
  else {
    _Src = (void *)*param_1;
    memcpy(_Dst,_Src,sVar5);
    *(undefined2 *)(sVar5 + (longlong)_Dst) = param_4;
    *(undefined2 *)(sVar5 + 2 + (longlong)_Dst) = 0;
    _Memory = _Src;
    if ((0xfff < uVar3 * 2 + 2) &&
       (_Memory = *(void **)((longlong)_Src + -8),
       0x1f < (ulonglong)((longlong)_Src + (-8 - (longlong)_Memory)))) {
LAB_18001116a:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = _Dst;
  return param_1;
}


/* ============================================================
 * FUNC 1800111c0  FUN_1800111c0
 * SIG  undefined FUN_1800111c0(undefined8 * param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x64
 * ============================================================ */

void FUN_1800111c0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  
  if (param_1 != param_2) {
    lVar4 = (longlong)param_3 - (longlong)param_1;
    puVar3 = param_1 + 3;
    do {
      *param_3 = 0;
      param_3[1] = 0;
      *(undefined8 *)(lVar4 + -0x28 + (longlong)(puVar3 + 4)) = 0;
      puVar1 = puVar3 + 1;
      *(undefined8 *)((longlong)puVar3 + lVar4) = 0;
      uVar2 = puVar3[-2];
      *param_3 = puVar3[-3];
      param_3[1] = uVar2;
      uVar2 = *puVar3;
      param_3[2] = puVar3[-1];
      param_3[3] = uVar2;
      puVar3[-1] = 0;
      param_3 = param_3 + 4;
      *puVar3 = 7;
      *(undefined2 *)(puVar3 + -3) = 0;
      puVar3 = puVar3 + 4;
    } while (puVar1 != param_2);
  }
  return;
}


/* ============================================================
 * FUNC 180011230  FUN_180011230
 * SIG  undefined8 * FUN_180011230(undefined8 * param_1, ulonglong param_2, char param_3)
 * SIZE 0x121
 * ============================================================ */

undefined8 * FUN_180011230(undefined8 *param_1,ulonglong param_2,char param_3)

{
  size_t sVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  void *_Dst;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (0x7fffffffffffffff < param_2) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  param_1[3] = 0xf;
  if (param_2 < 0x10) {
    param_1[2] = param_2;
    memset(param_1,(int)param_3,param_2);
    *(undefined1 *)(param_2 + (longlong)param_1) = 0;
    return param_1;
  }
  uVar2 = param_2 | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    sVar1 = uVar2 + 1;
    if (sVar1 < 0x1000) {
      if (sVar1 != 0) {
        _Dst = (void *)FUN_1800148d8(sVar1);
      }
      goto LAB_18001130d;
    }
    uVar3 = uVar2 + 0x28;
    if (uVar3 <= sVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_180008ba0();
    }
  }
  else {
    uVar3 = 0x8000000000000027;
    uVar2 = 0x7fffffffffffffff;
  }
  lVar4 = FUN_1800148d8(uVar3);
  if (lVar4 == 0) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar4;
LAB_18001130d:
  *param_1 = _Dst;
  param_1[2] = param_2;
  param_1[3] = uVar2;
  memset(_Dst,(int)param_3,param_2);
  *(undefined1 *)((longlong)_Dst + param_2) = 0;
  return param_1;
}


/* ============================================================
 * FUNC 180011380  FUN_180011380
 * SIG  undefined FUN_180011380(longlong * param_1)
 * SIZE 0x2a
 * ============================================================ */

void FUN_180011380(longlong *param_1)

{
  FUN_180010a30(param_1,param_1,*(longlong **)(*param_1 + 8));
  free((void *)*param_1);
  return;
}


/* ============================================================
 * FUNC 1800113d0  FUN_1800113d0
 * SIG  undefined FUN_1800113d0(longlong * param_1)
 * SIZE 0xa9
 * ============================================================ */

void FUN_1800113d0(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180011473;
    free(pvVar2);
  }
  param_1[6] = 0;
  param_1[7] = 0xf;
  *(undefined1 *)(param_1 + 4) = 0;
  if (0xf < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    pvVar2 = pvVar1;
    if ((0xfff < param_1[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_180011473:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar2);
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return;
}


/* ============================================================
 * FUNC 180011480  FUN_180011480
 * SIG  undefined FUN_180011480(longlong * param_1)
 * SIZE 0x8b
 * ============================================================ */

void FUN_180011480(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *_Memory;
  longlong *plVar3;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 4) {
      FUN_18000d160(plVar3);
    }
    pvVar2 = (void *)*param_1;
    _Memory = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xffffffffffffffe0U)) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


/* ============================================================
 * FUNC 180011510  FUN_180011510
 * SIG  undefined FUN_180011510(ConstVisitorBase * param_1)
 * SIZE 0x4a
 * ============================================================ */

void FUN_180011510(ConstVisitorBase *param_1)

{
  FUN_180011480((longlong *)(param_1 + 0x28));
  ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
  ~ConstVisitor<DocumentStructuralDesign::Station>
            ((ConstVisitor<DocumentStructuralDesign::Station> *)(param_1 + 0x20));
  ArtDoc::ConstVisitor<DocumentLayout::Station>::~ConstVisitor<DocumentLayout::Station>
            ((ConstVisitor<DocumentLayout::Station> *)(param_1 + 0x18));
  ArtDoc::ConstVisitor<DocumentLayout::Grid>::~ConstVisitor<DocumentLayout::Grid>
            ((ConstVisitor<DocumentLayout::Grid> *)(param_1 + 0x10));
  *(undefined ***)(param_1 + 8) = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::_vftable_;
                    /* WARNING: Could not recover jumptable at 0x000180011553. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::ConstVisitorBase::~ConstVisitorBase(param_1);
  return;
}


/* ============================================================
 * FUNC 180011570  FUN_180011570
 * SIG  longlong * FUN_180011570(longlong * param_1, undefined8 * param_2)
 * SIZE 0xff
 * ============================================================ */

longlong * FUN_180011570(longlong *param_1,undefined8 *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *local_38;
  longlong *plStack_30;
  longlong *local_28;
  undefined8 uStack_20;
  longlong *local_18;
  
  FUN_180010db0(param_1,(longlong *)&local_28,param_2);
  if (*(char *)((longlong)local_18 + 0x19) == '\0') {
    lVar1 = FUN_1800116e0(param_1,param_2,local_18 + 4);
    if ((char)lVar1 == '\0') goto LAB_18001164b;
  }
  if (param_1[1] == 0x2aaaaaaaaaaaaaa) {
                    /* WARNING: Subroutine does not return */
    FUN_180008bc0();
  }
  lVar1 = *param_1;
  plStack_30 = (longlong *)0x0;
  local_38 = param_1;
  plVar2 = (longlong *)FUN_1800148d8(0x60);
  plStack_30 = plVar2;
  FUN_18000ee80(plVar2 + 4,param_2);
  plVar2[8] = 0;
  plVar2[9] = 0;
  plVar2[10] = 0;
  plVar2[0xb] = 0xf;
  *(undefined1 *)(plVar2 + 8) = 0;
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = local_28;
  plStack_30 = (longlong *)uStack_20;
  local_18 = FUN_180008870(param_1,(longlong *)&local_38,plVar2);
LAB_18001164b:
  return local_18 + 8;
}


/* ============================================================
 * FUNC 180011670  FUN_180011670
 * SIG  longlong * FUN_180011670(longlong * param_1)
 * SIZE 0x66
 * ============================================================ */

longlong * FUN_180011670(longlong *param_1)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong lVar5;
  
  lVar2 = *param_1;
  plVar3 = *(longlong **)(lVar2 + 0x10);
  if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar3 + 0x19);
    plVar4 = (longlong *)*plVar3;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar4 + 0x19);
      plVar3 = plVar4;
      plVar4 = (longlong *)*plVar4;
    }
    *param_1 = (longlong)plVar3;
    return param_1;
  }
  cVar1 = *(char *)(*(longlong *)(lVar2 + 8) + 0x19);
  lVar5 = *(longlong *)(lVar2 + 8);
  while ((cVar1 == '\0' && (lVar2 == *(longlong *)(lVar5 + 0x10)))) {
    *param_1 = lVar5;
    cVar1 = *(char *)(*(longlong *)(lVar5 + 8) + 0x19);
    lVar2 = lVar5;
    lVar5 = *(longlong *)(lVar5 + 8);
  }
  *param_1 = lVar5;
  return param_1;
}


/* ============================================================
 * FUNC 1800116e0  FUN_1800116e0
 * SIG  longlong FUN_1800116e0(undefined8 param_1, undefined8 * param_2, undefined8 * param_3)
 * SIZE 0x75
 * ============================================================ */

longlong FUN_1800116e0(undefined8 param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int iVar3;
  undefined4 extraout_var;
  uint7 uVar4;
  ulonglong _Size;
  
  uVar1 = param_3[2];
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  uVar2 = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  _Size = uVar2;
  if (uVar1 < uVar2) {
    _Size = uVar1;
  }
  iVar3 = memcmp(param_2,param_3,_Size);
  uVar4 = (uint7)(CONCAT44(extraout_var,iVar3) >> 8);
  if (iVar3 == 0) {
    if (uVar1 <= uVar2) {
      if (uVar2 <= uVar1) {
        return (ulonglong)uVar4 << 8;
      }
      goto LAB_180011748;
    }
  }
  else if (-1 < iVar3) {
LAB_180011748:
    return (ulonglong)uVar4 << 8;
  }
  return CONCAT71(uVar4,1);
}


/* ============================================================
 * FUNC 180011760  FUN_180011760
 * SIG  ConstVisitorBase * FUN_180011760(ConstVisitorBase * param_1, uint param_2)
 * SIZE 0x6a
 * ============================================================ */

ConstVisitorBase * FUN_180011760(ConstVisitorBase *param_1,uint param_2)

{
  FUN_180011480((longlong *)(param_1 + 0x28));
  ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
  ~ConstVisitor<DocumentStructuralDesign::Station>
            ((ConstVisitor<DocumentStructuralDesign::Station> *)(param_1 + 0x20));
  ArtDoc::ConstVisitor<DocumentLayout::Station>::~ConstVisitor<DocumentLayout::Station>
            ((ConstVisitor<DocumentLayout::Station> *)(param_1 + 0x18));
  ArtDoc::ConstVisitor<DocumentLayout::Grid>::~ConstVisitor<DocumentLayout::Grid>
            ((ConstVisitor<DocumentLayout::Grid> *)(param_1 + 0x10));
  *(undefined ***)(param_1 + 8) = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::_vftable_;
  ArtDoc::ConstVisitorBase::~ConstVisitorBase(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 1800117cc  FUN_1800117cc
 * SIG  undefined FUN_1800117cc(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_1800117cc(longlong param_1,uint param_2)

{
  FUN_180011760((ConstVisitorBase *)(param_1 + -8),param_2);
  return;
}


/* ============================================================
 * FUNC 1800117d8  FUN_1800117d8
 * SIG  undefined FUN_1800117d8(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_1800117d8(longlong param_1,uint param_2)

{
  FUN_180011760((ConstVisitorBase *)(param_1 + -0x10),param_2);
  return;
}


/* ============================================================
 * FUNC 1800117e4  FUN_1800117e4
 * SIG  undefined FUN_1800117e4(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_1800117e4(longlong param_1,uint param_2)

{
  FUN_180011760((ConstVisitorBase *)(param_1 + -0x18),param_2);
  return;
}


/* ============================================================
 * FUNC 1800117f0  FUN_1800117f0
 * SIG  undefined FUN_1800117f0(longlong param_1, uint param_2)
 * SIZE 0x9
 * ============================================================ */

void FUN_1800117f0(longlong param_1,uint param_2)

{
  FUN_180011760((ConstVisitorBase *)(param_1 + -0x20),param_2);
  return;
}


/* ============================================================
 * FUNC 180011800  FUN_180011800
 * SIG  char * FUN_180011800(char * param_1, int param_2, map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> * param_3, undefined8 param_4, undefined1 param_5)
 * SIZE 0x413
 * ============================================================ */

char * FUN_180011800(char *param_1,int param_2,
                    map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_>
                    *param_3,longlong param_4,undefined1 param_5)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *plVar6;
  Content *pCVar7;
  longlong *plVar8;
  longlong *plVar9;
  path *ppVar10;
  int local_128;
  longlong *local_120;
  longlong local_118;
  path *local_110;
  longlong *local_108 [2];
  undefined **local_f8;
  undefined **local_f0;
  undefined **local_e8;
  undefined **local_e0;
  undefined **local_d8;
  path *local_d0;
  path *local_c8;
  undefined8 uStack_c0;
  undefined1 local_b8;
  path *local_a0;
  longlong **local_98;
  longlong *local_90;
  longlong *local_88;
  longlong lStack_80;
  longlong local_78;
  longlong local_68 [6];
  
  pCVar7 = ArtDoc::GetContentForVariableContext(param_2);
  if (pCVar7 == (Content *)0x0) {
    param_1[0] = '\0';
    param_1[1] = '\0';
    param_1[2] = '\0';
    param_1[3] = '\0';
    param_1[4] = '\0';
    param_1[5] = '\0';
    param_1[6] = '\0';
    param_1[7] = '\0';
    param_1[8] = '\0';
    param_1[9] = '\0';
    param_1[10] = '\0';
    param_1[0xb] = '\0';
    param_1[0xc] = '\0';
    param_1[0xd] = '\0';
    param_1[0xe] = '\0';
    param_1[0xf] = '\0';
    param_1[0x10] = '\0';
    param_1[0x11] = '\0';
    param_1[0x12] = '\0';
    param_1[0x13] = '\0';
    param_1[0x14] = '\0';
    param_1[0x15] = '\0';
    param_1[0x16] = '\0';
    param_1[0x17] = '\0';
    param_1[0x18] = '\x0f';
    param_1[0x19] = '\0';
    param_1[0x1a] = '\0';
    param_1[0x1b] = '\0';
    param_1[0x1c] = '\0';
    param_1[0x1d] = '\0';
    param_1[0x1e] = '\0';
    param_1[0x1f] = '\0';
    *param_1 = '\0';
  }
  else {
    ArtDoc::ConstVisitorBase::ConstVisitorBase((ConstVisitorBase *)&local_f8);
    local_f0 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::_vftable_;
    ArtDoc::ConstVisitor<DocumentLayout::Grid>::ConstVisitor<DocumentLayout::Grid>
              ((ConstVisitor<DocumentLayout::Grid> *)&local_e8);
    ArtDoc::ConstVisitor<DocumentLayout::Station>::ConstVisitor<DocumentLayout::Station>
              ((ConstVisitor<DocumentLayout::Station> *)&local_e0);
    ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
    ConstVisitor<DocumentStructuralDesign::Station>
              ((ConstVisitor<DocumentStructuralDesign::Station> *)&local_d8);
    local_f8 = _anon_AA1A1BBF::LinksVisitor::vftable;
    local_f0 = _anon_AA1A1BBF::LinksVisitor::vftable;
    local_e8 = _anon_AA1A1BBF::LinksVisitor::vftable;
    local_e0 = _anon_AA1A1BBF::LinksVisitor::vftable;
    local_d8 = _anon_AA1A1BBF::LinksVisitor::vftable;
    local_d0 = (path *)0x0;
    local_c8 = (path *)0x0;
    uStack_c0 = 0;
    local_b8 = param_5;
    (**(code **)(*(longlong *)pCVar7 + 8))(pCVar7,&local_f8);
    local_120 = (longlong *)0x0;
    local_118 = 0;
    local_120 = (longlong *)FUN_1800148d8(0x60);
    *local_120 = (longlong)local_120;
    local_120[1] = (longlong)local_120;
    local_120[2] = (longlong)local_120;
    *(undefined2 *)(local_120 + 3) = 0x101;
    local_128 = 1;
    local_110 = local_d0;
    local_a0 = local_c8;
    ppVar10 = local_d0;
    if (local_d0 != local_c8) {
      do {
        local_110 = ppVar10;
        FUN_180011c20((longlong *)local_108,ppVar10,(longlong)local_128);
        plVar5 = local_108[0];
        plVar3 = local_120;
        plVar9 = (longlong *)*local_108[0];
        if (plVar9 != local_108[0]) {
          do {
            plVar8 = FUN_180010ab0((longlong *)&local_120,local_68,plVar3,plVar9 + 4);
            plVar6 = local_120;
            plVar2 = (longlong *)*plVar8;
            lVar4 = plVar8[1];
            local_78 = plVar8[2];
            if ((char)local_78 == '\0') {
              if (local_118 == 0x2aaaaaaaaaaaaaa) {
                    /* WARNING: Subroutine does not return */
                FUN_180008bc0();
              }
              local_98 = &local_120;
              local_90 = (longlong *)0x0;
              plVar8 = (longlong *)FUN_1800148d8(0x60);
              local_88 = plVar8 + 4;
              local_90 = plVar8;
              FUN_18000ee80(local_88,plVar9 + 4);
              FUN_18000ee80(plVar8 + 8,plVar9 + 8);
              *plVar8 = (longlong)plVar6;
              plVar8[1] = (longlong)plVar6;
              plVar8[2] = (longlong)plVar6;
              *(undefined2 *)(plVar8 + 3) = 0;
              local_90 = (longlong *)0x0;
              local_88 = plVar2;
              lStack_80 = lVar4;
              FUN_180008870((longlong *)&local_120,(longlong *)&local_88,plVar8);
            }
            plVar2 = (longlong *)plVar9[2];
            if (*(char *)((longlong)plVar2 + 0x19) == '\0') {
              cVar1 = *(char *)(*plVar2 + 0x19);
              plVar9 = plVar2;
              plVar2 = (longlong *)*plVar2;
              while (cVar1 == '\0') {
                cVar1 = *(char *)(*plVar2 + 0x19);
                plVar9 = plVar2;
                plVar2 = (longlong *)*plVar2;
              }
            }
            else {
              cVar1 = *(char *)(plVar9[1] + 0x19);
              plVar6 = (longlong *)plVar9[1];
              plVar2 = plVar9;
              while ((plVar9 = plVar6, cVar1 == '\0' && (plVar2 == (longlong *)plVar9[2]))) {
                cVar1 = *(char *)(plVar9[1] + 0x19);
                plVar6 = (longlong *)plVar9[1];
                plVar2 = plVar9;
              }
            }
          } while (plVar9 != plVar5);
          ppVar10 = local_110;
        }
        local_128 = local_128 + 1;
        cVar1 = *(char *)(local_108[0][1] + 0x19);
        plVar9 = (longlong *)local_108[0][1];
        while (cVar1 == '\0') {
          FUN_180010a30(local_108,local_108,(longlong *)plVar9[2]);
          plVar3 = (longlong *)*plVar9;
          FUN_1800113d0(plVar9 + 4);
          free(plVar9);
          plVar9 = plVar3;
          cVar1 = *(char *)((longlong)plVar3 + 0x19);
        }
        free(local_108[0]);
        ppVar10 = ppVar10 + 0x20;
      } while (ppVar10 != local_a0);
      local_110 = ppVar10;
    }
    if (0xf < *(ulonglong *)(param_3 + 0x18)) {
      param_3 = *(map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_>
                  **)param_3;
    }
    VariableEngine::ExpandVariables(param_1,param_3,(char *)&local_120);
    cVar1 = *(char *)(local_120[1] + 0x19);
    plVar9 = (longlong *)local_120[1];
    while (cVar1 == '\0') {
      FUN_180010a30(&local_120,&local_120,(longlong *)plVar9[2]);
      plVar3 = (longlong *)*plVar9;
      FUN_1800113d0(plVar9 + 4);
      free(plVar9);
      plVar9 = plVar3;
      cVar1 = *(char *)((longlong)plVar3 + 0x19);
    }
    free(local_120);
    FUN_180011480((longlong *)&local_d0);
    ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
    ~ConstVisitor<DocumentStructuralDesign::Station>
              ((ConstVisitor<DocumentStructuralDesign::Station> *)&local_d8);
    ArtDoc::ConstVisitor<DocumentLayout::Station>::~ConstVisitor<DocumentLayout::Station>
              ((ConstVisitor<DocumentLayout::Station> *)&local_e0);
    ArtDoc::ConstVisitor<DocumentLayout::Grid>::~ConstVisitor<DocumentLayout::Grid>
              ((ConstVisitor<DocumentLayout::Grid> *)&local_e8);
    local_f0 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::_vftable_;
    ArtDoc::ConstVisitorBase::~ConstVisitorBase((ConstVisitorBase *)&local_f8);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180011c20  FUN_180011c20
 * SIG  longlong * FUN_180011c20(longlong * param_1, path * param_2, ulonglong param_3)
 * SIZE 0xa51
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_180011c20(longlong *param_1,path *param_2,ulonglong param_3)

{
  size_t sVar1;
  void *pvVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined8 ***pppuVar7;
  ulonglong uVar8;
  longlong *plVar9;
  __uint64 _Var10;
  path *ppVar11;
  undefined8 ****ppppuVar12;
  longlong *plVar13;
  longlong *plVar14;
  void *_Memory;
  longlong *plVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  undefined8 ****ppppuVar18;
  undefined8 ****ppppuVar19;
  path *ppVar20;
  char *pcVar21;
  undefined1 auStack_1b8 [32];
  undefined4 local_198;
  byte local_194;
  longlong *local_190;
  longlong *local_188;
  path *local_180;
  longlong *local_178;
  longlong *local_170;
  undefined8 uStack_168;
  undefined *local_160;
  ulonglong uStack_158;
  undefined8 ****local_150;
  undefined8 uStack_148;
  ulonglong local_140;
  ulonglong local_138;
  undefined8 ****local_130;
  undefined8 uStack_128;
  ulonglong local_120;
  ulonglong local_118;
  path local_110;
  undefined7 uStack_10f;
  undefined8 local_100;
  ulonglong uStack_f8;
  undefined8 ****local_f0 [2];
  size_t local_e0;
  ulonglong local_d8;
  undefined8 ****local_d0;
  undefined8 uStack_c8;
  ulonglong local_c0;
  ulonglong uStack_b8;
  undefined8 ****local_b0 [2];
  ulonglong local_a0;
  ulonglong local_98;
  path local_90 [40];
  longlong *local_68;
  longlong *plStack_60;
  char local_54 [12];
  ulonglong local_48;
  
  local_48 = DAT_1800270c0 ^ (ulonglong)auStack_1b8;
  local_198 = 0;
  *param_1 = 0;
  param_1[1] = 0;
  local_190 = param_1;
  local_180 = param_2;
  local_178 = param_1;
  lVar5 = FUN_1800148d8(0x60);
  *(longlong *)lVar5 = lVar5;
  *(longlong *)(lVar5 + 8) = lVar5;
  *(longlong *)(lVar5 + 0x10) = lVar5;
  *(undefined2 *)(lVar5 + 0x18) = 0x101;
  *param_1 = lVar5;
  local_198 = 1;
  pcVar21 = local_54 + 1;
  do {
    pcVar21 = pcVar21 + -1;
    uVar16 = param_3 / 10;
    *pcVar21 = (char)param_3 + (char)uVar16 * -10 + '0';
    param_3 = uVar16;
  } while (uVar16 != 0);
  FUN_180010580(local_f0,pcVar21,local_54 + 1);
  local_198 = 7;
  if (0x7fffffffffffffff - local_e0 < 4) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ca0();
  }
  ppppuVar12 = local_f0;
  if (0xf < local_d8) {
    ppppuVar12 = local_f0[0];
  }
  local_130 = (undefined8 ****)0x0;
  uStack_128 = 0;
  local_120 = 0;
  local_118 = 0;
  uVar16 = local_e0 + 4;
  uVar17 = 0xf;
  ppppuVar18 = &local_130;
  if (0xf < uVar16) {
    uVar17 = uVar16 | 0xf;
    if (uVar17 < 0x8000000000000000) {
      if (uVar17 < 0x16) {
        uVar17 = 0x16;
      }
      sVar1 = uVar17 + 1;
      if (0xfff < sVar1) {
        uVar6 = uVar17 + 0x28;
        if (uVar6 <= sVar1) {
                    /* WARNING: Subroutine does not return */
          FUN_180008ba0();
        }
        goto LAB_180011d62;
      }
      if (sVar1 == 0) {
        ppppuVar18 = (undefined8 ****)0x0;
      }
      else {
        ppppuVar18 = (undefined8 ****)FUN_1800148d8(sVar1);
      }
    }
    else {
      uVar17 = 0x7fffffffffffffff;
      uVar6 = 0x8000000000000027;
LAB_180011d62:
      pppuVar7 = (undefined8 ***)FUN_1800148d8(uVar6);
      if (pppuVar7 == (undefined8 ***)0x0) goto LAB_1800125f8;
      ppppuVar18 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
      ppppuVar18[-1] = pppuVar7;
    }
    local_130 = ppppuVar18;
  }
  local_120 = uVar16;
  local_118 = uVar17;
  *(undefined4 *)ppppuVar18 = 0x656d616e;
  memcpy((undefined4 *)((longlong)ppppuVar18 + 4),ppppuVar12,local_e0);
  *(undefined1 *)((longlong)ppppuVar18 + uVar16) = 0;
  local_198 = 0xf;
  ppppuVar12 = local_f0;
  if (0xf < local_d8) {
    ppppuVar12 = local_f0[0];
  }
  local_150 = (undefined8 ****)0x0;
  uStack_148 = 0;
  ppppuVar19 = (undefined8 ****)0x0;
  local_140 = 0;
  local_138 = 0;
  uVar17 = local_e0 + 3;
  uVar6 = 0xf;
  ppppuVar18 = &local_150;
  if (0xf < uVar17) {
    uVar6 = uVar17 | 0xf;
    if (uVar6 < 0x8000000000000000) {
      if (uVar6 < 0x16) {
        uVar6 = 0x16;
      }
      sVar1 = uVar6 + 1;
      if (0xfff < sVar1) {
        uVar8 = uVar6 + 0x28;
        if (uVar8 <= sVar1) {
                    /* WARNING: Subroutine does not return */
          FUN_180008ba0();
        }
        goto LAB_180011e42;
      }
      if (sVar1 != 0) {
        ppppuVar19 = (undefined8 ****)FUN_1800148d8(sVar1);
      }
    }
    else {
      uVar6 = 0x7fffffffffffffff;
      uVar8 = 0x8000000000000027;
LAB_180011e42:
      pppuVar7 = (undefined8 ***)FUN_1800148d8(uVar8);
      if (pppuVar7 == (undefined8 ***)0x0) goto LAB_1800125a8;
      ppppuVar19 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
      ppppuVar19[-1] = pppuVar7;
    }
    ppppuVar18 = ppppuVar19;
    local_150 = ppppuVar19;
  }
  local_140 = uVar17;
  local_138 = uVar6;
  *(short *)ppppuVar18 = (short)DAT_180019458;
  *(char *)((longlong)ppppuVar18 + 2) = (char)((uint)DAT_180019458 >> 0x10);
  memcpy((void *)((longlong)ppppuVar18 + 3),ppppuVar12,local_e0);
  *(undefined1 *)((longlong)ppppuVar18 + uVar17) = 0;
  local_198 = 0x1f;
  ppppuVar12 = local_f0;
  if (0xf < local_d8) {
    ppppuVar12 = local_f0[0];
  }
  local_d0 = (undefined8 ****)0x0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  uVar17 = 0xf;
  ppppuVar18 = &local_d0;
  if (0xf < uVar16) {
    uVar17 = uVar16 | 0xf;
    if (uVar17 < 0x8000000000000000) {
      if (uVar17 < 0x16) {
        uVar17 = 0x16;
      }
      sVar1 = uVar17 + 1;
      if (0xfff < sVar1) {
        uVar6 = uVar17 + 0x28;
        if (uVar6 <= sVar1) {
                    /* WARNING: Subroutine does not return */
          FUN_180008ba0();
        }
        goto LAB_180011f2a;
      }
      if (sVar1 == 0) {
        ppppuVar18 = (undefined8 ****)0x0;
      }
      else {
        ppppuVar18 = (undefined8 ****)FUN_1800148d8(sVar1);
      }
    }
    else {
      uVar17 = 0x7fffffffffffffff;
      uVar6 = 0x8000000000000027;
LAB_180011f2a:
      pppuVar7 = (undefined8 ***)FUN_1800148d8(uVar6);
      if (pppuVar7 == (undefined8 ***)0x0) goto LAB_180012558;
      ppppuVar18 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
      ppppuVar18[-1] = pppuVar7;
    }
    local_d0 = ppppuVar18;
  }
  local_c0 = uVar16;
  uStack_b8 = uVar17;
  *(undefined4 *)ppppuVar18 = 0x68746170;
  memcpy((undefined4 *)((longlong)ppppuVar18 + 4),ppppuVar12,local_e0);
  *(undefined1 *)((longlong)ppppuVar18 + uVar16) = 0;
  local_198 = 0x3f;
  boost::filesystem::detail::path_algorithms::stem_v3(local_90);
  local_198 = 0x7f;
  local_188 = (longlong *)ExtraBoostFilesystem::ToUTF8String(&local_110);
  uVar17 = local_118;
  uVar16 = local_120;
  ppppuVar12 = local_130;
  plVar13 = (longlong *)*local_190;
  plVar15 = (longlong *)plVar13[1];
  uStack_168 = (ulonglong)uStack_168._4_4_ << 0x20;
  plVar14 = plVar13;
  local_170 = plVar15;
  if (*(char *)((longlong)plVar15 + 0x19) == '\0') {
    do {
      plVar9 = plVar15 + 4;
      ppppuVar18 = &local_130;
      if (0xf < uVar17) {
        ppppuVar18 = ppppuVar12;
      }
      uVar6 = plVar15[6];
      if (0xf < (ulonglong)plVar15[7]) {
        plVar9 = (longlong *)*plVar9;
      }
      uVar8 = uVar6;
      if (uVar16 < uVar6) {
        uVar8 = uVar16;
      }
      local_170 = plVar15;
      iVar4 = memcmp(plVar9,ppppuVar18,uVar8);
      if (iVar4 == 0) {
        if (uVar6 < uVar16) {
          cVar3 = -1;
          goto LAB_180012059;
        }
        if (uVar16 < uVar6) goto LAB_180012057;
LAB_18001206b:
        uStack_168 = CONCAT44(uStack_168._4_4_,1);
        plVar9 = (longlong *)*plVar15;
        plVar14 = plVar15;
      }
      else {
        if (iVar4 < 0) {
          cVar3 = -1;
        }
        else {
LAB_180012057:
          cVar3 = '\x01';
        }
LAB_180012059:
        if (-1 < cVar3) goto LAB_18001206b;
        uStack_168 = (ulonglong)uStack_168._4_4_ << 0x20;
        plVar9 = (longlong *)plVar15[2];
      }
      plVar15 = plVar9;
    } while (*(char *)((longlong)plVar9 + 0x19) == '\0');
  }
  plVar15 = local_190;
  if (*(char *)((longlong)plVar14 + 0x19) == '\0') {
    plVar9 = plVar14 + 4;
    uVar6 = plVar14[6];
    if (0xf < (ulonglong)plVar14[7]) {
      plVar9 = (longlong *)*plVar9;
    }
    ppppuVar18 = &local_130;
    if (0xf < uVar17) {
      ppppuVar18 = ppppuVar12;
    }
    uVar17 = uVar16;
    if (uVar6 < uVar16) {
      uVar17 = uVar6;
    }
    iVar4 = memcmp(ppppuVar18,plVar9,uVar17);
    if (iVar4 == 0) {
      if (uVar16 < uVar6) {
        cVar3 = -1;
        goto LAB_1800120d9;
      }
      if (uVar6 < uVar16) goto LAB_1800120d7;
    }
    else {
      if (iVar4 < 0) {
        cVar3 = -1;
      }
      else {
LAB_1800120d7:
        cVar3 = '\x01';
      }
LAB_1800120d9:
      if (cVar3 < '\0') goto LAB_1800120ee;
    }
  }
  else {
LAB_1800120ee:
    if (plVar15[1] == 0x2aaaaaaaaaaaaaa) {
                    /* WARNING: Subroutine does not return */
      FUN_180008bc0();
    }
    plStack_60 = (longlong *)0x0;
    local_68 = plVar15;
    plVar14 = (longlong *)FUN_1800148d8(0x60);
    plStack_60 = plVar14;
    FUN_18000ee80(plVar14 + 4,&local_130);
    plVar15 = local_190;
    plVar14[8] = 0;
    plVar14[9] = 0;
    plVar14[10] = 0;
    plVar14[0xb] = 0xf;
    *(undefined1 *)(plVar14 + 8) = 0;
    *plVar14 = (longlong)plVar13;
    plVar14[1] = (longlong)plVar13;
    plVar14[2] = (longlong)plVar13;
    *(undefined2 *)(plVar14 + 3) = 0;
    local_68 = local_170;
    plStack_60 = (longlong *)uStack_168;
    plVar14 = FUN_180008870(local_190,(longlong *)&local_68,plVar14);
  }
  FUN_180006360(plVar14 + 8,local_188);
  if (0xf < uStack_f8) {
    pvVar2 = (void *)CONCAT71(uStack_10f,local_110);
    _Memory = pvVar2;
    if ((0xfff < uStack_f8 + 1) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  local_100 = _DAT_180019650;
  uStack_f8 = _UNK_180019658;
  local_110 = (path)0x0;
  FUN_18000d160((longlong *)local_90);
  boost::filesystem::detail::path_algorithms::extension_v3(local_90);
  local_198 = 0xff;
  local_188 = (longlong *)ExtraBoostFilesystem::ToUTF8String(&local_110);
  uVar17 = local_138;
  uVar16 = local_140;
  ppppuVar12 = local_150;
  plVar13 = (longlong *)*plVar15;
  local_170 = (longlong *)plVar13[1];
  uStack_168 = uStack_168 & 0xffffffff00000000;
  plVar14 = local_170;
  plVar9 = plVar13;
  if (*(char *)((longlong)local_170 + 0x19) == '\0') {
    do {
      plVar15 = plVar14 + 4;
      ppppuVar18 = &local_150;
      if (0xf < uVar17) {
        ppppuVar18 = ppppuVar12;
      }
      uVar6 = plVar14[6];
      if (0xf < (ulonglong)plVar14[7]) {
        plVar15 = (longlong *)*plVar15;
      }
      uVar8 = uVar6;
      if (uVar16 < uVar6) {
        uVar8 = uVar16;
      }
      local_170 = plVar14;
      iVar4 = memcmp(plVar15,ppppuVar18,uVar8);
      if (iVar4 == 0) {
        if (uVar6 < uVar16) {
          cVar3 = -1;
          goto LAB_18001226a;
        }
        if (uVar16 < uVar6) goto LAB_180012268;
LAB_18001227c:
        uStack_168 = CONCAT44(uStack_168._4_4_,1);
        plVar15 = (longlong *)*plVar14;
        plVar9 = plVar14;
      }
      else {
        if (iVar4 < 0) {
          cVar3 = -1;
        }
        else {
LAB_180012268:
          cVar3 = '\x01';
        }
LAB_18001226a:
        if (-1 < cVar3) goto LAB_18001227c;
        uStack_168 = (ulonglong)uStack_168._4_4_ << 0x20;
        plVar15 = (longlong *)plVar14[2];
      }
      plVar14 = plVar15;
    } while (*(char *)((longlong)plVar15 + 0x19) == '\0');
    plVar15 = local_190;
  }
  if (*(char *)((longlong)plVar9 + 0x19) == '\0') {
    plVar14 = plVar9 + 4;
    uVar6 = plVar9[6];
    if (0xf < (ulonglong)plVar9[7]) {
      plVar14 = (longlong *)*plVar14;
    }
    ppppuVar18 = &local_150;
    if (0xf < uVar17) {
      ppppuVar18 = ppppuVar12;
    }
    uVar17 = uVar16;
    if (uVar6 < uVar16) {
      uVar17 = uVar6;
    }
    iVar4 = memcmp(ppppuVar18,plVar14,uVar17);
    if (iVar4 == 0) {
      if (uVar16 < uVar6) {
        cVar3 = -1;
        goto LAB_1800122e1;
      }
      if (uVar6 < uVar16) goto LAB_1800122df;
    }
    else {
      if (iVar4 < 0) {
        cVar3 = -1;
      }
      else {
LAB_1800122df:
        cVar3 = '\x01';
      }
LAB_1800122e1:
      if (cVar3 < '\0') goto LAB_1800122f2;
    }
    plVar15 = local_190;
  }
  else {
LAB_1800122f2:
    if (plVar15[1] == 0x2aaaaaaaaaaaaaa) {
                    /* WARNING: Subroutine does not return */
      FUN_180008bc0();
    }
    plStack_60 = (longlong *)0x0;
    local_68 = plVar15;
    plVar14 = (longlong *)FUN_1800148d8(0x60);
    plStack_60 = plVar14;
    FUN_18000ee80(plVar14 + 4,&local_150);
    plVar15 = local_190;
    plVar14[8] = 0;
    plVar14[9] = 0;
    plVar14[10] = 0;
    plVar14[0xb] = 0xf;
    *(undefined1 *)(plVar14 + 8) = 0;
    *plVar14 = (longlong)plVar13;
    plVar14[1] = (longlong)plVar13;
    plVar14[2] = (longlong)plVar13;
    *(undefined2 *)(plVar14 + 3) = 0;
    local_68 = local_170;
    plStack_60 = (longlong *)uStack_168;
    plVar9 = FUN_180008870(local_190,(longlong *)&local_68,plVar14);
  }
  FUN_180006360(plVar9 + 8,local_188);
  if (0xf < uStack_f8) {
    FUN_180008430(&local_110,(void *)CONCAT71(uStack_10f,local_110),uStack_f8);
  }
  local_100 = _DAT_180019650;
  uStack_f8 = _UNK_180019658;
  local_110 = (path)0x0;
  FUN_18000d160((longlong *)local_90);
  ppVar20 = local_180;
  ppVar11 = local_180;
  if (7 < *(ulonglong *)(local_180 + 0x18)) {
    ppVar11 = *(path **)local_180;
  }
  _Var10 = boost::filesystem::detail::path_algorithms::find_parent_path_size(local_180);
  if (7 < *(ulonglong *)(ppVar20 + 0x18)) {
    ppVar20 = *(path **)ppVar20;
  }
  local_170 = (longlong *)0x0;
  uStack_168 = 0;
  local_160 = (undefined *)0x0;
  uStack_158 = 0;
  if (ppVar20 == ppVar11 + _Var10 * 2) {
    local_160 = PTR_180019640;
    uStack_158 = _UNK_180019648;
    local_170 = (longlong *)0x0;
  }
  else {
    FUN_1800106c0(&local_170,ppVar20,(longlong)(ppVar11 + _Var10 * 2) - (longlong)ppVar20 >> 1);
  }
  local_198 = 0x1ff;
  ppVar11 = boost::filesystem::path::make_preferred((path *)&local_170);
  FUN_18000c940(local_b0,(undefined8 *)ppVar11);
  if (7 < uStack_158) {
    plVar13 = local_170;
    if ((0xfff < uStack_158 * 2 + 2) &&
       (plVar13 = (longlong *)local_170[-1],
       0x1f < (ulonglong)((longlong)local_170 + (-8 - (longlong)plVar13)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar13);
  }
  local_160 = PTR_180019640;
  uStack_158 = _UNK_180019648;
  local_170 = (longlong *)((ulonglong)local_170 & 0xffffffffffff0000);
  if (local_a0 < local_98) {
    ppppuVar12 = local_b0;
    if (7 < local_98) {
      ppppuVar12 = local_b0[0];
    }
    lVar5 = local_a0 * 2;
    local_a0 = local_a0 + 1;
    *(undefined4 *)((longlong)ppppuVar12 + lVar5) = 0x5c;
  }
  else {
    FUN_180011010(local_b0,1,(ulonglong)local_194,0x5c);
  }
  plVar13 = (longlong *)ExtraBoostFilesystem::ToUTF8String(&local_110);
  plVar14 = FUN_180011570(plVar15,&local_d0);
  FUN_180006360(plVar14,plVar13);
  if (0xf < uStack_f8) {
    FUN_180008430(&local_110,(void *)CONCAT71(uStack_10f,local_110),uStack_f8);
  }
  FUN_18000d160((longlong *)local_b0);
  if (0xf < uStack_b8) {
    ppppuVar12 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_d0[-1],
       0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)ppppuVar12)))) {
LAB_180012558:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppuVar12);
  }
  local_c0 = _DAT_180019650;
  uStack_b8 = _UNK_180019658;
  local_d0 = (undefined8 ****)((ulonglong)local_d0 & 0xffffffffffffff00);
  if (0xf < local_138) {
    ppppuVar12 = local_150;
    if ((0xfff < local_138 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_150[-1],
       0x1f < (ulonglong)((longlong)local_150 + (-8 - (longlong)ppppuVar12)))) {
LAB_1800125a8:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppuVar12);
  }
  local_140 = 0;
  local_138 = 0xf;
  local_150 = (undefined8 ****)((ulonglong)local_150 & 0xffffffffffffff00);
  if (0xf < local_118) {
    ppppuVar12 = local_130;
    if ((0xfff < local_118 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_130[-1],
       0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)ppppuVar12)))) {
LAB_1800125f8:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppuVar12);
  }
  local_120 = 0;
  local_118 = 0xf;
  local_130 = (undefined8 ****)((ulonglong)local_130 & 0xffffffffffffff00);
  if (0xf < local_d8) {
    FUN_180008430(local_f0,local_f0[0],local_d8);
  }
  return plVar15;
}


/* ============================================================
 * FUNC 180012680  FUN_180012680
 * SIG  undefined FUN_180012680(longlong param_1, undefined8 * param_2)
 * SIZE 0x73
 * ============================================================ */

void FUN_180012680(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  optional<ArtImg::PictureLink> *poVar6;
  
  poVar6 = ArtImg::PictureData::GetLink((PictureData *)*param_2);
  if (poVar6[0x140] != (optional<ArtImg::PictureLink>)0x0) {
    FUN_180012700(param_1,poVar6);
  }
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* ============================================================
 * FUNC 180012700  FUN_180012700
 * SIG  undefined FUN_180012700(longlong param_1, undefined8 param_2)
 * SIZE 0x1bf
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180012700(longlong param_1,undefined8 param_2)

{
  path *ppVar1;
  int iVar2;
  void **ppvVar3;
  void *pvVar4;
  path *ppVar5;
  undefined1 auStack_b8 [32];
  undefined8 local_98;
  longlong local_90;
  void *local_80;
  void *pvStack_78;
  void *local_70;
  void *pvStack_68;
  uri local_40 [32];
  ulonglong local_20;
  
  local_20 = DAT_1800270c0 ^ (ulonglong)auStack_b8;
  pvStack_78 = (void *)0x0;
  local_70 = (void *)0x0;
  pvStack_68 = (void *)0x7;
  local_80 = (void *)0x0;
  local_98 = param_2;
  local_90 = param_1;
  ppvVar3 = (void **)ExtraBoostFilesystem::MountURI(local_40);
  if (&local_80 != ppvVar3) {
    if ((void *)0x7 < pvStack_68) {
      pvVar4 = local_80;
      if ((0xfff < (longlong)pvStack_68 * 2 + 2U) &&
         (pvVar4 = *(void **)((longlong)local_80 + -8),
         0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar4)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar4);
    }
    local_80 = *ppvVar3;
    pvStack_78 = ppvVar3[1];
    local_70 = ppvVar3[2];
    pvStack_68 = ppvVar3[3];
    ppvVar3[2] = (void *)0x0;
    ppvVar3[3] = (void *)0x7;
    *(undefined2 *)ppvVar3 = 0;
  }
  FUN_18000d160((longlong *)local_40);
  if (local_70 != (void *)0x0) {
    ppVar1 = *(path **)(param_1 + 0x30);
    ppVar5 = *(path **)(param_1 + 0x28);
    while ((ppVar5 != ppVar1 &&
           (iVar2 = boost::filesystem::detail::path_algorithms::compare_v3(ppVar5,(path *)&local_80)
           , iVar2 != 0))) {
      ppVar5 = ppVar5 + 0x20;
    }
    ppVar1 = *(path **)(param_1 + 0x30);
    if (ppVar5 == ppVar1) {
      if (ppVar1 == *(path **)(param_1 + 0x38)) {
        FUN_180010830((longlong *)(param_1 + 0x28),(undefined8 *)ppVar1,&local_80);
      }
      else {
        FUN_18000c940((undefined8 *)ppVar1,&local_80);
        *(longlong *)(param_1 + 0x30) = *(longlong *)(param_1 + 0x30) + 0x20;
      }
    }
  }
  if ((void *)0x7 < pvStack_68) {
    pvVar4 = local_80;
    if ((0xfff < (longlong)pvStack_68 * 2 + 2U) &&
       (pvVar4 = *(void **)((longlong)local_80 + -8),
       0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar4)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar4);
  }
  return;
}


/* ============================================================
 * FUNC 1800128d0  FUN_1800128d0
 * SIG  undefined FUN_1800128d0(LinksCategory * param_1)
 * SIZE 0x81e
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_1800128d0(LinksCategory *param_1)

{
  bool bVar1;
  undefined8 uVar2;
  bool bVar3;
  int iVar4;
  char **ppcVar5;
  char *pcVar6;
  longlong lVar7;
  longlong lVar8;
  void *pvVar9;
  undefined1 auStack_1b8 [32];
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  ulonglong uStack_180;
  undefined8 local_178;
  ulonglong uStack_170;
  undefined8 local_168;
  ulonglong local_160;
  undefined8 local_158;
  ulonglong uStack_150;
  undefined8 local_148;
  ulonglong local_140;
  Field local_138 [128];
  undefined **local_b8 [7];
  function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
  *local_80;
  undefined **local_78 [7];
  undefined ***local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_1b8;
  bVar1 = false;
  ppcVar5 = ArtDoc::LinksCategory::GetFieldIDs(param_1,0);
  if ((ppcVar5 != (char **)0x0) && (pcVar6 = *ppcVar5, pcVar6 != (char *)0x0)) {
    do {
      bVar3 = VariableEngine::CDataCategory::IsPDFPlusCompatible((CDataCategory *)param_1,pcVar6);
      if (bVar3) {
        pcVar6 = *ppcVar5;
        iVar4 = strcmp(pcVar6,"PLACEDART");
        if (iVar4 != 0) {
          lVar7 = 0;
          do {
            lVar8 = lVar7 + 1;
            if (pcVar6[lVar7] != "IMAGES"[lVar7]) goto LAB_180012977;
            lVar7 = lVar8;
          } while (lVar8 != 7);
        }
        bVar1 = true;
      }
LAB_180012977:
      ppcVar5 = ppcVar5 + 1;
      pcVar6 = *ppcVar5;
    } while (pcVar6 != (char *)0x0);
    if (bVar1) {
      return;
    }
  }
  local_148 = 10;
  local_140 = 0xf;
  local_158 = (void *)s_Placed_Art_180019478._0_8_;
  uStack_150 = (ulonglong)(ushort)s_Placed_Art_180019478._8_2_;
  local_168 = 9;
  local_160 = 0xf;
  local_178 = (void *)s_PLACEDART_180019460._0_8_;
  uStack_170 = (ulonglong)(byte)s_PLACEDART_180019460[8];
  ArtDoc::Field::Field
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_178
             ,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_158);
  if (0xf < local_160) {
    pvVar9 = local_178;
    if ((0xfff < local_160 + 1) &&
       (pvVar9 = *(void **)((longlong)local_178 + -8),
       0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_168 = 0;
  local_160 = 0xf;
  local_178 = (void *)((ulonglong)local_178 & 0xffffffffffffff00);
  if (0xf < local_140) {
    pvVar9 = local_158;
    if ((0xfff < local_140 + 1) &&
       (pvVar9 = *(void **)((longlong)local_158 + -8),
       0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_148 = 0;
  local_140 = 0xf;
  local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
  uStack_190 = 0;
  local_188 = 7;
  uStack_180 = 0xf;
  local_198._0_6_ = CONCAT24(DAT_180019488._4_2_,(undefined4)DAT_180019488);
  local_198._0_7_ = CONCAT16(DAT_180019488._6_1_,(undefined6)local_198);
  local_198 = (char *)(ulonglong)(uint7)local_198;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_188 = 0xd;
  uStack_180 = 0xf;
  local_198 = DAT_180019490;
  uStack_190._0_5_ = CONCAT14(DAT_18001949c,DAT_180019498);
  uStack_190 = (ulonglong)(uint5)uStack_190;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_198 = (char *)0x0;
  uStack_190 = 0;
  local_188 = 0;
  uStack_180 = 0xf;
  local_198 = (char *)FUN_1800148d8(0x20);
  uVar2 = s__path1__name1__ext1__1800194a0._8_8_;
  local_188 = 0x14;
  uStack_180 = 0x1f;
  *(undefined8 *)local_198 = s__path1__name1__ext1__1800194a0._0_8_;
  *(undefined8 *)(local_198 + 8) = uVar2;
  *(undefined4 *)(local_198 + 0x10) = s__path1__name1__ext1__1800194a0._16_4_;
  local_198[0x14] = '\0';
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pcVar6 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pcVar6 = *(char **)(local_198 + -8), (char *)0x1f < local_198 + (-8 - (longlong)pcVar6))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pcVar6);
  }
  ArtDoc::Field::AddVariableInformation(local_138,"path1","File path to the first placed art");
  ArtDoc::Field::AddVariableInformation(local_138,"name1","File name of the first placed art");
  ArtDoc::Field::AddVariableInformation(local_138,"ext1","File extension of the first placed art");
  ArtDoc::Field::SetSupportsCustomFormats(local_138,true);
  ArtDoc::Field::SetSupportsCustomFormatsInRepeat(local_138,true);
  ArtDoc::Field::SetSupportsRepeat(local_138,true);
  ArtDoc::Field::SetSupportsUnits(local_138,false);
  local_b8[0] = std::
                _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`14'::<lambda_1>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                ::vftable;
  local_80 = (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_b8;
  ArtDoc::Category::AddListField
            ((Category *)param_1,0,local_138,
             (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_b8);
  if (local_80 !=
      (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
       *)0x0) {
    (**(code **)(*(longlong *)local_80 + 0x20))
              (local_80,CONCAT71((int7)((ulonglong)local_b8 >> 8),
                                 local_80 !=
                                 (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
                                  *)local_b8));
  }
  ArtDoc::Field::~Field(local_138);
  uStack_170 = 0;
  local_168 = 6;
  local_160 = 0xf;
  local_178 = (void *)(ulonglong)CONCAT24(s_Images_180019548._4_2_,s_Images_180019548._0_4_);
  uStack_150 = 0;
  local_148 = 6;
  local_140 = 0xf;
  local_158 = (void *)(ulonglong)CONCAT24(s_IMAGES_18001946c._4_2_,s_IMAGES_18001946c._0_4_);
  ArtDoc::Field::Field
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_158
             ,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_178);
  if (0xf < local_140) {
    pvVar9 = local_158;
    if ((0xfff < local_140 + 1) &&
       (pvVar9 = *(void **)((longlong)local_158 + -8),
       0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_148 = 0;
  local_140 = 0xf;
  local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
  if (0xf < local_160) {
    pvVar9 = local_178;
    if ((0xfff < local_160 + 1) &&
       (pvVar9 = *(void **)((longlong)local_178 + -8),
       0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_168 = 0;
  local_160 = 0xf;
  local_178 = (void *)((ulonglong)local_178 & 0xffffffffffffff00);
  uStack_190 = 0;
  local_188 = 7;
  uStack_180 = 0xf;
  local_198._0_6_ = CONCAT24(DAT_180019488._4_2_,(undefined4)DAT_180019488);
  local_198._0_7_ = CONCAT16(DAT_180019488._6_1_,(undefined6)local_198);
  local_198 = (char *)(ulonglong)(uint7)local_198;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_188 = 0xd;
  uStack_180 = 0xf;
  local_198 = DAT_180019490;
  uStack_190._0_5_ = CONCAT14(DAT_18001949c,DAT_180019498);
  uStack_190 = (ulonglong)(uint5)uStack_190;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_198 = (void *)0x0;
  uStack_190 = 0;
  local_188 = 0;
  uStack_180 = 0;
  FUN_180002210(&local_198,"[path1][name1][ext1]",0x14);
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  ArtDoc::Field::AddVariableInformation(local_138,"path1","File path to the first linked image");
  ArtDoc::Field::AddVariableInformation(local_138,"name1","File name of the first linked image");
  ArtDoc::Field::AddVariableInformation(local_138,"ext1","File extension of the first linked image")
  ;
  ArtDoc::Field::SetSupportsCustomFormats(local_138,true);
  ArtDoc::Field::SetSupportsCustomFormatsInRepeat(local_138,true);
  ArtDoc::Field::SetSupportsRepeat(local_138,true);
  ArtDoc::Field::SetSupportsUnits(local_138,false);
  local_78[0] = std::
                _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`15'::<lambda_2>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                ::vftable;
  local_40 = local_78;
  ArtDoc::Category::AddListField
            ((Category *)param_1,0,local_138,
             (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_78);
  if (local_40 != (undefined ***)0x0) {
    (*(code *)(*local_40)[4])
              (local_40,CONCAT71((int7)((ulonglong)local_78 >> 8),local_40 != local_78));
  }
  ArtDoc::Field::~Field(local_138);
  ArtDoc::LinksCategory::AddCanChangeVariablesFunc(param_1,FUN_180010410);
  return;
}


/* ============================================================
 * FUNC 180013100  FUN_180013100
 * SIG  undefined8 FUN_180013100(longlong param_1, Grid * param_2)
 * SIZE 0x69
 * ============================================================ */

ulonglong FUN_180013100(longlong param_1,Grid *param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong extraout_RAX;
  FormPaint local_128 [280];
  char local_10;
  
  DocumentLayout::Grid::GetCellProperties(param_2);
  uVar1 = DocumentEdit::GetLink(local_128);
  if (local_10 == '\0') {
    return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
  }
  uVar2 = FUN_180012700(param_1 + -0x10,local_128);
  if (local_10 != '\0') {
    DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
    uVar2 = extraout_RAX;
  }
  return uVar2 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180013170  FUN_180013170
 * SIG  ulonglong FUN_180013170(longlong param_1, Image * param_2)
 * SIZE 0x5f
 * ============================================================ */

ulonglong FUN_180013170(longlong param_1,Image *param_2)

{
  int *piVar1;
  ulonglong in_RAX;
  shared_ptr<ArtImg::PaintedPicture_const_> *psVar2;
  shared_ptr<ArtImg::PictureData_const_> *psVar3;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (*(char *)(param_1 + 0x40) == '\0') {
    psVar2 = ArtDoc::Image::GetPaintedPicture(param_2);
    psVar3 = ArtImg::PaintedPicture::GetPictureData(*(PaintedPicture **)psVar2,false);
    if (*(longlong *)(psVar3 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar3 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_18 = *(undefined8 *)psVar3;
    uStack_10 = *(undefined8 *)(psVar3 + 8);
    in_RAX = FUN_180012680(param_1,&local_18);
  }
  return in_RAX & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 1800131d0  FUN_1800131d0
 * SIG  ulonglong FUN_1800131d0(longlong param_1, ImageMask * param_2)
 * SIZE 0x54
 * ============================================================ */

ulonglong FUN_1800131d0(longlong param_1,ImageMask *param_2)

{
  int *piVar1;
  ulonglong in_RAX;
  shared_ptr<ArtImg::PictureData_const_> *psVar2;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (*(char *)(param_1 + 0x40) == '\0') {
    psVar2 = ArtDoc::ImageMask::GetPictureData(param_2);
    if (*(longlong *)(psVar2 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar2 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_18 = *(undefined8 *)psVar2;
    uStack_10 = *(undefined8 *)(psVar2 + 8);
    in_RAX = FUN_180012680(param_1,&local_18);
  }
  return in_RAX & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180013230  FUN_180013230
 * SIG  undefined8 FUN_180013230(longlong param_1, Fillable * param_2)
 * SIZE 0xd6
 * ============================================================ */

undefined8 FUN_180013230(longlong param_1,Fillable *param_2)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  Type TVar6;
  shared_ptr<ArtPaint::Paint_const_> *psVar7;
  undefined4 extraout_var;
  ulonglong extraout_RAX;
  ulonglong uVar8;
  FormPaint local_128 [280];
  char local_10;
  
  psVar7 = ArtDoc::Fillable::GetFillPaint(param_2);
  TVar6 = ArtPaint::GetType(psVar7);
  uVar8 = CONCAT44(extraout_var,TVar6);
  if (TVar6 == 10) {
    psVar7 = ArtDoc::Fillable::GetFillPaint(param_2);
    if (*(longlong *)(psVar7 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar7 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar5 = *(longlong **)(psVar7 + 8);
    DocumentEdit::GetLink(local_128);
    if (local_10 != '\0') {
      FUN_180012700(param_1,local_128);
    }
    uVar8 = 0;
    if (local_10 != '\0') {
      DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
      uVar8 = extraout_RAX;
    }
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar5 + 1);
      uVar3 = *puVar2;
      uVar8 = (ulonglong)uVar3;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar3 == 1) {
        uVar8 = (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          uVar8 = (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
  }
  return CONCAT71((int7)(uVar8 >> 8),1);
}


/* ============================================================
 * FUNC 180013310  FUN_180013310
 * SIG  ulonglong FUN_180013310(longlong param_1, PlacedArt * param_2)
 * SIZE 0xd4
 * ============================================================ */

ulonglong FUN_180013310(longlong param_1,PlacedArt *param_2)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  ulonglong in_RAX;
  Path *this;
  shared_ptr<ArtPaint::Paint_const_> *psVar6;
  ulonglong extraout_RAX;
  FormPaint local_128 [280];
  char local_10;
  
  if (*(char *)(param_1 + 0x38) != '\0') {
    this = DocumentPlacedArt::PlacedArt::GetFormInstance(param_2);
    in_RAX = 0;
    if (this != (Path *)0x0) {
      psVar6 = ArtDoc::Fillable::GetFillPaint((Fillable *)this);
      if (*(longlong *)(psVar6 + 8) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(psVar6 + 8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plVar5 = *(longlong **)(psVar6 + 8);
      DocumentEdit::GetLink(local_128);
      if (local_10 != '\0') {
        FUN_180012700(param_1 + -8,local_128);
      }
      in_RAX = 0;
      if (local_10 != '\0') {
        DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
        in_RAX = extraout_RAX;
      }
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        puVar2 = (uint *)(plVar5 + 1);
        uVar3 = *puVar2;
        in_RAX = (ulonglong)uVar3;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar3 == 1) {
          in_RAX = (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            in_RAX = (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 1800133f0  FUN_1800133f0
 * SIG  ulonglong FUN_1800133f0(longlong param_1, longlong param_2)
 * SIZE 0xc7
 * ============================================================ */

ulonglong FUN_1800133f0(longlong param_1,longlong param_2)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  Path *this;
  shared_ptr<ArtPaint::Paint_const_> *psVar6;
  ulonglong extraout_RAX;
  ulonglong uVar7;
  FormPaint local_128 [280];
  char local_10;
  
  this = DocumentLayout::Station::GetFormInstance((Station *)(param_2 + 0x370));
  psVar6 = ArtDoc::Fillable::GetFillPaint((Fillable *)this);
  if (*(longlong *)(psVar6 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(psVar6 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  plVar5 = *(longlong **)(psVar6 + 8);
  DocumentEdit::GetLink(local_128);
  if (local_10 != '\0') {
    FUN_180012700(param_1 + -0x18,local_128);
  }
  uVar7 = 0;
  if (local_10 != '\0') {
    DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
    uVar7 = extraout_RAX;
  }
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar5 + 1);
    uVar3 = *puVar2;
    uVar7 = (ulonglong)uVar3;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar3 == 1) {
      uVar7 = (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        uVar7 = (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return uVar7 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 1800134c0  FUN_1800134c0
 * SIG  ulonglong FUN_1800134c0(longlong param_1, longlong param_2)
 * SIZE 0xcf
 * ============================================================ */

ulonglong FUN_1800134c0(longlong param_1,longlong param_2)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  Path *this;
  shared_ptr<ArtPaint::Paint_const_> *psVar6;
  ulonglong extraout_RAX;
  ulonglong uVar7;
  FormPaint local_128 [280];
  char local_10;
  
  this = DocumentStructuralDesign::Station::GetFormInstance((Station *)(param_2 + 0x378));
  uVar7 = 0;
  if (this != (Path *)0x0) {
    psVar6 = ArtDoc::Fillable::GetFillPaint((Fillable *)this);
    if (*(longlong *)(psVar6 + 8) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(psVar6 + 8) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar5 = *(longlong **)(psVar6 + 8);
    DocumentEdit::GetLink(local_128);
    if (local_10 != '\0') {
      FUN_180012700(param_1 + -0x20,local_128);
    }
    uVar7 = 0;
    if (local_10 != '\0') {
      DocumentEdit::ReferencePageLink::~ReferencePageLink((ReferencePageLink *)local_128);
      uVar7 = extraout_RAX;
    }
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar5 + 1);
      uVar3 = *puVar2;
      uVar7 = (ulonglong)uVar3;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar3 == 1) {
        uVar7 = (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          uVar7 = (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
  }
  return uVar7 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180013590  FUN_180013590
 * SIG  undefined8 * FUN_180013590(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

undefined8 * FUN_180013590(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`14'::<lambda_1>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
             ::vftable;
  return param_2;
}


/* ============================================================
 * FUNC 1800135a0  FUN_1800135a0
 * SIG  undefined8 * FUN_1800135a0(undefined8 param_1, undefined8 * param_2)
 * SIZE 0xe
 * ============================================================ */

undefined8 * FUN_1800135a0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::
             _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`15'::<lambda_2>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
             ::vftable;
  return param_2;
}


/* ============================================================
 * FUNC 1800135b0  FUN_1800135b0
 * SIG  char * FUN_1800135b0(undefined8 param_1, char * param_2, int * param_3, map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> * param_4, undefined8 param_5)
 * SIZE 0x30
 * ============================================================ */

char * FUN_1800135b0(undefined8 param_1,char *param_2,int *param_3,
                    map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_>
                    *param_4,undefined8 param_5)

{
  FUN_180011800(param_2,*param_3,param_4,param_5,1);
  return param_2;
}


/* ============================================================
 * FUNC 1800135e0  FUN_1800135e0
 * SIG  char * FUN_1800135e0(undefined8 param_1, char * param_2, int * param_3, map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> * param_4, undefined8 param_5)
 * SIZE 0x30
 * ============================================================ */

char * FUN_1800135e0(undefined8 param_1,char *param_2,int *param_3,
                    map<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const_,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_>
                    *param_4,undefined8 param_5)

{
  FUN_180011800(param_2,*param_3,param_4,param_5,0);
  return param_2;
}


/* ============================================================
 * FUNC 180013610  FUN_180013610
 * SIG  TypeDescriptor * FUN_180013610(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_180013610(void)

{
  return &`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::
          __l14::<lambda_1>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 180013620  FUN_180013620
 * SIG  TypeDescriptor * FUN_180013620(void)
 * SIZE 0x8
 * ============================================================ */

TypeDescriptor * FUN_180013620(void)

{
  return &`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::
          __l15::<lambda_2>::RTTI_Type_Descriptor;
}


/* ============================================================
 * FUNC 180013630  FUN_180013630
 * SIG  undefined4 * FUN_180013630(undefined8 param_1, undefined4 * param_2, undefined4 param_3)
 * SIZE 0xb
 * ============================================================ */

undefined4 * FUN_180013630(undefined8 param_1,undefined4 *param_2,undefined4 param_3)

{
  *param_2 = param_3;
  *(undefined8 *)(param_2 + 2) = param_1;
  return param_2;
}


/* ============================================================
 * FUNC 180013640  FUN_180013640
 * SIG  uint * FUN_180013640(undefined8 param_1, uint * param_2, uint param_3)
 * SIZE 0x5b
 * ============================================================ */

uint * FUN_180013640(undefined8 param_1,uint *param_2,uint param_3)

{
  undefined8 uVar1;
  
  uVar1 = FUN_180013e10(param_3);
  if ((uint)uVar1 == 0xffffffff) {
    *param_2 = param_3;
    *(undefined8 *)(param_2 + 2) = param_1;
    return param_2;
  }
  *param_2 = (uint)uVar1;
  param_2[2] = 0;
  param_2[3] = 0;
  return param_2;
}


/* ============================================================
 * FUNC 1800136a0  FUN_1800136a0
 * SIG  ulonglong FUN_1800136a0(longlong param_1, int * param_2, int param_3)
 * SIZE 0x81
 * ============================================================ */

ulonglong FUN_1800136a0(longlong param_1,int *param_2,int param_3)

{
  longlong lVar1;
  int iVar2;
  ulonglong uVar3;
  undefined4 extraout_var;
  bool bVar4;
  
  uVar3 = *(ulonglong *)(param_2 + 4);
  if (uVar3 == 0) {
    if ((param_3 == 0) &&
       (uVar3 = 0xb2ab117a257edfd1, *(longlong *)(param_1 + 8) == -0x4d54ee85da81202f)) {
LAB_180013719:
      return CONCAT71((int7)(uVar3 >> 8),1);
    }
  }
  else if (uVar3 == 1) {
    uVar3 = 0xb2ab117a257edfd2;
    if (*(longlong *)(param_1 + 8) == -0x4d54ee85da81202e) {
      iVar2 = FUN_1800144c0(param_2);
      uVar3 = CONCAT44(extraout_var,iVar2);
      if (param_3 == iVar2) {
        return CONCAT71((int7)(uVar3 >> 8),1);
      }
    }
  }
  else if (param_3 == *param_2) {
    lVar1 = *(longlong *)(*(longlong *)(param_2 + 2) + 8);
    if (lVar1 == 0) {
      bVar4 = param_1 == *(longlong *)(param_2 + 2);
    }
    else {
      bVar4 = *(longlong *)(param_1 + 8) == lVar1;
    }
    uVar3 = CONCAT71((int7)((ulonglong)lVar1 >> 8),bVar4);
    if (bVar4 != false) goto LAB_180013719;
  }
  return uVar3 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180013730  FUN_180013730
 * SIG  ulonglong FUN_180013730(longlong * param_1, undefined4 param_2, int * param_3)
 * SIZE 0x8e
 * ============================================================ */

ulonglong FUN_180013730(longlong *param_1,undefined4 param_2,int *param_3)

{
  longlong lVar1;
  longlong lVar2;
  int *piVar3;
  undefined7 uVar4;
  longlong lVar5;
  undefined1 local_18 [16];
  
  piVar3 = (int *)(**(code **)(*param_1 + 8))(param_1,local_18,param_2);
  if (*piVar3 != *param_3) {
    return (ulonglong)piVar3 & 0xffffffffffffff00;
  }
  lVar1 = *(longlong *)(piVar3 + 2);
  lVar2 = *(longlong *)(param_3 + 2);
  uVar4 = (undefined7)((ulonglong)lVar2 >> 8);
  if (lVar1 == 0) {
    if (lVar2 == 0) {
      return 1;
    }
    return CONCAT71(uVar4,*(longlong *)(lVar2 + 8) == -0x4d54ee85da812030);
  }
  if (lVar2 == 0) {
    lVar5 = -0x4d54ee85da812030;
  }
  else {
    lVar5 = *(longlong *)(lVar2 + 8);
    if (lVar5 == 0) {
      return CONCAT71(uVar4,lVar1 == lVar2);
    }
  }
  return CONCAT71(uVar4,*(longlong *)(lVar1 + 8) == lVar5);
}


/* ============================================================
 * FUNC 1800137c0  FUN_1800137c0
 * SIG  bool FUN_1800137c0(undefined8 param_1, int param_2)
 * SIZE 0x6
 * ============================================================ */

bool FUN_1800137c0(undefined8 param_1,int param_2)

{
  return param_2 != 0;
}


/* ============================================================
 * FUNC 1800137d0  FUN_1800137d0
 * SIG  char * FUN_1800137d0(longlong * param_1, undefined4 param_2, char * param_3, longlong param_4)
 * SIZE 0xc7
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

char * FUN_1800137d0(longlong *param_1,undefined4 param_2,char *param_3,longlong param_4)

{
  char ****ppppcVar1;
  char *_Count;
  undefined1 auStack_78 [32];
  undefined4 local_58;
  char *local_50;
  longlong local_48;
  char ****local_40 [3];
  ulonglong local_28;
  ulonglong local_20;
  
  local_20 = DAT_1800270c0 ^ (ulonglong)auStack_78;
  if (param_4 != 0) {
    if (param_4 == 1) {
      *param_3 = '\0';
    }
    else {
      local_58 = param_2;
      local_50 = param_3;
      local_48 = param_4;
      (**(code **)(*param_1 + 0x28))(param_1,local_40,param_2);
      ppppcVar1 = (char ****)local_40;
      if (0xf < local_28) {
        ppppcVar1 = local_40[0];
      }
      _Count = (char *)(param_4 - 1);
      strncpy(param_3,(char *)ppppcVar1,(size_t)_Count);
      param_3[param_4 + -1] = '\0';
      param_3 = _Count;
      if (0xf < local_28) {
        ppppcVar1 = local_40[0];
        if ((0xfff < local_28 + 1) &&
           (ppppcVar1 = (char ****)local_40[0][-1],
           (char *)0x1f < (char *)((longlong)local_40[0] + (-8 - (longlong)ppppcVar1)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(ppppcVar1);
        param_3 = _Count;
      }
    }
  }
  return param_3;
}


/* ============================================================
 * FUNC 1800138a0  FUN_1800138a0
 * SIG  undefined8 * FUN_1800138a0(undefined8 param_1, undefined8 * param_2, int param_3)
 * SIZE 0x198
 * ============================================================ */

undefined8 * FUN_1800138a0(undefined8 param_1,undefined8 *param_2,int param_3)

{
  undefined8 uVar1;
  char *pcVar2;
  
  *param_2 = 0;
  param_2[1] = 0;
  if (param_3 == 1) {
    param_2[2] = 0xc;
    param_2[3] = 0xf;
    *param_2 = s_Already_open_180019210._0_8_;
    *(undefined4 *)(param_2 + 1) = s_Already_open_180019210._8_4_;
    *(undefined1 *)((longlong)param_2 + 0xc) = 0;
    return param_2;
  }
  if (param_3 == 2) {
    param_2[2] = 0xb;
    param_2[3] = 0xf;
    *param_2 = s_End_of_file_180019220._0_8_;
    *(undefined2 *)(param_2 + 1) = s_End_of_file_180019220._8_2_;
    *(char *)((longlong)param_2 + 10) = s_End_of_file_180019220[10];
    *(undefined1 *)((longlong)param_2 + 0xb) = 0;
    return param_2;
  }
  if (param_3 == 3) {
    param_2[2] = 0;
    param_2[3] = 0xf;
    pcVar2 = (char *)FUN_1800148d8(0x20);
    *param_2 = pcVar2;
    param_2[2] = 0x11;
    param_2[3] = 0x1f;
    uVar1 = s_Element_not_found_180019230._8_8_;
    *(undefined8 *)pcVar2 = s_Element_not_found_180019230._0_8_;
    *(undefined8 *)(pcVar2 + 8) = uVar1;
    pcVar2[0x10] = s_Element_not_found_180019230[0x10];
    pcVar2[0x11] = '\0';
    return param_2;
  }
  if (param_3 == 4) {
    param_2[2] = 0;
    param_2[3] = 0xf;
    pcVar2 = (char *)FUN_1800148d8(0x40);
    *param_2 = pcVar2;
    param_2[2] = 0x39;
    param_2[3] = 0x3f;
    uVar1 = s_The_descriptor_does_not_fit_into_180019248._8_8_;
    *(undefined8 *)pcVar2 = s_The_descriptor_does_not_fit_into_180019248._0_8_;
    *(undefined8 *)(pcVar2 + 8) = uVar1;
    uVar1 = s_The_descriptor_does_not_fit_into_180019248._24_8_;
    *(undefined8 *)(pcVar2 + 0x10) = s_The_descriptor_does_not_fit_into_180019248._16_8_;
    *(undefined8 *)(pcVar2 + 0x18) = uVar1;
    uVar1 = s_The_descriptor_does_not_fit_into_180019248._40_8_;
    *(undefined8 *)(pcVar2 + 0x20) = s_The_descriptor_does_not_fit_into_180019248._32_8_;
    *(undefined8 *)(pcVar2 + 0x28) = uVar1;
    *(undefined8 *)(pcVar2 + 0x30) = s_The_descriptor_does_not_fit_into_180019248._48_8_;
    pcVar2[0x38] = s_The_descriptor_does_not_fit_into_180019248[0x38];
    pcVar2[0x39] = '\0';
    return param_2;
  }
  param_2[2] = 0xf;
  param_2[3] = 0xf;
  *param_2 = s_asio_misc_error_180019288._0_8_;
  *(undefined4 *)(param_2 + 1) = s_asio_misc_error_180019288._8_4_;
  *(undefined2 *)((longlong)param_2 + 0xc) = s_asio_misc_error_180019288._12_2_;
  *(char *)((longlong)param_2 + 0xe) = s_asio_misc_error_180019288[0xe];
  *(undefined1 *)((longlong)param_2 + 0xf) = 0;
  return param_2;
}


/* ============================================================
 * FUNC 180013a40  FUN_180013a40
 * SIG  undefined8 * FUN_180013a40(undefined8 param_1, undefined8 * param_2, DWORD param_3)
 * SIZE 0x1d
 * ============================================================ */

undefined8 * FUN_180013a40(undefined8 param_1,undefined8 *param_2,DWORD param_3)

{
  FUN_180014210(param_2,param_3);
  return param_2;
}


/* ============================================================
 * FUNC 180013a60  FUN_180013a60
 * SIG  LPSTR FUN_180013a60(undefined8 param_1, uint param_2, LPSTR param_3, longlong param_4)
 * SIZE 0xeb
 * ============================================================ */

LPSTR FUN_180013a60(undefined8 param_1,uint param_2,LPSTR param_3,longlong param_4)

{
  char *pcVar1;
  DWORD DVar2;
  LPSTR pCVar3;
  ulonglong uVar4;
  
  if (param_4 != 0) {
    if (param_4 == 1) {
      *param_3 = '\0';
      return param_3;
    }
    DVar2 = FormatMessageA(0x1200,(LPCVOID)0x0,param_2,0x400,param_3,(DWORD)param_4,(va_list *)0x0);
    uVar4 = (ulonglong)(int)DVar2;
    if (DVar2 == 0) {
      FUN_180013db0(param_3,param_4,"Unknown error (%d)",(ulonglong)param_2);
      return param_3;
    }
    if (0 < (int)DVar2) {
      pCVar3 = param_3 + uVar4;
      do {
        DVar2 = (DWORD)uVar4;
        pcVar1 = pCVar3 + -1;
        pCVar3 = pCVar3 + -1;
        if ((*pcVar1 != '\n') && (*pcVar1 != '\r')) break;
        *pCVar3 = '\0';
        DVar2 = DVar2 - 1;
        uVar4 = (ulonglong)DVar2;
      } while (0 < (longlong)pCVar3 - (longlong)param_3);
    }
    if ((0 < (int)DVar2) && (param_3[(longlong)(int)DVar2 + -1] == '.')) {
      param_3[(longlong)(int)DVar2 + -1] = '\0';
    }
  }
  return param_3;
}


/* ============================================================
 * FUNC 180013b50  FUN_180013b50
 * SIG  char * FUN_180013b50(void)
 * SIZE 0x8
 * ============================================================ */

char * FUN_180013b50(void)

{
  return "asio.misc";
}


/* ============================================================
 * FUNC 180013b60  FUN_180013b60
 * SIG  char * FUN_180013b60(void)
 * SIZE 0x8
 * ============================================================ */

char * FUN_180013b60(void)

{
  return "system";
}


/* ============================================================
 * FUNC 180013b70  FUN_180013b70
 * SIG  undefined8 * FUN_180013b70(longlong param_1, undefined8 * param_2)
 * SIZE 0x19d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_180013b70(longlong param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 **ppuVar4;
  undefined8 *puVar5;
  ulonglong *puVar6;
  bool bVar7;
  undefined1 auStack_78 [40];
  undefined8 *local_50;
  undefined8 *puStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  undefined8 *local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  ulonglong uStack_18;
  ulonglong local_10;
  
  local_10 = DAT_1800270c0 ^ (ulonglong)auStack_78;
  local_50 = param_2;
  ppuVar4 = &local_30;
  if (*(char *)(param_1 + 0x78) == '\0') {
    local_50 = (undefined8 *)0x0;
    puStack_48 = (undefined8 *)0x0;
    ppuVar4 = &local_50;
  }
  else {
    local_30 = *(undefined8 **)(param_1 + 0x80);
    uStack_28 = *(undefined8 *)(param_1 + 0x88);
  }
  puVar5 = *ppuVar4;
  puVar1 = ppuVar4[1];
  local_50 = puVar5;
  puStack_48 = puVar1;
  bVar7 = puVar5 == puVar1;
  if (bVar7) {
    ppuVar4 = &local_30;
    uStack_28 = 0;
    local_30 = (undefined8 *)0x0;
    puVar5 = &local_20;
    local_20 = _DAT_180019650;
    uStack_18 = _UNK_180019658;
    puVar6 = &uStack_18;
  }
  else {
    local_40 = 0;
    uStack_38 = 0;
    local_50 = (undefined8 *)0x0;
    puStack_48 = (undefined8 *)0x0;
    FUN_180002210(&local_50,puVar5,(longlong)puVar1 - (longlong)puVar5);
    ppuVar4 = &local_50;
    puVar5 = &local_40;
    puVar6 = &uStack_38;
  }
  puVar1 = ppuVar4[1];
  puVar2 = ppuVar4[2];
  puVar3 = ppuVar4[3];
  *param_2 = *ppuVar4;
  param_2[1] = puVar1;
  param_2[2] = puVar2;
  param_2[3] = puVar3;
  *puVar5 = 0;
  *puVar6 = 0xf;
  *(undefined1 *)ppuVar4 = 0;
  if ((bVar7) && (0xf < uStack_18)) {
    puVar5 = local_30;
    if ((0xfff < uStack_18 + 1) &&
       (puVar5 = (undefined8 *)local_30[-1],
       0x1f < (ulonglong)((longlong)local_30 + (-8 - (longlong)puVar5)))) goto LAB_180013ce4;
    free(puVar5);
  }
  if ((!bVar7) && (0xf < uStack_38)) {
    puVar5 = local_50;
    if ((0xfff < uStack_38 + 1) &&
       (puVar5 = (undefined8 *)local_50[-1],
       0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)puVar5)))) {
LAB_180013ce4:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar5);
  }
  return param_2;
}


/* ============================================================
 * FUNC 180013d10  FUN_180013d10
 * SIG  undefined FUN_180013d10(undefined8 * param_1, ulonglong param_2, char param_3)
 * SIZE 0x98
 * ============================================================ */

void FUN_180013d10(undefined8 *param_1,ulonglong param_2,char param_3)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  ulonglong _Size;
  byte local_res8;
  
  uVar2 = param_1[2];
  puVar1 = param_1 + 2;
  if (param_2 <= uVar2) {
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    *puVar1 = param_2;
    *(undefined1 *)((longlong)param_1 + param_2) = 0;
    return;
  }
  _Size = param_2 - uVar2;
  if (param_1[3] - uVar2 < _Size) {
    FUN_180010e80(param_1,_Size,(ulonglong)local_res8,_Size,param_3);
    return;
  }
  *puVar1 = param_2;
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  memset((void *)((longlong)param_1 + uVar2),(int)param_3,_Size);
  *(undefined1 *)((longlong)((longlong)param_1 + uVar2) + _Size) = 0;
  return;
}


/* ============================================================
 * FUNC 180013db0  FUN_180013db0
 * SIG  undefined FUN_180013db0(undefined8 param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4)
 * SIZE 0x52
 * ============================================================ */

void FUN_180013db0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong *puVar1;
  undefined8 local_res20;
  
  local_res20 = param_4;
  puVar1 = (ulonglong *)FUN_180014510();
  __stdio_common_vsprintf(*puVar1 | 2,param_1,param_2,param_3,0,&local_res20);
  return;
}


/* ============================================================
 * FUNC 180013e10  FUN_180013e10
 * SIG  undefined8 FUN_180013e10(uint param_1)
 * SIZE 0x213
 * ============================================================ */

undefined8 FUN_180013e10(uint param_1)

{
  if ((int)param_1 < 0) {
    if ((param_1 & 0x1fff0000) == 0x70000) {
      param_1 = param_1 & 0xffff;
      goto LAB_180013e25;
    }
  }
  else {
LAB_180013e25:
    if (0x102 < (int)param_1) {
      if ((int)param_1 < 0x2715) {
        if (param_1 == 0x2714) {
          return 4;
        }
        if (0x4d4 < (int)param_1) {
          if (param_1 == 0x4d5) {
            return 0xb;
          }
          if (param_1 == 0x5b4) {
            return 0x8a;
          }
          if (param_1 == 0x961) {
            return 0x10;
          }
          if (param_1 == 0x964) {
            return 0x10;
          }
          if (param_1 == 0x1129) {
            return 0x16;
          }
          return 0xffffffff;
        }
        if (param_1 == 0x4d4) {
          return 0x6a;
        }
        if (0x3f3 < (int)param_1) {
          if (param_1 == 0x3f4) {
            return 5;
          }
          if (param_1 == 0x3f5) {
            return 5;
          }
          return 0xffffffff;
        }
        if (param_1 == 0x3f3) {
          return 5;
        }
        if (param_1 == 0x10b) {
          return 0x16;
        }
        if (param_1 == 0x3e3) {
          return 0x69;
        }
        if (param_1 == 0x3e6) {
          return 0xd;
        }
        return 0xffffffff;
      }
      switch(param_1) {
      case 0x2719:
        return 9;
      default:
        return 0xffffffff;
      case 0x271d:
        goto switchD_180013e62_caseD_5;
      case 0x271e:
        return 0xe;
      case 0x2726:
        goto switchD_180013e62_caseD_6;
      case 0x2728:
switchD_180013e62_caseD_4:
        return 0x18;
      case 0x2733:
        return 0x8c;
      case 0x2734:
        return 0x70;
      case 0x2735:
        return 0x67;
      case 0x2736:
        return 0x80;
      case 0x2737:
        return 0x6d;
      case 0x2738:
        return 0x73;
      case 0x2739:
        return 0x88;
      case 0x273a:
        return 0x7b;
      case 0x273b:
        return 0x87;
      case 0x273d:
        return 0x82;
      case 0x273f:
        return 0x66;
      case 0x2740:
        return 100;
      case 0x2741:
        return 0x65;
      case 0x2742:
        return 0x74;
      case 0x2743:
        return 0x76;
      case 0x2744:
        return 0x75;
      case 0x2745:
        return 0x6a;
      case 0x2746:
        return 0x6c;
      case 0x2747:
        return 0x77;
      case 0x2748:
        return 0x71;
      case 0x2749:
        return 0x7e;
      case 0x274c:
        goto switchD_180013e62_caseD_79;
      case 0x274d:
        return 0x6b;
      case 0x274f:
        goto switchD_180013e62_caseD_6f;
      case 0x2751:
        return 0x6e;
      }
    }
    if (param_1 == 0x102) {
      return 0x8a;
    }
  }
  switch(param_1) {
  case 0:
    return 0;
  case 1:
    return 0x28;
  case 2:
  case 3:
  case 0x35:
  case 0x43:
  case 0x7b:
    return 2;
  case 4:
    goto switchD_180013e62_caseD_4;
  case 5:
  case 0xc:
  case 0x10:
  case 0x13:
  case 0x20:
  case 0x52:
switchD_180013e62_caseD_5:
    return 0xd;
  case 6:
  case 0x57:
  case 0x83:
switchD_180013e62_caseD_6:
    return 0x16;
  default:
    return 0xffffffff;
  case 8:
  case 0xe:
    return 0xc;
  case 0xf:
  case 0x14:
  case 0x37:
    return 0x13;
  case 0x11:
    return 0x12;
  case 0x15:
    return 0xb;
  case 0x19:
  case 0x1d:
  case 0x1e:
  case 0x6e:
    return 5;
  case 0x21:
  case 0xd4:
    return 0x27;
  case 0x27:
  case 0x70:
    return 0x1c;
  case 0x32:
    return 0x81;
  case 0x50:
  case 0xb7:
    return 0x11;
  case 0x6d:
    return 0x20;
  case 0x6f:
  case 0xce:
switchD_180013e62_caseD_6f:
    return 0x26;
  case 0x79:
switchD_180013e62_caseD_79:
    return 0x8a;
  case 0x8e:
  case 0xaa:
    return 0x10;
  case 0x91:
    return 0x29;
  }
}


/* ============================================================
 * FUNC 180014210  FUN_180014210
 * SIG  undefined8 * FUN_180014210(undefined8 * param_1, DWORD param_2)
 * SIZE 0x21c
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180014210(undefined8 *param_1,DWORD param_2)

{
  void *pvVar1;
  CHAR *pCVar2;
  LPCWSTR hMem;
  DWORD DVar3;
  int iVar4;
  LPSTR lpMultiByteStr;
  CHAR *pCVar5;
  void *_Memory;
  longlong lVar6;
  undefined1 auStackY_a8 [32];
  LPCWSTR local_68 [2];
  LPCWSTR local_58;
  CHAR local_50;
  undefined7 uStack_4f;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  ulonglong local_30;
  
  local_30 = DAT_1800270c0 ^ (ulonglong)auStackY_a8;
  local_68[0] = (LPCWSTR)0x0;
  DVar3 = FormatMessageW(0x1300,(LPCVOID)0x0,param_2,0x400,(LPWSTR)local_68,0,(va_list *)0x0);
  hMem = local_68[0];
  if (DVar3 == 0) {
    FUN_180014430(param_1,param_2);
  }
  else {
    local_58 = local_68[0];
    iVar4 = WideCharToMultiByte(0,0,local_68[0],-1,(LPSTR)0x0,0,(LPCSTR)0x0,(LPBOOL)0x0);
    if (iVar4 == 0) {
      FUN_180014430(param_1,param_2);
    }
    else {
      FUN_180011230((undefined8 *)&local_50,(longlong)iVar4,'\0');
      lpMultiByteStr = &local_50;
      if (0xf < uStack_38) {
        lpMultiByteStr = (LPSTR)CONCAT71(uStack_4f,local_50);
      }
      iVar4 = WideCharToMultiByte(0,0,local_68[0],-1,lpMultiByteStr,iVar4,(LPCSTR)0x0,(LPBOOL)0x0);
      if (iVar4 == 0) {
        FUN_180014430(param_1,param_2);
        if (0xf < uStack_38) {
          pvVar1 = (void *)CONCAT71(uStack_4f,local_50);
          _Memory = pvVar1;
          if ((0xfff < uStack_38 + 1) &&
             (_Memory = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(_Memory);
        }
      }
      else {
        iVar4 = iVar4 + -1;
        lVar6 = (longlong)iVar4;
        pCVar2 = (CHAR *)CONCAT71(uStack_4f,local_50);
        if (0 < iVar4) {
          do {
            pCVar5 = &local_50;
            if (0xf < uStack_38) {
              pCVar5 = pCVar2;
            }
            if (pCVar5[lVar6 + -1] != '\n') {
              pCVar5 = &local_50;
              if (0xf < uStack_38) {
                pCVar5 = pCVar2;
              }
              if (pCVar5[lVar6 + -1] != '\r') break;
            }
            iVar4 = iVar4 + -1;
            lVar6 = lVar6 + -1;
          } while (0 < lVar6);
          if (0 < iVar4) {
            pCVar5 = &local_50;
            if (0xf < uStack_38) {
              pCVar5 = pCVar2;
            }
            if (pCVar5[(longlong)iVar4 + -1] == '.') {
              iVar4 = iVar4 + -1;
            }
          }
        }
        FUN_180013d10((undefined8 *)&local_50,(longlong)iVar4,'\0');
        *param_1 = CONCAT71(uStack_4f,local_50);
        param_1[1] = uStack_48;
        param_1[2] = local_40;
        param_1[3] = uStack_38;
      }
      local_50 = '\0';
      uStack_38 = 0xf;
      local_40 = 0;
    }
    LocalFree(hMem);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180014430  FUN_180014430
 * SIG  undefined8 * FUN_180014430(undefined8 * param_1, uint param_2)
 * SIZE 0x8d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180014430(undefined8 *param_1,uint param_2)

{
  longlong lVar1;
  size_t sVar3;
  size_t sVar2;
  undefined1 auStack_68 [40];
  undefined8 *local_40;
  char local_38 [40];
  ulonglong local_10;
  
  local_10 = DAT_1800270c0 ^ (ulonglong)auStack_68;
  local_40 = param_1;
  FUN_180013db0(local_38,0x26,"Unknown error (%d)",(ulonglong)param_2);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  sVar3 = 0xffffffffffffffff;
  do {
    sVar2 = sVar3 + 1;
    lVar1 = sVar3 + 1;
    sVar3 = sVar2;
  } while (local_38[lVar1] != '\0');
  FUN_180002210(param_1,local_38,sVar2);
  return param_1;
}


/* ============================================================
 * FUNC 1800144c0  FUN_1800144c0
 * SIG  int FUN_1800144c0(int * param_1)
 * SIZE 0x42
 * ============================================================ */

int FUN_1800144c0(int *param_1)

{
  ulonglong uVar1;
  undefined1 auVar2 [16];
  longlong lVar3;
  
  if (*(longlong *)(param_1 + 4) == 1) {
    uVar1 = *(ulonglong *)(param_1 + 2);
    auVar2._8_8_ = 0;
    auVar2._0_8_ = uVar1;
    lVar3 = SUB168(ZEXT816(0x4800144005b3) * auVar2,8);
    return ((int)uVar1 + (int)((uVar1 - lVar3 >> 1) + lVar3 >> 0x14) * -0x1ffff7) * 1000 + *param_1;
  }
  return *param_1;
}


/* ============================================================
 * FUNC 180014510  FUN_180014510
 * SIG  undefined * FUN_180014510(void)
 * SIZE 0x8
 * ============================================================ */

undefined * FUN_180014510(void)

{
  return &DAT_18002b8c0;
}


/* ============================================================
 * FUNC 180014808  `eh_vector_destructor_iterator'
 * SIG  void `eh_vector_destructor_iterator'(void * param_1, __uint64 param_2, __uint64 param_3, _func_void_void_ptr * param_4)
 * SIZE 0x6b
 * ============================================================ */

/* Library Function - Single Match
    void __cdecl `eh vector destructor iterator'(void * __ptr64,unsigned __int64,unsigned
   __int64,void (__cdecl*)(void * __ptr64))
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl
_eh_vector_destructor_iterator_
          (void *param_1,__uint64 param_2,__uint64 param_3,_func_void_void_ptr *param_4)

{
  void *pvVar1;
  
  pvVar1 = (void *)(param_2 * param_3 + (longlong)param_1);
  while( true ) {
    if (param_3 == 0) break;
    pvVar1 = (void *)((longlong)pvVar1 - param_2);
    (*(code *)PTR__guard_dispatch_icall_180017a40)(pvVar1);
    param_3 = param_3 - 1;
  }
  return;
}


/* ============================================================
 * FUNC 180014874  __ArrayUnwind
 * SIG  void __ArrayUnwind(void * param_1, __uint64 param_2, __uint64 param_3, _func_void_void_ptr * param_4)
 * SIZE 0x61
 * ============================================================ */

/* Library Function - Single Match
    void __cdecl __ArrayUnwind(void * __ptr64,unsigned __int64,unsigned __int64,void (__cdecl*)(void
   * __ptr64))
   
   Library: Visual Studio 2019 Release */

void __cdecl
__ArrayUnwind(void *param_1,__uint64 param_2,__uint64 param_3,_func_void_void_ptr *param_4)

{
  __uint64 _Var1;
  
  for (_Var1 = 0; _Var1 != param_3; _Var1 = _Var1 + 1) {
    param_1 = (void *)((longlong)param_1 - param_2);
    (*(code *)PTR__guard_dispatch_icall_180017a40)(param_1);
  }
  return;
}


/* ============================================================
 * FUNC 1800148d8  FUN_1800148d8
 * SIG  undefined FUN_1800148d8(size_t param_1)
 * SIZE 0x3a
 * ============================================================ */

void FUN_1800148d8(size_t param_1)

{
  int iVar1;
  void *pvVar2;
  
  do {
    pvVar2 = malloc(param_1);
    if (pvVar2 != (void *)0x0) {
      return;
    }
    iVar1 = _callnewh(param_1);
  } while (iVar1 != 0);
  if (param_1 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180008ba0();
  }
                    /* WARNING: Subroutine does not return */
  FUN_180015168();
}


/* ============================================================
 * FUNC 180014924  __GSHandlerCheck
 * SIG  undefined8 __GSHandlerCheck(undefined8 param_1, undefined8 param_2, undefined8 param_3, longlong param_4)
 * SIZE 0x1d
 * ============================================================ */

/* Library Function - Single Match
    __GSHandlerCheck
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8
__GSHandlerCheck(undefined8 param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4);
  return 1;
}


/* ============================================================
 * FUNC 180014944  __GSHandlerCheckCommon
 * SIG  ulonglong __GSHandlerCheckCommon(undefined8 param_1, longlong param_2)
 * SIZE 0x5b
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

ulonglong __GSHandlerCheckCommon(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar2 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8);
  uVar1 = *(ulonglong *)(param_2 + 8);
  if ((*(byte *)(uVar2 + 3 + uVar1) & 0xf) != 0) {
    uVar1 = (ulonglong)(*(byte *)(uVar2 + 3 + uVar1) & 0xfffffff0);
  }
  return uVar1;
}


/* ============================================================
 * FUNC 1800149a0  FID_conflict:__GSHandlerCheck_EH
 * SIG  undefined FID_conflict:__GSHandlerCheck_EH(longlong param_1, undefined8 param_2, undefined8 param_3, longlong param_4)
 * SIZE 0x7f
 * ============================================================ */

/* Library Function - Multiple Matches With Different Base Names
    __GSHandlerCheck_EH
    __GSHandlerCheck_EH4
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void FID_conflict___GSHandlerCheck_EH
               (longlong param_1,undefined8 param_2,undefined8 param_3,longlong param_4)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_4 + 0x38);
  __GSHandlerCheckCommon(param_2,param_4);
  if ((*(uint *)(lVar1 + 4) & ((*(uint *)(param_1 + 4) & 0x66) != 0) + 1) != 0) {
    __CxxFrameHandler4(param_1,param_2,param_3,param_4);
  }
  return;
}


/* ============================================================
 * FUNC 180014a30  __security_check_cookie
 * SIG  void __security_check_cookie(uintptr_t _StackCookie)
 * SIZE 0x1e
 * ============================================================ */

/* WARNING: This is an inlined function */

void __cdecl __security_check_cookie(uintptr_t _StackCookie)

{
  if ((_StackCookie == DAT_1800270c0) && ((short)(_StackCookie >> 0x30) == 0)) {
    return;
  }
  FUN_1800151c4();
  return;
}


/* ============================================================
 * FUNC 180014a50  FUN_180014a50
 * SIG  undefined8 * FUN_180014a50(undefined8 * param_1, ulonglong param_2)
 * SIZE 0x2b
 * ============================================================ */

undefined8 * FUN_180014a50(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = type_info::vftable;
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


/* ============================================================
 * FUNC 180014a7c  __scrt_acquire_startup_lock
 * SIG  undefined8 __scrt_acquire_startup_lock(void)
 * SIZE 0x39
 * ============================================================ */

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

ulonglong __scrt_acquire_startup_lock(void)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  uVar2 = CONCAT71(extraout_var,bVar1);
  if ((int)uVar2 == 0) {
LAB_180014aaa:
    uVar2 = uVar2 & 0xffffffffffffff00;
  }
  else {
    do {
      uVar2 = 0;
      LOCK();
      bVar1 = DAT_18002b8d8 == 0;
      if (bVar1) {
        DAT_18002b8d8 = *(ulonglong *)((longlong)Self + 8);
      }
      else {
        uVar2 = DAT_18002b8d8;
      }
      UNLOCK();
      if (bVar1) goto LAB_180014aaa;
    } while (*(ulonglong *)((longlong)Self + 8) != uVar2);
    uVar2 = CONCAT71((int7)(uVar2 >> 8),1);
  }
  return uVar2;
}


/* ============================================================
 * FUNC 180014ab8  __scrt_dllmain_after_initialize_c
 * SIG  undefined8 __scrt_dllmain_after_initialize_c(void)
 * SIZE 0x34
 * ============================================================ */

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_1800154b8();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = FUN_18001530c();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}


/* ============================================================
 * FUNC 180014aec  FUN_180014aec
 * SIG  bool FUN_180014aec(void)
 * SIZE 0x15
 * ============================================================ */

bool FUN_180014aec(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_180014c24(0);
  return (char)uVar1 != '\0';
}


/* ============================================================
 * FUNC 180014b04  FUN_180014b04
 * SIG  undefined1 FUN_180014b04(ConstVisitor<DocumentPlacedArt::PlacedArt> * param_1, PlacedArt * param_2)
 * SIZE 0x28
 * ============================================================ */

undefined1 FUN_180014b04(ConstVisitor<DocumentPlacedArt::PlacedArt> *param_1,PlacedArt *param_2)

{
  bool bVar1;
  
  bVar1 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
  if (bVar1) {
    bVar1 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
    if (bVar1) {
      return 1;
    }
    ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
  }
  return 0;
}


/* ============================================================
 * FUNC 180014b2c  FUN_180014b2c
 * SIG  undefined1 FUN_180014b2c(ConstVisitor<DocumentPlacedArt::PlacedArt> * param_1, PlacedArt * param_2)
 * SIZE 0x15
 * ============================================================ */

undefined1 FUN_180014b2c(ConstVisitor<DocumentPlacedArt::PlacedArt> *param_1,PlacedArt *param_2)

{
  ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
  ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
  return 1;
}


/* ============================================================
 * FUNC 180014b44  __scrt_dllmain_exception_filter
 * SIG  undefined __scrt_dllmain_exception_filter(undefined8 param_1, int param_2, undefined8 param_3, undefined * param_4, undefined4 param_5, undefined8 param_6)
 * SIZE 0x60
 * ============================================================ */

/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_exception_filter
               (undefined8 param_1,int param_2,undefined8 param_3,undefined *param_4,
               undefined4 param_5,undefined8 param_6)

{
  bool bVar1;
  undefined7 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) && (param_2 == 1)) {
    (*(code *)PTR__guard_dispatch_icall_180017a40)(param_1,0,param_3);
  }
  _seh_filter_dll(param_5,param_6);
  return;
}


/* ============================================================
 * FUNC 180014ba4  __scrt_dllmain_uninitialize_c
 * SIG  undefined __scrt_dllmain_uninitialize_c(void)
 * SIZE 0x30
 * ============================================================ */

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    _execute_onexit_table(&DAT_18002b8e8);
    return;
  }
  uVar2 = FUN_180008860();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}


/* ============================================================
 * FUNC 180014bd4  FUN_180014bd4
 * SIG  undefined FUN_180014bd4(undefined8 param_1, PlacedArt * param_2)
 * SIZE 0x14
 * ============================================================ */

void FUN_180014bd4(undefined8 param_1,PlacedArt *param_2)

{
  ConstVisitor<DocumentPlacedArt::PlacedArt> *this;
  
  this = (ConstVisitor<DocumentPlacedArt::PlacedArt> *)0x0;
  ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit
            ((ConstVisitor<DocumentPlacedArt::PlacedArt> *)0x0,param_2);
  ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(this,param_2);
  return;
}


/* ============================================================
 * FUNC 180014be8  FUN_180014be8
 * SIG  longlong FUN_180014be8(ConstVisitor<DocumentPlacedArt::PlacedArt> * param_1, PlacedArt * param_2)
 * SIZE 0x3a
 * ============================================================ */

longlong FUN_180014be8(ConstVisitor<DocumentPlacedArt::PlacedArt> *param_1,PlacedArt *param_2)

{
  bool bVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if ((int)param_1 == 0) {
    DAT_18002b8e0 = 1;
  }
  FUN_18001530c();
  bVar1 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
  uVar2 = extraout_var;
  if (bVar1) {
    bVar1 = ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
    if (bVar1) {
      return CONCAT71(extraout_var_00,1);
    }
    ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit
              ((ConstVisitor<DocumentPlacedArt::PlacedArt> *)0x0,param_2);
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}


/* ============================================================
 * FUNC 180014c24  FUN_180014c24
 * SIG  undefined8 FUN_180014c24(uint param_1)
 * SIZE 0x8a
 * ============================================================ */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_180014c24(uint param_1)

{
  bool bVar1;
  ulonglong in_RAX;
  undefined7 extraout_var;
  
  if (DAT_18002b8e1 == '\0') {
    if (1 < param_1) {
                    /* WARNING: Subroutine does not return */
      FUN_1800154d4(5);
    }
    bVar1 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar1) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_18002b8e8 = _DAT_180019670;
      uRam000000018002b8f0 = _UNK_180019678;
      _DAT_18002b8f8 = 0xffffffffffffffff;
      _DAT_18002b900 = _DAT_180019670;
      uRam000000018002b908 = _UNK_180019678;
      _DAT_18002b910 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_18002b8e8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_18002b900), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_18002b8e1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}


/* ============================================================
 * FUNC 180014cb0  FUN_180014cb0
 * SIG  ulonglong FUN_180014cb0(longlong param_1)
 * SIZE 0x96
 * ============================================================ */

ulonglong FUN_180014cb0(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  longlong lVar3;
  longlong lVar4;
  
  uVar1 = 0x5a4d;
  if (IMAGE_DOS_HEADER_180000000.e_magic == (char  [2])0x5a4d) {
    lVar3 = (longlong)(int)IMAGE_DOS_HEADER_180000000.e_lfanew;
    if ((*(int *)(lVar3 + 0x180000000) == 0x4550) &&
       (uVar1 = 0x20b,
       *(short *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -4) == 0x20b)) {
      lVar4 = (ulonglong)*(ushort *)((longlong)IMAGE_DOS_HEADER_180000000.e_res_4_ + lVar3 + -8) +
              0x18 + lVar3 + 0x180000000;
      uVar1 = (ulonglong)*(ushort *)(IMAGE_DOS_HEADER_180000000.e_magic + lVar3 + 6);
      lVar3 = lVar4 + uVar1 * 0x28;
      for (; lVar4 != lVar3; lVar4 = lVar4 + 0x28) {
        if (((ulonglong)*(uint *)(lVar4 + 0xc) <= param_1 - 0x180000000U) &&
           (uVar1 = (ulonglong)(*(int *)(lVar4 + 8) + *(uint *)(lVar4 + 0xc)),
           param_1 - 0x180000000U < uVar1)) goto LAB_180014d26;
      }
      lVar4 = 0;
LAB_180014d26:
      if (lVar4 == 0) {
        return uVar1 & 0xffffffffffffff00;
      }
      uVar2 = (uint7)(uVar1 >> 8);
      if (*(int *)(lVar4 + 0x24) < 0) {
        return (ulonglong)uVar2 << 8;
      }
      return CONCAT71(uVar2,1);
    }
  }
  return uVar1 & 0xffffffffffffff00;
}


/* ============================================================
 * FUNC 180014d48  __scrt_release_startup_lock
 * SIG  undefined __scrt_release_startup_lock(char param_1)
 * SIZE 0x24
 * ============================================================ */

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_18002b8d8 = 0;
    UNLOCK();
  }
  return;
}


/* ============================================================
 * FUNC 180014d6c  __scrt_uninitialize_crt
 * SIG  undefined1 __scrt_uninitialize_crt(ConstVisitor<DocumentPlacedArt::PlacedArt> * param_1, PlacedArt * param_2)
 * SIZE 0x29
 * ============================================================ */

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1
__scrt_uninitialize_crt(ConstVisitor<DocumentPlacedArt::PlacedArt> *param_1,PlacedArt *param_2)

{
  undefined7 uVar1;
  char cVar2;
  undefined7 uVar3;
  
  cVar2 = (char)param_2;
  uVar3 = (undefined7)((ulonglong)param_2 >> 8);
  uVar1 = (undefined7)((ulonglong)param_1 >> 8);
  if ((DAT_18002b8e0 == '\0') || (cVar2 == '\0')) {
    ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit(param_1,param_2);
    ArtDoc::ConstVisitor<DocumentPlacedArt::PlacedArt>::Visit
              ((ConstVisitor<DocumentPlacedArt::PlacedArt> *)CONCAT71(uVar1,(char)param_1),
               (PlacedArt *)CONCAT71(uVar3,cVar2));
  }
  return 1;
}


/* ============================================================
 * FUNC 180014d98  _onexit
 * SIG  _onexit_t _onexit(_onexit_t _Func)
 * SIZE 0x3a
 * ============================================================ */

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_18002b8e8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_18002b8e8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}


/* ============================================================
 * FUNC 180014dd4  atexit
 * SIG  int atexit(_func_5014 * param_1)
 * SIZE 0x17
 * ============================================================ */

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}


/* ============================================================
 * FUNC 180014dec  FUN_180014dec
 * SIG  ulonglong FUN_180014dec(ConstVisitor<DocumentPlacedArt::PlacedArt> * param_1, int param_2, PlacedArt * param_3)
 * SIZE 0x50
 * ============================================================ */

ulonglong FUN_180014dec(ConstVisitor<DocumentPlacedArt::PlacedArt> *param_1,int param_2,
                       PlacedArt *param_3)

{
  byte bVar1;
  undefined1 uVar2;
  ulonglong uVar3;
  undefined7 extraout_var;
  
  if (param_2 == 0) {
    uVar2 = FUN_180014f54(CONCAT71((int7)((ulonglong)param_1 >> 8),param_3 != (PlacedArt *)0x0));
    return CONCAT71(extraout_var,uVar2);
  }
  if (param_2 == 1) {
    uVar3 = FUN_180014e3c(param_1,param_3);
    return uVar3;
  }
  if (param_2 == 2) {
    bVar1 = FUN_180014b04(param_1,(PlacedArt *)0x0);
  }
  else {
    if (param_2 != 3) {
      return 1;
    }
    bVar1 = FUN_180014b2c(param_1,(PlacedArt *)0x1);
  }
  return (ulonglong)bVar1;
}


/* ============================================================
 * FUNC 180014e3c  FUN_180014e3c
 * SIG  undefined8 FUN_180014e3c(undefined8 param_1, PlacedArt * param_2)
 * SIZE 0x114
 * ============================================================ */

undefined8 FUN_180014e3c(undefined8 param_1,PlacedArt *param_2)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  
  lVar4 = FUN_180014be8((ConstVisitor<DocumentPlacedArt::PlacedArt> *)0x0,param_2);
  if ((char)lVar4 != '\0') {
    uVar5 = __scrt_acquire_startup_lock();
    bVar1 = true;
    if (DAT_18002b8d0 != 0) {
                    /* WARNING: Subroutine does not return */
      FUN_1800154d4(7);
    }
    DAT_18002b8d0 = 1;
    bVar2 = FUN_180014aec();
    if (bVar2) {
      FUN_180015734();
      FUN_1800156ec();
      FUN_180015710();
      iVar3 = _initterm_e(&DAT_180017d88,&DAT_180017d90);
      if ((iVar3 == 0) && (uVar6 = __scrt_dllmain_after_initialize_c(), (char)uVar6 != '\0')) {
        _initterm(&DAT_180017a68,&DAT_180017d80);
        DAT_18002b8d0 = 2;
        bVar1 = false;
      }
    }
    __scrt_release_startup_lock((char)uVar5);
    if (!bVar1) {
      plVar7 = (longlong *)FUN_18001572c();
      if ((*plVar7 != 0) && (uVar8 = FUN_180014cb0((longlong)plVar7), (char)uVar8 != '\0')) {
        (*(code *)PTR__guard_dispatch_icall_180017a40)(param_1,2,param_2);
      }
      DAT_18002b918 = DAT_18002b918 + 1;
      return 1;
    }
  }
  return 0;
}


/* ============================================================
 * FUNC 180014f54  FUN_180014f54
 * SIG  undefined1 FUN_180014f54(undefined8 param_1)
 * SIZE 0x7d
 * ============================================================ */

undefined1 FUN_180014f54(undefined8 param_1)

{
  undefined1 uVar1;
  undefined8 uVar2;
  undefined7 uVar4;
  ConstVisitor<DocumentPlacedArt::PlacedArt> *pCVar3;
  PlacedArt *pPVar5;
  
  uVar1 = (undefined1)param_1;
  if (DAT_18002b918 < 1) {
    uVar1 = 0;
  }
  else {
    DAT_18002b918 = DAT_18002b918 + -1;
    uVar2 = __scrt_acquire_startup_lock();
    if (DAT_18002b8d0 != 2) {
                    /* WARNING: Subroutine does not return */
      FUN_1800154d4(7);
    }
    __scrt_dllmain_uninitialize_c();
    FUN_1800156fc();
    FUN_180015770();
    DAT_18002b8d0 = 0;
    uVar4 = (undefined7)((ulonglong)param_1 >> 8);
    __scrt_release_startup_lock((char)uVar2);
    pPVar5 = (PlacedArt *)0x0;
    pCVar3 = (ConstVisitor<DocumentPlacedArt::PlacedArt> *)CONCAT71(uVar4,uVar1);
    uVar1 = __scrt_uninitialize_crt(pCVar3,(PlacedArt *)0x0);
    FUN_180014bd4(pCVar3,pPVar5);
  }
  return uVar1;
}


/* ============================================================
 * FUNC 180014fd4  dllmain_dispatch
 * SIG  int dllmain_dispatch(HINSTANCE__ * param_1, ulong param_2, void * param_3)
 * SIZE 0x12b
 * ============================================================ */

/* Library Function - Single Match
    int __cdecl dllmain_dispatch(struct HINSTANCE__ * __ptr64 const,unsigned long,void * __ptr64
   const)
   
   Library: Visual Studio 2019 Release */

int __cdecl dllmain_dispatch(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  HINSTANCE__ *pHVar3;
  int iVar4;
  
  if ((param_2 == 0) && (DAT_18002b918 < 1)) {
    iVar4 = 0;
  }
  else {
    if (param_2 - 1 < 2) {
      if ((DAT_180019680 != 0) &&
         (iVar4 = (*(code *)PTR__guard_dispatch_icall_180017a40)(), iVar4 == 0)) {
        return 0;
      }
      uVar1 = FUN_180014dec((ConstVisitor<DocumentPlacedArt::PlacedArt> *)param_1,param_2,param_3);
      if ((int)uVar1 == 0) {
        return 0;
      }
    }
    uVar2 = DllMain(param_1,param_2);
    iVar4 = (int)uVar2;
    if ((param_2 == 1) && (iVar4 == 0)) {
      pHVar3 = param_1;
      DllMain(param_1,0);
      FUN_180014f54(CONCAT71((int7)((ulonglong)pHVar3 >> 8),param_3 != (void *)0x0));
      if (DAT_180019680 != 0) {
        (*(code *)PTR__guard_dispatch_icall_180017a40)(param_1,0,param_3);
      }
    }
    if ((param_2 == 0) || (param_2 == 3)) {
      uVar1 = FUN_180014dec((ConstVisitor<DocumentPlacedArt::PlacedArt> *)param_1,param_2,param_3);
      iVar4 = 0;
      if ((int)uVar1 != 0) {
        if (DAT_180019680 == 0) {
          iVar4 = 1;
        }
        else {
          iVar4 = (*(code *)PTR__guard_dispatch_icall_180017a40)(param_1,param_2,param_3);
        }
      }
    }
  }
  return iVar4;
}


/* ============================================================
 * FUNC 180015108  entry
 * SIG  undefined entry(HINSTANCE__ * param_1, ulong param_2, void * param_3)
 * SIZE 0x3d
 * ============================================================ */

void entry(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  if (param_2 == 1) {
    __security_init_cookie();
  }
  dllmain_dispatch(param_1,param_2,param_3);
  return;
}


/* ============================================================
 * FUNC 180015148  FUN_180015148
 * SIG  undefined8 * FUN_180015148(undefined8 * param_1)
 * SIZE 0x1e
 * ============================================================ */

undefined8 * FUN_180015148(undefined8 *param_1)

{
  param_1[2] = 0;
  param_1[1] = "bad allocation";
  *param_1 = std::bad_alloc::vftable;
  return param_1;
}


/* ============================================================
 * FUNC 180015168  FUN_180015168
 * SIG  undefined FUN_180015168(void)
 * SIZE 0x1f
 * ============================================================ */

void FUN_180015168(void)

{
  undefined8 local_28 [5];
  
  FUN_180015148(local_28);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_28,(ThrowInfo *)&DAT_18001fd48);
}


/* ============================================================
 * FUNC 180015190  __raise_securityfailure
 * SIG  undefined __raise_securityfailure(_EXCEPTION_POINTERS * param_1)
 * SIZE 0x34
 * ============================================================ */

/* Library Function - Single Match
    __raise_securityfailure
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __raise_securityfailure(_EXCEPTION_POINTERS *param_1)

{
  HANDLE pvVar1;
  
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  UnhandledExceptionFilter(param_1);
  pvVar1 = GetCurrentProcess();
                    /* WARNING: Could not recover jumptable at 0x0001800151bd. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  TerminateProcess(pvVar1,0xc0000409);
  return;
}


/* ============================================================
 * FUNC 1800151c4  FUN_1800151c4
 * SIG  undefined FUN_1800151c4(void)
 * SIZE 0xd2
 * ============================================================ */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1800151c4(void)

{
  code *pcVar1;
  BOOL BVar2;
  undefined1 *puVar3;
  undefined1 auStack_38 [8];
  undefined1 auStack_30 [48];
  
  BVar2 = IsProcessorFeaturePresent(0x17);
  puVar3 = auStack_38;
  if (BVar2 != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(2);
    puVar3 = auStack_30;
  }
  *(undefined8 *)(puVar3 + -8) = 0x1800151ef;
  capture_previous_context((PCONTEXT)&DAT_18002b9c0);
  _DAT_18002b930 = *(undefined8 *)(puVar3 + 0x38);
  _DAT_18002ba58 = puVar3 + 0x40;
  _DAT_18002ba40 = *(undefined8 *)(puVar3 + 0x40);
  _DAT_18002b920 = 0xc0000409;
  _DAT_18002b924 = 1;
  _DAT_18002b938 = 1;
  DAT_18002b940 = 2;
  *(undefined8 *)(puVar3 + 0x20) = DAT_1800270c0;
  *(undefined8 *)(puVar3 + 0x28) = DAT_180027100;
  *(undefined8 *)(puVar3 + -8) = 0x180015291;
  DAT_18002bab8 = _DAT_18002b930;
  __raise_securityfailure((_EXCEPTION_POINTERS *)&PTR_DAT_180019698);
  return;
}


/* ============================================================
 * FUNC 180015298  capture_previous_context
 * SIG  undefined capture_previous_context(PCONTEXT param_1)
 * SIZE 0x71
 * ============================================================ */

/* Library Function - Single Match
    capture_previous_context
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void capture_previous_context(PCONTEXT param_1)

{
  DWORD64 ControlPc;
  PRUNTIME_FUNCTION FunctionEntry;
  int iVar1;
  DWORD64 local_res8;
  ulonglong local_res10;
  PVOID local_res18 [2];
  
  RtlCaptureContext();
  ControlPc = param_1->Rip;
  iVar1 = 0;
  do {
    FunctionEntry = RtlLookupFunctionEntry(ControlPc,&local_res8,(PUNWIND_HISTORY_TABLE)0x0);
    if (FunctionEntry == (PRUNTIME_FUNCTION)0x0) {
      return;
    }
    RtlVirtualUnwind(0,local_res8,ControlPc,FunctionEntry,param_1,local_res18,&local_res10,
                     (PKNONVOLATILE_CONTEXT_POINTERS)0x0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  return;
}


/* ============================================================
 * FUNC 18001530c  FUN_18001530c
 * SIG  undefined8 FUN_18001530c(void)
 * SIZE 0x1ac
 * ============================================================ */

/* WARNING: Removing unreachable block (ram,0x0001800153d6) */
/* WARNING: Removing unreachable block (ram,0x000180015346) */
/* WARNING: Removing unreachable block (ram,0x00018001531f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_18001530c(void)

{
  int *piVar1;
  uint *puVar2;
  longlong lVar3;
  uint uVar4;
  undefined8 uVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  byte in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  uVar8 = 0;
  puVar2 = (uint *)cpuid_Version_info(1);
  uVar4 = puVar2[3];
  if ((piVar1[2] == 0x49656e69 && piVar1[3] == 0x6c65746e) && piVar1[1] == 0x756e6547) {
    _DAT_180027120 = 0xffffffffffffffff;
    uVar7 = *puVar2 & 0xfff3ff0;
    _DAT_180027118 = 0x8000;
    if ((((uVar7 == 0x106c0) || (uVar7 == 0x20660)) || (uVar7 == 0x20670)) ||
       ((uVar7 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar7 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_18002be90 = DAT_18002be90 | 1;
    }
  }
  if (6 < *piVar1) {
    lVar3 = cpuid_Extended_Feature_Enumeration_info(7);
    uVar8 = *(uint *)(lVar3 + 4);
    if ((uVar8 >> 9 & 1) != 0) {
      DAT_18002be90 = DAT_18002be90 | 2;
    }
  }
  _DAT_180027110 = 1;
  DAT_180027114 = 2;
  if ((uVar4 >> 0x14 & 1) != 0) {
    _DAT_180027110 = 2;
    DAT_180027114 = 6;
    if (((uVar4 >> 0x1b & 1) != 0) && ((uVar4 >> 0x1c & 1) != 0)) {
      uVar5 = xinuse(0);
      bVar6 = in_XCR0 & (byte)uVar5;
      if ((bVar6 & 6) == 6) {
        _DAT_180027110 = 3;
        DAT_180027114 = 0xe;
        if ((uVar8 & 0x20) != 0) {
          _DAT_180027110 = 5;
          DAT_180027114 = 0x2e;
          if (((uVar8 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
            DAT_180027114 = 0x6e;
            _DAT_180027110 = 6;
          }
        }
      }
    }
  }
  return 0;
}


/* ============================================================
 * FUNC 1800154b8  FUN_1800154b8
 * SIG  undefined8 FUN_1800154b8(void)
 * SIZE 0x6
 * ============================================================ */

undefined8 FUN_1800154b8(void)

{
  return 1;
}


/* ============================================================
 * FUNC 1800154c0  __scrt_is_ucrt_dll_in_use
 * SIG  bool __scrt_is_ucrt_dll_in_use(void)
 * SIZE 0xc
 * ============================================================ */

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_180027130 != 0;
}


/* ============================================================
 * FUNC 1800154cc  FUN_1800154cc
 * SIG  undefined FUN_1800154cc(void)
 * SIZE 0x8
 * ============================================================ */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1800154cc(void)

{
  _DAT_18002be94 = 0;
  return;
}


/* ============================================================
 * FUNC 1800154d4  FUN_1800154d4
 * SIG  undefined FUN_1800154d4(undefined4 param_1)
 * SIZE 0x148
 * ============================================================ */

void FUN_1800154d4(undefined4 param_1)

{
  code *pcVar1;
  BOOL BVar2;
  LONG LVar3;
  PRUNTIME_FUNCTION FunctionEntry;
  undefined1 *puVar4;
  undefined8 unaff_retaddr;
  undefined8 local_res10;
  undefined1 local_res18 [8];
  undefined1 local_res20 [8];
  undefined1 auStack_5c8 [8];
  undefined1 auStack_5c0 [232];
  undefined1 local_4d8 [152];
  undefined1 *local_440;
  DWORD64 local_3e0;
  
  BVar2 = IsProcessorFeaturePresent(0x17);
  puVar4 = auStack_5c8;
  if (BVar2 != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(param_1);
    puVar4 = auStack_5c0;
  }
  *(undefined8 *)(puVar4 + -8) = 0x180015508;
  FUN_1800154cc();
  *(undefined8 *)(puVar4 + -8) = 0x180015519;
  memset(local_4d8,0,0x4d0);
  *(undefined8 *)(puVar4 + -8) = 0x180015523;
  RtlCaptureContext(local_4d8);
  *(undefined8 *)(puVar4 + -8) = 0x18001553d;
  FunctionEntry = RtlLookupFunctionEntry(local_3e0,&local_res10,(PUNWIND_HISTORY_TABLE)0x0);
  if (FunctionEntry != (PRUNTIME_FUNCTION)0x0) {
    *(undefined8 *)(puVar4 + 0x38) = 0;
    *(undefined1 **)(puVar4 + 0x30) = local_res18;
    *(undefined1 **)(puVar4 + 0x28) = local_res20;
    *(undefined1 **)(puVar4 + 0x20) = local_4d8;
    *(undefined8 *)(puVar4 + -8) = 0x18001557e;
    RtlVirtualUnwind(0,local_res10,local_3e0,FunctionEntry,*(PCONTEXT *)(puVar4 + 0x20),
                     *(PVOID **)(puVar4 + 0x28),*(PDWORD64 *)(puVar4 + 0x30),
                     *(PKNONVOLATILE_CONTEXT_POINTERS *)(puVar4 + 0x38));
  }
  local_440 = local_res18 + -0x10;
  *(undefined8 *)(puVar4 + -8) = 0x1800155b0;
  memset(puVar4 + 0x50,0,0x98);
  *(undefined8 *)(puVar4 + 0x60) = unaff_retaddr;
  *(undefined4 *)(puVar4 + 0x50) = 0x40000015;
  *(undefined4 *)(puVar4 + 0x54) = 1;
  *(undefined8 *)(puVar4 + -8) = 0x1800155d2;
  BVar2 = IsDebuggerPresent();
  *(undefined1 **)(puVar4 + 0x40) = puVar4 + 0x50;
  *(undefined1 **)(puVar4 + 0x48) = local_4d8;
  *(undefined8 *)(puVar4 + -8) = 0x1800155ef;
  SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)0x0);
  *(undefined8 *)(puVar4 + -8) = 0x1800155fa;
  LVar3 = UnhandledExceptionFilter((_EXCEPTION_POINTERS *)(puVar4 + 0x40));
  if ((LVar3 == 0) && (BVar2 != 1)) {
    *(undefined8 *)(puVar4 + -8) = 0x18001560b;
    FUN_1800154cc();
  }
  return;
}


/* ============================================================
 * FUNC 18001561c  __security_init_cookie
 * SIG  void __security_init_cookie(void)
 * SIZE 0xac
 * ============================================================ */

/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl __security_init_cookie(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_1800270c0 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_1800270c0 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_1800270c0 == 0x2b992ddfa232) {
      DAT_1800270c0 = 0x2b992ddfa233;
    }
  }
  DAT_180027100 = ~DAT_1800270c0;
  return;
}


/* ============================================================
 * FUNC 1800156c8  DllMain
 * SIG  undefined8 DllMain(HMODULE param_1, int param_2)
 * SIZE 0x23
 * ============================================================ */

/* Library Function - Single Match
    DllMain
   
   Library: Visual Studio 2019 Release */

undefined8 DllMain(HMODULE param_1,int param_2)

{
  if ((param_2 == 1) && (DAT_180019680 == 0)) {
    DisableThreadLibraryCalls(param_1);
  }
  return 1;
}


/* ============================================================
 * FUNC 1800156ec  FUN_1800156ec
 * SIG  undefined FUN_1800156ec(void)
 * SIZE 0xe
 * ============================================================ */

void FUN_1800156ec(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001800156f3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_18002bea0);
  return;
}


/* ============================================================
 * FUNC 1800156fc  FUN_1800156fc
 * SIG  undefined FUN_1800156fc(void)
 * SIZE 0xc
 * ============================================================ */

void FUN_1800156fc(void)

{
  __std_type_info_destroy_list(&DAT_18002bea0);
  return;
}


/* ============================================================
 * FUNC 180015708  FUN_180015708
 * SIG  undefined * FUN_180015708(void)
 * SIZE 0x8
 * ============================================================ */

undefined * FUN_180015708(void)

{
  return &DAT_18002beb0;
}


/* ============================================================
 * FUNC 180015710  FUN_180015710
 * SIG  undefined FUN_180015710(void)
 * SIZE 0x1b
 * ============================================================ */

void FUN_180015710(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_180014510();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_180015708();
  *puVar1 = *puVar1 | 2;
  return;
}


/* ============================================================
 * FUNC 18001572c  FUN_18001572c
 * SIG  undefined * FUN_18001572c(void)
 * SIZE 0x8
 * ============================================================ */

undefined * FUN_18001572c(void)

{
  return &DAT_18002beb8;
}


/* ============================================================
 * FUNC 180015734  FUN_180015734
 * SIG  undefined FUN_180015734(void)
 * SIZE 0x3c
 * ============================================================ */

void FUN_180015734(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_18001d278; plVar1 < &DAT_18001d278; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_180017a40)();
    }
  }
  return;
}


/* ============================================================
 * FUNC 180015770  FUN_180015770
 * SIG  undefined FUN_180015770(void)
 * SIZE 0x3c
 * ============================================================ */

void FUN_180015770(void)

{
  longlong *plVar1;
  
  for (plVar1 = &DAT_18001d288; plVar1 < &DAT_18001d288; plVar1 = plVar1 + 1) {
    if (*plVar1 != 0) {
      (*(code *)PTR__guard_dispatch_icall_180017a40)();
    }
  }
  return;
}


/* ============================================================
 * FUNC 180015880  _guard_dispatch_icall
 * SIG  undefined _guard_dispatch_icall(void)
 * SIZE 0x2
 * ============================================================ */

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000180015880. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


/* ============================================================
 * FUNC 1800158c0  FUN_1800158c0
 * SIG  undefined FUN_1800158c0(void)
 * SIZE 0x16
 * ============================================================ */

void FUN_1800158c0(void)

{
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 1800158e0  FUN_1800158e0
 * SIG  undefined FUN_1800158e0(undefined8 param_1, longlong param_2)
 * SIZE 0x1f
 * ============================================================ */

void FUN_1800158e0(undefined8 param_1,longlong param_2)

{
  FUN_180002de0(*(longlong **)(param_2 + 0x38));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180015910  FUN_180015910
 * SIG  undefined FUN_180015910(undefined8 param_1, longlong param_2)
 * SIZE 0x1f
 * ============================================================ */

void FUN_180015910(undefined8 param_1,longlong param_2)

{
  FUN_180002e20(*(void **)(param_2 + 0x38));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 1800159c0  FUN_1800159c0
 * SIG  undefined8 FUN_1800159c0(void)
 * SIZE 0x1d
 * ============================================================ */

undefined8 FUN_1800159c0(void)

{
  return 0;
}


/* ============================================================
 * FUNC 1800159e0  FUN_1800159e0
 * SIG  undefined FUN_1800159e0(undefined8 param_1, longlong param_2)
 * SIZE 0x2a
 * ============================================================ */

void FUN_1800159e0(undefined8 param_1,longlong param_2)

{
  _guard_check_icall(*(void **)(param_2 + 0x30),*(PlacedArt **)(param_2 + 0x98));
  return;
}


/* ============================================================
 * FUNC 180015a30  FUN_180015a30
 * SIG  undefined FUN_180015a30(undefined8 param_1, longlong param_2)
 * SIZE 0x2f
 * ============================================================ */

void FUN_180015a30(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_180008850(*(longlong *)(param_2 + 0x60));
  FUN_180002460(*(undefined8 *)(param_2 + 0x78),lVar1,*(longlong **)(param_2 + 0x68));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180015a90  FUN_180015a90
 * SIG  undefined FUN_180015a90(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015a90(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x70));
  return;
}


/* ============================================================
 * FUNC 180015ac0  FUN_180015ac0
 * SIG  undefined FUN_180015ac0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015ac0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x60));
  return;
}


/* ============================================================
 * FUNC 180015ae0  FUN_180015ae0
 * SIG  undefined FUN_180015ae0(undefined8 param_1, longlong param_2)
 * SIZE 0x20
 * ============================================================ */

void FUN_180015ae0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x90));
  return;
}


/* ============================================================
 * FUNC 180015b40  FUN_180015b40
 * SIG  undefined FUN_180015b40(undefined8 param_1, longlong param_2)
 * SIZE 0x27
 * ============================================================ */

void FUN_180015b40(undefined8 param_1,longlong param_2)

{
  _guard_check_icall(*(void **)(param_2 + 0x28),*(PlacedArt **)(param_2 + 0xa0));
  return;
}


/* ============================================================
 * FUNC 180015b70  FUN_180015b70
 * SIG  undefined FUN_180015b70(undefined8 param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

void FUN_180015b70(undefined8 param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = *(longlong **)(param_2 + 0x48);
  for (plVar2 = *(longlong **)(param_2 + 0x38); plVar2 != plVar1; plVar2 = plVar2 + 5) {
    FUN_1800072f0(plVar2,0);
  }
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180015bc0  FUN_180015bc0
 * SIG  undefined FUN_180015bc0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015bc0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x70));
  return;
}


/* ============================================================
 * FUNC 180015cd0  FUN_180015cd0
 * SIG  undefined FUN_180015cd0(undefined8 param_1, longlong param_2)
 * SIZE 0x20
 * ============================================================ */

void FUN_180015cd0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0xa8));
  return;
}


/* ============================================================
 * FUNC 180015d10  FUN_180015d10
 * SIG  undefined FUN_180015d10(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015d10(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x58));
  return;
}


/* ============================================================
 * FUNC 180015e60  FUN_180015e60
 * SIG  undefined FUN_180015e60(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015e60(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x30));
  return;
}


/* ============================================================
 * FUNC 180015eb0  FUN_180015eb0
 * SIG  undefined FUN_180015eb0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015eb0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x40));
  return;
}


/* ============================================================
 * FUNC 180015f60  FUN_180015f60
 * SIG  undefined FUN_180015f60(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180015f60(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x30));
  return;
}


/* ============================================================
 * FUNC 180016010  FUN_180016010
 * SIG  undefined FUN_180016010(undefined8 param_1, longlong param_2)
 * SIZE 0x2f
 * ============================================================ */

void FUN_180016010(undefined8 param_1,longlong param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  
  puVar1 = (undefined8 *)FUN_180006490(*(longlong **)(param_2 + 0x50));
  plVar2 = (longlong *)FUN_180006480(puVar1);
  FUN_18000a6a0(plVar2);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016100  FUN_180016100
 * SIG  undefined FUN_180016100(undefined8 param_1, longlong param_2)
 * SIZE 0x21
 * ============================================================ */

void FUN_180016100(undefined8 param_1,longlong param_2)

{
  **(undefined8 **)(param_2 + 0x30) = 0;
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016140  FUN_180016140
 * SIG  undefined FUN_180016140(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180016140(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x40));
  return;
}


/* ============================================================
 * FUNC 180016160  FUN_180016160
 * SIG  undefined FUN_180016160(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180016160(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x40));
  return;
}


/* ============================================================
 * FUNC 1800161c0  FUN_1800161c0
 * SIG  undefined FUN_1800161c0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_1800161c0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x78));
  return;
}


/* ============================================================
 * FUNC 1800161e0  FUN_1800161e0
 * SIG  undefined FUN_1800161e0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_1800161e0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x70));
  return;
}


/* ============================================================
 * FUNC 180016200  FUN_180016200
 * SIG  undefined8 FUN_180016200(undefined8 param_1, longlong param_2)
 * SIZE 0x63
 * ============================================================ */

undefined8 FUN_180016200(undefined8 param_1,longlong param_2)

{
  Group *this;
  
  this = (Group *)FUN_1800148d8(0x370);
  *(Group **)(param_2 + 0x70) = this;
  if (this == (Group *)0x0) {
    this = (Group *)0x0;
  }
  else {
    ArtDoc::Group::Group(this,4);
    *(undefined ***)this = ArtDoc::Group::vftable;
    *(undefined ***)(this + 0x20) = ArtDoc::Group::vftable;
  }
  **(undefined8 **)(param_2 + 0x68) = this;
  return 0;
}


/* ============================================================
 * FUNC 1800162b0  FUN_1800162b0
 * SIG  undefined FUN_1800162b0(undefined8 param_1, longlong param_2)
 * SIZE 0x2b
 * ============================================================ */

void FUN_1800162b0(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x38) & 1) != 0) {
    *(uint *)(param_2 + 0x38) = *(uint *)(param_2 + 0x38) & 0xfffffffe;
    ArtDoc::Module::~Module((Module *)(*(longlong *)(param_2 + 0x30) + 0x10));
  }
  return;
}


/* ============================================================
 * FUNC 1800162e0  FUN_1800162e0
 * SIG  undefined FUN_1800162e0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_1800162e0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x40));
  return;
}


/* ============================================================
 * FUNC 180016300  FUN_180016300
 * SIG  undefined FUN_180016300(undefined8 param_1, longlong param_2)
 * SIZE 0x2b
 * ============================================================ */

void FUN_180016300(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x20) & 4) != 0) {
    *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) & 0xfffffffb;
    ArtDoc::Module::~Module((Module *)(*(longlong *)(param_2 + 0x40) + 0x10));
  }
  return;
}


/* ============================================================
 * FUNC 180016340  FUN_180016340
 * SIG  undefined FUN_180016340(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180016340(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x58));
  return;
}


/* ============================================================
 * FUNC 180016380  FUN_180016380
 * SIG  undefined FUN_180016380(undefined8 param_1, longlong param_2)
 * SIZE 0x27
 * ============================================================ */

void FUN_180016380(undefined8 param_1,longlong param_2)

{
  FUN_18000ea10(*(undefined8 *)(param_2 + 0x60),*(void **)(param_2 + 0x78),
                *(longlong *)(param_2 + 0x68));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 1800163b0  FUN_1800163b0
 * SIG  undefined FUN_1800163b0(undefined8 param_1, longlong param_2)
 * SIZE 0x27
 * ============================================================ */

void FUN_1800163b0(undefined8 param_1,longlong param_2)

{
  deallocate(*(undefined8 *)(param_2 + 0x60),*(void **)(param_2 + 0x78),
             *(longlong *)(param_2 + 0x68));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016460  FUN_180016460
 * SIG  undefined FUN_180016460(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_180016460(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x60));
  return;
}


/* ============================================================
 * FUNC 180016490  FUN_180016490
 * SIG  undefined FUN_180016490(undefined8 param_1, longlong param_2)
 * SIZE 0x29
 * ============================================================ */

void FUN_180016490(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x40) & 1) != 0) {
    *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) & 0xfffffffe;
    FID_conflict__vector<CHN*___ptr64,std::allocator<CHN*___ptr64>_>(*(void **)(param_2 + 0x2a0));
  }
  return;
}


/* ============================================================
 * FUNC 1800164f0  FUN_1800164f0
 * SIG  undefined FUN_1800164f0(undefined8 param_1, longlong param_2)
 * SIZE 0x1d
 * ============================================================ */

void FUN_1800164f0(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x58));
  return;
}


/* ============================================================
 * FUNC 180016540  FUN_180016540
 * SIG  undefined FUN_180016540(undefined8 param_1, longlong param_2)
 * SIZE 0x3c
 * ============================================================ */

void FUN_180016540(undefined8 param_1,longlong param_2)

{
  FUN_18000eb20(*(longlong **)(param_2 + 0x78),*(longlong **)(param_2 + 0x28));
  FUN_1800103c0(*(undefined8 *)(param_2 + 0x70),*(void **)(param_2 + 0x20),
                *(longlong *)(param_2 + 0x88));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016580  FUN_180016580
 * SIG  undefined FUN_180016580(undefined8 param_1, longlong param_2)
 * SIZE 0x2a
 * ============================================================ */

void FUN_180016580(undefined8 param_1,longlong param_2)

{
  FUN_1800103c0(*(undefined8 *)(param_2 + 0x40),*(void **)(param_2 + 0x50),
                **(longlong **)(param_2 + 0x48));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016690  FUN_180016690
 * SIG  undefined FUN_180016690(undefined8 param_1, longlong param_2)
 * SIZE 0x20
 * ============================================================ */

void FUN_180016690(undefined8 param_1,longlong param_2)

{
  free(*(void **)(param_2 + 0x100));
  return;
}


/* ============================================================
 * FUNC 1800166b0  FUN_1800166b0
 * SIG  undefined8 FUN_1800166b0(void)
 * SIZE 0x1d
 * ============================================================ */

undefined8 FUN_1800166b0(void)

{
  return 0;
}


/* ============================================================
 * FUNC 1800166d0  FUN_1800166d0
 * SIG  undefined FUN_1800166d0(undefined8 param_1, longlong param_2)
 * SIZE 0x42
 * ============================================================ */

void FUN_1800166d0(undefined8 param_1,longlong param_2)

{
  FUN_1800107f0(*(longlong **)(param_2 + 0x98),*(longlong **)(param_2 + 0x30));
  FUN_1800103c0(*(undefined8 *)(param_2 + 0x80),*(void **)(param_2 + 0x28),
                *(longlong *)(param_2 + 0x20));
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* ============================================================
 * FUNC 180016780  FUN_180016780
 * SIG  undefined FUN_180016780(undefined8 param_1, longlong param_2)
 * SIZE 0x26
 * ============================================================ */

void FUN_180016780(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x20) & 1) != 0) {
    *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) & 0xfffffffe;
    FUN_180011380(*(longlong **)(param_2 + 0x40));
  }
  return;
}


/* ============================================================
 * FUNC 180016880  FUN_180016880
 * SIG  undefined8 FUN_180016880(undefined8 param_1, longlong param_2)
 * SIZE 0xdf
 * ============================================================ */

undefined8 FUN_180016880(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  char *pcVar2;
  char *pcVar3;
  undefined2 *puVar4;
  
  FUN_180013b70(*(longlong *)(param_2 + 0x20),(undefined8 *)(param_2 + 0x78));
  pcVar2 = (char *)ExtraBoostFilesystem::FromPercentEncoding
                             ((basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                               *)(param_2 + 0x58));
  pcVar3 = pcVar2;
  if (0xf < *(ulonglong *)(pcVar2 + 0x18)) {
    pcVar3 = *(char **)pcVar2;
  }
  lVar1 = *(longlong *)(pcVar2 + 0x10);
  if (0xf < *(ulonglong *)(pcVar2 + 0x18)) {
    pcVar2 = *(char **)pcVar2;
  }
  puVar4 = (undefined2 *)(param_2 + 0x38);
  if (7 < *(ulonglong *)(param_2 + 0x50)) {
    puVar4 = *(undefined2 **)(param_2 + 0x38);
  }
  *(undefined8 *)(param_2 + 0x48) = 0;
  *puVar4 = 0;
  boost::filesystem::detail::path_traits::convert
            (pcVar2,pcVar3 + lVar1,
             (basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_> *)
             (param_2 + 0x38),(codecvt<wchar_t,char,_Mbstatet> *)0x0);
  if (0xf < *(ulonglong *)(param_2 + 0x70)) {
    FUN_180008430(param_2 + 0x58,*(void **)(param_2 + 0x58),*(ulonglong *)(param_2 + 0x70));
  }
  *(undefined8 *)(param_2 + 0x68) = 0;
  *(undefined8 *)(param_2 + 0x70) = 0xf;
  *(undefined1 *)(param_2 + 0x58) = 0;
  if (0xf < *(ulonglong *)(param_2 + 0x90)) {
    FUN_180008430(param_2 + 0x78,*(void **)(param_2 + 0x78),*(ulonglong *)(param_2 + 0x90));
  }
  return 0;
}


/* ============================================================
 * FUNC 1800169e0  FUN_1800169e0
 * SIG  undefined8 FUN_1800169e0(undefined8 param_1, longlong param_2)
 * SIZE 0x36
 * ============================================================ */

undefined8 FUN_1800169e0(undefined8 param_1,longlong param_2)

{
  FUN_180013db0(*(undefined8 *)(param_2 + 0x28),*(undefined8 *)(param_2 + 0x30),
                "No message text available for error %d",(ulonglong)*(uint *)(param_2 + 0x20));
  return 0;
}


/* ============================================================
 * FUNC 180016a2c  FUN_180016a2c
 * SIG  undefined FUN_180016a2c(undefined8 param_1, longlong param_2)
 * SIZE 0x2b
 * ============================================================ */

void FUN_180016a2c(undefined8 param_1,longlong param_2)

{
  if (*(char *)(param_2 + 0x20) == '\0') {
    __ArrayUnwind(*(void **)(param_2 + 0x60),*(__uint64 *)(param_2 + 0x68),
                  *(__uint64 *)(param_2 + 0x70),*(_func_void_void_ptr **)(param_2 + 0x78));
  }
  return;
}


/* ============================================================
 * FUNC 180016a58  FUN_180016a58
 * SIG  undefined4 FUN_180016a58(undefined8 param_1, longlong param_2)
 * SIZE 0x5d
 * ============================================================ */

undefined4 FUN_180016a58(undefined8 param_1,longlong param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined8 *)(param_2 + 0x30) = param_1;
  *(undefined8 *)(param_2 + 0x28) = **(undefined8 **)(param_2 + 0x30);
  if (**(int **)(param_2 + 0x28) == -0x1f928c9d) {
    puVar2 = (undefined8 *)__current_exception();
    *puVar2 = *(undefined8 *)(param_2 + 0x28);
    uVar1 = *(undefined8 *)(*(longlong *)(param_2 + 0x30) + 8);
    puVar2 = (undefined8 *)__current_exception_context();
    *puVar2 = uVar1;
                    /* WARNING: Subroutine does not return */
    terminate();
  }
  *(undefined4 *)(param_2 + 0x20) = 0;
  return *(undefined4 *)(param_2 + 0x20);
}


/* ============================================================
 * FUNC 180016ab7  FUN_180016ab7
 * SIG  bool FUN_180016ab7(undefined8 * param_1)
 * SIZE 0x17
 * ============================================================ */

bool FUN_180016ab7(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}


/* ============================================================
 * FUNC 180016acf  FUN_180016acf
 * SIG  undefined FUN_180016acf(undefined8 param_1, longlong param_2)
 * SIZE 0x16
 * ============================================================ */

void FUN_180016acf(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x40));
  return;
}


/* ============================================================
 * FUNC 180016ae6  FUN_180016ae6
 * SIG  undefined FUN_180016ae6(undefined8 param_1, longlong param_2)
 * SIZE 0x18
 * ============================================================ */

void FUN_180016ae6(undefined8 param_1,longlong param_2)

{
  __scrt_release_startup_lock(*(char *)(param_2 + 0x20));
  return;
}


/* ============================================================
 * FUNC 180016aff  FUN_180016aff
 * SIG  undefined FUN_180016aff(undefined8 param_1, PlacedArt * param_2)
 * SIZE 0x13
 * ============================================================ */

void FUN_180016aff(undefined8 param_1,PlacedArt *param_2)

{
  FUN_180014bd4(param_1,param_2);
  return;
}


/* ============================================================
 * FUNC 180016b13  FUN_180016b13
 * SIG  undefined FUN_180016b13(undefined8 * param_1, longlong param_2)
 * SIZE 0x35
 * ============================================================ */

void FUN_180016b13(undefined8 *param_1,longlong param_2)

{
  __scrt_dllmain_exception_filter
            (*(undefined8 *)(param_2 + 0x60),*(int *)(param_2 + 0x68),
             *(undefined8 *)(param_2 + 0x70),FUN_180014dec,*(undefined4 *)*param_1,param_1);
  return;
}


