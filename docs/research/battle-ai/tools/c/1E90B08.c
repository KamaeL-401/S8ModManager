
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1E90B08(longlong param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined8 *puVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  uint uVar8;
  undefined8 *unaff_RBX;
  ushort unaff_BP;
  ulonglong uVar9;
  ushort *unaff_RSI;
  int unaff_EDI;
  int unaff_R12D;
  longlong unaff_R13;
  longlong unaff_R15;
  int iStack0000000000000030;
  undefined4 uStack0000000000000034;
  
  if (unaff_EDI == 1) {
    unaff_BP = *(ushort *)(param_1 + 0xd0);
  }
  else if (unaff_EDI == 2) {
    unaff_BP = *(ushort *)(param_1 + 0xd4);
  }
  else if (unaff_EDI != 3) {
    if (unaff_EDI == 4) {
      unaff_BP = *(ushort *)(param_1 + 0xd8);
    }
    else {
      unaff_BP = (ushort)unaff_RBX;
      if (unaff_EDI == 5) {
        unaff_BP = *(ushort *)(param_1 + 0xdc);
      }
    }
  }
  uVar9 = (ulonglong)unaff_RBX & 0xffffffff;
  uVar8 = (uint)unaff_RBX;
  puVar3 = unaff_RBX;
  if ((*(uint **)(unaff_R13 + 8) != (uint *)0x0) && (_DAT_1434c8628 != unaff_RBX)) {
    uVar1 = **(uint **)(unaff_R13 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
      puVar3 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
    }
  }
  for (; puVar3 != (undefined8 *)0x0; puVar3 = (undefined8 *)puVar3[1]) {
    iVar5 = FUN_1417a7d30(*puVar3,*(undefined1 *)(unaff_R15 + 0x220));
    uVar8 = iVar5 * 3 + (int)uVar9;
    uVar9 = (ulonglong)uVar8;
  }
  uVar1 = (uint)unaff_BP - unaff_R12D;
  if ((int)uVar8 <= (int)((uint)unaff_BP - unaff_R12D)) {
    uVar1 = uVar8;
  }
  uVar6 = FUN_140014c70();
  FUN_140014c50(uVar6);
  FUN_141d17190(unaff_R15 + 0x140,0x1f);
  uVar2 = 7;
  if (uVar1 == 0) {
    uVar2 = 1;
  }
  FUN_141d17280(unaff_R15 + 0x140,0x1f,uVar2);
  FUN_140014c70();
  if ((unaff_RSI != (ushort *)0x0) && (*unaff_RSI != (ushort)unaff_RBX)) {
    do {
      unaff_RSI = unaff_RSI + 1;
      unaff_RBX = (undefined8 *)(ulonglong)((int)unaff_RBX + 1);
    } while (*unaff_RSI != 0);
  }
  iVar5 = 7 - (int)unaff_RBX;
  if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
    cVar4 = FUN_1416ac280();
  }
  if (cVar4 == '\x01') {
    iVar5 = ((int)(_DAT_142c51fb8 + (_DAT_142c51fb8 >> 0x1f & 3U)) >> 2) * iVar5 + _DAT_142c51fb8;
  }
  else {
    iVar5 = ((int)(_DAT_142c59248 + (_DAT_142c59248 >> 0x1f & 3U)) >> 2) * iVar5 + _DAT_142c59248;
  }
  FUN_141d15070(unaff_R15 + 0x140,0x1e,iVar5,1);
  uVar6 = FUN_1417f4470();
  uVar6 = FUN_140014490(uVar6);
  uVar7 = FUN_140014c70();
  FUN_140014c50(uVar7,uVar6,0x2000,&UNK_1420a6e3c,iStack0000000000000030 + uVar1);
  FUN_141d17190(unaff_R15 + 0x140,0x1e,uVar6,1);
  FUN_141d17280(unaff_R15 + 0x140,0x1e,uVar2);
  if (*(longlong *)(unaff_R15 + 0x1b8) != 0) {
    FUN_14162be40(*(longlong *)(unaff_R15 + 0x1b8),iStack0000000000000030 + uVar1,
                  uStack0000000000000034);
  }
  FUN_141e904a0();
  return;
}

