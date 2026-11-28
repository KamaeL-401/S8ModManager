
void FUN_14189d400(longlong param_1,int param_2)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  
  lVar2 = FUN_140685840();
  iVar1 = *(int *)(lVar2 + 0x468);
  iVar3 = FUN_14189dfc0(param_1);
  if (param_2 < iVar1) {
    *(int *)(param_1 + 0x28) = iVar1;
    return;
  }
  if (iVar3 < param_2) {
    param_2 = iVar3;
  }
  *(int *)(param_1 + 0x28) = param_2;
  return;
}

