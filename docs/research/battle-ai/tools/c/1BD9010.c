
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd9010(longlong param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  
  *(longlong *)(param_1 + 0x480) = *(longlong *)(param_1 + 0x480) + 1;
  uVar2 = (_DAT_1434c8750 - _DAT_1434c8748) / 0x60;
  if (*(ulonglong *)(param_1 + 0x480) < uVar2) {
    FUN_141691eb0(*(undefined8 *)(*(longlong *)(param_1 + 0x488) + 0x1a8),
                  CONCAT71((int7)(uVar2 >> 8),4));
    *(undefined4 *)(param_1 + 0x478) = 3;
    return;
  }
  lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x488) + 0x1a0);
  if ((lVar1 != 0) && (*(int *)(lVar1 + 0x1c8) != 0)) {
    FUN_141697d10(lVar1,0);
  }
  FUN_141565f40(_DAT_142e99738 + 0x140,0x72,0,0,1);
  *(undefined4 *)(param_1 + 0x478) = 7;
  return;
}

