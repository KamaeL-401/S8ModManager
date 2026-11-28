
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6a570(longlong param_1)

{
  byte bVar1;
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
  undefined8 uVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  longlong lVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  undefined4 uVar28;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar24 = (longlong *)0x0;
  plVar26 = plVar24;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar26 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  uVar12 = _DAT_142e9c960;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  bVar1 = *(byte *)(param_1 + 0x10);
  uStack_278 = 100000;
  auStack_274[0] = 0;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  bVar15 = FUN_1417b6aa0(plVar26,plVar24,0);
  if ((((((plVar26 != (longlong *)0x0) &&
         (cVar16 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar16 != '\0')) &&
        (plVar24 != (longlong *)0x0)) &&
       (cVar16 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar16 != '\0')) &&
      ((((longlong *)plVar26[2] == (longlong *)0x0 ||
        (cVar16 = (**(code **)(*(longlong *)plVar26[2] + 0x48))(), cVar16 == '\0')) ||
       (*(char *)(plVar26[2] + 8) != '\r')))) &&
     ((((longlong *)plVar24[2] == (longlong *)0x0 ||
       (cVar16 = (**(code **)(*(longlong *)plVar24[2] + 0x48))(), cVar16 == '\0')) ||
      (*(char *)(plVar24[2] + 8) != '\r')))) {
    uStack_44 = (uint)(bVar15 == bVar1);
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar26 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar16 == '\0')) {
    lVar18 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar18 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  lVar25 = _DAT_142c0a268;
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar18);
    lVar25 = _DAT_142c0a268;
  }
  if ((plVar24 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar24 + 0x48))(plVar24), lVar25 = _DAT_142c0a268, cVar16 == '\0')) {
    lVar18 = lVar25;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar18 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar18 = FUN_141b44e40(*(undefined4 *)(param_1 + 0xc));
    lVar25 = _DAT_142c0a268;
  }
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar18);
    lVar25 = _DAT_142c0a268;
  }
  if (((byte)(bVar1 - 1) < 7) && (1 < (byte)(bVar1 - 6))) {
    if (((*(char *)(_DAT_142c64390 + 0xc) != '\x01') || (_DAT_142c64390 == 0)) ||
       (*(char *)(_DAT_142c64390 + 0x14) != '\0')) goto LAB_141b6a864;
    lVar18 = ((ulonglong)bVar1 + 0x4c7c) * (ulonglong)*(ushort *)(_DAT_142c64390 + 10);
  }
  else {
    if ((*(char *)(_DAT_142c64390 + 0xc) != '\x01') ||
       ((_DAT_142c64390 == 0 || (*(char *)(_DAT_142c64390 + 0x14) != '\0')))) goto LAB_141b6a864;
    lVar18 = (ulonglong)*(ushort *)(_DAT_142c64390 + 10) * 0x4c7c;
  }
  lVar25 = (ulonglong)
           *(uint *)(lVar18 + _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10)) +
           _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10);
LAB_141b6a864:
  puVar27 = (undefined1 *)0x142c66198;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar25 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66198,0x1fe,lVar25);
  }
  uVar22 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar22 = 0x30d6e;
  }
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar27 = (undefined1 *)0x142c66398;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c66398,0x1fe,lVar18);
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e2a);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_274,0x2000,uVar22);
  lVar18 = 4;
  puVar13 = auStack_4b8;
  puVar14 = (undefined8 *)&uStack_278;
  do {
    puVar23 = puVar14;
    puVar20 = puVar13;
    uVar22 = puVar23[1];
    uVar19 = puVar23[2];
    uVar10 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar22;
    uVar22 = puVar23[4];
    uVar11 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar10;
    uVar19 = puVar23[6];
    uVar10 = puVar23[7];
    puVar20[4] = uVar22;
    puVar20[5] = uVar11;
    uVar22 = puVar23[8];
    uVar11 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar10;
    uVar19 = puVar23[10];
    uVar10 = puVar23[0xb];
    puVar20[8] = uVar22;
    puVar20[9] = uVar11;
    uVar22 = puVar23[0xc];
    uVar11 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar10;
    uVar19 = puVar23[0xe];
    uVar10 = puVar23[0xf];
    puVar20[0xc] = uVar22;
    puVar20[0xd] = uVar11;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar10;
    lVar18 = lVar18 + -1;
    puVar13 = puVar20 + 0x10;
    puVar14 = puVar23 + 0x10;
  } while (lVar18 != 0);
  uVar22 = puVar23[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar10 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar22;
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
  FUN_141b46c80(uVar12,auStack_4b8,iVar2 != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_4e8);
  return;
}

