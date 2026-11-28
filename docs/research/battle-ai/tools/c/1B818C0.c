
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b818c0(longlong param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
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
  longlong lVar17;
  undefined8 uVar18;
  longlong lVar19;
  longlong lVar20;
  ulonglong uVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  undefined8 *puVar24;
  uint uVar25;
  undefined1 *puVar26;
  uint uVar27;
  longlong lVar28;
  undefined4 uVar29;
  undefined1 auStack_4f8 [48];
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  lVar19 = _DAT_142e98bc8;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  iVar1 = *(int *)(param_1 + 0xc);
  uVar25 = 0;
  uVar2 = *(uint *)(param_1 + 8);
  uStack_288 = 100000;
  auStack_284[0] = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  if (uVar2 < 0x20) {
    bVar15 = *(byte *)((ulonglong)uVar2 + 0x1ed560 + _DAT_142e98bc8);
  }
  else {
    bVar15 = 0;
  }
  uVar3 = *(uint *)(param_1 + 0x10);
  uVar27 = (uint)bVar15;
  if (iVar1 == 0) {
    uVar25 = (uint)((int)uVar27 < (int)uVar3);
  }
  else if (iVar1 == 1) {
    uVar25 = (uint)((int)uVar27 <= (int)uVar3);
  }
  else if (iVar1 == 2) {
    uVar25 = (uint)(uVar27 == uVar3);
  }
  else if (iVar1 == 3) {
    uVar25 = (uint)((int)uVar3 <= (int)uVar27);
  }
  else if (iVar1 == 4) {
    uVar25 = (uint)((int)uVar3 < (int)uVar27);
  }
  uStack_54 = uVar25;
  FUN_141720240(&DAT_142c64650);
  lVar28 = 4;
  if (uVar2 == 0x10) {
    lVar17 = FUN_141b44e40(0x235b);
    puVar26 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar17);
    }
    lVar17 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x826 +
                         (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    puVar26 = (undefined1 *)0x142c65f98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65f98,0x1fe,lVar17);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
    if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
      cVar16 = FUN_1416ac280();
    }
    uVar25 = *(uint *)(param_1 + 0xc);
    if (cVar16 == '\x01') {
      lVar17 = FUN_141b4c450(uVar25,1);
    }
    else {
      auStack_48[0] = 0x30d50;
      auStack_48[1] = 0x30d4f;
      uVar21 = (ulonglong)uVar25;
      if (4 < uVar25) {
        uVar21 = 4;
      }
      auStack_48[2] = 0x30d4e;
      auStack_48[3] = 0x30d4d;
      auStack_48[4] = 0x30d4c;
      lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar21]);
    }
    puVar26 = (undefined1 *)0x142c66198;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c66198,0x1fe,lVar17);
    }
    uVar23 = 0x30e94;
LAB_141b81b6c:
    uVar23 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar23);
    uVar18 = FUN_140014c70();
    FUN_140014c50(uVar18,auStack_284,0x2000,uVar23);
    uVar25 = uStack_54;
  }
  else if (uVar2 == 0x11) {
    lVar17 = FUN_141b44e40(0x235b);
    puVar26 = (undefined1 *)0x142c65d98;
    for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar17 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar17);
    }
    uVar23 = 0x30e92;
    goto LAB_141b81b6c;
  }
  if ((*(int *)(param_1 + 4) == 0) && (uVar25 != 0)) {
    if (uVar2 == 0x18) {
      if ((*(longlong **)(lVar19 + 0x5b40) == (longlong *)0x0) ||
         (cVar16 = (**(code **)(**(longlong **)(lVar19 + 0x5b40) + 0x48))(), cVar16 == '\0'))
      goto LAB_141b81c3f;
      lVar19 = *(longlong *)(lVar19 + 0x5b40);
    }
    else if (uVar2 == 0x19) {
      if ((*(longlong **)(lVar19 + 0x5b68) == (longlong *)0x0) ||
         (cVar16 = (**(code **)(**(longlong **)(lVar19 + 0x5b68) + 0x48))(), cVar16 == '\0'))
      goto LAB_141b81c3f;
      lVar19 = *(longlong *)(lVar19 + 0x5b68);
    }
    else {
      if (((uVar2 != 0x1a) || (*(longlong **)(lVar19 + 0x5b90) == (longlong *)0x0)) ||
         (cVar16 = (**(code **)(**(longlong **)(lVar19 + 0x5b90) + 0x48))(), cVar16 == '\0'))
      goto LAB_141b81c3f;
      lVar19 = *(longlong *)(lVar19 + 0x5b90);
    }
    if (_DAT_142ea65b8 != 0) {
      *(undefined2 *)(_DAT_142ea65b8 + 0x110) = *(undefined2 *)(lVar19 + 8);
    }
  }
LAB_141b81c3f:
  puVar13 = auStack_4c8;
  puVar14 = (undefined8 *)&uStack_288;
  do {
    puVar24 = puVar14;
    puVar22 = puVar13;
    uVar23 = puVar24[1];
    uVar18 = puVar24[2];
    uVar11 = puVar24[3];
    *puVar22 = *puVar24;
    puVar22[1] = uVar23;
    uVar23 = puVar24[4];
    uVar12 = puVar24[5];
    puVar22[2] = uVar18;
    puVar22[3] = uVar11;
    uVar18 = puVar24[6];
    uVar11 = puVar24[7];
    puVar22[4] = uVar23;
    puVar22[5] = uVar12;
    uVar23 = puVar24[8];
    uVar12 = puVar24[9];
    puVar22[6] = uVar18;
    puVar22[7] = uVar11;
    uVar18 = puVar24[10];
    uVar11 = puVar24[0xb];
    puVar22[8] = uVar23;
    puVar22[9] = uVar12;
    uVar23 = puVar24[0xc];
    uVar12 = puVar24[0xd];
    puVar22[10] = uVar18;
    puVar22[0xb] = uVar11;
    uVar18 = puVar24[0xe];
    uVar11 = puVar24[0xf];
    puVar22[0xc] = uVar23;
    puVar22[0xd] = uVar12;
    puVar22[0xe] = uVar18;
    puVar22[0xf] = uVar11;
    lVar28 = lVar28 + -1;
    puVar13 = puVar22 + 0x10;
    puVar14 = puVar24 + 0x10;
  } while (lVar28 != 0);
  uVar23 = puVar24[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar18 = puVar24[0x12];
  uVar11 = puVar24[0x13];
  puVar22[0x10] = puVar24[0x10];
  puVar22[0x11] = uVar23;
  uVar29 = *(undefined4 *)(puVar24 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar24 + 0xa4);
  uVar5 = *(undefined4 *)(puVar24 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar24 + 0xac);
  puVar22[0x12] = uVar18;
  puVar22[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar24 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar24 + 0xb4);
  uVar9 = *(undefined4 *)(puVar24 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar24 + 0xbc);
  *(undefined4 *)(puVar22 + 0x14) = uVar29;
  *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar4;
  *(undefined4 *)(puVar22 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar22 + 0xac) = uVar6;
  *(undefined4 *)(puVar22 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar8;
  *(undefined4 *)(puVar22 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar1 != 0);
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

