
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141575310(longlong param_1)

{
  char cVar1;
  int iVar2;
  longlong lVar3;
  uint uVar4;
  longlong lVar5;
  
  lVar5 = _DAT_14350a4b8;
  lVar3 = _DAT_142e99460;
  if (*(int *)(param_1 + 0x248) != 0) {
    *(int *)(param_1 + 0x248) = *(int *)(param_1 + 0x248) + 1;
    return;
  }
  if (*(uint *)(_DAT_14350a4b8 + 0x10) < 2) {
    *(undefined1 *)(param_1 + 0x23e) = 1;
    FUN_14168ca70(lVar5,0,1,0,1);
  }
  lVar5 = *(longlong *)(lVar3 + 0x18);
  if (((byte)*(undefined4 *)(lVar5 + 0x40) & 3) == 3) {
    if (*(longlong *)(lVar5 + 8) != 0) {
      uVar4 = *(uint *)(lVar5 + 0x10);
      if (uVar4 == 0xffffffff) {
        iVar2 = FUN_141ede760();
        uVar4 = (uint)(iVar2 != 0);
        *(uint *)(lVar5 + 0x10) = uVar4;
      }
      if (uVar4 == 0) goto LAB_1415753be;
    }
    FUN_141d0b900(lVar3);
    lVar5 = *(longlong *)(lVar3 + 0x10);
    if ((lVar5 != 0) &&
       (lVar5 = *(longlong *)(lVar5 + 0x1a0 + (longlong)*(int *)(lVar5 + 0x21c) * 8), lVar5 != 0)) {
      *(undefined4 *)(lVar5 + 0x3c8) = 0;
    }
  }
LAB_1415753be:
  cVar1 = FUN_141d0ba60(lVar3);
  lVar3 = _DAT_142e99460;
  if (cVar1 != '\0') {
    *(undefined1 *)(param_1 + 0x240) = 1;
    if (*(longlong *)(lVar3 + 0x28) != 0) {
      FUN_14163a170();
    }
  }
  if (*(longlong *)(param_1 + 0x1f8) != 0) {
    iVar2 = FUN_141ede760();
    if (iVar2 != 0) {
      *(undefined1 *)(param_1 + 0x243) = 1;
    }
  }
  if (*(longlong *)(param_1 + 0x200) != 0) {
    iVar2 = FUN_141ede760();
    if (iVar2 != 0) {
      *(undefined1 *)(param_1 + 0x244) = 1;
      if (*(longlong *)(param_1 + 0x218) != 0) {
        FUN_14168ae60();
      }
    }
  }
  lVar3 = FUN_14184ed70();
  if ((lVar3 != 0) && (*(char *)(lVar3 + 0x261) == '\0')) {
    *(undefined1 *)(param_1 + 0x245) = 1;
    *(undefined1 *)(lVar3 + 0x261) = 1;
    FUN_141611150(lVar3);
  }
  FUN_141575030(param_1);
  *(int *)(param_1 + 0x248) = *(int *)(param_1 + 0x248) + 1;
  return;
}

