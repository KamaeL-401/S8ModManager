
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b63eb0(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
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
  byte bVar15;
  char cVar16;
  ushort uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  longlong *plVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  longlong *plVar27;
  undefined4 uVar28;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  bVar15 = FUN_141b4bef0(*(undefined4 *)(param_1 + 8));
  plVar24 = (longlong *)0x0;
  plVar25 = plVar24;
  if ((byte)(bVar15 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar15) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar25 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar15 * 8);
  }
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  plVar27 = plVar24;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar27 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  if ((((plVar25 != (longlong *)0x0) &&
       (cVar16 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar16 != '\0')) &&
      ((longlong *)plVar25[0x12] != (longlong *)0x0)) &&
     (cVar16 = (**(code **)(*(longlong *)plVar25[0x12] + 0x48))(), cVar16 != '\0')) {
    plVar24 = *(longlong **)(plVar25[0x12] + 0x10);
  }
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  if ((plVar24 != (longlong *)0x0) &&
     (cVar16 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar16 != '\0')) {
    plVar2 = (longlong *)plVar24[0x18];
    uStack_34 = (uint)(plVar2 == plVar27);
    if (((*(int *)(param_1 + 0x10) != 0) && ((plVar2 != plVar27 && (plVar2 != (longlong *)0x0)))) &&
       (cVar16 = (**(code **)(*plVar2 + 0x48))(), cVar16 != '\0')) {
      uStack_34 = (uint)(*(longlong *)(plVar24[0x18] + 0x40) == plVar27[8]);
    }
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar25 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar16 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar18 = FUN_141b44ad0(plVar25);
  }
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar18);
  }
  if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
    cVar16 = FUN_1416ac280();
  }
  if (cVar16 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
      cVar16 = FUN_1416ac280();
    }
    if (cVar16 != '\x03') {
      uVar23 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar23 = 0x30d68;
      }
      goto LAB_141b64121;
    }
  }
  uVar23 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar23 = 0x30d6e;
  }
LAB_141b64121:
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  puVar26 = (undefined1 *)0x142c66198;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar18);
  }
  if (*(int *)(param_1 + 0x10) == 0) {
    lVar18 = FUN_141b44550(plVar27);
    puVar26 = (undefined1 *)0x142c65f98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar18);
    }
    uVar23 = 0x30dd4;
  }
  else {
    if ((plVar27 == (longlong *)0x0) ||
       (cVar16 = (**(code **)(*plVar27 + 0x48))(plVar27), cVar16 == '\0')) {
      lVar18 = _DAT_142c0a268;
      if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
         ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
        lVar18 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x138 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else {
      lVar18 = FUN_141b44e40(*(undefined4 *)(param_1 + 0xc));
    }
    puVar26 = (undefined1 *)0x142c65f98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar18);
    }
    uVar23 = 0x30dd5;
  }
  uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_264,0x2000,uVar23);
  lVar18 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar22 = puVar14;
    puVar20 = puVar13;
    uVar23 = puVar22[1];
    uVar19 = puVar22[2];
    uVar11 = puVar22[3];
    *puVar20 = *puVar22;
    puVar20[1] = uVar23;
    uVar23 = puVar22[4];
    uVar12 = puVar22[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar11;
    uVar19 = puVar22[6];
    uVar11 = puVar22[7];
    puVar20[4] = uVar23;
    puVar20[5] = uVar12;
    uVar23 = puVar22[8];
    uVar12 = puVar22[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar11;
    uVar19 = puVar22[10];
    uVar11 = puVar22[0xb];
    puVar20[8] = uVar23;
    puVar20[9] = uVar12;
    uVar23 = puVar22[0xc];
    uVar12 = puVar22[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar11;
    uVar19 = puVar22[0xe];
    uVar11 = puVar22[0xf];
    puVar20[0xc] = uVar23;
    puVar20[0xd] = uVar12;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar11;
    lVar18 = lVar18 + -1;
    puVar13 = puVar20 + 0x10;
    puVar14 = puVar22 + 0x10;
  } while (lVar18 != 0);
  uVar23 = puVar22[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar22[0x12];
  uVar11 = puVar22[0x13];
  puVar20[0x10] = puVar22[0x10];
  puVar20[0x11] = uVar23;
  uVar28 = *(undefined4 *)(puVar22 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar22 + 0xa4);
  uVar5 = *(undefined4 *)(puVar22 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar22 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar22 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar22 + 0xb4);
  uVar9 = *(undefined4 *)(puVar22 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar22 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar4;
  *(undefined4 *)(puVar20 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar6;
  *(undefined4 *)(puVar20 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar8;
  *(undefined4 *)(puVar20 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

