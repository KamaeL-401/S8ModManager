
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1416fb430(longlong param_1)

{
  ushort uVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  int iVar7;
  uint uVar8;
  longlong *plVar9;
  uint uVar10;
  
  if (*(char *)(param_1 + 0xe) != '\x1a') {
    return 0;
  }
  iVar7 = *(ushort *)(param_1 + 8) - 0xfa;
  if ((iVar7 < 0) || (0x13 < (byte)((char)*(ushort *)(param_1 + 8) + 5U))) {
    lVar5 = 0;
  }
  else {
    uVar6 = (ulonglong)(byte)iVar7;
    if (0x14 < uVar6) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      uVar6 = (*pcVar2)();
      return uVar6;
    }
    lVar5 = *(longlong *)(_DAT_142e98bc8 + 0x575918 + uVar6 * 8);
  }
  uVar8 = 1;
  iVar7 = 0;
  uVar1 = *(ushort *)(lVar5 + 0x10);
  uVar10 = (uint)uVar1;
  uVar6 = 1;
  do {
    iVar4 = FUN_1417abbf0(uVar6 & 0xffff);
    if (iVar4 != 0) {
      if ((ushort)((short)uVar6 - 1U) < 500) {
        if (500 < (uVar6 & 0xffff)) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar6 = (*pcVar2)();
          return uVar6;
        }
        plVar9 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar6 & 0xffff) * 8);
      }
      else {
        plVar9 = (longlong *)0x0;
      }
      cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9);
      if (cVar3 != '\0') {
        if (*(char *)((longlong)plVar9 + 0xe) == '\x15') {
          iVar7 = iVar7 + (uint)*(ushort *)((longlong)plVar9 + 0x12);
        }
        if (*(char *)((longlong)plVar9 + 0x14) == '\x15') {
          iVar7 = iVar7 + (uint)*(ushort *)(plVar9 + 3);
        }
        if (*(char *)((longlong)plVar9 + 0x1a) == '\x15') {
          iVar7 = iVar7 + (uint)*(ushort *)((longlong)plVar9 + 0x1e);
        }
      }
    }
    uVar8 = uVar8 + 1;
    uVar6 = (ulonglong)uVar8;
  } while (uVar8 != 0x1f5);
  if (iVar7 != 0) {
    lVar5 = FUN_140685840();
    uVar10 = (*(int *)(lVar5 + 0x21f0) * (uint)uVar1) / 100;
  }
  return (ulonglong)uVar10;
}

