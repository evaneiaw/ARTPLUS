// address: 180002f80
// name: FUN_180002f80
// namespace: Global
// signature: ConstVisitorBase * __fastcall FUN_180002f80(ConstVisitorBase * param_1, ulonglong param_2)
// body_size: 110
// --- callers ---
//   180002f68 FUN_180002f68
// --- callees ---
//   EXTERNAL:00000005 ~ConstVisitor<DocumentLayout::Station>
//   EXTERNAL:0000004f ~ConstVisitorBase
//   18000cbc4 free
// --- strings referenced ---
//   18000f2a8  "0001375c"
//   18000f150  "000140cc"
// --- decompiled ---

ConstVisitorBase * FUN_180002f80(ConstVisitorBase *param_1,ulonglong param_2)

{
  ConstVisitorBase *pCVar1;
  
  pCVar1 = *(ConstVisitorBase **)(param_1 + 0x48);
  if (pCVar1 != (ConstVisitorBase *)0x0) {
    (**(code **)(*(longlong *)pCVar1 + 0x20))(pCVar1,pCVar1 != param_1 + 0x10);
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  ArtDoc::ConstVisitor<DocumentLayout::Station>::~ConstVisitor<DocumentLayout::Station>
            ((ConstVisitor<DocumentLayout::Station> *)(param_1 + 8));
  ArtDoc::ConstVisitorBase::~ConstVisitorBase(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


