
void f_17103A0(longlong param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(param_1 + 0x300);
  if (0 < param_2) {
    uVar2 = iVar1 + param_2;
    if (99999 < uVar2) {
      uVar2 = 99999;
    }
    *(uint *)(param_1 + 0x300) = uVar2;
    return;
  }
  if (iVar1 < -param_2) {
    param_2 = -iVar1;
  }
  *(int *)(param_1 + 0x300) = iVar1 + param_2;
  return;
}

