
undefined8 f_1BD5F60(longlong param_1)

{
  int iVar1;
  undefined8 uVar2;
  
  if (*(longlong **)(param_1 + 0x60) != (longlong *)0x0) {
    iVar1 = (**(code **)(**(longlong **)(param_1 + 0x60) + 0x168))();
    if (iVar1 != 0) {
      return 1;
    }
    iVar1 = (**(code **)(**(longlong **)(param_1 + 0x60) + 0x170))();
    if (iVar1 != 0) {
      return 1;
    }
  }
  if (*(int *)(param_1 + 0x6c) == 1) {
    uVar2 = FUN_14000f410();
    uVar2 = FUN_141ec12b0(uVar2,1);
    if ((int)uVar2 != 0) {
      return 1;
    }
    *(undefined4 *)(param_1 + 0x6c) = 2;
    return uVar2;
  }
  if (*(int *)(param_1 + 0x6c) == 4) {
    uVar2 = FUN_14000f410();
    iVar1 = FUN_141ec12b0(uVar2,0);
    if (iVar1 != 0) {
      return 1;
    }
    *(undefined4 *)(param_1 + 0x6c) = 5;
  }
  return 0;
}

