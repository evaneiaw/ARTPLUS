// 18005fbf0  FUN_18005fbf0
// undefined8 * FUN_18005fbf0(longlong param_1, undefined8 * param_2, undefined8 param_3, undefined8 param_4)

undefined8 *
FUN_18005fbf0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *local_res10 [3];
  
  local_res10[0] = param_2;
  (**(code **)(param_1 + 8))(local_res10,param_3,param_4);
  *param_2 = local_res10[0];
  return param_2;
}

