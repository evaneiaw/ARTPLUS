---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000af10
funcao: DocumentDimensions::Box::Factory::AddDimensionArrow
nome: AddDimensionArrow
assinatura: "void AddDimensionArrow(Factory * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1, PointBase<YAGL::MilliPointCoordinateSystem> * param_2, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_3, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_4, bool param_5, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_6)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024090, 18002e768, Entry, 18000c301, 18000c3fd, 18000cf4f, 18000d087]
strings: []
---

# DocumentDimensions.dll :: AddDimensionArrow @ 0x18000af10

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::AddDimensionArrow`  
**Assinatura (Ghidra):** `void AddDimensionArrow(Factory * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1, PointBase<YAGL::MilliPointCoordinateSystem> * param_2, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_3, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_4, bool param_5, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_6)`  
**Confianca:** alta

## Xrefs de entrada

- 180024090 DATA from <data>
- 18002e768 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000c301 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c3fd UNCONDITIONAL_CALL from GetResult@18000b630
- 18000cf4f UNCONDITIONAL_CALL from GetResult@18000b630
- 18000d087 UNCONDITIONAL_CALL from GetResult@18000b630

## Callees

- 180004980  FUN_180004980
- 180005ca0  FUN_180005ca0
- 180007130  FUN_180007130
- 18000a8d0  FUN_18000a8d0
- 18000d7c0  FUN_18000d7c0
- 1800189e0  __security_check_cookie
- EXTERNAL:0000004f  AddOnTop
- EXTERNAL:000000a3  GetLength

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: void __cdecl DocumentDimensions::Box::Factory::AddDimensionArrow(class
   YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> const & __ptr64,class
   YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> const & __ptr64,class
   YAGL::CoordinateBase<struct YAGL::MilliPointCoordinateSystem> const & __ptr64,class
   YAGL::CoordinateBase<struct YAGL::MilliPointCoordinateSystem> const & __ptr64,bool,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64)const __ptr64 */

void __thiscall
DocumentDimensions::Box::Factory::AddDimensionArrow
          (Factory *this,PointBase<YAGL::MilliPointCoordinateSystem> *param_1,
          PointBase<YAGL::MilliPointCoordinateSystem> *param_2,
          CoordinateBase<YAGL::MilliPointCoordinateSystem> *param_3,
          CoordinateBase<YAGL::MilliPointCoordinateSystem> *param_4,bool param_5,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_6)

{
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar1;
  Group *this_00;
  ContentObject *pCVar2;
  Path *pPVar3;
  undefined1 auStackY_3f8 [32];
  undefined8 *local_3a8;
  undefined8 local_3a0;
  undefined8 local_398;
  double dStack_390;
  undefined8 local_388;
  double dStack_380;
  undefined8 local_378;
  double dStack_370;
  undefined8 local_368;
  double dStack_360;
  PointBase<YAGL::MilliPointCoordinateSystem> local_358 [16];
  undefined8 local_348 [70];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_118 [240];
  ulonglong local_28;
  
                    /* 0xaf10  31
                       ?AddDimensionArrow@Factory@Box@DocumentDimensions@@AEBAXAEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@0AEBV?$CoordinateBase@UMilliPointCoordinateSystem@YAGL@@@5@1_NAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  local_28 = DAT_18002c100 ^ (ulonglong)auStackY_3f8;
  local_398 = *(undefined8 *)param_2;
  local_388 = *(undefined8 *)(param_2 + 0x10);
  dStack_390 = *(double *)(param_2 + 8) - *(double *)(param_1 + 8);
  dStack_380 = *(double *)(param_2 + 0x18) - *(double *)(param_1 + 0x18);
  FUN_180004980(local_348,*(undefined8 *)this,(undefined8 *)(this + 8),(undefined8 *)(this + 0x1b8),
                (undefined8 *)param_1,&local_398,(undefined8 *)param_3,(undefined8 *)param_4,param_5
               );
  if (local_118 != param_6) {
    pbVar1 = param_6 + 0x10;
    if (0xf < *(ulonglong *)(param_6 + 0x18)) {
      param_6 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_6;
    }
    FUN_18000d7c0((longlong *)local_118,param_6,*(size_t *)pbVar1);
  }
  local_378 = *(undefined8 *)param_2;
  local_368 = *(undefined8 *)(param_2 + 0x10);
  dStack_370 = *(double *)(param_2 + 8) - *(double *)(param_1 + 8);
  dStack_360 = *(double *)(param_2 + 0x18) - *(double *)(param_1 + 0x18);
  pPVar3 = (Path *)YAGL::GetLength(local_358);
  local_3a0 = 0;
  FUN_180005ca0(local_348,(Path *)&local_3a8,pPVar3);
  this_00 = *(Group **)(this + 0x1c8);
  pPVar3 = FUN_180007130(local_348,(Path *)&local_3a8);
  pCVar2 = *(ContentObject **)pPVar3;
  *(undefined8 *)pPVar3 = 0;
  ArtDoc::Group::AddOnTop(this_00,pCVar2);
  if (local_3a8 != (undefined8 *)0x0) {
    (**(code **)*local_3a8)(local_3a8,1);
  }
  FUN_18000a8d0((longlong)local_348);
  return;
}

```
