// address: 180002ff0
// name: FUN_180002ff0
// namespace: Global
// signature: ConstVisitorBase * __fastcall FUN_180002ff0(ConstVisitorBase * param_1, uint param_2)
// body_size: 105
// --- callers ---
//   18000305c FUN_18000305c
//   180003080 FUN_180003080
//   180003068 FUN_180003068
//   180003074 FUN_180003074
// --- callees ---
//   180004aa0 FUN_180004aa0
//   EXTERNAL:0000000d ~ConstVisitor<DocumentLayout::Grid>
//   EXTERNAL:0000000a ~ConstVisitor<DocumentLayout::StaticGrid>
//   EXTERNAL:00000017 ~ConstVisitor<DocumentMarks::DynamicMark>
//   EXTERNAL:0000004f ~ConstVisitorBase
//   EXTERNAL:00000010 ~ConstVisitor<DocumentStructuralDesign::Station>
//   18000cbc4 free
// --- strings referenced ---
//   18000f380  "00013a10"
//   18000f310  "00013b34"
//   18000f2d0  "000135ba"
//   18000f2e8  "000134f6"
//   18000f150  "000140cc"
// --- decompiled ---

ConstVisitorBase * FUN_180002ff0(ConstVisitorBase *param_1,uint param_2)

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
  ArtDoc::ConstVisitorBase::~ConstVisitorBase(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}


