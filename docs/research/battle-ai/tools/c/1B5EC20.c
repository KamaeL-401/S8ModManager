
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5ec20(longlong param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  char cVar16;
  longlong lVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  uint uVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4e8 [48];
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined4 auStack_38 [6];
  ulonglong uStack_20;
  
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_4e8;
  uStack_278 = 100000;
  auStack_274[0] = 0;
  uStack_40 = 0;
  plVar4 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uVar25 = 0;
  uStack_3c = 0;
  if ((plVar4 == (longlong *)0x0) ||
     (cVar16 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar16 == '\0')) goto LAB_141b5ef54;
  iVar1 = *(int *)(param_1 + 8);
  iVar2 = *(int *)(param_1 + 0xc);
  iVar3 = (int)plVar4[0x60];
  if (iVar1 == 0) {
    uVar25 = (uint)(iVar3 < iVar2);
  }
  else if (iVar1 == 1) {
    uVar25 = (uint)(iVar3 <= iVar2);
  }
  else if (iVar1 == 2) {
    uVar25 = (uint)(iVar3 == iVar2);
  }
  else if (iVar1 == 3) {
    uVar25 = (uint)(iVar2 <= iVar3);
  }
  else if (iVar1 == 4) {
    uVar25 = (uint)(iVar2 < iVar3);
  }
  uStack_44 = uVar25;
  FUN_141720240(&DAT_142c64650);
  cVar16 = (**(code **)(*plVar4 + 0x48))(plVar4);
  if (cVar16 == '\0') {
    lVar17 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar17 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar17 = FUN_141b44e40(0x235b);
  }
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar17);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0xc);
  lVar17 = 4;
  auStack_38[0] = 0x30d50;
  uVar18 = (ulonglong)*(uint *)(param_1 + 8);
  if (4 < *(uint *)(param_1 + 8)) {
    uVar18 = 4;
  }
  auStack_38[1] = 0x30d4f;
  auStack_38[2] = 0x30d4e;
  auStack_38[3] = 0x30d4d;
  auStack_38[4] = 0x30d4c;
  lVar21 = FUN_14171cec0(&DAT_142c64650,auStack_38[uVar18]);
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar21);
  }
  _DAT_142c65d74 = iVar3;
  cVar16 = FUN_141b4be90();
  if (cVar16 == '\0') {
    uVar24 = 0x30e2e;
LAB_141b5ee79:
    uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
    uVar19 = FUN_140014c70();
    FUN_140014c50(uVar19,auStack_274,0x2000,uVar24);
  }
  else {
    iVar1 = *(int *)(param_1 + 8);
    if (iVar1 == 0) {
      uVar24 = 0x30e32;
      goto LAB_141b5ee79;
    }
    if (iVar1 == 1) {
      uVar24 = 0x30e31;
      goto LAB_141b5ee79;
    }
    if (iVar1 == 3) {
      uVar24 = 0x30e30;
      goto LAB_141b5ee79;
    }
    if (iVar1 == 4) {
      uVar24 = 0x30e2f;
      goto LAB_141b5ee79;
    }
  }
  puVar14 = auStack_4b8;
  puVar15 = (undefined8 *)&uStack_278;
  do {
    puVar23 = puVar15;
    puVar20 = puVar14;
    uVar24 = puVar23[1];
    uVar19 = puVar23[2];
    uVar12 = puVar23[3];
    *puVar20 = *puVar23;
    puVar20[1] = uVar24;
    uVar24 = puVar23[4];
    uVar13 = puVar23[5];
    puVar20[2] = uVar19;
    puVar20[3] = uVar12;
    uVar19 = puVar23[6];
    uVar12 = puVar23[7];
    puVar20[4] = uVar24;
    puVar20[5] = uVar13;
    uVar24 = puVar23[8];
    uVar13 = puVar23[9];
    puVar20[6] = uVar19;
    puVar20[7] = uVar12;
    uVar19 = puVar23[10];
    uVar12 = puVar23[0xb];
    puVar20[8] = uVar24;
    puVar20[9] = uVar13;
    uVar24 = puVar23[0xc];
    uVar13 = puVar23[0xd];
    puVar20[10] = uVar19;
    puVar20[0xb] = uVar12;
    uVar19 = puVar23[0xe];
    uVar12 = puVar23[0xf];
    puVar20[0xc] = uVar24;
    puVar20[0xd] = uVar13;
    puVar20[0xe] = uVar19;
    puVar20[0xf] = uVar12;
    lVar17 = lVar17 + -1;
    puVar14 = puVar20 + 0x10;
    puVar15 = puVar23 + 0x10;
  } while (lVar17 != 0);
  uVar24 = puVar23[0x11];
  iVar1 = *(int *)(param_1 + 4);
  uVar19 = puVar23[0x12];
  uVar12 = puVar23[0x13];
  puVar20[0x10] = puVar23[0x10];
  puVar20[0x11] = uVar24;
  uVar27 = *(undefined4 *)(puVar23 + 0x14);
  uVar5 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar6 = *(undefined4 *)(puVar23 + 0x15);
  uVar7 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar20[0x12] = uVar19;
  puVar20[0x13] = uVar12;
  uVar8 = *(undefined4 *)(puVar23 + 0x16);
  uVar9 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar10 = *(undefined4 *)(puVar23 + 0x17);
  uVar11 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar20 + 0x14) = uVar27;
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar5;
  *(undefined4 *)(puVar20 + 0x15) = uVar6;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar7;
  *(undefined4 *)(puVar20 + 0x16) = uVar8;
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar9;
  *(undefined4 *)(puVar20 + 0x17) = uVar10;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar11;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,iVar1 != 0);
LAB_141b5ef54:
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_4e8);
  return;
}

