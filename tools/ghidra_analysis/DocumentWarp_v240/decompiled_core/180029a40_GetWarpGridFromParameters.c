// 180029a40  GetWarpGridFromParameters
// variant<std::shared_ptr<DocumentWarp::WarpGrid_const_>,DocumentWarp::CreateGridErrorType> GetWarpGridFromParameters(ConicalLabelParameters * param_1)

/* class std::variant<class std::shared_ptr<class DocumentWarp::WarpGrid const >,enum
   DocumentWarp::CreateGridErrorType> __cdecl DocumentWarp::GetWarpGridFromParameters(struct
   DocumentWarp::ConicalLabelParameters const & __ptr64) */

ConicalLabelParameters * __cdecl
DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters *param_1)

{
  undefined1 (*in_RDX) [16];
  
                    /* 0x29a40  141
                       ?GetWarpGridFromParameters@DocumentWarp@@YA?AV?$variant@V?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@W4CreateGridErrorType@DocumentWarp@@@std@@AEBUConicalLabelParameters@1@@Z
                        */
  FUN_180028ae0((undefined8 *)param_1,in_RDX);
  return param_1;
}

