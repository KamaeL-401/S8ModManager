
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6f1d0(longlong param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  char cVar14;
  ushort uVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  longlong *plVar22;
  longlong *plVar23;
  longlong *plVar24;
  undefined1 *puVar26;
  longlong *plVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  longlong *plVar25;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar25 = (longlong *)0x0;
  plVar24 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar22 = plVar25;
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
    if ((plVar23 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar14 != '\0')) {
      plVar22 = (longlong *)plVar23[3];
    }
  }
  else {
    plVar23 = (longlong *)0x0;
  }
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar27 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
    plVar24 = plVar25;
    if ((plVar27 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar27 + 0x48))(plVar27), cVar14 != '\0')) {
      plVar24 = (longlong *)plVar27[3];
    }
  }
  else {
    plVar27 = (longlong *)0x0;
  }
  if (((((plVar24 != (longlong *)0x0) &&
        (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 != '\0')) &&
       (plVar22 != (longlong *)0x0)) &&
      (cVar14 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar14 != '\0')) &&
     ((((bVar1 = *(byte *)(plVar24 + 1), *(byte *)(plVar22 + 1) != bVar1 && (bVar1 < 0x79)) &&
       ('\0' < *(char *)((ulonglong)bVar1 + 0x149 + (longlong)plVar22))) ||
      ((((longlong *)plVar22[0x39] != (longlong *)0x0 &&
        (cVar14 = (**(code **)(*(longlong *)plVar22[0x39] + 0x48))(), cVar14 != '\0')) &&
       (plVar22[0x39] == plVar24[0x39])))))) {
    uStack_34 = 1;
  }
  FUN_141720240(&DAT_142c64650);
  lVar16 = FUN_141b44550(plVar23);
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar16);
  }
  lVar16 = FUN_141b44550(plVar27);
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar16);
  }
  uVar21 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar21 = 0x30d6e;
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar26 = (undefined1 *)0x142c66198;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar16);
  }
  cVar14 = FUN_141b4be90();
  if (cVar14 == '\0') {
    uVar21 = 0x30e16;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar21 = 0x30e17;
  }
  else {
    uVar21 = 0x30e18;
  }
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_264,0x2000,uVar21);
  lVar16 = 4;
  puVar12 = auStack_4a8;
  puVar13 = (undefined8 *)&uStack_268;
  do {
    puVar20 = puVar13;
    puVar18 = puVar12;
    uVar21 = puVar20[1];
    uVar17 = puVar20[2];
    uVar10 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar21;
    uVar21 = puVar20[4];
    uVar11 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar10;
    uVar17 = puVar20[6];
    uVar10 = puVar20[7];
    puVar18[4] = uVar21;
    puVar18[5] = uVar11;
    uVar21 = puVar20[8];
    uVar11 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar10;
    uVar17 = puVar20[10];
    uVar10 = puVar20[0xb];
    puVar18[8] = uVar21;
    puVar18[9] = uVar11;
    uVar21 = puVar20[0xc];
    uVar11 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar10;
    uVar17 = puVar20[0xe];
    uVar10 = puVar20[0xf];
    puVar18[0xc] = uVar21;
    puVar18[0xd] = uVar11;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar10;
    lVar16 = lVar16 + -1;
    puVar12 = puVar18 + 0x10;
    puVar13 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar21 = puVar20[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar10 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar21;
  uVar28 = *(undefined4 *)(puVar20 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar4 = *(undefined4 *)(puVar20 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar20 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar8 = *(undefined4 *)(puVar20 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar3;
  *(undefined4 *)(puVar18 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar5;
  *(undefined4 *)(puVar18 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar7;
  *(undefined4 *)(puVar18 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

