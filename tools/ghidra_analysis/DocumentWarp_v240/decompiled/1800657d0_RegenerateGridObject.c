// 1800657d0  RegenerateGridObject
// void RegenerateGridObject(GridObject * param_1)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentWarp::RegenerateGridObject(class DocumentWarp::GridObject & __ptr64) */

void __cdecl DocumentWarp::RegenerateGridObject(GridObject *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  Content *this;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar5;
  ContentObject *pCVar6;
  Document *this_00;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar7;
  undefined8 uVar8;
  void *pvVar9;
  undefined1 auStack_218 [32];
  undefined4 local_1f8;
  undefined8 local_1e8 [3];
  longlong *plStack_1d0;
  ulonglong local_1c8;
  ulonglong local_1c0;
  longlong local_1b0;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_1a8 [28];
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  avStack_18c [4];
  undefined *local_188 [2];
  basic_streambuf<char,std::char_traits<char>_> local_178 [8];
  basic_istream<char,std::char_traits<char>_> local_170 [120];
  basic_ios<char,std::char_traits<char>_> local_f8 [96];
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong local_80;
  void *local_78 [3];
  ulonglong local_60;
  basic_istream<char,std::char_traits<char>_> local_58 [56];
  ulonglong local_20;
  
                    /* 0x657d0  153  ?RegenerateGridObject@DocumentWarp@@YAXAEAVGridObject@1@@Z */
  local_20 = DAT_1800d04c0 ^ (ulonglong)auStack_218;
  local_1f8 = 0;
  this = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  GridObject::GetGridInfo(param_1);
  uStack_90 = 0;
  local_88 = 4;
  local_80 = 0xf;
  local_98 = (void *)(ulonglong)DAT_1800a2a48;
  pbVar5 = ValidateImportProfile
                     ((basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                       *)&local_98);
  FUN_18001cfb0(local_78,(undefined8 *)pbVar5);
  if (0xf < local_80) {
    pvVar9 = local_98;
    if ((0xfff < local_80 + 1) &&
       (pvVar9 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_88 = 0;
  local_80 = 0xf;
  local_98 = (void *)((ulonglong)local_98 & 0xffffffffffffff00);
  local_188[0] = &DAT_18009d690;
  std::basic_ios<char,std::char_traits<char>_>::basic_ios<char,std::char_traits<char>_>(local_f8);
  local_1f8 = 1;
  std::basic_istream<char,std::char_traits<char>_>::basic_istream<char,std::char_traits<char>_>
            ((basic_istream<char,std::char_traits<char>_> *)local_188,local_178,false);
  *(undefined ***)((longlong)local_188 + (longlong)*(int *)(local_188[0] + 4)) =
       std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)(local_1a8 + (longlong)*(int *)(local_188[0] + 4) + 0x1c) =
       *(int *)(local_188[0] + 4) + -0x90;
  FUN_18001d200(local_178,local_78,1);
  StructuralDesignImportProfile::ReadProfile(local_58);
  pCVar6 = *(ContentObject **)(param_1 + 0x360);
  while (pCVar6 != (ContentObject *)0x0) {
    DocumentEdit::Delete(pCVar6);
    pCVar6 = *(ContentObject **)(param_1 + 0x360);
  }
  if (plStack_1d0 != (longlong *)0x0) {
    LOCK();
    *(int *)(plStack_1d0 + 1) = (int)plStack_1d0[1] + 1;
    UNLOCK();
  }
  FUN_18002b890(&local_1c8,local_1e8,(basic_string_view<char,std::char_traits<char>_> *)local_58,
                this);
  if (local_1b0 != 0) {
    pCVar6 = *(ContentObject **)(local_1b0 + 0x360);
    while (pCVar6 != (ContentObject *)0x0) {
      pCVar6 = ArtDoc::ContentObject::ExtractFromParent(pCVar6);
      DocumentEdit::InsertNewObjectOnTop(pCVar6,(Group *)param_1,false);
      pCVar6 = *(ContentObject **)(local_1b0 + 0x360);
    }
    if (local_1c8 != local_1c0) {
      this_00 = ArtDoc::Content::GetDocument(this);
      pvVar7 = ArtDoc::Document::GetSeparationInfo(this_00);
      uVar8 = ArtDoc::Separation::MergeSeparationInfo
                        (local_1a8,
                         (vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
                          *)pvVar7);
      DocumentEdit::SetSeparationInfo(this_00,uVar8);
    }
  }
  FUN_180029ab0((longlong *)&local_1c8);
  StructuralDesignImportProfile::ImportProfile::~ImportProfile((ImportProfile *)local_58);
  *(undefined ***)((longlong)local_188 + (longlong)*(int *)(local_188[0] + 4)) =
       std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)(local_1a8 + (longlong)*(int *)(local_188[0] + 4) + 0x1c) =
       *(int *)(local_188[0] + 4) + -0x90;
  FUN_18001dc70(local_178);
  std::basic_istream<char,std::char_traits<char>_>::~basic_istream<char,std::char_traits<char>_>
            (local_170);
  std::basic_ios<char,std::char_traits<char>_>::~basic_ios<char,std::char_traits<char>_>(local_f8);
  if (0xf < local_60) {
    pvVar9 = local_78[0];
    if ((0xfff < local_60 + 1) &&
       (pvVar9 = *(void **)((longlong)local_78[0] + -8),
       0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  if (plStack_1d0 != (longlong *)0x0) {
    LOCK();
    plVar1 = plStack_1d0 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plStack_1d0)(plStack_1d0);
      LOCK();
      piVar2 = (int *)((longlong)plStack_1d0 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_1d0 + 8))(plStack_1d0);
      }
    }
  }
  return;
}

