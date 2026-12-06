
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141e89150(longlong param_1)

{
  uint uVar1;
  longlong *plVar2;
  code *pcVar3;
  ulonglong uVar4;
  longlong lVar5;
  ulonglong uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  longlong *plVar10;
  undefined *puStack_b8;
  longlong *plStack_b0;
  longlong *plStack_a8;
  undefined1 uStack_a0;
  undefined1 uStack_9f;
  undefined *puStack_98;
  longlong *plStack_90;
  undefined8 uStack_88;
  undefined1 uStack_80;
  undefined1 uStack_7f;
  undefined1 auStack_78 [8];
  longlong *plStack_70;
  longlong *plStack_68;
  undefined1 uStack_60;
  undefined1 uStack_5f;
  longlong *plStack_50;
  undefined8 uStack_48;
  undefined1 uStack_40;
  undefined1 uStack_3f;
  undefined8 uStack_38;
  
  uStack_38 = 0xfffffffffffffffe;
  iVar9 = 0;
  uVar8 = 1;
  uVar6 = 1;
  do {
    uVar4 = FUN_1417abbf0(uVar6 & 0xffff);
    if ((int)uVar4 != 0) {
      if ((ushort)((short)uVar6 - 1U) < 500) {
        if (500 < (uVar6 & 0xffff)) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          uVar6 = (*pcVar3)();
          return uVar6;
        }
        plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar6 & 0xffff) * 8);
      }
      else {
        plVar10 = (longlong *)0x0;
      }
      uVar4 = (**(code **)(*plVar10 + 0x48))(plVar10);
      if ((char)uVar4 != '\0') {
        if (*(char *)((longlong)plVar10 + 0xe) == 'T') {
          uVar4 = (ulonglong)*(ushort *)((longlong)plVar10 + 0x12);
          iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x12);
        }
        if (*(char *)((longlong)plVar10 + 0x14) == 'T') {
          uVar4 = (ulonglong)*(ushort *)(plVar10 + 3);
          iVar9 = iVar9 + (uint)*(ushort *)(plVar10 + 3);
        }
        if (*(char *)((longlong)plVar10 + 0x1a) == 'T') {
          uVar4 = (ulonglong)*(ushort *)((longlong)plVar10 + 0x1e);
          iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x1e);
        }
      }
    }
    uVar8 = uVar8 + 1;
    uVar6 = (ulonglong)uVar8;
  } while (uVar8 != 0x1f5);
  if ((iVar9 < 1) ||
     (((plVar10 = *(longlong **)(param_1 + 0x98), plVar10 != (longlong *)0x0 &&
       (uVar4 = (**(code **)(*plVar10 + 0x48))(plVar10), (char)uVar4 != '\0')) &&
      (uVar4 = _DAT_142e98bc8, plVar10 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
    lVar5 = FUN_140685840();
    uVar8 = *(uint *)(lVar5 + 0x2c9c);
    lVar5 = FUN_140685840();
    uVar1 = *(uint *)(lVar5 + 0x2c98);
    FUN_14170fb20(param_1,auStack_78,0);
    plStack_b0 = plStack_70;
    plStack_a8 = plStack_68;
    puStack_b8 = &UNK_142595610;
    uStack_a0 = uStack_60;
    uStack_9f = uStack_5f;
    plStack_90 = plStack_50;
    uStack_88 = uStack_48;
    puStack_98 = &UNK_142595610;
    uStack_80 = uStack_40;
    uVar4 = 0;
    uStack_7f = uStack_3f;
LAB_141e892c1:
    if (plStack_b0 != plStack_50) {
      plVar10 = (longlong *)*plStack_b0;
      if ((((plVar10 != (longlong *)0x0) &&
           (uVar4 = (**(code **)(*plVar10 + 0x48))(plVar10), (char)uVar4 != '\0')) &&
          ((plVar2 = (longlong *)plVar10[2], plVar2 != (longlong *)0x0 &&
           ((uVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), (char)uVar4 != '\0' &&
            (uVar4 = 0, 2 < (byte)((char)plVar2[1] - 0xcU))))))) &&
         ((uVar4 = (**(code **)(*plVar10 + 0x48))(plVar10), (char)uVar4 == '\0' ||
          (uVar4 = _DAT_142e98bc8, plVar10 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
        uVar4 = uVar4 & 0xffffffffffffff00;
        while ((byte)uVar4 < 5) {
          uVar4 = (ulonglong)(byte)((byte)uVar4 + 1);
          uVar7 = (uint)*(byte *)(uVar4 + 0xa9 + (longlong)plVar10);
          if ((uVar7 != uVar8) && (uVar7 != uVar1)) {
            return 1;
          }
        }
      }
      do {
        plStack_b0 = (longlong *)plStack_b0[1];
        if (plStack_b0 == plStack_a8) break;
        uVar4 = (**(code **)(puStack_b8 + 8))(&puStack_b8,plStack_b0);
      } while ((char)uVar4 == '\0');
      goto LAB_141e892c1;
    }
  }
  return uVar4 & 0xffffffffffffff00;
}

