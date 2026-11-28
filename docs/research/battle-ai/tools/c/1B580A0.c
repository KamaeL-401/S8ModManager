
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b580a0(longlong param_1)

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
  uint uVar18;
  longlong lVar20;
  longlong lVar21;
  undefined8 uVar22;
  undefined8 *puVar23;
  longlong lVar24;
  undefined8 *puVar25;
  undefined8 uVar26;
  undefined1 *puVar27;
  ulonglong uVar28;
  bool bVar29;
  undefined4 uVar30;
  undefined1 auStack_4d8 [32];
  undefined4 uStack_4b8;
  undefined4 uStack_4b4;
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  ulonglong uVar19;
  
  lVar20 = _DAT_142c0a268;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  uVar19 = 0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  bVar29 = false;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  uVar28 = uVar19;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    uVar28 = *(ulonglong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  bVar15 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  if ((byte)(bVar15 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar15) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar15 * 8);
    if ((plVar2 != (longlong *)0x0) &&
       (cVar16 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar16 != '\0')) {
      uStack_4b8 = 0;
      uStack_4b4 = 3;
      do {
        bVar15 = (byte)uVar19;
        if ((3 < bVar15) || (*(char *)((uVar19 & 0xff) + 0x7350 + _DAT_142e98bc8) == '\0')) break;
        uVar18 = (int)uVar19 + 1;
        uVar19 = (ulonglong)uVar18;
        bVar15 = 3;
      } while (uVar18 != 3);
      iVar1 = *(int *)(param_1 + 0xc);
      if (iVar1 == 0) {
        bVar29 = true;
      }
      else if (iVar1 == 1) {
        bVar29 = bVar15 == 0;
        lVar20 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a38));
      }
      else if (iVar1 == 2) {
        bVar29 = bVar15 == 1;
        lVar20 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a40));
      }
      else if (iVar1 == 3) {
        bVar29 = bVar15 == 2;
        lVar20 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a48));
      }
      cVar16 = FUN_141773400(plVar2);
      if ((cVar16 == '\0') || (uStack_34 = 1, !bVar29)) {
        uStack_34 = 0;
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  uVar26 = 0x30d67;
  if (*(int *)(param_1 + 4) != 0) {
    uVar26 = 0x30d68;
  }
  lVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar26);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65d98,0x1fe,lVar21);
  }
  lVar21 = FUN_141b44550(uVar28);
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar30 = FUN_140014c70();
    FUN_140014510(uVar30,0x142c65f98,0x1fe,lVar21);
  }
  if (lVar20 == _DAT_142c0a268) {
    uVar26 = 0x30def;
  }
  else {
    puVar27 = (undefined1 *)0x142c66198;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar20 != 0) {
      FUN_140014c70();
      uVar30 = FUN_140014c70();
      FUN_140014510(uVar30,0x142c66198,0x1fe,lVar20);
    }
    uVar26 = 0x30df0;
  }
  uVar26 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar26);
  uVar22 = FUN_140014c70();
  FUN_140014c50(uVar22,auStack_264,0x2000,uVar26);
  lVar20 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar25 = puVar14;
    puVar23 = puVar13;
    uVar26 = puVar25[1];
    uVar22 = puVar25[2];
    uVar11 = puVar25[3];
    *puVar23 = *puVar25;
    puVar23[1] = uVar26;
    uVar26 = puVar25[4];
    uVar12 = puVar25[5];
    puVar23[2] = uVar22;
    puVar23[3] = uVar11;
    uVar22 = puVar25[6];
    uVar11 = puVar25[7];
    puVar23[4] = uVar26;
    puVar23[5] = uVar12;
    uVar26 = puVar25[8];
    uVar12 = puVar25[9];
    puVar23[6] = uVar22;
    puVar23[7] = uVar11;
    uVar22 = puVar25[10];
    uVar11 = puVar25[0xb];
    puVar23[8] = uVar26;
    puVar23[9] = uVar12;
    uVar26 = puVar25[0xc];
    uVar12 = puVar25[0xd];
    puVar23[10] = uVar22;
    puVar23[0xb] = uVar11;
    uVar22 = puVar25[0xe];
    uVar11 = puVar25[0xf];
    puVar23[0xc] = uVar26;
    puVar23[0xd] = uVar12;
    puVar23[0xe] = uVar22;
    puVar23[0xf] = uVar11;
    lVar20 = lVar20 + -1;
    puVar13 = puVar23 + 0x10;
    puVar14 = puVar25 + 0x10;
  } while (lVar20 != 0);
  uVar26 = puVar25[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar22 = puVar25[0x12];
  uVar11 = puVar25[0x13];
  puVar23[0x10] = puVar25[0x10];
  puVar23[0x11] = uVar26;
  uVar30 = *(undefined4 *)(puVar25 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar25 + 0xa4);
  uVar5 = *(undefined4 *)(puVar25 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar25 + 0xac);
  puVar23[0x12] = uVar22;
  puVar23[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar25 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar25 + 0xb4);
  uVar9 = *(undefined4 *)(puVar25 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar25 + 0xbc);
  *(undefined4 *)(puVar23 + 0x14) = uVar30;
  *(undefined4 *)((longlong)puVar23 + 0xa4) = uVar4;
  *(undefined4 *)(puVar23 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar23 + 0xac) = uVar6;
  *(undefined4 *)(puVar23 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar23 + 0xb4) = uVar8;
  *(undefined4 *)(puVar23 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar23 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar1 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

