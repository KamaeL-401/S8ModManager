
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b72a00(longlong param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  char cVar6;
  ushort uVar7;
  longlong lVar8;
  undefined8 uVar9;
  short *psVar10;
  short *psVar11;
  undefined8 *puVar12;
  longlong lVar13;
  longlong lVar14;
  undefined8 *puVar15;
  undefined8 uVar16;
  longlong *plVar17;
  longlong *plVar18;
  longlong lVar19;
  uint uVar20;
  longlong *plVar21;
  undefined1 *puVar22;
  uint uVar23;
  undefined4 uVar25;
  undefined1 auStack_518 [40];
  longlong lStack_4f0;
  longlong *plStack_4e8;
  longlong *plStack_4e0;
  undefined8 uStack_4d0;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  short asStack_284 [280];
  undefined4 uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  ulonglong uStack_28;
  longlong *plVar24;
  
  uStack_4d0 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_288 = 100000;
  plVar17 = (longlong *)0x0;
  asStack_284[0] = 0;
  uStack_50 = 0;
  uVar20 = 0;
  uStack_4c = 0;
  uVar7 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar18 = plVar17;
  if ((ushort)(uVar7 - 1) < 0x1450) {
    plVar18 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar7 * 8);
  }
  plVar24 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uStack_54 = 0;
  plVar21 = plVar17;
  if ((plVar18 != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar6 != '\0')) {
    plVar21 = (longlong *)plVar18[3];
  }
  if ((plVar21 != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar6 != '\0')) {
    FUN_1417110d0(plVar21,&lStack_4f0);
LAB_141b72ae7:
    if (plStack_4e8 != (longlong *)0x0) {
      plVar21 = *(longlong **)(*plStack_4e8 + 0x98);
      if (((plVar21 == (longlong *)0x0) ||
          (cVar6 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar6 == '\0')) ||
         (((((longlong *)plVar21[2] == (longlong *)0x0 ||
            ((cVar6 = (**(code **)(*(longlong *)plVar21[2] + 0x48))(), cVar6 == '\0' ||
             (*(char *)(plVar21[2] + 8) != '\x01')))) &&
           (((longlong *)plVar21[2] == (longlong *)0x0 ||
            ((cVar6 = (**(code **)(*(longlong *)plVar21[2] + 0x48))(), cVar6 == '\0' ||
             (*(char *)(plVar21[2] + 8) != '\x02')))))) &&
          ((plVar24 == (longlong *)0x0 ||
           ((cVar6 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar6 == '\0' || (plVar21 != plVar24))
           )))))) {
        uStack_54 = 1;
        goto LAB_141b72ba9;
      }
      do {
        plStack_4e8 = (longlong *)plStack_4e8[1];
        if (plStack_4e8 == plStack_4e0) break;
        cVar6 = (**(code **)(lStack_4f0 + 8))(&lStack_4f0);
      } while (cVar6 == '\0');
      goto LAB_141b72ae7;
    }
  }
LAB_141b72ba9:
  FUN_141720240(&DAT_142c64650);
  lVar8 = FUN_141b44550(plVar18);
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar8 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar8);
  }
  uVar16 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar16 = 0x30d66;
  }
  lVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar16);
  puVar22 = (undefined1 *)0x142c65f98;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar8 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar8);
  }
  uVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30df8);
  uVar9 = FUN_140014c70();
  FUN_140014c50(uVar9,asStack_284,0x2000,uVar16);
  FUN_141720240(&DAT_142c64650);
  lVar13 = _DAT_142c643a0;
  lVar8 = _DAT_142c0a268;
  lVar19 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar19 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f + _DAT_142c643a0 +
                      (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
  }
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar19);
    lVar8 = _DAT_142c0a268;
    lVar13 = _DAT_142c643a0;
  }
  if (((*(char *)(lVar13 + 0xc) == '\x01') && (lVar13 != 0)) && (*(char *)(lVar13 + 0x14) == '\0'))
  {
    lVar8 = (ulonglong)
            *(uint *)((ulonglong)*(ushort *)(lVar13 + 10) * 0x186 + lVar13 +
                     (ulonglong)*(uint *)(lVar13 + 0x10)) + lVar13 +
            (ulonglong)*(uint *)(lVar13 + 0x10);
  }
  puVar22 = (undefined1 *)0x142c65f98;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar8 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar8);
  }
  lVar8 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30d6e);
  puVar22 = (undefined1 *)0x142c66198;
  for (lVar13 = 0x200; lVar13 != 0; lVar13 = lVar13 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar8 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c66198,0x1fe,lVar8);
  }
  FUN_140014c70();
  psVar10 = asStack_284;
  plVar18 = plVar17;
  sVar1 = asStack_284[0];
  while (sVar1 != 0) {
    psVar10 = psVar10 + 1;
    plVar18 = (longlong *)(ulonglong)((int)plVar18 + 1);
    sVar1 = *psVar10;
  }
  psVar10 = (short *)&UNK_142006bf4;
  plVar24 = plVar17;
  do {
    psVar10 = psVar10 + 1;
    uVar23 = (int)plVar24 + 1;
    plVar24 = (longlong *)(ulonglong)uVar23;
  } while (*psVar10 != 0);
  uVar23 = uVar23 + (int)plVar18;
  if ((ulonglong)(uVar23 + 1) * 2 < 0x4001) {
    FUN_14124e060(asStack_284 + (longlong)plVar18,&UNK_142006bf4,(longlong)plVar24 * 2);
    asStack_284[uVar23] = 0;
  }
  sVar1 = asStack_284[0];
  psVar11 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30df9);
  FUN_140014c70();
  psVar10 = asStack_284;
  plVar18 = plVar17;
  while (sVar1 != 0) {
    psVar10 = psVar10 + 1;
    uVar20 = (int)plVar18 + 1;
    plVar18 = (longlong *)(ulonglong)uVar20;
    sVar1 = *psVar10;
  }
  if (psVar11 != (short *)0x0) {
    sVar1 = *psVar11;
    plVar17 = (longlong *)0x0;
    psVar10 = psVar11;
    while (sVar1 != 0) {
      psVar10 = psVar10 + 1;
      plVar17 = (longlong *)(ulonglong)((int)plVar17 + 1);
      sVar1 = *psVar10;
    }
  }
  uVar23 = uVar20 + (int)plVar17;
  if ((ulonglong)(uVar23 + 1) * 2 < 0x4001) {
    FUN_14124e060(asStack_284 + uVar20,psVar11,(longlong)plVar17 * 2);
    asStack_284[uVar23] = 0;
  }
  lVar8 = 4;
  puVar4 = auStack_4c8;
  puVar5 = (undefined8 *)&uStack_288;
  do {
    puVar15 = puVar5;
    puVar12 = puVar4;
    uVar16 = puVar15[1];
    *puVar12 = *puVar15;
    puVar12[1] = uVar16;
    uVar16 = puVar15[3];
    puVar12[2] = puVar15[2];
    puVar12[3] = uVar16;
    uVar16 = puVar15[5];
    puVar12[4] = puVar15[4];
    puVar12[5] = uVar16;
    uVar16 = puVar15[7];
    puVar12[6] = puVar15[6];
    puVar12[7] = uVar16;
    uVar16 = puVar15[9];
    puVar12[8] = puVar15[8];
    puVar12[9] = uVar16;
    uVar16 = puVar15[0xb];
    puVar12[10] = puVar15[10];
    puVar12[0xb] = uVar16;
    uVar16 = puVar15[0xd];
    puVar12[0xc] = puVar15[0xc];
    puVar12[0xd] = uVar16;
    uVar16 = puVar15[0xf];
    puVar12[0xe] = puVar15[0xe];
    puVar12[0xf] = uVar16;
    lVar8 = lVar8 + -1;
    puVar4 = puVar12 + 0x10;
    puVar5 = puVar15 + 0x10;
  } while (lVar8 != 0);
  uVar16 = puVar15[0x11];
  puVar12[0x10] = puVar15[0x10];
  puVar12[0x11] = uVar16;
  uVar16 = puVar15[0x13];
  puVar12[0x12] = puVar15[0x12];
  puVar12[0x13] = uVar16;
  uVar25 = *(undefined4 *)((longlong)puVar15 + 0xa4);
  uVar2 = *(undefined4 *)(puVar15 + 0x15);
  uVar3 = *(undefined4 *)((longlong)puVar15 + 0xac);
  *(undefined4 *)(puVar12 + 0x14) = *(undefined4 *)(puVar15 + 0x14);
  *(undefined4 *)((longlong)puVar12 + 0xa4) = uVar25;
  *(undefined4 *)(puVar12 + 0x15) = uVar2;
  *(undefined4 *)((longlong)puVar12 + 0xac) = uVar3;
  uVar25 = *(undefined4 *)((longlong)puVar15 + 0xb4);
  uVar2 = *(undefined4 *)(puVar15 + 0x17);
  uVar3 = *(undefined4 *)((longlong)puVar15 + 0xbc);
  *(undefined4 *)(puVar12 + 0x16) = *(undefined4 *)(puVar15 + 0x16);
  *(undefined4 *)((longlong)puVar12 + 0xb4) = uVar25;
  *(undefined4 *)(puVar12 + 0x17) = uVar2;
  *(undefined4 *)((longlong)puVar12 + 0xbc) = uVar3;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_518);
  return;
}

