
int * FUN_140660a10(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  uint uVar1;
  
  *param_3 = 0;
  if (*param_1 == 1) {
    if (param_4 != 0) {
      uVar1 = FUN_141b81f20();
      *param_2 = uVar1;
    }
    if (param_1[1] == 0) {
      *param_2 = *param_2;
      param_1 = param_1 + 3;
      *param_3 = 1;
    }
    else {
      param_1 = param_1 + 3;
      *param_2 = (uint)(*param_2 == 0);
      *param_3 = 1;
    }
  }
  return param_1;
}

