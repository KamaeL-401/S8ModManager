
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5f850(longlong param_1)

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
  int iVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  undefined1 *puVar25;
  undefined4 uVar26;
  undefined1 auStack_518 [40];
  undefined1 uStack_4f0;
  undefined1 uStack_4e8;
  undefined1 uStack_4e0;
  undefined1 uStack_4d8;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_278 = 100000;
  auStack_274[0] = 0;
  iVar16 = 0;
  uStack_44 = 0;
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uStack_40 = 0;
  uStack_3c = 0;
  if ((plVar3 != (longlong *)0x0) &&
     (cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 != '\0')) {
    uStack_4f0 = *(int *)(param_1 + 0x14) != 0;
    uStack_4e8 = uStack_4f0;
    uStack_4e0 = uStack_4f0;
    uStack_4d8 = uStack_4f0;
    iVar16 = FUN_141790b20(plVar3,*(undefined1 *)(param_1 + 8));
    iVar1 = *(int *)(param_1 + 0xc);
    iVar2 = *(int *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uStack_44 = (uint)(iVar16 < iVar2);
    }
    else if (iVar1 == 1) {
      uStack_44 = (uint)(iVar16 <= iVar2);
    }
    else if (iVar1 == 2) {
      uStack_44 = (uint)(iVar16 == iVar2);
    }
    else if (iVar1 == 3) {
      uStack_44 = (uint)(iVar2 <= iVar16);
    }
    else if (iVar1 == 4) {
      uStack_44 = (uint)(iVar2 < iVar16);
    }
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar3 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 == '\0')) {
    lVar17 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar17 = FUN_141b44e40(0x235b);
  }
  puVar25 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar17);
  }
  lVar17 = func_0x000141b8dd40(*(undefined1 *)(param_1 + 8));
  puVar25 = (undefined1 *)0x142c65f98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar17);
  }
  auStack_38[0] = 0x30d5a;
  lVar17 = 4;
  auStack_38[1] = 0x30d59;
  uVar18 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar18 = 4;
  }
  auStack_38[2] = 0x30d58;
  auStack_38[3] = 0x30d57;
  auStack_38[4] = 0x30d56;
  lVar21 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar18]);
  puVar25 = (undefined1 *)0x142c66198;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar26 = FUN_140014c70();
    FUN_140014510(uVar26,0x142c66198,0x1fe,lVar21);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  _DAT_142c65d74 = iVar16;
  cVar15 = FUN_141b4be90();
  if (cVar15 == '\0') {
    uVar24 = 0x30db3;
  }
  else if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
    uVar24 = 0x30db5;
  }
  else if (*(int *)(param_1 + 4) == 0) {
    uVar24 = 0x30db4;
  }
  else {
    uVar24 = 0x30db5;
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar19 = FUN_140014c70();
  FUN_140014c50(uVar19,auStack_274,0x2000,uVar24);
  puVar13 = auStack_4b8;
  puVar14 = (undefined8 *)&uStack_278;
  do {
    puVar23 = puVar14;
    puVar20 = puVar13;
    uVar24 = puVar23[1];
    uVar19 = puVar23[2];
    uVar11 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar24;
    uVar24 = puVar23[4];
    uVar12 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar11;
    uVar19 = puVar23[6];
    uVar11 = puVar23[7];
    puVar20[4] = uVar24;
    puVar20[5] = uVar12;
    uVar24 = puVar23[8];
    uVar12 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar11;
    uVar19 = puVar23[10];
    uVar11 = puVar23[0xb];
    puVar20[8] = uVar24;
    puVar20[9] = uVar12;
    uVar24 = puVar23[0xc];
    uVar12 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar11;
    uVar19 = puVar23[0xe];
    uVar11 = puVar23[0xf];
    puVar20[0xc] = uVar24;
    puVar20[0xd] = uVar12;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar11;
    lVar17 = lVar17 + -1;
    puVar13 = puVar20 + 0x10;
    puVar14 = puVar23 + 0x10;
  } while (lVar17 != 0);
  uVar24 = puVar23[0x11];
  iVar16 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar11 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar24;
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
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar16 != 0);
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_518);
  return;
}

