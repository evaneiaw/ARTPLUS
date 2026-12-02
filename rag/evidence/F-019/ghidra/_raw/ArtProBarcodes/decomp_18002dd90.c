// function: GetBarCodeName
// address: 18002dd90
// signature: basic_string<char,std::char_traits<char>,std::allocator<char>_> __cdecl GetBarCodeName(BarID param_1)
// callers: 18003d4a0 getParameters
// callees: 180002e20 FUN_180002e20; 18002def0 GetReusedType


/* class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl
   GetBarCodeName(enum BarID) */

undefined8 * __cdecl GetBarCodeName(BarID param_1)

{
  BarID BVar1;
  undefined4 in_register_0000000c;
  BarID in_EDX;
  ulonglong uVar2;
  ulonglong uVar3;
  
                    /* 0x2dd90  598
                       ?GetBarCodeName@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4BarID@@@Z
                        */
  uVar3 = 0;
  BVar1 = GetReusedType(in_EDX);
  uVar2 = 0;
  do {
    if (BVar1 == *(BarID *)((longlong)&baridtab + uVar2 * 4)) {
      uVar3 = uVar2;
      break;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x88);
  FUN_180002e20((undefined8 *)CONCAT44(in_register_0000000c,param_1),&gBarcodeNames + uVar3 * 4);
  return (undefined8 *)CONCAT44(in_register_0000000c,param_1);
}


