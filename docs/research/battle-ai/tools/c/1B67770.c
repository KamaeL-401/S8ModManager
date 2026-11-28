
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b67770(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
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
  char cVar15;
  ushort uVar16;
  int iVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined1 *puVar24;
  undefined4 uVar25;
  undefined1 auStack_4f8 [40];
  undefined1 uStack_4d0;
  undefined1 uStack_4c8;
  undefined1 uStack_4c0;
  undefined1 uStack_4b8;
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  uint uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  uStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((((ushort)(uVar16 - 1) < 0x1450) &&
      (plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8),
      plVar3 != (longlong *)0x0)) &&
     (cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 != '\0')) {
    uStack_4d0 = *(int *)(param_1 + 0x18) != 0;
    iVar1 = *(int *)(param_1 + 0x10);
    uStack_4c8 = uStack_4d0;
    uStack_4c0 = uStack_4d0;
    uStack_4b8 = uStack_4d0;
    iVar17 = FUN_141790b20(plVar3,*(undefined1 *)(param_1 + 0xc));
    iVar2 = *(int *)(param_1 + 0x14);
    if (iVar1 == 0) {
      uStack_24 = (uint)(iVar17 < iVar2);
    }
    else if (iVar1 == 1) {
      uStack_24 = (uint)(iVar17 <= iVar2);
    }
    else if (iVar1 == 2) {
      uStack_24 = (uint)(iVar17 == iVar2);
    }
    else if (iVar1 == 3) {
      uStack_24 = (uint)(iVar2 <= iVar17);
    }
    else if (iVar1 == 4) {
      uStack_24 = (uint)(iVar2 < iVar17);
    }
    FUN_141720240(&DAT_142c64650);
    cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3);
    if (cVar15 == '\0') {
      lVar18 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar18 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else {
      lVar18 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    }
    puVar24 = (undefined1 *)0x142c65d98;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c65d98,0x1fe,lVar18);
    }
    lVar18 = func_0x000141b8dd40(*(undefined1 *)(param_1 + 0xc));
    puVar24 = (undefined1 *)0x142c65f98;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c65f98,0x1fe,lVar18);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x14);
    lVar18 = FUN_141b4c3e0(*(undefined4 *)(param_1 + 0x10));
    puVar24 = (undefined1 *)0x142c66198;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar18 != 0) {
      FUN_140014c70();
      uVar25 = FUN_140014c70();
      FUN_140014510(uVar25,0x142c66198,0x1fe,lVar18);
    }
    uStack_4d0 = *(int *)(param_1 + 0x18) != 0;
    uStack_4c8 = uStack_4d0;
    uStack_4c0 = uStack_4d0;
    uStack_4b8 = uStack_4d0;
    _DAT_142c65d74 = FUN_141790b20(plVar3,*(undefined1 *)(param_1 + 0xc));
    uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30db3);
    uVar20 = FUN_140014c70();
    FUN_140014c50(uVar20,auStack_254,0x2000,uVar19);
    cVar15 = FUN_141b4be90();
    if (cVar15 == '\0') {
      uVar19 = 0x30db3;
    }
    else if ((*(int *)(param_1 + 0x10) - 1U & 0xfffffffd) == 0) {
      uVar19 = 0x30db5;
    }
    else {
      uVar19 = 0x30db4;
    }
    uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar19);
    uVar20 = FUN_140014c70();
    FUN_140014c50(uVar20,auStack_254,0x2000,uVar19);
    lVar18 = 4;
    puVar13 = (undefined8 *)&uStack_258;
    puVar14 = auStack_498;
    do {
      puVar23 = puVar14;
      puVar21 = puVar13;
      uVar19 = puVar21[1];
      uVar20 = puVar21[2];
      uVar11 = puVar21[3];
      *puVar23 = *puVar21;
      puVar23[1] = uVar19;
      uVar19 = puVar21[4];
      uVar12 = puVar21[5];
      puVar23[2] = uVar20;
      puVar23[3] = uVar11;
      uVar20 = puVar21[6];
      uVar11 = puVar21[7];
      puVar23[4] = uVar19;
      puVar23[5] = uVar12;
      uVar19 = puVar21[8];
      uVar12 = puVar21[9];
      puVar23[6] = uVar20;
      puVar23[7] = uVar11;
      uVar20 = puVar21[10];
      uVar11 = puVar21[0xb];
      puVar23[8] = uVar19;
      puVar23[9] = uVar12;
      uVar19 = puVar21[0xc];
      uVar12 = puVar21[0xd];
      puVar23[10] = uVar20;
      puVar23[0xb] = uVar11;
      uVar20 = puVar21[0xe];
      uVar11 = puVar21[0xf];
      puVar23[0xc] = uVar19;
      puVar23[0xd] = uVar12;
      puVar23[0xe] = uVar20;
      puVar23[0xf] = uVar11;
      lVar18 = lVar18 + -1;
      puVar13 = puVar21 + 0x10;
      puVar14 = puVar23 + 0x10;
    } while (lVar18 != 0);
    uVar19 = puVar21[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar20 = puVar21[0x12];
    uVar11 = puVar21[0x13];
    puVar23[0x10] = puVar21[0x10];
    puVar23[0x11] = uVar19;
    uVar25 = *(undefined4 *)(puVar21 + 0x14);
    uVar4 = *(undefined4 *)((longlong)puVar21 + 0xa4);
    uVar5 = *(undefined4 *)(puVar21 + 0x15);
    uVar6 = *(undefined4 *)((longlong)puVar21 + 0xac);
    puVar23[0x12] = uVar20;
    puVar23[0x13] = uVar11;
    uVar7 = *(undefined4 *)(puVar21 + 0x16);
    uVar8 = *(undefined4 *)((longlong)puVar21 + 0xb4);
    uVar9 = *(undefined4 *)(puVar21 + 0x17);
    uVar10 = *(undefined4 *)((longlong)puVar21 + 0xbc);
    *(undefined4 *)(puVar23 + 0x14) = uVar25;
    *(undefined4 *)((longlong)puVar23 + 0xa4) = uVar4;
    *(undefined4 *)(puVar23 + 0x15) = uVar5;
    *(undefined4 *)((longlong)puVar23 + 0xac) = uVar6;
    *(undefined4 *)(puVar23 + 0x16) = uVar7;
    *(undefined4 *)((longlong)puVar23 + 0xb4) = uVar8;
    *(undefined4 *)(puVar23 + 0x17) = uVar9;
    *(undefined4 *)((longlong)puVar23 + 0xbc) = uVar10;
    FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar1 != 0);
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4f8);
  return;
}

