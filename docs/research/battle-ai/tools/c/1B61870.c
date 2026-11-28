
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b61870(longlong param_1)

{
  code *pcVar1;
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
  byte bVar15;
  longlong lVar16;
  ulonglong uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  int iVar24;
  uint uVar25;
  longlong *plVar26;
  int iVar27;
  undefined1 *puVar28;
  uint uVar29;
  longlong lVar30;
  undefined4 uVar31;
  undefined1 auStack_4f8 [32];
  longlong lStack_4d8;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  undefined4 uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  plVar26 = (longlong *)0x0;
  uVar25 = 0;
  iVar27 = 0;
  uStack_288 = 100000;
  lVar30 = _DAT_142e98bc8 + 0xd8;
  auStack_284[0] = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  lStack_4d8 = lVar30;
  bVar13 = FUN_141b4bef0(*(undefined4 *)(param_1 + 8));
  uVar29 = (uint)bVar13;
  if ((byte)(bVar13 - 1) < 0x33) {
    if (0x33 < (ulonglong)bVar13) {
      FUN_140584f70();
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
    plVar26 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar13 * 8);
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar26 == (longlong *)0x0) ||
     (cVar14 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar14 == '\0')) {
    lVar16 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar16 = FUN_141b44ad0(plVar26);
  }
  puVar28 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar28 = 0;
    puVar28 = puVar28 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar31 = FUN_140014c70();
    FUN_140014510(uVar31,0x142c65d98,0x1fe,lVar16);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x28);
  auStack_48[0] = 0x30d5a;
  uVar17 = (ulonglong)*(uint *)(param_1 + 0x24);
  if (4 < *(uint *)(param_1 + 0x24)) {
    uVar17 = 4;
  }
  auStack_48[1] = 0x30d59;
  auStack_48[2] = 0x30d58;
  auStack_48[3] = 0x30d57;
  auStack_48[4] = 0x30d56;
  lVar16 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar17]);
  puVar28 = (undefined1 *)0x142c65f98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar28 = 0;
    puVar28 = puVar28 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar31 = FUN_140014c70();
    FUN_140014510(uVar31,0x142c65f98,0x1fe,lVar16);
  }
  lVar16 = _DAT_142c0a268;
  if (*(int *)(param_1 + 0xc) != 0) {
    uVar25 = 0;
    if (bVar13 != 0) {
      if (uVar29 - 1 < 0x34) {
        uVar25 = (uint)*(byte *)((ulonglong)(uVar29 - 1) * 0xb + 0x72 + lVar30);
      }
      else {
        uVar25 = 0;
      }
    }
    lVar21 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar21 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x815 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    puVar28 = (undefined1 *)0x142c66198;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar28 = 0;
      puVar28 = puVar28 + 1;
    }
    if (lVar21 != 0) {
      FUN_140014c70();
      uVar31 = FUN_140014c70();
      FUN_140014510(uVar31,0x142c66198,0x1fe,lVar21);
      lVar16 = _DAT_142c0a268;
    }
    iVar27 = 1;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    if (bVar13 != 0) {
      if (uVar29 - 1 < 0x34) {
        bVar15 = *(byte *)((ulonglong)(uVar29 - 1) * 0xb + 0x73 + lVar30);
      }
      else {
        bVar15 = 0;
      }
      uVar25 = uVar25 + bVar15;
    }
    lVar30 = lVar16;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar30 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x816 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    lVar21 = (ulonglong)(iVar27 + 2) * 0x200;
    puVar28 = (undefined1 *)(lVar21 + 0x142c65d98);
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar28 = 0;
      puVar28 = puVar28 + 1;
    }
    if (lVar30 != 0) {
      FUN_140014c70();
      uVar31 = FUN_140014c70();
      FUN_140014510(uVar31,lVar21 + 0x142c65d98,0x1fe,lVar30);
      lVar16 = _DAT_142c0a268;
    }
    iVar27 = iVar27 + 1;
    lVar30 = lStack_4d8;
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    if (bVar13 != 0) {
      if (uVar29 - 1 < 0x34) {
        bVar15 = *(byte *)((ulonglong)(uVar29 - 1) * 0xb + 0x74 + lVar30);
      }
      else {
        bVar15 = 0;
      }
      uVar25 = uVar25 + bVar15;
    }
    lVar30 = lVar16;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar30 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x817 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    lVar21 = (ulonglong)(iVar27 + 2) * 0x200;
    puVar28 = (undefined1 *)(lVar21 + 0x142c65d98);
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar28 = 0;
      puVar28 = puVar28 + 1;
    }
    if (lVar30 != 0) {
      FUN_140014c70();
      uVar31 = FUN_140014c70();
      FUN_140014510(uVar31,lVar21 + 0x142c65d98,0x1fe,lVar30);
      lVar16 = _DAT_142c0a268;
    }
    iVar27 = iVar27 + 1;
  }
  lVar30 = lStack_4d8;
  if (*(int *)(param_1 + 0x18) != 0) {
    if (bVar13 != 0) {
      if (bVar13 - 1 < 0x34) {
        bVar15 = *(byte *)((ulonglong)(bVar13 - 1) * 0xb + 0x75 + lStack_4d8);
      }
      else {
        bVar15 = 0;
      }
      uVar25 = uVar25 + bVar15;
    }
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar16 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x818 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    if (iVar27 + 2U < 10) {
      lVar22 = (ulonglong)(iVar27 + 2U) * 0x200;
      puVar28 = (undefined1 *)(lVar22 + 0x142c65d98);
      for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
        *puVar28 = 0;
        puVar28 = puVar28 + 1;
      }
      if (lVar16 != 0) {
        FUN_140014c70();
        uVar31 = FUN_140014c70();
        FUN_140014510(uVar31,lVar22 + 0x142c65d98,0x1fe,lVar16);
      }
    }
    iVar27 = iVar27 + 1;
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
    if (bVar13 != 0) {
      if (uVar29 - 1 < 0x34) {
        bVar13 = *(byte *)((ulonglong)(uVar29 - 1) * 0xb + 0x76 + lVar30);
      }
      else {
        bVar13 = 0;
      }
      uVar25 = uVar25 + bVar13;
    }
    uVar18 = FUN_1417daf60(0x142c64398,0x819);
    FUN_14171fea0(&DAT_142c64650,uVar18,iVar27 + 2);
    iVar27 = iVar27 + 1;
  }
  if (iVar27 - 1U < 6) {
    _DAT_142c65d74 = uVar25;
    uStack_54 = func_0x000141b8f4c0(uVar25,*(undefined4 *)(param_1 + 0x28),
                                    *(undefined4 *)(param_1 + 0x24));
    iVar24 = 0x30dc4;
    if (iVar27 != 5) {
      iVar24 = iVar27 + 0x30dbe;
    }
    uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,iVar24);
    uVar19 = FUN_140014c70();
    FUN_140014c50(uVar19,auStack_284,0x2000,uVar18);
    lVar30 = 4;
    puVar11 = auStack_4c8;
    puVar12 = (undefined8 *)&uStack_288;
    do {
      puVar23 = puVar12;
      puVar20 = puVar11;
      uVar18 = puVar23[1];
      uVar19 = puVar23[2];
      uVar9 = puVar23[3];
      *puVar20 = *puVar23;
      puVar20[1] = uVar18;
      uVar18 = puVar23[4];
      uVar10 = puVar23[5];
      puVar20[2] = uVar19;
      puVar20[3] = uVar9;
      uVar19 = puVar23[6];
      uVar9 = puVar23[7];
      puVar20[4] = uVar18;
      puVar20[5] = uVar10;
      uVar18 = puVar23[8];
      uVar10 = puVar23[9];
      puVar20[6] = uVar19;
      puVar20[7] = uVar9;
      uVar19 = puVar23[10];
      uVar9 = puVar23[0xb];
      puVar20[8] = uVar18;
      puVar20[9] = uVar10;
      uVar18 = puVar23[0xc];
      uVar10 = puVar23[0xd];
      puVar20[10] = uVar19;
      puVar20[0xb] = uVar9;
      uVar19 = puVar23[0xe];
      uVar9 = puVar23[0xf];
      puVar20[0xc] = uVar18;
      puVar20[0xd] = uVar10;
      puVar20[0xe] = uVar19;
      puVar20[0xf] = uVar9;
      lVar30 = lVar30 + -1;
      puVar11 = puVar20 + 0x10;
      puVar12 = puVar23 + 0x10;
    } while (lVar30 != 0);
    uVar18 = puVar23[0x11];
    iVar27 = *(int *)(param_1 + 4);
    uVar19 = puVar23[0x12];
    uVar9 = puVar23[0x13];
    puVar20[0x10] = puVar23[0x10];
    puVar20[0x11] = uVar18;
    uVar31 = *(undefined4 *)(puVar23 + 0x14);
    uVar2 = *(undefined4 *)((longlong)puVar23 + 0xa4);
    uVar3 = *(undefined4 *)(puVar23 + 0x15);
    uVar4 = *(undefined4 *)((longlong)puVar23 + 0xac);
    puVar20[0x12] = uVar19;
    puVar20[0x13] = uVar9;
    uVar5 = *(undefined4 *)(puVar23 + 0x16);
    uVar6 = *(undefined4 *)((longlong)puVar23 + 0xb4);
    uVar7 = *(undefined4 *)(puVar23 + 0x17);
    uVar8 = *(undefined4 *)((longlong)puVar23 + 0xbc);
    *(undefined4 *)(puVar20 + 0x14) = uVar31;
    *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar2;
    *(undefined4 *)(puVar20 + 0x15) = uVar3;
    *(undefined4 *)((longlong)puVar20 + 0xac) = uVar4;
    *(undefined4 *)(puVar20 + 0x16) = uVar5;
    *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar6;
    *(undefined4 *)(puVar20 + 0x17) = uVar7;
    *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar8;
    FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar27 != 0);
  }
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

