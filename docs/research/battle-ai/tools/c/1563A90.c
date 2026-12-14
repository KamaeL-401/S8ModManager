
void FUN_141563a90(longlong param_1,int param_2)

{
  longlong lVar1;
  int iVar2;
  
  lVar1 = FUN_1417ea330();
  iVar2 = func_0x0001417ea420(lVar1 + 8,0x18);
  if (iVar2 == 0) {
    *(undefined4 *)(param_1 + 0xe74) = 0;
    return;
  }
  if (*(int *)(param_1 + 0xe70) != param_2) {
    if (param_2 == 0) {
      FUN_141568230(param_1 + 0x140,*(undefined4 *)(param_1 + 0xe78),0);
    }
    else {
      FUN_141563b50(param_1,*(undefined4 *)(param_1 + 0xe7c));
    }
    *(int *)(param_1 + 0xe74) = param_2;
    lVar1 = FUN_1417ea330();
    iVar2 = func_0x0001417ea420(lVar1 + 8,0x18);
    if (iVar2 == 0) {
      *(undefined4 *)(param_1 + 0xe70) = 0;
      return;
    }
    if (*(int *)(param_1 + 0xe70) != param_2) {
      *(int *)(param_1 + 0xe70) = param_2;
      *(undefined4 *)(param_1 + 0xe6c) = 1;
    }
  }
  return;
}

