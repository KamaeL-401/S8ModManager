
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b7ecd0(longlong param_1)

{
  int iVar1;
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
  undefined8 *puVar12;
  undefined8 *puVar13;
  ushort uVar14;
  longlong lVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  int iVar21;
  undefined1 *puVar22;
  undefined4 uVar23;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uStack_24 = 0;
  auStack_254[0] = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uStack_258 = 0x82;
  iVar2 = (uint)*(byte *)(_DAT_142e98bc8 + 0x72d2) +
          ((uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0) +
          (uint)*(ushort *)(_DAT_142e98bc8 + 0x72d0) * 2) * 4;
  iVar21 = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 8) * 0xc;
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 == 0) {
    uStack_24 = (uint)(iVar2 < iVar21);
  }
  else if (iVar1 == 1) {
    uStack_24 = (uint)(iVar2 <= iVar21);
  }
  else if (iVar1 == 2) {
    uStack_24 = (uint)(iVar2 == iVar21);
  }
  else if (iVar1 == 3) {
    uStack_24 = (uint)(iVar21 <= iVar2);
  }
  else if (iVar1 == 4) {
    uStack_24 = (uint)(iVar21 < iVar2);
  }
  FUN_141720240(&DAT_142c64650);
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 8);
  uVar14 = *(short *)(param_1 + 0xc) + 0x444;
  lVar15 = _DAT_142c0a268;
  if ((((uVar14 < 0xd8e) && (*(char *)(_DAT_142c643a0 + 0xc) == '\x01')) && (_DAT_142c643a0 != 0))
     && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar15 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * (ulonglong)uVar14 +
                       (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
  }
  puVar22 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c65f98,0x1fe,lVar15);
  }
  lVar15 = FUN_141b4c1f0(*(undefined4 *)(param_1 + 0x10));
  puVar22 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  if (lVar15 != 0) {
    FUN_140014c70();
    uVar23 = FUN_140014c70();
    FUN_140014510(uVar23,0x142c65d98,0x1fe,lVar15);
  }
  uVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dd6);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_254,0x2000,uVar16);
  lVar15 = 4;
  puVar12 = auStack_498;
  puVar13 = (undefined8 *)&uStack_258;
  do {
    puVar20 = puVar13;
    puVar18 = puVar12;
    uVar16 = puVar20[1];
    uVar17 = puVar20[2];
    uVar10 = puVar20[3];
    *puVar18 = *puVar20;
    puVar18[1] = uVar16;
    uVar16 = puVar20[4];
    uVar11 = puVar20[5];
    puVar18[2] = uVar17;
    puVar18[3] = uVar10;
    uVar17 = puVar20[6];
    uVar10 = puVar20[7];
    puVar18[4] = uVar16;
    puVar18[5] = uVar11;
    uVar16 = puVar20[8];
    uVar11 = puVar20[9];
    puVar18[6] = uVar17;
    puVar18[7] = uVar10;
    uVar17 = puVar20[10];
    uVar10 = puVar20[0xb];
    puVar18[8] = uVar16;
    puVar18[9] = uVar11;
    uVar16 = puVar20[0xc];
    uVar11 = puVar20[0xd];
    puVar18[10] = uVar17;
    puVar18[0xb] = uVar10;
    uVar17 = puVar20[0xe];
    uVar10 = puVar20[0xf];
    puVar18[0xc] = uVar16;
    puVar18[0xd] = uVar11;
    puVar18[0xe] = uVar17;
    puVar18[0xf] = uVar10;
    lVar15 = lVar15 + -1;
    puVar12 = puVar18 + 0x10;
    puVar13 = puVar20 + 0x10;
  } while (lVar15 != 0);
  uVar16 = puVar20[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar17 = puVar20[0x12];
  uVar10 = puVar20[0x13];
  puVar18[0x10] = puVar20[0x10];
  puVar18[0x11] = uVar16;
  uVar23 = *(undefined4 *)(puVar20 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar20 + 0xa4);
  uVar4 = *(undefined4 *)(puVar20 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar20 + 0xac);
  puVar18[0x12] = uVar17;
  puVar18[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar20 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar20 + 0xb4);
  uVar8 = *(undefined4 *)(puVar20 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar20 + 0xbc);
  *(undefined4 *)(puVar18 + 0x14) = uVar23;
  *(undefined4 *)((longlong)puVar18 + 0xa4) = uVar3;
  *(undefined4 *)(puVar18 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar18 + 0xac) = uVar5;
  *(undefined4 *)(puVar18 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar18 + 0xb4) = uVar7;
  *(undefined4 *)(puVar18 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar18 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar2 != 0);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

