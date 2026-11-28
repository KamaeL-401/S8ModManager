
/* WARNING: Removing unreachable block (ram,0x000141bd6830) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141bd67c0(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  longlong lVar6;
  int *piVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  undefined4 *puVar10;
  longlong lVar11;
  longlong lVar12;
  int iVar13;
  int *piVar14;
  
  *(undefined4 *)(_DAT_142e9a920 + 0x80) = 1;
  FUN_141b8d720(0,0);
  piVar14 = (int *)&UNK_1426cf7c0;
  lVar11 = 0;
  puVar10 = (undefined4 *)&UNK_1426cf7c0;
  *(undefined4 *)(_DAT_142e9a920 + 0x80) = 0;
  lVar12 = lVar11;
  do {
    FUN_141ef55a0(param_1 + 0x490,*puVar10);
    lVar6 = _DAT_142e98bc8;
    lVar12 = lVar12 + 1;
    puVar10 = puVar10 + 1;
  } while (lVar12 != 10);
  *(undefined1 *)(param_1 + 0x4a8) = 1;
  iVar13 = (*(uint *)(lVar6 + 0x72d0) >> 0x10 & 0xff) - 1;
  if (iVar13 == (iVar13 / 3 + (iVar13 >> 0x1f) +
                (int)(((longlong)iVar13 / 3 + ((longlong)iVar13 >> 0x3f) & 0xffffffffU) >> 0x1f)) *
                3) {
    FUN_141c7f8c0();
    FUN_141c7fbf0();
    FUN_141c802d0();
  }
  bVar5 = true;
  do {
    lVar6 = _DAT_142ea6838;
    iVar13 = *piVar14;
    lVar12 = *(longlong *)(_DAT_142ea6838 + 0x40);
    piVar7 = (int *)FUN_141ee4fd0();
    bVar3 = false;
    if ((piVar7 != (int *)0x0) && (*piVar7 - 0x2eU < 0x19)) {
      lVar1 = (longlong)*piVar7 + -0x2e;
      lVar2 = *(longlong *)(lVar12 + lVar1 * 0x18);
      uVar9 = *(longlong *)(lVar12 + 0x10 + lVar1 * 0x18) - lVar2 & 0xffffffffffffffe0;
      if ((*(int *)((uVar9 - 8) + lVar2) < 0) || (*(int *)((uVar9 - 0x20) + lVar2) != iVar13)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
    }
    lVar12 = *(longlong *)(*(longlong *)(lVar6 + 8) + (longlong)iVar13 * 8);
    if (((lVar12 == 0) || (*(longlong *)(lVar12 + 8) == 0)) || (bVar3)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    bVar4 = false;
    if (!bVar3) {
      bVar4 = bVar5;
    }
    piVar14 = piVar14 + 1;
    lVar11 = lVar11 + 1;
    bVar5 = bVar4;
  } while (lVar11 != 10);
  if (bVar4) {
    FUN_141ef5640(param_1 + 0x490);
  }
  *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) & 0xffffffdf;
  *(undefined4 *)(param_1 + 0x488) = 1;
  uVar8 = FUN_140185ed0();
  FUN_141eedbd0(uVar8);
  return 1;
}

