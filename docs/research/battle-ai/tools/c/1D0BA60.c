
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141d0ba60(longlong param_1)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  
  lVar3 = *(longlong *)(param_1 + 0x28);
  if (lVar3 == 0) {
    return 0;
  }
  if (((byte)*(undefined4 *)(lVar3 + 0x40) & 3) != 3) {
    return 0;
  }
  if (*(longlong *)(lVar3 + 8) != 0) {
    uVar2 = *(uint *)(lVar3 + 0x10);
    if (uVar2 == 0xffffffff) {
      iVar1 = FUN_141ede760();
      uVar2 = (uint)(iVar1 != 0);
      *(uint *)(lVar3 + 0x10) = uVar2;
    }
    if (uVar2 == 0) {
      return 0;
    }
  }
  lVar3 = *(longlong *)(param_1 + 0x28) + 0xa8;
  iVar1 = FUN_141ed1040(lVar3,_DAT_142116c50);
  if (((iVar1 == 0) && (iVar1 = FUN_141ed1040(lVar3,_DAT_142116c48), iVar1 == 0)) &&
     (iVar1 = FUN_141ed1040(lVar3,_DAT_142116c60), iVar1 == 0)) {
    return 0;
  }
  return 1;
}

