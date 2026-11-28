
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * f_651270(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  *param_3 = 0;
  if (*param_1 != 0x690) {
    return param_1;
  }
  if (param_4 == 0) {
    uVar1 = *param_2;
  }
  else {
    if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
      uVar2 = **(uint **)(_DAT_142e9c960 + 0x3a8);
    }
    uVar1 = 1;
    *(undefined1 *)((ulonglong)uVar2 * 0x58 + 0x25a + _DAT_142e9c960) = 1;
    *param_2 = 1;
  }
  if (param_1[1] == 0) {
    *param_2 = uVar1;
    *param_3 = 1;
    return param_1 + 2;
  }
  *param_2 = (uint)(uVar1 == 0);
  *param_3 = 1;
  return param_1 + 2;
}

