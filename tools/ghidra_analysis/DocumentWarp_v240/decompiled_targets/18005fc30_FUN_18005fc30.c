// 18005fc30  FUN_18005fc30
// undefined8 FUN_18005fc30(longlong param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4, undefined8 param_5, undefined8 param_6)

undefined8
FUN_18005fc30(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             undefined8 param_5,undefined8 param_6)

{
  (**(code **)(param_1 + 8))(param_2,param_3,param_4,param_5,param_6);
  return param_2;
}

