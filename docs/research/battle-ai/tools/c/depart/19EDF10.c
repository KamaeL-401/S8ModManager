
void FUN_1419edf10(longlong param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  longlong lVar2;
  
  if (param_2 != 0) {
    lVar2 = param_1 + 600;
    if (*(uint *)(param_1 + 0x250) < 10) {
      lVar2 = lVar2 + (ulonglong)*(uint *)(param_1 + 0x250) * 0x48;
    }
    if ((*(int *)(param_2 + 0x88) == 0x83) && (*(longlong *)(param_1 + 0x590) != 0)) {
      uVar1 = FUN_141695760();
      FUN_14189d400(lVar2 + 0x30,uVar1);
    }
    FUN_1419ee3a0(param_1);
    FUN_141decb40(*(undefined8 *)(param_1 + 0x598),lVar2 + 0x30,*(undefined8 *)(param_1 + 0x558),
                  param_4,0);
    FUN_1419ee2f0(param_1);
  }
  return;
}

