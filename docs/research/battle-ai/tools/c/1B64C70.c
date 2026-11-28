
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b64c70(longlong param_1)

{
  longlong *plVar1;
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
  int iVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  uint uVar22;
  undefined1 *puVar23;
  int iVar24;
  undefined4 uVar25;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  uStack_278 = 100000;
  uVar22 = 1;
  auStack_274[0] = 0;
  iVar24 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uStack_44 = 1;
  FUN_141720240(&DAT_142c64650);
  if (*(int *)(param_1 + 8) != 0) {
    uVar14 = FUN_141b45c10(*(int *)(param_1 + 8),0);
    if ((((ushort)(uVar14 - 1) < 0x1450) &&
        (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8),
        plVar1 != (longlong *)0x0)) && (cVar13 = (**(code **)(*plVar1 + 0x48))(), cVar13 != '\0')) {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    }
    else {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13a +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    puVar23 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar16);
    }
    iVar15 = FUN_141b45a60(*(undefined4 *)(param_1 + 8));
    iVar24 = 1;
    uVar22 = (uint)(iVar15 != 0);
    uStack_44 = uVar22;
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    uVar14 = FUN_141b45c10(*(int *)(param_1 + 0xc),0);
    if ((((ushort)(uVar14 - 1) < 0x1450) &&
        (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8),
        plVar1 != (longlong *)0x0)) && (cVar13 = (**(code **)(*plVar1 + 0x48))(), cVar13 != '\0')) {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 0xc));
    }
    else {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13b +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    puVar23 = (undefined1 *)0x142c65f98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar16);
    }
    iVar15 = FUN_141b45a60(*(undefined4 *)(param_1 + 0xc));
    if (iVar15 == 0) {
      uVar22 = 0;
    }
    iVar24 = iVar24 + 1;
    uStack_44 = uVar22;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    uVar14 = FUN_141b45c10(*(int *)(param_1 + 0x10),0);
    if ((((ushort)(uVar14 - 1) < 0x1450) &&
        (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8),
        plVar1 != (longlong *)0x0)) && (cVar13 = (**(code **)(*plVar1 + 0x48))(), cVar13 != '\0')) {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 0x10));
    }
    else {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13c +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    puVar23 = (undefined1 *)0x142c66198;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c66198,0x1fe,lVar16);
    }
    iVar15 = FUN_141b45a60(*(undefined4 *)(param_1 + 0x10));
    if (iVar15 == 0) {
      uVar22 = 0;
    }
    iVar24 = iVar24 + 1;
    uStack_44 = uVar22;
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    uVar14 = FUN_141b45c10(*(int *)(param_1 + 0x14),0);
    if ((((ushort)(uVar14 - 1) < 0x1450) &&
        (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8),
        plVar1 != (longlong *)0x0)) && (cVar13 = (**(code **)(*plVar1 + 0x48))(), cVar13 != '\0')) {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 0x14));
    }
    else {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13d +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    puVar23 = (undefined1 *)0x142c66398;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c66398,0x1fe,lVar16);
    }
    iVar15 = FUN_141b45a60(*(undefined4 *)(param_1 + 0x14));
    if (iVar15 == 0) {
      uVar22 = 0;
    }
    iVar24 = iVar24 + 1;
    uStack_44 = uVar22;
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    uVar14 = FUN_141b45c10(*(int *)(param_1 + 0x18),0);
    if ((((ushort)(uVar14 - 1) < 0x1450) &&
        (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8),
        plVar1 != (longlong *)0x0)) && (cVar13 = (**(code **)(*plVar1 + 0x48))(), cVar13 != '\0')) {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 0x18));
    }
    else {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13e + _DAT_142c643a0 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
    }
    puVar23 = (undefined1 *)0x142c66598;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c66598,0x1fe,lVar16);
    }
    iVar15 = FUN_141b45a60(*(undefined4 *)(param_1 + 0x18));
    if (iVar15 == 0) {
      uVar22 = 0;
    }
    iVar24 = iVar24 + 1;
    uStack_44 = uVar22;
  }
  uVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,iVar24 + 0x30db6);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_274,0x2000,uVar17);
  lVar16 = 4;
  puVar11 = auStack_4b8;
  puVar12 = (undefined8 *)&uStack_278;
  do {
    puVar21 = puVar12;
    puVar19 = puVar11;
    uVar17 = puVar21[1];
    uVar18 = puVar21[2];
    uVar9 = puVar21[3];
    *puVar19 = *puVar21;
    puVar19[1] = uVar17;
    uVar17 = puVar21[4];
    uVar10 = puVar21[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar9;
    uVar18 = puVar21[6];
    uVar9 = puVar21[7];
    puVar19[4] = uVar17;
    puVar19[5] = uVar10;
    uVar17 = puVar21[8];
    uVar10 = puVar21[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar9;
    uVar18 = puVar21[10];
    uVar9 = puVar21[0xb];
    puVar19[8] = uVar17;
    puVar19[9] = uVar10;
    uVar17 = puVar21[0xc];
    uVar10 = puVar21[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar9;
    uVar18 = puVar21[0xe];
    uVar9 = puVar21[0xf];
    puVar19[0xc] = uVar17;
    puVar19[0xd] = uVar10;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar9;
    lVar16 = lVar16 + -1;
    puVar11 = puVar19 + 0x10;
    puVar12 = puVar21 + 0x10;
  } while (lVar16 != 0);
  uVar17 = puVar21[0x11];
  iVar24 = *(int *)(param_1 + 4);
  uVar18 = puVar21[0x12];
  uVar9 = puVar21[0x13];
  puVar19[0x10] = puVar21[0x10];
  puVar19[0x11] = uVar17;
  uVar25 = *(undefined4 *)(puVar21 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar3 = *(undefined4 *)(puVar21 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar21 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar7 = *(undefined4 *)(puVar21 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar25;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar2;
  *(undefined4 *)(puVar19 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar4;
  *(undefined4 *)(puVar19 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar6;
  *(undefined4 *)(puVar19 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar24 != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4e8);
  return;
}

