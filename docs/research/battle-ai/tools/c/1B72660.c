
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b72660(longlong param_1)

{
  int iVar1;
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
  int iVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  longlong *plVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  undefined4 auStack_28 [6];
  ulonglong uStack_10;
  
  uStack_10 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar26 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
    if ((plVar25 != (longlong *)0x0) &&
       (cVar14 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar14 != '\0')) {
      plVar26 = (longlong *)plVar25[3];
    }
  }
  else {
    plVar25 = (longlong *)0x0;
  }
  if ((plVar26 != (longlong *)0x0) &&
     (cVar14 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar14 != '\0')) {
    iVar16 = FUN_14170cbe0(plVar26);
    iVar1 = *(int *)(param_1 + 0xc);
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uStack_34 = (uint)(iVar16 < iVar2);
    }
    else if (iVar1 == 1) {
      uStack_34 = (uint)(iVar16 <= iVar2);
    }
    else if (iVar1 == 2) {
      uStack_34 = (uint)(iVar16 == iVar2);
    }
    else if (iVar1 == 3) {
      uStack_34 = (uint)(iVar2 <= iVar16);
    }
    else if (iVar1 == 4) {
      uStack_34 = (uint)(iVar2 < iVar16);
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar17 = FUN_141b44550(plVar25);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar17);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  lVar17 = 4;
  auStack_28[0] = 0x30d50;
  uVar18 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar18 = 4;
  }
  auStack_28[1] = 0x30d4f;
  auStack_28[2] = 0x30d4e;
  auStack_28[3] = 0x30d4d;
  auStack_28[4] = 0x30d4c;
  lVar21 = FUN_14171cec0(&DAT_142c64650,auStack_28[uVar18]);
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar21);
  }
  cVar14 = FUN_141b4be90();
  if (cVar14 == '\0') {
    uVar24 = 0x30df3;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar24 = 0x30df5;
  }
  else {
    uVar24 = 0x30df4;
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_264,0x2000,uVar24);
  puVar12 = auStack_4a8;
  puVar13 = (undefined8 *)&uStack_268;
  do {
    puVar23 = puVar13;
    puVar20 = puVar12;
    uVar24 = puVar23[1];
    uVar19 = puVar23[2];
    uVar10 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar24;
    uVar24 = puVar23[4];
    uVar11 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar10;
    uVar19 = puVar23[6];
    uVar10 = puVar23[7];
    puVar20[4] = uVar24;
    puVar20[5] = uVar11;
    uVar24 = puVar23[8];
    uVar11 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar10;
    uVar19 = puVar23[10];
    uVar10 = puVar23[0xb];
    puVar20[8] = uVar24;
    puVar20[9] = uVar11;
    uVar24 = puVar23[0xc];
    uVar11 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar10;
    uVar19 = puVar23[0xe];
    uVar10 = puVar23[0xf];
    puVar20[0xc] = uVar24;
    puVar20[0xd] = uVar11;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar10;
    lVar17 = lVar17 + -1;
    puVar12 = puVar20 + 0x10;
    puVar13 = puVar23 + 0x10;
  } while (lVar17 != 0);
  uVar24 = puVar23[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar10 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar24;
  uVar28 = *(undefined4 *)(puVar23 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar4 = *(undefined4 *)(puVar23 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar23 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar8 = *(undefined4 *)(puVar23 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar3;
  *(undefined4 *)(puVar20 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar5;
  *(undefined4 *)(puVar20 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar7;
  *(undefined4 *)(puVar20 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_10 ^ (ulonglong)auStack_4d8);
  return;
}

