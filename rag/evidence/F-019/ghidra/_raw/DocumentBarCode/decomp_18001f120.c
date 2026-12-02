// function: IsBarCodeTypeSupported
// address: 18001f120
// signature: bool __thiscall IsBarCodeTypeSupported(Type param_1)
// callers: 180028b40 ConvertToBarCode; 1800337f0 FUN_1800337f0; 18004a030 FUN_18004a030
// callees: 


/* public: bool __cdecl DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported(enum
   BarCodeWrapper::Type)const __ptr64 */

bool __thiscall
DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported(BarCodeModule *this,Type param_1)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
                    /* 0x1f120  192
                       ?IsBarCodeTypeSupported@BarCodeModule@DocumentBarCode@@QEBA_NW4Type@BarCodeWrapper@@@Z
                        */
  puVar2 = *(undefined8 **)(this + 8);
  cVar1 = *(char *)((longlong)puVar2[1] + 0x19);
  puVar5 = puVar2;
  puVar4 = (undefined8 *)puVar2[1];
  while (cVar1 == '\0') {
    if (*(int *)((longlong)puVar4 + 0x1c) < (int)param_1) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = puVar5;
    }
    else {
      puVar3 = (undefined8 *)*puVar4;
    }
    puVar5 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x19);
  }
  if ((*(char *)((longlong)puVar5 + 0x19) != '\0') ||
     ((int)param_1 < *(int *)((longlong)puVar5 + 0x1c))) {
    puVar5 = puVar2;
  }
  return puVar5 != puVar2;
}


