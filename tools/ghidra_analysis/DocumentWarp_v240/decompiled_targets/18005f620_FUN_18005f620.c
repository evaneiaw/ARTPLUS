// 18005f620  FUN_18005f620
// undefined8 * FUN_18005f620(undefined8 param_1, undefined8 * param_2)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_18005f620(undefined8 param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = _UNK_1800a1b08;
  *param_2 = PTR_s_Esko_WarpGrid_1800a1b00;
  param_2[1] = uVar1;
  return param_2;
}

