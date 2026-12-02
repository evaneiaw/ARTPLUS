
/* public: void __cdecl DocumentVariableData::Barcode::SetVariableCompositeComponent(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) __ptr64 */

void __thiscall
DocumentVariableData::Barcode::SetVariableCompositeComponent
          (Barcode *this,basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar1;
  
                    /* 0x1bf60  356
                       ?SetVariableCompositeComponent@Barcode@DocumentVariableData@@QEAAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  if (this + 0x818 == (Barcode *)param_1) {
    return;
  }
  pbVar1 = param_1 + 0x10;
  if (0xf < *(ulonglong *)(param_1 + 0x18)) {
    param_1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_1;
  }
  FUN_1800116a0((longlong *)(this + 0x818),param_1,*(size_t *)pbVar1);
  return;
}

