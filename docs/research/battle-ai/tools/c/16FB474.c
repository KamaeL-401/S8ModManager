
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong f_16FB474(void)

{
  ushort uVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong in_RAX;
  longlong lVar5;
  ulonglong uVar6;
  uint uVar7;
  int iVar8;
  longlong *plVar9;
  uint uVar10;
  undefined4 uStack0000000000000040;
  undefined4 uStack0000000000000044;
  
  uVar7 = 1;
  iVar8 = 0;
  uVar1 = *(ushort *)(in_RAX + 0x10);
  uVar10 = (uint)uVar1;
  uStack0000000000000040 = 1;
  uStack0000000000000044 = 0x1f5;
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
          iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar9 + 0x12);
        }
        if (*(char *)((longlong)plVar9 + 0x14) == '\x15') {
          iVar8 = iVar8 + (uint)*(ushort *)(plVar9 + 3);
        }
        if (*(char *)((longlong)plVar9 + 0x1a) == '\x15') {
          iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar9 + 0x1e);
        }
      }
    }
    uVar7 = uVar7 + 1;
    uVar6 = (ulonglong)uVar7;
  } while (uVar7 != 0x1f5);
  if (iVar8 != 0) {
    lVar5 = FUN_140685840();
    uVar10 = (*(int *)(lVar5 + 0x21f0) * (uint)uVar1) / 100;
  }
  return (ulonglong)uVar10;
}

