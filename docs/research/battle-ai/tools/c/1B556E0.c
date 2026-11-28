
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b556e0(longlong param_1)

{
  uint uVar1;
  int iVar2;
  longlong *plVar3;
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
  ulonglong uVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined8 uVar22;
  undefined1 *puVar23;
  undefined4 uVar24;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  undefined4 auStack_28 [6];
  ulonglong uStack_10;
  
  uStack_10 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uStack_34 = FUN_140661eb0();
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  FUN_141720240(&DAT_142c64650);
  if ((plVar3 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 == '\0')) {
    lVar16 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar16 = FUN_141b44e40(0x235b);
  }
  puVar23 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65d98,0x1fe,lVar16);
  }
  lVar16 = FUN_1417ba150(*(undefined1 *)(param_1 + 8));
  puVar23 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar24 = FUN_140014c70();
    FUN_140014510(uVar24,0x142c65f98,0x1fe,lVar16);
  }
  uVar1 = *(uint *)(param_1 + 0xc);
  if (uVar1 == 2) {
    uVar22 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar22 = 0x30d6e;
    }
    lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
    puVar23 = (undefined1 *)0x142c66198;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar24 = FUN_140014c70();
      FUN_140014510(uVar24,0x142c66198,0x1fe,lVar16);
    }
    cVar15 = FUN_141b4be90();
    if (cVar15 == '\0') {
      uVar22 = 0x30d83;
    }
    else if (*(int *)(param_1 + 4) == 0) {
      uVar22 = 0x30d84;
    }
    else {
      uVar22 = 0x30d85;
    }
  }
  else {
    auStack_28[0] = 0x30d46;
    auStack_28[1] = 0x30d45;
    uVar17 = (ulonglong)uVar1;
    if (5 < uVar1) {
      uVar17 = 5;
    }
    auStack_28[2] = 0x30d44;
    auStack_28[3] = 0x30d43;
    auStack_28[4] = 0x30d41;
    auStack_28[5] = 0x30d42;
    lVar16 = FUN_14171cec0(&DAT_142c64650,auStack_28[uVar17]);
    puVar23 = (undefined1 *)0x142c66198;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar24 = FUN_140014c70();
      FUN_140014510(uVar24,0x142c66198,0x1fe,lVar16);
    }
    uVar22 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar22 = 0x30d6e;
    }
    lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
    puVar23 = (undefined1 *)0x142c66398;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar24 = FUN_140014c70();
      FUN_140014510(uVar24,0x142c66398,0x1fe,lVar16);
    }
    uVar22 = 0x30d86;
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_264,0x2000,uVar22);
  lVar16 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar21 = puVar14;
    puVar19 = puVar13;
    uVar22 = puVar21[1];
    uVar18 = puVar21[2];
    uVar11 = puVar21[3];
    *puVar19 = *puVar21;
    puVar19[1] = uVar22;
    uVar22 = puVar21[4];
    uVar12 = puVar21[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar11;
    uVar18 = puVar21[6];
    uVar11 = puVar21[7];
    puVar19[4] = uVar22;
    puVar19[5] = uVar12;
    uVar22 = puVar21[8];
    uVar12 = puVar21[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar11;
    uVar18 = puVar21[10];
    uVar11 = puVar21[0xb];
    puVar19[8] = uVar22;
    puVar19[9] = uVar12;
    uVar22 = puVar21[0xc];
    uVar12 = puVar21[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar11;
    uVar18 = puVar21[0xe];
    uVar11 = puVar21[0xf];
    puVar19[0xc] = uVar22;
    puVar19[0xd] = uVar12;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar11;
    lVar16 = lVar16 + -1;
    puVar13 = puVar19 + 0x10;
    puVar14 = puVar21 + 0x10;
  } while (lVar16 != 0);
  uVar22 = puVar21[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar18 = puVar21[0x12];
  uVar11 = puVar21[0x13];
  puVar19[0x10] = puVar21[0x10];
  puVar19[0x11] = uVar22;
  uVar24 = *(undefined4 *)(puVar21 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar5 = *(undefined4 *)(puVar21 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar21 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar9 = *(undefined4 *)(puVar21 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar24;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar4;
  *(undefined4 *)(puVar19 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar6;
  *(undefined4 *)(puVar19 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar8;
  *(undefined4 *)(puVar19 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  FUN_1412286e0(uStack_10 ^ (ulonglong)auStack_4d8);
  return;
}

