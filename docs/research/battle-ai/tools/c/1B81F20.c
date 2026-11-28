
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141b81f20(longlong param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  code *pcVar5;
  char cVar6;
  undefined1 uVar7;
  byte bVar8;
  undefined2 uVar9;
  ushort uVar10;
  uint uVar11;
  ulonglong uVar12;
  uint uVar13;
  longlong *plVar14;
  uint uVar15;
  longlong *plVar16;
  undefined2 uVar17;
  longlong *plVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uStackX_10;
  
  lVar4 = _DAT_142e98bc8;
  plVar18 = (longlong *)0x0;
  iVar2 = *(int *)(*(longlong *)(_DAT_142e9c960 + 0x3a8) + 0xc);
  iVar3 = *(int *)(*(longlong *)(_DAT_142e9c960 + 0x3a8) + 8);
  plVar16 = plVar18;
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
     (cVar6 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar6 != '\0')) {
    plVar16 = *(longlong **)(*(longlong *)(lVar4 + 0xe0) + 0x20);
  }
  uVar17 = 0;
  uVar9 = uVar17;
  if (_DAT_142ea65b8 != 0) {
    uVar9 = *(undefined2 *)(_DAT_142ea65b8 + 0x110);
  }
  uVar10 = FUN_141b45c10(uVar9,0);
  uVar13 = 0;
  if (((ushort)(uVar10 - 1) < 0x1450) &&
     (lVar4 = *(longlong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8), lVar4 != 0)) {
    uStackX_10 = (uint)*(ushort *)(lVar4 + 8);
  }
  else {
    uStackX_10 = 0;
  }
  uVar9 = uVar17;
  if (_DAT_142ea65b8 != 0) {
    uVar9 = *(undefined2 *)(_DAT_142ea65b8 + 0x112);
  }
  uVar10 = FUN_141b45c10(uVar9,0);
  uVar11 = uVar13;
  if (((ushort)(uVar10 - 1) < 0x1450) &&
     (lVar4 = *(longlong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8), lVar4 != 0)) {
    uVar11 = (uint)*(ushort *)(lVar4 + 8);
  }
  if (_DAT_142ea65b8 != 0) {
    uVar17 = *(undefined2 *)(_DAT_142ea65b8 + 0x114);
  }
  uVar10 = FUN_141b45c10(uVar17,0);
  uVar19 = uVar13;
  if (((ushort)(uVar10 - 1) < 0x1450) &&
     (lVar4 = *(longlong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8), lVar4 != 0)) {
    uVar19 = (uint)*(ushort *)(lVar4 + 8);
  }
  uVar7 = 0;
  if (_DAT_142ea65b8 != 0) {
    uVar7 = *(undefined1 *)(_DAT_142ea65b8 + 0x124);
  }
  bVar8 = FUN_141b4bef0(uVar7);
  plVar14 = plVar18;
  uVar21 = uVar13;
  if ((byte)(bVar8 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar5 = (code *)swi(3);
      uVar12 = (*pcVar5)();
      return uVar12;
    }
    plVar14 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar8 * 8);
    if (plVar14 != (longlong *)0x0) {
      uVar21 = (uint)*(byte *)(plVar14 + 1);
    }
  }
  uVar7 = 0;
  if (_DAT_142ea65b8 != 0) {
    uVar7 = *(undefined1 *)(_DAT_142ea65b8 + 0x125);
  }
  bVar8 = FUN_141b4bef0(uVar7);
  uVar20 = uVar13;
  if ((byte)(bVar8 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar5 = (code *)swi(3);
      uVar12 = (*pcVar5)();
      return uVar12;
    }
    if (*(longlong *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar8 * 8) != 0) {
      uVar20 = (uint)*(byte *)(plVar14 + 1);
    }
  }
  uVar7 = 0;
  if (_DAT_142ea65b8 != 0) {
    uVar7 = *(undefined1 *)(_DAT_142ea65b8 + 0x126);
  }
  bVar8 = FUN_141b4bef0(uVar7);
  uVar15 = uVar13;
  if ((byte)(bVar8 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar8) {
      FUN_140584f70();
      pcVar5 = (code *)swi(3);
      uVar12 = (*pcVar5)();
      return uVar12;
    }
    lVar4 = *(longlong *)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar8 * 8);
    if (lVar4 != 0) {
      uVar15 = (uint)*(byte *)(lVar4 + 8);
    }
  }
  if ((plVar16 != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar6 != '\0')) {
    plVar18 = (longlong *)(ulonglong)*(byte *)(plVar16 + 1);
  }
  sVar1 = *(short *)(_DAT_142e98bc8 + 0x72d0);
  bVar8 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
  uVar10 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
  plVar16 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar16 != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar6 != '\0')) {
    uVar13 = (uint)*(ushort *)(plVar16 + 1);
  }
  uVar13 = (uint)uVar10 + (uint)(ushort)((bVar8 - 1) + sVar1 * 0xc) + (int)plVar18 + uVar15 + uVar20
           + uVar21 + uVar19 + uVar11 + uStackX_10 + iVar2 + iVar3 + uVar13;
  uVar11 = (uVar13 & 0xf) + 1;
  uVar12 = (ulonglong)uVar11;
  if (uVar11 != 0) {
    do {
      uVar13 = uVar13 * 0x693d4b5 + 0xd6faaf49;
      uVar13 = uVar13 * 0x10000 | uVar13 >> 0x10;
      uVar12 = uVar12 - 1;
    } while (uVar12 != 0);
  }
  uVar13 = uVar13 * 0x41c64e6d + 0x3039;
  return (ulonglong)
         ((int)((uVar13 * 0x10000 & 0x7fffffff | uVar13 >> 0x10) % 100 + 1) <= *(int *)(param_1 + 8)
         );
}

