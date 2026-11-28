
void f_1710FC0(longlong param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)(param_1 + 0xc4);
  if (0 < param_2) {
    uVar1 = param_2 + uVar1;
    if (999999 < uVar1) {
      uVar1 = 999999;
    }
    if (999999 < uVar1) {
      uVar1 = 999999;
    }
    *(uint *)(param_1 + 0xc4) = uVar1;
    return;
  }
  if ((longlong)(ulonglong)uVar1 < (longlong)-param_2) {
    param_2 = -uVar1;
  }
  uVar1 = uVar1 + param_2;
  if (999999 < uVar1) {
    uVar1 = 999999;
  }
  *(uint *)(param_1 + 0xc4) = uVar1;
  return;
}

