// address: 180004b30
// name: FUN_180004b30
// namespace: Global
// signature: undefined __fastcall FUN_180004b30(void)
// body_size: 17
// --- callers ---
//   1800066d0 FUN_1800066d0
//   180008ad0 FUN_180008ad0
//   180009d10 FUN_180009d10
//   180002240 FUN_180002240
//   180008d90 FUN_180008d90
//   180005b80 FUN_180005b80
//   180001d30 FUN_180001d30
//   180002090 FUN_180002090
//   180006560 FUN_180006560
//   180008ef0 FUN_180008ef0
//   180008310 FUN_180008310
//   180008640 FUN_180008640
//   180009160 FUN_180009160
//   180009600 FUN_180009600
//   180007f40 FUN_180007f40
//   180007160 FUN_180007160
//   180001b60 FUN_180001b60
//   180003530 GetInkEaterArea
//   1800062b0 FUN_1800062b0
//   180005e30 FUN_180005e30
//   18000c3c0 FUN_18000c3c0
//   18000b020 FUN_18000b020
//   180008820 FUN_180008820
//   1800098f0 FUN_1800098f0
// --- callees ---
//   18000cb7b _Xlength_error
// --- strings referenced ---
//   180010200  "vector too long"
// --- decompiled ---

void FUN_180004b30(void)

{
  code *pcVar1;
  
  std::_Xlength_error("vector too long");
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


