
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b65230(longlong param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  char cVar12;
  ushort uVar13;
  longlong lVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  longlong lVar17;
  undefined8 *puVar18;
  undefined8 uVar19;
  longlong lVar20;
  longlong *plVar21;
  undefined1 *puVar22;
  int iVar23;
  longlong lVar24;
  undefined4 uVar25;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  lVar14 = _DAT_142e98bc8;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  uStack_278 = 100000;
  iVar23 = 0;
  auStack_274[0] = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uVar13 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar13 - 1) < 0x1450) {
    plVar21 = *(longlong **)(lVar14 + 0x21bdf0 + (ulonglong)uVar13 * 8);
    if (((plVar21 != (longlong *)0x0) &&
        (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 != '\0')) &&
       ((*(uint *)(plVar21 + 100) >> 0x12 & 1) == 0)) {
      cVar12 = FUN_14179dc10(plVar21);
      if (cVar12 == '\x01') {
        uStack_44 = *(undefined4 *)(param_1 + 0xc);
      }
      else if (cVar12 == '\x02') {
        uStack_44 = *(undefined4 *)(param_1 + 0x10);
      }
      else if (cVar12 == '\x03') {
        uStack_44 = *(undefined4 *)(param_1 + 0x14);
      }
    }
  }
  else {
    plVar21 = (longlong *)0x0;
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar21 == (longlong *)0x0) ||
     (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 == '\0')) {
    lVar14 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar14 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar14 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  lVar20 = _DAT_142c0a268;
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar14 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar14);
    lVar20 = _DAT_142c0a268;
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    lVar14 = lVar20;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar14 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x109 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    puVar22 = (undefined1 *)0x142c65f98;
    for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
      *puVar22 = 0;
      puVar22 = puVar22 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar14);
      lVar20 = _DAT_142c0a268;
    }
    iVar23 = 1;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    lVar14 = lVar20;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar14 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x2ef +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    lVar24 = (ulonglong)(iVar23 * 2 + 1) * 0x200;
    puVar22 = (undefined1 *)(lVar24 + 0x142c65d98);
    for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
      *puVar22 = 0;
      puVar22 = puVar22 + 1;
    }
    if (lVar14 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,lVar24 + 0x142c65d98,0x1fe,lVar14);
      lVar20 = _DAT_142c0a268;
    }
    iVar23 = iVar23 + 1;
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar20 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x2f0 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    lVar17 = 0x600;
    lVar14 = 0x200;
    if (iVar23 == 0) {
      lVar17 = 0x200;
    }
    puVar22 = (undefined1 *)(lVar17 + 0x142c65d98);
    for (; lVar14 != 0; lVar14 = lVar14 + -1) {
      *puVar22 = 0;
      puVar22 = puVar22 + 1;
    }
    if (lVar20 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,lVar17 + 0x142c65d98,0x1fe,lVar20);
    }
    iVar23 = iVar23 + 1;
  }
  uVar19 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar19 = 0x30d6e;
  }
  lVar14 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar19);
  puVar22 = (undefined1 *)0x142c66198;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar14 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c66198,0x1fe,lVar14);
  }
  cVar12 = FUN_141b4be90();
  if (iVar23 == 1) {
    if (cVar12 == '\0') {
      uVar19 = 0x30dfa;
    }
    else if (*(int *)(param_1 + 4) == 0) {
      uVar19 = 0x30dfc;
    }
    else {
      uVar19 = 0x30dfd;
    }
  }
  else if (cVar12 == '\0') {
    uVar19 = 0x30dfb;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar19 = 0x30dfe;
  }
  else {
    uVar19 = 0x30dff;
  }
  uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar19);
  uVar15 = FUN_140014c70();
  FUN_140014c50(uVar15,auStack_274,0x2000,uVar19);
  lVar14 = 4;
  puVar10 = auStack_4b8;
  puVar11 = (undefined8 *)&uStack_278;
  do {
    puVar18 = puVar11;
    puVar16 = puVar10;
    uVar19 = puVar18[1];
    uVar15 = puVar18[2];
    uVar8 = puVar18[3];
    *puVar16 = *puVar18;
    puVar16[1] = uVar19;
    uVar19 = puVar18[4];
    uVar9 = puVar18[5];
    puVar16[2] = uVar15;
    puVar16[3] = uVar8;
    uVar15 = puVar18[6];
    uVar8 = puVar18[7];
    puVar16[4] = uVar19;
    puVar16[5] = uVar9;
    uVar19 = puVar18[8];
    uVar9 = puVar18[9];
    puVar16[6] = uVar15;
    puVar16[7] = uVar8;
    uVar15 = puVar18[10];
    uVar8 = puVar18[0xb];
    puVar16[8] = uVar19;
    puVar16[9] = uVar9;
    uVar19 = puVar18[0xc];
    uVar9 = puVar18[0xd];
    puVar16[10] = uVar15;
    puVar16[0xb] = uVar8;
    uVar15 = puVar18[0xe];
    uVar8 = puVar18[0xf];
    puVar16[0xc] = uVar19;
    puVar16[0xd] = uVar9;
    puVar16[0xe] = uVar15;
    puVar16[0xf] = uVar8;
    lVar14 = lVar14 + -1;
    puVar10 = puVar16 + 0x10;
    puVar11 = puVar18 + 0x10;
  } while (lVar14 != 0);
  uVar19 = puVar18[0x11];
  iVar23 = *(int *)(param_1 + 4);
  uVar15 = puVar18[0x12];
  uVar8 = puVar18[0x13];
  puVar16[0x10] = puVar18[0x10];
  puVar16[0x11] = uVar19;
  uVar25 = *(undefined4 *)(puVar18 + 0x14);
  uVar1 = *(undefined4 *)((longlong)puVar18 + 0xa4);
  uVar2 = *(undefined4 *)(puVar18 + 0x15);
  uVar3 = *(undefined4 *)((longlong)puVar18 + 0xac);
  puVar16[0x12] = uVar15;
  puVar16[0x13] = uVar8;
  uVar4 = *(undefined4 *)(puVar18 + 0x16);
  uVar5 = *(undefined4 *)((longlong)puVar18 + 0xb4);
  uVar6 = *(undefined4 *)(puVar18 + 0x17);
  uVar7 = *(undefined4 *)((longlong)puVar18 + 0xbc);
  *(undefined4 *)(puVar16 + 0x14) = uVar25;
  *(undefined4 *)((longlong)puVar16 + 0xa4) = uVar1;
  *(undefined4 *)(puVar16 + 0x15) = uVar2;
  *(undefined4 *)((longlong)puVar16 + 0xac) = uVar3;
  *(undefined4 *)(puVar16 + 0x16) = uVar4;
  *(undefined4 *)((longlong)puVar16 + 0xb4) = uVar5;
  *(undefined4 *)(puVar16 + 0x17) = uVar6;
  *(undefined4 *)((longlong)puVar16 + 0xbc) = uVar7;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar23 != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4e8);
  return;
}

