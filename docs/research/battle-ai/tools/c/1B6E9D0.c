
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6e9d0(longlong param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  char cVar13;
  ushort uVar14;
  longlong lVar15;
  undefined8 uVar16;
  undefined8 *puVar17;
  longlong lVar18;
  undefined8 *puVar19;
  undefined8 uVar20;
  longlong *plVar21;
  longlong *plVar22;
  undefined1 *puVar23;
  longlong *plVar24;
  longlong *plVar25;
  undefined4 uVar26;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar21 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar14 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar24 = plVar21;
  if ((ushort)(uVar14 - 1) < 0x1450) {
    plVar22 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8);
    if ((plVar22 != (longlong *)0x0) &&
       (cVar13 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar13 != '\0')) {
      plVar24 = (longlong *)plVar22[3];
    }
  }
  else {
    plVar22 = (longlong *)0x0;
  }
  uVar14 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  if ((ushort)(uVar14 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8);
    if ((plVar25 != (longlong *)0x0) &&
       (cVar13 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar13 != '\0')) {
      plVar21 = (longlong *)plVar25[3];
    }
  }
  else {
    plVar25 = (longlong *)0x0;
  }
  if ((((plVar24 != (longlong *)0x0) &&
       (cVar13 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar13 != '\0')) &&
      (plVar21 != (longlong *)0x0)) &&
     (((cVar13 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar13 != '\0' &&
       ((longlong *)plVar21[0x3a] != (longlong *)0x0)) &&
      (cVar13 = (**(code **)(*(longlong *)plVar21[0x3a] + 0x48))(), cVar13 != '\0')))) {
    uStack_34 = (uint)((longlong *)plVar21[0x3a] == plVar24);
  }
  FUN_141720240(&DAT_142c64650);
  lVar15 = FUN_141b44550(plVar22);
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar15);
  }
  uVar20 = 0x30d67;
  if (*(int *)(param_1 + 4) != 0) {
    uVar20 = 0x30d68;
  }
  lVar15 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar20);
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar15);
  }
  lVar15 = FUN_141b44550(plVar25);
  puVar23 = (undefined1 *)0x142c66198;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c66198,0x1fe,lVar15);
  }
  uVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e3a);
  uVar16 = FUN_140014c70();
  FUN_140014c50(uVar16,auStack_264,0x2000,uVar20);
  lVar15 = 4;
  puVar11 = auStack_4a8;
  puVar12 = (undefined8 *)&uStack_268;
  do {
    puVar19 = puVar12;
    puVar17 = puVar11;
    uVar20 = puVar19[1];
    uVar16 = puVar19[2];
    uVar9 = puVar19[3];
    *puVar17 = *puVar19;
    puVar17[1] = uVar20;
    uVar20 = puVar19[4];
    uVar10 = puVar19[5];
    puVar17[2] = uVar16;
    puVar17[3] = uVar9;
    uVar16 = puVar19[6];
    uVar9 = puVar19[7];
    puVar17[4] = uVar20;
    puVar17[5] = uVar10;
    uVar20 = puVar19[8];
    uVar10 = puVar19[9];
    puVar17[6] = uVar16;
    puVar17[7] = uVar9;
    uVar16 = puVar19[10];
    uVar9 = puVar19[0xb];
    puVar17[8] = uVar20;
    puVar17[9] = uVar10;
    uVar20 = puVar19[0xc];
    uVar10 = puVar19[0xd];
    puVar17[10] = uVar16;
    puVar17[0xb] = uVar9;
    uVar16 = puVar19[0xe];
    uVar9 = puVar19[0xf];
    puVar17[0xc] = uVar20;
    puVar17[0xd] = uVar10;
    puVar17[0xe] = uVar16;
    puVar17[0xf] = uVar9;
    lVar15 = lVar15 + -1;
    puVar11 = puVar17 + 0x10;
    puVar12 = puVar19 + 0x10;
  } while (lVar15 != 0);
  uVar20 = puVar19[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar16 = puVar19[0x12];
  uVar9 = puVar19[0x13];
  puVar17[0x10] = puVar19[0x10];
  puVar17[0x11] = uVar20;
  uVar26 = *(undefined4 *)(puVar19 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar19 + 0xa4);
  uVar3 = *(undefined4 *)(puVar19 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar19 + 0xac);
  puVar17[0x12] = uVar16;
  puVar17[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar19 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar19 + 0xb4);
  uVar7 = *(undefined4 *)(puVar19 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar19 + 0xbc);
  *(undefined4 *)(puVar17 + 0x14) = uVar26;
  *(undefined4 *)((longlong)puVar17 + 0xa4) = uVar2;
  *(undefined4 *)(puVar17 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar17 + 0xac) = uVar4;
  *(undefined4 *)(puVar17 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar17 + 0xb4) = uVar6;
  *(undefined4 *)(puVar17 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar17 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

