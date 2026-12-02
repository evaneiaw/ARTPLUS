// address: 180002a20
// name: FUN_180002a20
// namespace: Global
// signature: undefined __fastcall FUN_180002a20(ConstVisitorBase * param_1)
// body_size: 73
// --- callers ---
// --- callees ---
//   180004aa0 FUN_180004aa0
//   EXTERNAL:0000000d ~ConstVisitor<DocumentLayout::Grid>
//   EXTERNAL:0000000a ~ConstVisitor<DocumentLayout::StaticGrid>
//   EXTERNAL:00000017 ~ConstVisitor<DocumentMarks::DynamicMark>
//   EXTERNAL:00000010 ~ConstVisitor<DocumentStructuralDesign::Station>
// --- strings referenced ---
//   18000f380  "00013a10"
//   18000f310  "00013b34"
//   18000f2d0  "000135ba"
//   18000f2e8  "000134f6"
//   18000f150  "000140cc"
// --- decompiled ---

void FUN_180002a20(ConstVisitorBase *param_1)

{
  FUN_180004aa0((longlong *)(param_1 + 0x48));
  ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
  ~ConstVisitor<DocumentStructuralDesign::Station>
            ((ConstVisitor<DocumentStructuralDesign::Station> *)(param_1 + 0x20));
  ArtDoc::ConstVisitor<DocumentMarks::DynamicMark>::~ConstVisitor<DocumentMarks::DynamicMark>
            ((ConstVisitor<DocumentMarks::DynamicMark> *)(param_1 + 0x18));
  ArtDoc::ConstVisitor<DocumentLayout::StaticGrid>::~ConstVisitor<DocumentLayout::StaticGrid>
            ((ConstVisitor<DocumentLayout::StaticGrid> *)(param_1 + 0x10));
  ArtDoc::ConstVisitor<DocumentLayout::Grid>::~ConstVisitor<DocumentLayout::Grid>
            ((ConstVisitor<DocumentLayout::Grid> *)(param_1 + 8));
                    /* WARNING: Could not recover jumptable at 0x000180002a62. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::ConstVisitorBase::~ConstVisitorBase(param_1);
  return;
}


