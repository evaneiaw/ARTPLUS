// 180054ea0  FUN_180054ea0
// undefined FUN_180054ea0(undefined8 * param_1)

void FUN_180054ea0(undefined8 *param_1)

{
  PropertiesWithNotification *pPVar1;
  char local_res8 [32];
  
  pPVar1 = ArtDoc::LayerProperties::GetProperties((LayerProperties *)*param_1);
  local_res8[0] = '\x01';
  FUN_180053610((longlong *)pPVar1,&PTR_s_DocumentWarp_WarpLayer_1800a0318,local_res8);
  return;
}

