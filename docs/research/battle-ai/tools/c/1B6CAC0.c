
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6cac0(longlong param_1)

{
  int iVar1;
  code *pcVar2;
  byte bVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  char cVar16;
  ushort uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  undefined8 uVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  undefined1 *puVar25;
  undefined4 uVar26;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  undefined4 uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uVar13 = _DAT_142e9c960;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  plVar24 = (longlong *)0x0;
  auStack_254[0] = 0;
  uStack_258 = 100000;
  uStack_20 = 0;
  uStack_1c = 0;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  uStack_24 = FUN_141b458b0(*(undefined4 *)(param_1 + 0xc),plVar24);
  FUN_141720240(&DAT_142c64650);
  if ((plVar24 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar24 + 0x48))(plVar24), cVar16 == '\0')) {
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
  puVar25 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar18);
  }
  lVar18 = _DAT_142c0a268;
  if (*(int *)(param_1 + 0xc) == 0xf) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x585600);
  }
  else {
    bVar3 = (byte)*(int *)(param_1 + 0xc);
    if (0xd < (byte)(bVar3 - 1)) goto LAB_141b6cc84;
    if (0x14 < (ulonglong)bVar3) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x5855e0 + (ulonglong)bVar3 * 8);
  }
  if ((((plVar24 != (longlong *)0x0) &&
       (cVar16 = (**(code **)(*plVar24 + 0x48))(plVar24), lVar18 = _DAT_142c0a268, cVar16 != '\0'))
      && (uVar17 = *(short *)((longlong)plVar24 + 10) + 0x4bc7, uVar17 < 0x5824)) &&
     (((*(char *)(_DAT_142c64390 + 0xc) == '\x01' && (_DAT_142c64390 != 0)) &&
      (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
    lVar18 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar17 +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
  }
LAB_141b6cc84:
  puVar25 = (undefined1 *)0x142c65f98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar18);
  }
  uVar22 = 0x30d6d;
  if (*(int *)(param_1 + 4) != 0) {
    uVar22 = 0x30d6e;
  }
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar25 = (undefined1 *)0x142c66198;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c66198,0x1fe,lVar18);
  }
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dc7);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_254,0x2000,uVar22);
  lVar18 = 4;
  puVar14 = auStack_498;
  puVar15 = (undefined8 *)&uStack_258;
  do {
    puVar23 = puVar15;
    puVar20 = puVar14;
    uVar22 = puVar23[1];
    uVar19 = puVar23[2];
    uVar11 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar22;
    uVar22 = puVar23[4];
    uVar12 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar11;
    uVar19 = puVar23[6];
    uVar11 = puVar23[7];
    puVar20[4] = uVar22;
    puVar20[5] = uVar12;
    uVar22 = puVar23[8];
    uVar12 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar11;
    uVar19 = puVar23[10];
    uVar11 = puVar23[0xb];
    puVar20[8] = uVar22;
    puVar20[9] = uVar12;
    uVar22 = puVar23[0xc];
    uVar12 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar11;
    uVar19 = puVar23[0xe];
    uVar11 = puVar23[0xf];
    puVar20[0xc] = uVar22;
    puVar20[0xd] = uVar12;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar11;
    lVar18 = lVar18 + -1;
    puVar14 = puVar20 + 0x10;
    puVar15 = puVar23 + 0x10;
  } while (lVar18 != 0);
  uVar22 = puVar23[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar11 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar22;
  uVar26 = *(undefined4 *)(puVar23 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar5 = *(undefined4 *)(puVar23 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar23 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar9 = *(undefined4 *)(puVar23 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar26;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar4;
  *(undefined4 *)(puVar20 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar6;
  *(undefined4 *)(puVar20 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar8;
  *(undefined4 *)(puVar20 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar10;
  FUN_141b46c80(uVar13,auStack_498,iVar1 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

