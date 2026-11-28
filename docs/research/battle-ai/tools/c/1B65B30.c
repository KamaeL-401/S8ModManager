
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b65b30(longlong param_1)

{
  int iVar1;
  uint uVar2;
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
  char cVar14;
  ushort uVar15;
  longlong lVar16;
  ulonglong uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  uint uVar25;
  uint uVar26;
  undefined1 *puVar27;
  undefined4 uVar28;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  lVar16 = _DAT_142e98bc8;
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  plVar24 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uVar26 = 0;
  uStack_3c = 0;
  uStack_278 = 100000;
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((ushort)(uVar15 - 1) < 0x1450) {
    plVar24 = *(longlong **)(lVar16 + 0x21bdf0 + (ulonglong)uVar15 * 8);
  }
  if ((((longlong *)plVar24[2] == (longlong *)0x0) ||
      (cVar14 = (**(code **)(*(longlong *)plVar24[2] + 0x48))(), cVar14 == '\0')) ||
     (*(char *)(plVar24[2] + 8) != '\x01')) {
    cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24);
    uVar25 = uVar26;
    if (cVar14 != '\0') {
      uVar25 = (uint)*(ushort *)(plVar24 + 0x20);
    }
    iVar1 = *(int *)(param_1 + 0xc);
    uVar2 = *(uint *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uVar26 = (uint)((int)uVar25 < (int)uVar2);
    }
    else if (iVar1 == 1) {
      uVar26 = (uint)((int)uVar25 <= (int)uVar2);
    }
    else if (iVar1 == 2) {
      uVar26 = (uint)(uVar25 == uVar2);
    }
    else if (iVar1 == 3) {
      uVar26 = (uint)((int)uVar2 <= (int)uVar25);
    }
    else if (iVar1 == 4) {
      uVar26 = (uint)((int)uVar2 < (int)uVar25);
    }
    uStack_44 = uVar26;
    FUN_141720240(&DAT_142c64650);
    cVar14 = (**(code **)(*plVar24 + 0x48))(plVar24);
    if (cVar14 == '\0') {
      lVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar16 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
    }
    else {
      lVar16 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    }
    puVar27 = (undefined1 *)0x142c65d98;
    for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar16 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar16);
    }
    auStack_38[0] = 0x30d5a;
    lVar16 = 4;
    auStack_38[1] = 0x30d59;
    uVar17 = (ulonglong)*(uint *)(param_1 + 0xc);
    if (4 < *(uint *)(param_1 + 0xc)) {
      uVar17 = 4;
    }
    auStack_38[2] = 0x30d58;
    auStack_38[3] = 0x30d57;
    auStack_38[4] = 0x30d56;
    lVar21 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar17]);
    puVar27 = (undefined1 *)0x142c65f98;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar21 != 0) {
      FUN_140014c70();
      uVar28 = FUN_140014c70();
      FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar21);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
    _DAT_142c65d74 = uVar25;
    uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30db6);
    uVar19 = FUN_140014c70();
    FUN_140014c50(uVar19,auStack_274,0x2000,uVar18);
    puVar12 = auStack_4b8;
    puVar13 = (undefined8 *)&uStack_278;
    do {
      puVar23 = puVar13;
      puVar20 = puVar12;
      uVar18 = puVar23[1];
      uVar19 = puVar23[2];
      uVar10 = puVar23[3];
      *puVar20 = *puVar23;
      puVar20[1] = uVar18;
      uVar18 = puVar23[4];
      uVar11 = puVar23[5];
      puVar20[2] = uVar19;
      puVar20[3] = uVar10;
      uVar19 = puVar23[6];
      uVar10 = puVar23[7];
      puVar20[4] = uVar18;
      puVar20[5] = uVar11;
      uVar18 = puVar23[8];
      uVar11 = puVar23[9];
      puVar20[6] = uVar19;
      puVar20[7] = uVar10;
      uVar19 = puVar23[10];
      uVar10 = puVar23[0xb];
      puVar20[8] = uVar18;
      puVar20[9] = uVar11;
      uVar18 = puVar23[0xc];
      uVar11 = puVar23[0xd];
      puVar20[10] = uVar19;
      puVar20[0xb] = uVar10;
      uVar19 = puVar23[0xe];
      uVar10 = puVar23[0xf];
      puVar20[0xc] = uVar18;
      puVar20[0xd] = uVar11;
      puVar20[0xe] = uVar19;
      puVar20[0xf] = uVar10;
      lVar16 = lVar16 + -1;
      puVar12 = puVar20 + 0x10;
      puVar13 = puVar23 + 0x10;
    } while (lVar16 != 0);
    uVar18 = puVar23[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar19 = puVar23[0x12];
    uVar10 = puVar23[0x13];
    puVar20[0x10] = puVar23[0x10];
    puVar20[0x11] = uVar18;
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
    FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar1 != 0);
  }
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

