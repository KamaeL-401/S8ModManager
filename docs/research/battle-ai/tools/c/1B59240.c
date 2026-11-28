
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b59240(longlong param_1)

{
  ushort uVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  undefined1 *puVar22;
  undefined4 uVar23;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uVar1 = *(ushort *)(param_1 + 8);
  lVar16 = 0;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  if ((ushort)(uVar1 - 1) < 400) {
    if (400 < (ulonglong)uVar1) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    lVar16 = *(longlong *)(_DAT_142e98bc8 + 0x574290 + (ulonglong)uVar1 * 8);
  }
  if (*(longlong **)(lVar16 + 0x30) != (longlong *)0x0) {
    cVar15 = (**(code **)(**(longlong **)(lVar16 + 0x30) + 0x48))();
    uStack_24 = (uint)(cVar15 != '\0');
  }
  FUN_141720240(&DAT_142c64650);
  lVar16 = FUN_141b42bd0(lVar16);
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c65d98,0x1fe,lVar16);
  }
  if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
    cVar15 = FUN_1416ac280();
  }
  if (cVar15 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
      cVar15 = FUN_1416ac280();
    }
    if (cVar15 != '\x03') {
      uVar21 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar21 = 0x30d68;
      }
      goto LAB_141b593ad;
    }
  }
  uVar21 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar21 = 0x30d66;
  }
LAB_141b593ad:
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar22 = (undefined1 *)0x142c66198;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c66198,0x1fe,lVar16);
  }
  cVar15 = FUN_141b4be90();
  if (cVar15 == '\0') {
    uVar21 = 0x30e3c;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar21 = 0x30e3d;
  }
  else {
    uVar21 = 0x30e3e;
  }
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_254,0x2000,uVar21);
  lVar16 = 4;
  puVar13 = auStack_498;
  puVar14 = (undefined8 *)&uStack_258;
  do {
    puVar20 = puVar14;
    puVar18 = puVar13;
    uVar21 = puVar20[1];
    uVar17 = puVar20[2];
    uVar11 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar21;
    uVar21 = puVar20[4];
    uVar12 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar11;
    uVar17 = puVar20[6];
    uVar11 = puVar20[7];
    puVar18[4] = uVar21;
    puVar18[5] = uVar12;
    uVar21 = puVar20[8];
    uVar12 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar11;
    uVar17 = puVar20[10];
    uVar11 = puVar20[0xb];
    puVar18[8] = uVar21;
    puVar18[9] = uVar12;
    uVar21 = puVar20[0xc];
    uVar12 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar11;
    uVar17 = puVar20[0xe];
    uVar11 = puVar20[0xf];
    puVar18[0xc] = uVar21;
    puVar18[0xd] = uVar12;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar11;
    lVar16 = lVar16 + -1;
    puVar13 = puVar18 + 0x10;
    puVar14 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar21 = puVar20[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar11 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar21;
  uVar23 = *(undefined4 *)(puVar20 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar5 = *(undefined4 *)(puVar20 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar20 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar9 = *(undefined4 *)(puVar20 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar23;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar4;
  *(undefined4 *)(puVar18 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar6;
  *(undefined4 *)(puVar18 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar8;
  *(undefined4 *)(puVar18 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar2 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

