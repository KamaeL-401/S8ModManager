
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * f_6511E0(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  uint uVar1;
  
  uVar1 = 0;
  *param_3 = 0;
  if (*param_1 != 0x69a) {
    return param_1;
  }
  if (param_4 == 0) {
    uVar1 = *param_2;
  }
  else {
    if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
      uVar1 = **(uint **)(_DAT_142e9c960 + 0x3a8);
    }
    *(int *)((ulonglong)uVar1 * 0x58 + 0x270 + _DAT_142e9c960) = param_1[2];
    uVar1 = 1;
    *param_2 = 1;
  }
  if (param_1[1] == 0) {
    *param_2 = uVar1;
    *param_3 = 1;
    return param_1 + 3;
  }
  *param_2 = (uint)(uVar1 == 0);
  *param_3 = 1;
  return param_1 + 3;
}

