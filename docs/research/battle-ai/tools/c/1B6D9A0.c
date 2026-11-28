
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6d9a0(longlong param_1)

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
  bool bVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  char cVar14;
  ushort uVar15;
  ushort uVar16;
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined8 uVar22;
  longlong *plVar23;
  longlong *plVar24;
  longlong *plVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar24 = (longlong *)0x0;
  plVar23 = (longlong *)0x0;
  auStack_264[0] = 0;
  uStack_268 = 100000;
  uStack_30 = 0;
  bVar11 = false;
  uStack_2c = 0;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar25 = plVar24;
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
  }
  plVar26 = plVar24;
  if ((ushort)(uVar16 - 1) < 0x1450) {
    plVar26 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
  }
  if ((((plVar25 == (longlong *)0x0) ||
       (cVar14 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar14 == '\0')) ||
      (plVar26 == (longlong *)0x0)) ||
     (((cVar14 = (**(code **)(*plVar26 + 0x48))(plVar26), plVar24 = plVar23, cVar14 == '\0' ||
       ((longlong *)plVar26[3] == (longlong *)0x0)) ||
      ((cVar14 = (**(code **)(*(longlong *)plVar26[3] + 0x48))(), cVar14 == '\0' ||
       ((cVar14 = FUN_1400b5a50(plVar25), cVar14 != '\0' ||
        (cVar14 = FUN_1400b5a50(plVar26), cVar14 != '\0')))))))) {
LAB_141b6db03:
    uStack_34 = SUB84(plVar24,0);
  }
  else {
    plVar24 = *(longlong **)(plVar26[3] + 0xc0);
    cVar14 = FUN_14009f150(plVar25);
    if ((cVar14 == '\0') || (plVar25 != plVar24)) {
      uStack_34 = 0;
    }
    else {
      bVar11 = true;
      uStack_34 = 1;
    }
    if ((((*(char *)(param_1 + 0x10) != '\0') && (!bVar11)) && (plVar24 != (longlong *)0x0)) &&
       (cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar14 != '\0')) {
      plVar24 = (longlong *)(ulonglong)(plVar25[8] == plVar24[8]);
      goto LAB_141b6db03;
    }
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar26 == (longlong *)0x0) ||
     (cVar14 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar14 == '\0')) {
    lVar17 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar17 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar17);
  }
  if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
    cVar14 = FUN_1416ac280();
  }
  if (cVar14 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
      cVar14 = FUN_1416ac280();
    }
    if (cVar14 != '\x03') {
      uVar22 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar22 = 0x30d68;
      }
      goto LAB_141b6dc2f;
    }
  }
  uVar22 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar22 = 0x30d6e;
  }
LAB_141b6dc2f:
  lVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar27 = (undefined1 *)0x142c66198;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar17);
  }
  if (*(char *)(param_1 + 0x10) == '\0') {
    lVar17 = FUN_141b44550(plVar25);
  }
  else if ((plVar25 == (longlong *)0x0) ||
          (cVar14 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar14 == '\0')) {
    lVar17 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x138 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar17 = FUN_141b44e40(*(undefined4 *)(param_1 + 0xc));
  }
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar17);
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dcc);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_264,0x2000,uVar22);
  lVar17 = 4;
  puVar12 = auStack_4a8;
  puVar13 = (undefined8 *)&uStack_268;
  do {
    puVar21 = puVar13;
    puVar19 = puVar12;
    uVar22 = puVar21[1];
    uVar18 = puVar21[2];
    uVar9 = puVar21[3];
    *puVar19 = *puVar21;
    puVar19[1] = uVar22;
    uVar22 = puVar21[4];
    uVar10 = puVar21[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar9;
    uVar18 = puVar21[6];
    uVar9 = puVar21[7];
    puVar19[4] = uVar22;
    puVar19[5] = uVar10;
    uVar22 = puVar21[8];
    uVar10 = puVar21[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar9;
    uVar18 = puVar21[10];
    uVar9 = puVar21[0xb];
    puVar19[8] = uVar22;
    puVar19[9] = uVar10;
    uVar22 = puVar21[0xc];
    uVar10 = puVar21[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar9;
    uVar18 = puVar21[0xe];
    uVar9 = puVar21[0xf];
    puVar19[0xc] = uVar22;
    puVar19[0xd] = uVar10;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar9;
    lVar17 = lVar17 + -1;
    puVar12 = puVar19 + 0x10;
    puVar13 = puVar21 + 0x10;
  } while (lVar17 != 0);
  uVar22 = puVar21[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar18 = puVar21[0x12];
  uVar9 = puVar21[0x13];
  puVar19[0x10] = puVar21[0x10];
  puVar19[0x11] = uVar22;
  uVar28 = *(undefined4 *)(puVar21 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar3 = *(undefined4 *)(puVar21 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar21 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar7 = *(undefined4 *)(puVar21 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar2;
  *(undefined4 *)(puVar19 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar4;
  *(undefined4 *)(puVar19 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar6;
  *(undefined4 *)(puVar19 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

