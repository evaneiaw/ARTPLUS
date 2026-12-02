// 18005f320  FUN_18005f320
// MarkReader * FUN_18005f320(MarkReader * param_1, uint param_2)

MarkReader * FUN_18005f320(MarkReader *param_1,uint param_2)

{
  ArtDoc::MarkReader::~MarkReader(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}

