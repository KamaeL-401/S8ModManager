
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b54a60(longlong param_1)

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
  undefined1 uVar14;
  ushort uVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  longlong *plVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  undefined4 uVar25;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  undefined4 uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  plVar22 = (longlong *)0x0;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8);
    plVar22 = (longlong *)0x0;
    if ((plVar23 != (longlong *)0x0) &&
       (cVar13 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar13 != '\0')) {
      plVar22 = (longlong *)plVar23[4];
    }
  }
  else {
    plVar23 = (longlong *)0x0;
  }
  if ((plVar22 == (longlong *)0x0) ||
     (cVar13 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar13 == '\0')) {
    uVar14 = 0;
  }
  else {
    uVar14 = (undefined1)plVar22[1];
  }
  uStack_24 = FUN_140662a50(param_1,uVar14);
  FUN_141720240(&DAT_142c64650);
  if ((plVar23 == (longlong *)0x0) ||
     (cVar13 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar13 == '\0')) {
    lVar16 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xe7 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar16);
  }
  if ((_DAT_142e99c98 == 0) || (cVar13 = *(char *)(_DAT_142e99c98 + 0x188), cVar13 == -1)) {
    cVar13 = FUN_1416ac280();
  }
  if (cVar13 == '\x01') {
    uVar21 = 0x30d69;
    if (*(int *)(param_1 + 4) != 0) {
      uVar21 = 0x30d6a;
    }
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar13 = *(char *)(_DAT_142e99c98 + 0x188), cVar13 == -1)) {
      cVar13 = FUN_1416ac280();
    }
    if (cVar13 != '\x02') {
      if ((_DAT_142e99c98 == 0) || (cVar13 = *(char *)(_DAT_142e99c98 + 0x188), cVar13 == -1)) {
        cVar13 = FUN_1416ac280();
      }
      if (cVar13 != '\x03') {
        uVar21 = 0x30d67;
        if (*(int *)(param_1 + 4) != 0) {
          uVar21 = 0x30d68;
        }
        uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
        FUN_14171fea0(&DAT_142c64650,uVar21,1);
        goto LAB_141b54cd1;
      }
    }
    uVar21 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar21 = 0x30d6e;
    }
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar16);
  }
LAB_141b54cd1:
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30da0);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_254,0x2000,uVar21);
  lVar16 = 4;
  puVar11 = auStack_498;
  puVar12 = (undefined8 *)&uStack_258;
  do {
    puVar20 = puVar12;
    puVar18 = puVar11;
    uVar21 = puVar20[1];
    uVar17 = puVar20[2];
    uVar9 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar21;
    uVar21 = puVar20[4];
    uVar10 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar9;
    uVar17 = puVar20[6];
    uVar9 = puVar20[7];
    puVar18[4] = uVar21;
    puVar18[5] = uVar10;
    uVar21 = puVar20[8];
    uVar10 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar9;
    uVar17 = puVar20[10];
    uVar9 = puVar20[0xb];
    puVar18[8] = uVar21;
    puVar18[9] = uVar10;
    uVar21 = puVar20[0xc];
    uVar10 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar9;
    uVar17 = puVar20[0xe];
    uVar9 = puVar20[0xf];
    puVar18[0xc] = uVar21;
    puVar18[0xd] = uVar10;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar9;
    lVar16 = lVar16 + -1;
    puVar11 = puVar18 + 0x10;
    puVar12 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar21 = puVar20[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar9 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar21;
  uVar25 = *(undefined4 *)(puVar20 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar3 = *(undefined4 *)(puVar20 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar20 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar7 = *(undefined4 *)(puVar20 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar25;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar2;
  *(undefined4 *)(puVar18 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar4;
  *(undefined4 *)(puVar18 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar6;
  *(undefined4 *)(puVar18 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

