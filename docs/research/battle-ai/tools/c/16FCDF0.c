
void f_16FCDF0(longlong param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x1fc);
  if (param_2 < 0) {
    if (iVar1 < -param_2) {
      *(undefined4 *)(param_1 + 0x1f8) = 0;
      return;
    }
  }
  else if (999999 - iVar1 < param_2) {
    *(undefined4 *)(param_1 + 0x1fc) = 999999;
    return;
  }
  *(int *)(param_1 + 0x1fc) = iVar1 + param_2;
  return;
}

