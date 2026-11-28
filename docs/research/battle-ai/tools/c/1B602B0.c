
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b602b0(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  byte bVar16;
  char cVar17;
  longlong lVar18;
  longlong lVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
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
  plVar25 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  bVar16 = FUN_141b4bef0(*(undefined4 *)(param_1 + 8));
  lVar18 = _DAT_142e98bc8;
  plVar27 = plVar25;
  if ((byte)(bVar16 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar16) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar27 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar16 * 8);
  }
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar2 != (longlong *)0x0) &&
     (cVar17 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar17 != '\0')) {
    plVar25 = (longlong *)plVar2[4];
  }
  plVar3 = *(longlong **)(lVar18 + 0xf0);
  if ((plVar3 != (longlong *)0x0) && (cVar17 = (**(code **)(*plVar3 + 0x48))(), cVar17 != '\0')) {
    plVar25 = *(longlong **)(lVar18 + 0xf0);
  }
  if ((plVar2 != (longlong *)0x0) &&
     (cVar17 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar17 != '\0')) {
    uStack_34 = (uint)(plVar27 == plVar25);
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar2 == (longlong *)0x0) ||
     (cVar17 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar17 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar18 = FUN_141b44e40(0x235b);
  }
  lVar19 = _DAT_142c0a268;
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar18);
    lVar19 = _DAT_142c0a268;
  }
  if ((plVar27 == (longlong *)0x0) ||
     (cVar17 = (**(code **)(*plVar27 + 0x48))(plVar27), lVar19 = _DAT_142c0a268, cVar17 == '\0')) {
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar19 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar19 = FUN_141b44ad0(plVar27);
  }
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar19);
  }
  if ((_DAT_142e99c98 == 0) || (cVar17 = *(char *)(_DAT_142e99c98 + 0x188), cVar17 == -1)) {
    cVar17 = FUN_1416ac280();
  }
  if (cVar17 != '\x02') {
    if ((_DAT_142e99c98 == 0) || (cVar17 = *(char *)(_DAT_142e99c98 + 0x188), cVar17 == -1)) {
      cVar17 = FUN_1416ac280();
    }
    if (cVar17 != '\x03') {
      uVar24 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar24 = 0x30d68;
      }
      goto LAB_141b60560;
    }
  }
  uVar24 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar24 = 0x30d6e;
  }
LAB_141b60560:
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  puVar26 = (undefined1 *)0x142c66198;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar18);
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30db0);
  uVar20 = FUN_140014c70();
  FUN_140014c50(uVar20,auStack_264,0x2000,uVar24);
  lVar18 = 4;
  puVar14 = auStack_4a8;
  puVar15 = (undefined8 *)&uStack_268;
  do {
    puVar23 = puVar15;
    puVar21 = puVar14;
    uVar24 = puVar23[1];
    uVar20 = puVar23[2];
    uVar12 = puVar23[3];
    *puVar21 = *puVar23;
    puVar21[1] = uVar24;
    uVar24 = puVar23[4];
    uVar13 = puVar23[5];
    puVar21[2] = uVar20;
    puVar21[3] = uVar12;
    uVar20 = puVar23[6];
    uVar12 = puVar23[7];
    puVar21[4] = uVar24;
    puVar21[5] = uVar13;
    uVar24 = puVar23[8];
    uVar13 = puVar23[9];
    puVar21[6] = uVar20;
    puVar21[7] = uVar12;
    uVar20 = puVar23[10];
    uVar12 = puVar23[0xb];
    puVar21[8] = uVar24;
    puVar21[9] = uVar13;
    uVar24 = puVar23[0xc];
    uVar13 = puVar23[0xd];
    puVar21[10] = uVar20;
    puVar21[0xb] = uVar12;
    uVar20 = puVar23[0xe];
    uVar12 = puVar23[0xf];
    puVar21[0xc] = uVar24;
    puVar21[0xd] = uVar13;
    puVar21[0xe] = uVar20;
    puVar21[0xf] = uVar12;
    lVar18 = lVar18 + -1;
    puVar14 = puVar21 + 0x10;
    puVar15 = puVar23 + 0x10;
  } while (lVar18 != 0);
  uVar24 = puVar23[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar20 = puVar23[0x12];
  uVar12 = puVar23[0x13];
  puVar21[0x10] = puVar23[0x10];
  puVar21[0x11] = uVar24;
  uVar28 = *(undefined4 *)(puVar23 + 0x14);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar6 = *(undefined4 *)(puVar23 + 0x15);
  uVar7 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar21[0x12] = uVar20;
  puVar21[0x13] = uVar12;
  uVar8 = *(undefined4 *)(puVar23 + 0x16);
  uVar9 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar10 = *(undefined4 *)(puVar23 + 0x17);
  uVar11 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar21 + 0x14) = uVar28;
  *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar5;
  *(undefined4 *)(puVar21 + 0x15) = uVar6;
  *(undefined4 *)((longlong)puVar21 + 0xac) = uVar7;
  *(undefined4 *)(puVar21 + 0x16) = uVar8;
  *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar9;
  *(undefined4 *)(puVar21 + 0x17) = uVar10;
  *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar11;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

