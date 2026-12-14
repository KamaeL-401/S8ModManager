
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418280f0(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  
  if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
    FUN_14163a170();
  }
  if (*(longlong *)(param_1 + 0x20) != 0) {
    FUN_14156a310();
    (**(code **)(**(longlong **)(param_1 + 0x20) + 0x108))(*(longlong **)(param_1 + 0x20),1);
    lVar2 = *(longlong *)(param_1 + 0x20);
    lVar1 = *(longlong *)(lVar2 + 0x1d8);
    if ((lVar1 != 0) && (*(int *)(lVar1 + 0x1c8) != 1)) {
      FUN_141697f90(lVar1,0x55f,0);
      lVar2 = *(longlong *)(param_1 + 0x20);
    }
    if (((byte)(*(byte *)(lVar2 + 0x270) - 1) < 5) &&
       (lVar1 = *(longlong *)(lVar2 + 0x1f0 + (ulonglong)*(byte *)(lVar2 + 0x270) * 8), lVar1 != 0))
    {
      FUN_14156c1a0(lVar1,*(undefined8 *)(lVar2 + 0x268));
    }
    *(undefined1 *)(lVar2 + 0x270) = 0;
  }
  FUN_1400b1bc0();
  FUN_141528670();
  FUN_14168ca70(_DAT_14350a4b8,0,1,0,1);
  (**(code **)(**(longlong **)(param_1 + 0x20) + 0x238))(*(longlong **)(param_1 + 0x20),0);
  *(undefined4 *)(param_1 + 0x28) = 2;
  return;
}

