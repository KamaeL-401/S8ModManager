
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b61220(longlong param_1)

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
  ushort uVar14;
  longlong lVar15;
  undefined8 uVar16;
  longlong lVar17;
  undefined8 *puVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  undefined1 *puVar22;
  undefined4 uVar23;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  iVar1 = *(int *)(param_1 + 4);
  plVar21 = (longlong *)0x0;
  auStack_264[0] = 0;
  uStack_268 = 100000;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar14 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar14 - 1) < 0x1450) {
    plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar14 * 8);
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar21 == (longlong *)0x0) ||
     (cVar13 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar13 == '\0')) {
    lVar15 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar15 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar15 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c65d98,0x1fe,lVar15);
  }
  uVar19 = 0x30d6e;
  if (iVar1 == 0) {
    uVar19 = 0x30d6d;
  }
  lVar15 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar19);
  puVar22 = (undefined1 *)0x142c65f98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c65f98,0x1fe,lVar15);
  }
  uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dc5);
  uVar16 = FUN_140014c70();
  FUN_140014c50(uVar16,auStack_264,0x2000,uVar19);
  plVar21 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar21 != (longlong *)0x0) &&
     (cVar13 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar13 != '\0')) {
    uStack_34 = (uint)(*(ushort *)(plVar21 + 1) == uVar14);
  }
  lVar15 = 4;
  puVar11 = auStack_4a8;
  puVar12 = (undefined8 *)&uStack_268;
  do {
    puVar20 = puVar12;
    puVar18 = puVar11;
    uVar19 = puVar20[1];
    uVar16 = puVar20[2];
    uVar9 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar19;
    uVar19 = puVar20[4];
    uVar10 = puVar20[5];
    puVar18[2] = uVar16;
    puVar18[3] = uVar9;
    uVar16 = puVar20[6];
    uVar9 = puVar20[7];
    puVar18[4] = uVar19;
    puVar18[5] = uVar10;
    uVar19 = puVar20[8];
    uVar10 = puVar20[9];
    puVar18[6] = uVar16;
    puVar18[7] = uVar9;
    uVar16 = puVar20[10];
    uVar9 = puVar20[0xb];
    puVar18[8] = uVar19;
    puVar18[9] = uVar10;
    uVar19 = puVar20[0xc];
    uVar10 = puVar20[0xd];
    puVar18[10] = uVar16;
    puVar18[0xb] = uVar9;
    uVar16 = puVar20[0xe];
    uVar9 = puVar20[0xf];
    puVar18[0xc] = uVar19;
    puVar18[0xd] = uVar10;
    puVar18[0xe] = uVar16;
    puVar18[0xf] = uVar9;
    lVar15 = lVar15 + -1;
    puVar11 = puVar18 + 0x10;
    puVar12 = puVar20 + 0x10;
  } while (lVar15 != 0);
  uVar19 = puVar20[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar16 = puVar20[0x12];
  uVar9 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar19;
  uVar23 = *(undefined4 *)(puVar20 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar3 = *(undefined4 *)(puVar20 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar16;
  puVar18[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar20 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar7 = *(undefined4 *)(puVar20 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar23;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar2;
  *(undefined4 *)(puVar18 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar4;
  *(undefined4 *)(puVar18 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar6;
  *(undefined4 *)(puVar18 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

