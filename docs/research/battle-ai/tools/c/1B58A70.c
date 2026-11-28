
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b58a70(longlong param_1)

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
  byte bVar13;
  char cVar14;
  uint uVar15;
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  longlong lVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  undefined1 *puVar24;
  uint uVar25;
  undefined4 uVar26;
  undefined1 auStack_4c8 [32];
  undefined4 uStack_4a8;
  undefined4 uStack_4a4;
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  ulonglong uVar16;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uVar16 = 0;
  uVar25 = 0;
  uStack_258 = 100000;
  uStack_4a8 = 0;
  uStack_4a4 = 3;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  do {
    bVar13 = (byte)uVar16;
    if ((3 < bVar13) || (*(char *)((uVar16 & 0xff) + 0x7350 + _DAT_142e98bc8) == '\0')) break;
    uVar15 = (int)uVar16 + 1;
    uVar16 = (ulonglong)uVar15;
    bVar13 = 3;
  } while (uVar15 != 3);
  iVar1 = *(int *)(param_1 + 8);
  lVar17 = _DAT_142c0a268;
  if (iVar1 == 0) {
    uVar25 = (uint)(bVar13 != 3);
  }
  else if (iVar1 == 1) {
    uVar25 = (uint)(bVar13 == 0);
    lVar17 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a38));
  }
  else if (iVar1 == 2) {
    uVar25 = (uint)(bVar13 == 1);
    lVar17 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a40));
  }
  else if (iVar1 == 3) {
    uVar25 = (uint)(bVar13 == 2);
    lVar17 = FUN_141b45160(*(undefined8 *)(_DAT_142e98bc8 + 0x225a48));
  }
  uStack_24 = uVar25;
  if (bVar13 == 3) {
    uStack_24 = 0;
  }
  if (lVar17 != _DAT_142c0a268) {
    FUN_141720240(&DAT_142c64650);
    uVar23 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar23 = 0x30d6e;
    }
    lVar20 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
    puVar24 = (undefined1 *)0x142c65d98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar20 != 0) {
      FUN_140014c70();
      uVar26 = FUN_140014c70();
      FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar20);
    }
    puVar24 = (undefined1 *)0x142c65f98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar26 = FUN_140014c70();
      FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar17);
    }
    uVar23 = 0x30dee;
    goto LAB_141b58d7a;
  }
  FUN_141720240(&DAT_142c64650);
  if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
    cVar14 = FUN_1416ac280();
  }
  if (cVar14 == '\x02') {
LAB_141b58c08:
    uVar23 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar23 = 0x30d6e;
    }
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
      cVar14 = FUN_1416ac280();
    }
    if (cVar14 == '\x03') goto LAB_141b58c08;
    uVar23 = 0x30d67;
    if (*(int *)(param_1 + 4) != 0) {
      uVar23 = 0x30d68;
    }
  }
  lVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar17);
  }
  if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
    cVar14 = FUN_1416ac280();
  }
  if (cVar14 != '\0') {
    if ((_DAT_142e99c98 == 0) || (cVar14 = *(char *)(_DAT_142e99c98 + 0x188), cVar14 == -1)) {
      cVar14 = FUN_1416ac280();
    }
    if (cVar14 != '\x04') {
      if (*(int *)(param_1 + 4) == 0) {
        uVar23 = 0x30dec;
      }
      else {
        uVar23 = 0x30ded;
      }
      goto LAB_141b58d7a;
    }
  }
  uVar23 = 0x30deb;
LAB_141b58d7a:
  uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_254,0x2000,uVar23);
  lVar17 = 4;
  puVar11 = auStack_498;
  puVar12 = (undefined8 *)&uStack_258;
  do {
    puVar22 = puVar12;
    puVar19 = puVar11;
    uVar23 = puVar22[1];
    uVar18 = puVar22[2];
    uVar9 = puVar22[3];
    *puVar19 = *puVar22;
    puVar19[1] = uVar23;
    uVar23 = puVar22[4];
    uVar10 = puVar22[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar9;
    uVar18 = puVar22[6];
    uVar9 = puVar22[7];
    puVar19[4] = uVar23;
    puVar19[5] = uVar10;
    uVar23 = puVar22[8];
    uVar10 = puVar22[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar9;
    uVar18 = puVar22[10];
    uVar9 = puVar22[0xb];
    puVar19[8] = uVar23;
    puVar19[9] = uVar10;
    uVar23 = puVar22[0xc];
    uVar10 = puVar22[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar9;
    uVar18 = puVar22[0xe];
    uVar9 = puVar22[0xf];
    puVar19[0xc] = uVar23;
    puVar19[0xd] = uVar10;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar9;
    lVar17 = lVar17 + -1;
    puVar11 = puVar19 + 0x10;
    puVar12 = puVar22 + 0x10;
  } while (lVar17 != 0);
  uVar23 = puVar22[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar18 = puVar22[0x12];
  uVar9 = puVar22[0x13];
  puVar19[0x10] = puVar22[0x10];
  puVar19[0x11] = uVar23;
  uVar26 = *(undefined4 *)(puVar22 + 0x14);
  uVar2 = *(undefined4 *)((longlong)puVar22 + 0xa4);
  uVar3 = *(undefined4 *)(puVar22 + 0x15);
  uVar4 = *(undefined4 *)((longlong)puVar22 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar9;
  uVar5 = *(undefined4 *)(puVar22 + 0x16);
  uVar6 = *(undefined4 *)((longlong)puVar22 + 0xb4);
  uVar7 = *(undefined4 *)(puVar22 + 0x17);
  uVar8 = *(undefined4 *)((longlong)puVar22 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar26;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar2;
  *(undefined4 *)(puVar19 + 0x15) = uVar3;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar4;
  *(undefined4 *)(puVar19 + 0x16) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar6;
  *(undefined4 *)(puVar19 + 0x17) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar8;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

