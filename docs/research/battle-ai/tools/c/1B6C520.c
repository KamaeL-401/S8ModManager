
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6c520(longlong param_1)

{
  byte bVar1;
  int iVar2;
  code *pcVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  char cVar17;
  ushort uVar18;
  uint uVar19;
  longlong lVar20;
  ulonglong uVar21;
  undefined8 uVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  longlong lVar25;
  uint uVar26;
  undefined8 uVar27;
  undefined8 *puVar28;
  longlong *plVar29;
  ulonglong uVar30;
  undefined1 *puVar31;
  undefined4 uVar32;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uVar14 = _DAT_142e9c960;
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar29 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_278 = 100000;
  uStack_40 = 0;
  uStack_3c = 0;
  uVar18 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  uVar30 = 4;
  uVar19 = 0;
  if (((((ushort)(uVar18 - 1) < 0x1450) &&
       (plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar18 * 8),
       plVar24 != (longlong *)0x0)) &&
      (cVar17 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar17 != '\0')) &&
     (((longlong *)plVar24[0x1e] != (longlong *)0x0 &&
      (cVar17 = (**(code **)(*(longlong *)plVar24[0x1e] + 0x48))(), cVar17 != '\0')))) {
    iVar2 = *(int *)(param_1 + 0xc);
    uVar26 = (uint)*(byte *)(plVar24[0x1e] + 8);
    if (*(byte *)(plVar24[0x1e] + 8) == 0x14) {
      uVar26 = 0xffffffff;
    }
    uVar4 = *(uint *)(param_1 + 0x10);
    if (*(uint *)(param_1 + 0x10) == 0x14) {
      uVar4 = 0xffffffff;
    }
    if (iVar2 == 4) {
      uVar19 = (uint)((int)uVar26 < (int)uVar4);
    }
    else if (iVar2 == 3) {
      uVar19 = (uint)((int)uVar26 <= (int)uVar4);
    }
    else if (iVar2 == 2) {
      uVar19 = (uint)(uVar26 == uVar4);
    }
    else if (iVar2 == 1) {
      uVar19 = (uint)((int)uVar4 <= (int)uVar26);
    }
    else if (iVar2 == 0) {
      uVar19 = (uint)((int)uVar4 < (int)uVar26);
    }
  }
  uStack_44 = uVar19;
  FUN_141720240(&DAT_142c64650);
  uVar18 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar24 = plVar29;
  if ((ushort)(uVar18 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar18 * 8);
  }
  bVar1 = *(byte *)(param_1 + 0x10);
  if ((byte)(bVar1 - 1) < 0x16) {
    if (0x16 < (ulonglong)bVar1) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar29 = *(longlong **)(_DAT_142e98bc8 + 0x546d60 + (ulonglong)bVar1 * 8);
  }
  if ((plVar24 == (longlong *)0x0) || (cVar17 = (**(code **)(*plVar24 + 0x48))(), cVar17 == '\0')) {
    lVar20 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar20 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else {
    lVar20 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar31 = (undefined1 *)0x142c65d98;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c65d98,0x1fe,lVar20);
  }
  lVar20 = _DAT_142c0a268;
  if (((((plVar29 != (longlong *)0x0) &&
        (cVar17 = (**(code **)(*plVar29 + 0x48))(plVar29), lVar20 = _DAT_142c0a268, cVar17 != '\0'))
       && (uVar18 = *(short *)((longlong)plVar29 + 10) + 0x3b55, uVar18 < 0x5824)) &&
      ((*(char *)(_DAT_142c64390 + 0xc) == '\x01' && (_DAT_142c64390 != 0)))) &&
     (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
    lVar20 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar18 +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
  }
  puVar31 = (undefined1 *)0x142c65f98;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c65f98,0x1fe,lVar20);
  }
  auStack_38[0] = 0x30d5a;
  auStack_38[1] = 0x30d59;
  uVar21 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar21 = uVar30;
  }
  auStack_38[2] = 0x30d58;
  auStack_38[3] = 0x30d57;
  auStack_38[4] = 0x30d56;
  lVar20 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar21]);
  puVar31 = (undefined1 *)0x142c66198;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c66198,0x1fe,lVar20);
  }
  cVar17 = FUN_141b4be90();
  if (cVar17 == '\0') {
    uVar27 = 0x30e86;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar27 = 0x30e88;
  }
  else {
    uVar27 = 0x30e87;
  }
  uVar27 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar27);
  uVar22 = FUN_140014c70();
  FUN_140014c50(uVar22,auStack_274,0x2000,uVar27);
  puVar15 = auStack_4b8;
  puVar16 = (undefined8 *)&uStack_278;
  do {
    puVar28 = puVar16;
    puVar23 = puVar15;
    uVar27 = puVar28[1];
    uVar22 = puVar28[2];
    uVar12 = puVar28[3];
    *puVar23 = *puVar28;
    puVar23[1] = uVar27;
    uVar27 = puVar28[4];
    uVar13 = puVar28[5];
    puVar23[2] = uVar22;
    puVar23[3] = uVar12;
    uVar22 = puVar28[6];
    uVar12 = puVar28[7];
    puVar23[4] = uVar27;
    puVar23[5] = uVar13;
    uVar27 = puVar28[8];
    uVar13 = puVar28[9];
    puVar23[6] = uVar22;
    puVar23[7] = uVar12;
    uVar22 = puVar28[10];
    uVar12 = puVar28[0xb];
    puVar23[8] = uVar27;
    puVar23[9] = uVar13;
    uVar27 = puVar28[0xc];
    uVar13 = puVar28[0xd];
    puVar23[10] = uVar22;
    puVar23[0xb] = uVar12;
    uVar22 = puVar28[0xe];
    uVar12 = puVar28[0xf];
    puVar23[0xc] = uVar27;
    puVar23[0xd] = uVar13;
    puVar23[0xe] = uVar22;
    puVar23[0xf] = uVar12;
    uVar30 = uVar30 - 1;
    puVar15 = puVar23 + 0x10;
    puVar16 = puVar28 + 0x10;
  } while (uVar30 != 0);
  uVar27 = puVar28[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar22 = puVar28[0x12];
  uVar12 = puVar28[0x13];
  puVar23[0x10] = puVar28[0x10];
  puVar23[0x11] = uVar27;
  uVar32 = *(undefined4 *)(puVar28 + 0x14);
  uVar5 = *(undefined4 *)((longlong)puVar28 + 0xa4);
  uVar6 = *(undefined4 *)(puVar28 + 0x15);
  uVar7 = *(undefined4 *)((longlong)puVar28 + 0xac);
  puVar23[0x12] = uVar22;
  puVar23[0x13] = uVar12;
  uVar8 = *(undefined4 *)(puVar28 + 0x16);
  uVar9 = *(undefined4 *)((longlong)puVar28 + 0xb4);
  uVar10 = *(undefined4 *)(puVar28 + 0x17);
  uVar11 = *(undefined4 *)((longlong)puVar28 + 0xbc);
  *(undefined4 *)(puVar23 + 0x14) = uVar32;
  *(undefined4 *)((longlong)puVar23 + 0xa4) = uVar5;
  *(undefined4 *)(puVar23 + 0x15) = uVar6;
  *(undefined4 *)((longlong)puVar23 + 0xac) = uVar7;
  *(undefined4 *)(puVar23 + 0x16) = uVar8;
  *(undefined4 *)((longlong)puVar23 + 0xb4) = uVar9;
  *(undefined4 *)(puVar23 + 0x17) = uVar10;
  *(undefined4 *)((longlong)puVar23 + 0xbc) = uVar11;
  FUN_141b46c80(uVar14,auStack_4b8,iVar2 != 0);
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

