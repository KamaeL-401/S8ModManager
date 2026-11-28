
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b73d20(longlong param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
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
  ushort uVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  int iVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  longlong *plVar28;
  int iVar29;
  undefined4 uVar30;
  undefined1 auStack_4f8 [48];
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  plVar26 = (longlong *)0x0;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  uStack_50 = 0;
  iVar25 = 0;
  uStack_4c = 0;
  uStack_54 = 0;
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar16 - 1) < 0x1450) {
    plVar28 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
    if ((plVar28 != (longlong *)0x0) &&
       (cVar15 = (**(code **)(*plVar28 + 0x48))(plVar28), cVar15 != '\0')) {
      plVar26 = (longlong *)plVar28[3];
    }
  }
  else {
    plVar28 = (longlong *)0x0;
  }
  iVar29 = iVar25;
  if ((plVar26 != (longlong *)0x0) &&
     (cVar15 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar15 != '\0')) {
    iVar1 = *(int *)(param_1 + 0xc);
    iVar29 = *(int *)((longlong)plVar26 + 0x284);
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uStack_54 = (uint)(iVar29 < iVar2);
    }
    else if (iVar1 == 1) {
      uStack_54 = (uint)(iVar29 <= iVar2);
    }
    else if (iVar1 == 2) {
      uStack_54 = (uint)(iVar29 == iVar2);
    }
    else if (iVar1 == 3) {
      uStack_54 = (uint)(iVar2 <= iVar29);
    }
    else if (iVar1 == 4) {
      uStack_54 = (uint)(iVar2 < iVar29);
    }
  }
  FUN_141720240(&DAT_142c64650);
  cVar15 = FUN_141b4be90();
  lVar17 = FUN_141b44550(plVar28);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (cVar15 == '\0') {
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar30 = FUN_140014c70();
      FUN_140014510(uVar30,0x142c65d98,0x1fe,lVar17);
    }
    uVar3 = *(uint *)(param_1 + 0xc);
    uVar18 = (ulonglong)uVar3;
    auStack_48[0] = 0x30d50;
    auStack_48[1] = 0x30d4f;
    auStack_48[2] = 0x30d4e;
    auStack_48[3] = 0x30d4d;
    auStack_48[4] = 0x30d4c;
    if (uVar3 < 5) {
      lVar17 = _DAT_142c0a268;
      if (uVar3 != 2) goto LAB_141b74052;
    }
    else {
      uVar18 = 4;
LAB_141b74052:
      lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar18]);
    }
    puVar27 = (undefined1 *)0x142c65f98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar30 = FUN_140014c70();
      FUN_140014510(uVar30,0x142c65f98,0x1fe,lVar17);
    }
    if ((*(int *)(param_1 + 4) != 0) && (*(int *)(param_1 + 0xc) == 2)) {
      uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30d5b);
      FUN_14171fea0(&DAT_142c64650,uVar24,1);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
    uVar24 = 0x30edf;
    _DAT_142c65d74 = iVar29;
    goto LAB_141b740f6;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65d98,0x1fe,lVar17);
  }
  lVar17 = _DAT_142c0a268;
  lVar21 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar21 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x8df +
                       (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
  }
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65f98,0x1fe,lVar21);
    lVar17 = _DAT_142c0a268;
  }
  uVar3 = *(uint *)(param_1 + 0xc);
  uVar18 = (ulonglong)uVar3;
  auStack_48[0] = 0x30d50;
  auStack_48[1] = 0x30d4f;
  auStack_48[2] = 0x30d4e;
  auStack_48[3] = 0x30d4d;
  auStack_48[4] = 0x30d4c;
  if (uVar3 < 5) {
    if (uVar3 != 2) goto LAB_141b73f53;
  }
  else {
    uVar18 = 4;
LAB_141b73f53:
    lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar18]);
  }
  puVar27 = (undefined1 *)0x142c66198;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c66198,0x1fe,lVar17);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  if (plVar26 != (longlong *)0x0) {
    iVar25 = *(int *)((longlong)plVar26 + 0x284);
  }
  _DAT_142c65d74 = iVar25;
  if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar24 = 0x30dbe;
  }
  else {
    uVar24 = 0x30dbd;
  }
LAB_141b740f6:
  lVar17 = 4;
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_284,0x2000,uVar24);
  puVar13 = auStack_4c8;
  puVar14 = (undefined8 *)&uStack_288;
  do {
    puVar23 = puVar14;
    puVar20 = puVar13;
    uVar24 = puVar23[1];
    uVar19 = puVar23[2];
    uVar11 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar24;
    uVar24 = puVar23[4];
    uVar12 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar11;
    uVar19 = puVar23[6];
    uVar11 = puVar23[7];
    puVar20[4] = uVar24;
    puVar20[5] = uVar12;
    uVar24 = puVar23[8];
    uVar12 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar11;
    uVar19 = puVar23[10];
    uVar11 = puVar23[0xb];
    puVar20[8] = uVar24;
    puVar20[9] = uVar12;
    uVar24 = puVar23[0xc];
    uVar12 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar11;
    uVar19 = puVar23[0xe];
    uVar11 = puVar23[0xf];
    puVar20[0xc] = uVar24;
    puVar20[0xd] = uVar12;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar11;
    lVar17 = lVar17 + -1;
    puVar13 = puVar20 + 0x10;
    puVar14 = puVar23 + 0x10;
  } while (lVar17 != 0);
  uVar24 = puVar23[0x11];
  iVar25 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar11 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar24;
  uVar30 = *(undefined4 *)(puVar23 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar5 = *(undefined4 *)(puVar23 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar23 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar9 = *(undefined4 *)(puVar23 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar30;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar4;
  *(undefined4 *)(puVar20 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar6;
  *(undefined4 *)(puVar20 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar8;
  *(undefined4 *)(puVar20 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar25 != 0);
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

