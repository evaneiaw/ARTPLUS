// 18005f360  FUN_18005f360
// PieceInfoWriter * FUN_18005f360(PieceInfoWriter * param_1, uint param_2)

PieceInfoWriter * FUN_18005f360(PieceInfoWriter *param_1,uint param_2)

{
  ArtDoc::PieceInfoWriter::~PieceInfoWriter(param_1);
  if ((param_2 & 1) != 0) {
    free(param_1);
  }
  return param_1;
}

