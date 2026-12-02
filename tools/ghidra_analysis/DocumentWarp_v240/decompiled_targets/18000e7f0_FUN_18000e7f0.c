// 18000e7f0  FUN_18000e7f0
// undefined FUN_18000e7f0(void * param_1, char param_2)

void FUN_18000e7f0(void *param_1,char param_2)

{
  if (param_2 == '\0') {
    return;
  }
  free(param_1);
  return;
}

