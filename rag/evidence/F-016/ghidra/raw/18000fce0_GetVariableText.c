
/* public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentVariableData::AreaText::GetVariableText(void)const __ptr64 */

void __thiscall DocumentVariableData::AreaText::GetVariableText(AreaText *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  TextGroup *pTVar6;
  longlong *in_RDX;
  longlong *local_18;
  
                    /* 0xfce0  288
                       ?GetVariableText@AreaText@DocumentVariableData@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  puVar5 = (undefined8 *)Object::GetSourceContent((Object *)this);
  pTVar6 = FUN_180017510(puVar5);
  if (local_18 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_18 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_18)(local_18);
      LOCK();
      piVar2 = (int *)((longlong)local_18 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_18 + 8))(local_18);
      }
    }
  }
  if (pTVar6 == (TextGroup *)0x0) {
    *in_RDX = 0;
    in_RDX[1] = 0;
    in_RDX[2] = 0;
    in_RDX[3] = 0xf;
    *(undefined1 *)in_RDX = 0;
  }
  else {
    FUN_1800106e0(in_RDX,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)pTVar6);
  }
  return;
}

