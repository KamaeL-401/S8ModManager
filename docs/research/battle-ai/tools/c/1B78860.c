
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b78860(longlong param_1)

{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  byte bVar7;
  char cVar8;
  ushort uVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  longlong lVar13;
  ulonglong uVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  longlong lVar17;
  longlong lVar18;
  undefined8 *puVar19;
  longlong *plVar20;
  longlong *plVar21;
  undefined1 *puVar22;
  longlong *plVar23;
  longlong *plVar24;
  undefined4 uVar25;
  undefined1 auStack_538 [40];
  undefined8 uStack_510;
  undefined1 auStack_508 [64];
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_510 = 0xfffffffffffffffe;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_538;
  uStack_288 = 100000;
  plVar21 = (longlong *)0x0;
  auStack_284[0] = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  uVar9 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar23 = plVar21;
  if ((ushort)(uVar9 - 1) < 0x1450) {
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar9 * 8);
  }
  bVar7 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  plVar20 = plVar21;
  if ((byte)(bVar7 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar7) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar7 * 8);
  }
  uVar9 = FUN_141b45c10(*(undefined4 *)(param_1 + 0x10),0);
  plVar24 = plVar21;
  if ((ushort)(uVar9 - 1) < 0x1450) {
    plVar24 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar9 * 8);
  }
  bVar7 = FUN_141b45980(*(undefined4 *)(param_1 + 0x10));
  if ((byte)(bVar7 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar7) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    plVar21 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar7 * 8);
  }
  if ((((plVar20 != (longlong *)0x0) &&
       (cVar8 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar8 != '\0')) &&
      (plVar21 != (longlong *)0x0)) &&
     (cVar8 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar8 != '\0')) {
    uVar12 = FUN_14170f940(plVar20,auStack_508);
    iVar10 = FUN_140123910(uVar12);
    uVar12 = FUN_14170f940(plVar21,auStack_508);
    iVar11 = FUN_140123910(uVar12);
    iVar1 = *(int *)(param_1 + 0xc);
    if (iVar1 == 0) {
      uStack_54 = (uint)(iVar10 < iVar11);
    }
    else if (iVar1 == 1) {
      uStack_54 = (uint)(iVar10 <= iVar11);
    }
    else if (iVar1 == 2) {
      uStack_54 = (uint)(iVar10 == iVar11);
    }
    else if (iVar1 == 3) {
      uStack_54 = (uint)(iVar11 <= iVar10);
    }
    else if (iVar1 == 4) {
      uStack_54 = (uint)(iVar11 < iVar10);
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar13 = FUN_141b44550(plVar23);
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar13 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar13);
  }
  lVar13 = FUN_141b44550(plVar24);
  puVar22 = (undefined1 *)0x142c65f98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar13 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar13);
  }
  auStack_48[0] = 0x30d46;
  auStack_48[1] = 0x30d45;
  auStack_48[2] = 0x30d44;
  auStack_48[3] = 0x30d43;
  auStack_48[4] = 0x30d42;
  lVar13 = 4;
  uVar14 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar14 = 4;
  }
  lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar14]);
  puVar22 = (undefined1 *)0x142c66198;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar25 = FUN_140014c70();
    FUN_140014510(uVar25,0x142c66198,0x1fe,lVar17);
  }
  cVar8 = FUN_141b4be90();
  if ((cVar8 == '\0') || (*(int *)(param_1 + 0xc) != 4)) {
    cVar8 = FUN_141b4be90();
    if ((cVar8 == '\0') || (uVar12 = 0x30e29, *(int *)(param_1 + 0xc) != 3)) {
      uVar12 = 0x30e27;
    }
  }
  else {
    uVar12 = 0x30e28;
  }
  uVar12 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar12);
  uVar15 = FUN_140014c70();
  FUN_140014c50(uVar15,auStack_284,0x2000,uVar12);
  puVar5 = auStack_4c8;
  puVar6 = (undefined8 *)&uStack_288;
  do {
    puVar19 = puVar6;
    puVar16 = puVar5;
    uVar12 = puVar19[1];
    *puVar16 = *puVar19;
    puVar16[1] = uVar12;
    uVar12 = puVar19[3];
    puVar16[2] = puVar19[2];
    puVar16[3] = uVar12;
    uVar12 = puVar19[5];
    puVar16[4] = puVar19[4];
    puVar16[5] = uVar12;
    uVar12 = puVar19[7];
    puVar16[6] = puVar19[6];
    puVar16[7] = uVar12;
    uVar12 = puVar19[9];
    puVar16[8] = puVar19[8];
    puVar16[9] = uVar12;
    uVar12 = puVar19[0xb];
    puVar16[10] = puVar19[10];
    puVar16[0xb] = uVar12;
    uVar12 = puVar19[0xd];
    puVar16[0xc] = puVar19[0xc];
    puVar16[0xd] = uVar12;
    uVar12 = puVar19[0xf];
    puVar16[0xe] = puVar19[0xe];
    puVar16[0xf] = uVar12;
    lVar13 = lVar13 + -1;
    puVar5 = puVar16 + 0x10;
    puVar6 = puVar19 + 0x10;
  } while (lVar13 != 0);
  uVar12 = puVar19[0x11];
  puVar16[0x10] = puVar19[0x10];
  puVar16[0x11] = uVar12;
  uVar12 = puVar19[0x13];
  puVar16[0x12] = puVar19[0x12];
  puVar16[0x13] = uVar12;
  uVar25 = *(undefined4 *)((longlong)puVar19 + 0xa4);
  uVar3 = *(undefined4 *)(puVar19 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar19 + 0xac);
  *(undefined4 *)(puVar16 + 0x14) = *(undefined4 *)(puVar19 + 0x14);
  *(undefined4 *)((longlong)puVar16 + 0xa4) = uVar25;
  *(undefined4 *)(puVar16 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar16 + 0xac) = uVar4;
  uVar25 = *(undefined4 *)((longlong)puVar19 + 0xb4);
  uVar3 = *(undefined4 *)(puVar19 + 0x17);
  uVar4 = *(undefined4 *)((longlong)puVar19 + 0xbc);
  *(undefined4 *)(puVar16 + 0x16) = *(undefined4 *)(puVar19 + 0x16);
  *(undefined4 *)((longlong)puVar16 + 0xb4) = uVar25;
  *(undefined4 *)(puVar16 + 0x17) = uVar3;
  *(undefined4 *)((longlong)puVar16 + 0xbc) = uVar4;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_538);
  return;
}

