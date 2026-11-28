
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b69450(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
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
  longlong *plVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  char cVar16;
  ushort uVar17;
  uint uVar18;
  longlong lVar19;
  ulonglong uVar20;
  undefined8 uVar21;
  undefined8 *puVar22;
  longlong *plVar23;
  longlong lVar24;
  longlong lVar25;
  undefined8 *puVar26;
  int iVar27;
  undefined8 uVar28;
  int iVar29;
  longlong *plVar30;
  undefined1 *puVar31;
  bool bVar32;
  undefined4 uVar33;
  undefined1 auStack_4f8 [32];
  longlong lStack_4d8;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  plVar30 = (longlong *)0x0;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  iVar29 = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if (((0x144f < (ushort)(uVar17 - 1)) ||
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8),
      plVar2 == (longlong *)0x0)) ||
     (cVar16 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar16 == '\0')) goto LAB_141b69a08;
  lStack_4d8 = _DAT_142e98bc8 + 0x72c8;
  plVar13 = plVar30;
  if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar18 = **(uint **)(_DAT_142e98bc8 + 0x40);
    if ((_DAT_1434c8630 != 0) && (uVar18 < _DAT_1434c8660)) {
      plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar18 * 8);
    }
  }
  for (; plVar13 != (longlong *)0x0; plVar13 = (longlong *)plVar13[1]) {
    plVar3 = (longlong *)*plVar13;
    if ((((plVar3 != (longlong *)0x0) &&
         (cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar16 != '\0')) &&
        ((plVar23 = (longlong *)plVar3[2], plVar23 != (longlong *)0x0 &&
         ((cVar16 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar16 != '\0' &&
          (2 < (byte)((char)plVar23[1] - 0xcU))))))) &&
       ((plVar23 = (longlong *)plVar3[2], plVar23 == (longlong *)0x0 ||
        ((cVar16 = (**(code **)(*plVar23 + 0x48))(), cVar16 == '\0' ||
         (*(char *)(plVar3[2] + 8) != '\v')))))) {
      if (((short)plVar2[1] == (short)plVar3[1]) ||
         ((uVar18 = func_0x000141706e30(), (int)uVar18 < 0 || (0x18bba3 < uVar18)))) {
        uVar20 = (ulonglong)plVar23 & 0xffffffffffffff00;
      }
      else {
        uVar20 = (ulonglong)*(byte *)((longlong)(int)uVar18 + 0xf0 + lStack_4d8);
      }
      cVar16 = FUN_1417b0ab0(uVar20);
      iVar29 = *(int *)(param_1 + 0xc);
      iVar1 = *(int *)(param_1 + 0x10);
      iVar27 = (int)cVar16;
      if (iVar29 == 0) {
        bVar32 = iVar27 < iVar1;
      }
      else if (iVar29 == 1) {
        bVar32 = iVar27 <= iVar1;
      }
      else if (iVar29 == 2) {
        bVar32 = iVar27 == iVar1;
      }
      else if (iVar29 == 3) {
        bVar32 = iVar1 <= iVar27;
      }
      else {
        if (iVar29 != 4) goto LAB_141b6965e;
        bVar32 = iVar1 < iVar27;
      }
      if (bVar32) {
        plVar30 = (longlong *)(ulonglong)((int)plVar30 + 1);
      }
    }
LAB_141b6965e:
    iVar29 = (int)plVar30;
  }
  if ((((longlong *)plVar2[2] == (longlong *)0x0) ||
      (cVar16 = (**(code **)(*(longlong *)plVar2[2] + 0x48))(), cVar16 == '\0')) ||
     (*(char *)(plVar2[2] + 8) != '\r')) {
    iVar1 = *(int *)(param_1 + 0x14);
    iVar27 = *(int *)(param_1 + 0x18);
    if (iVar1 == 0) {
      uStack_54 = (uint)(iVar29 < iVar27);
    }
    else if (iVar1 == 1) {
      uStack_54 = (uint)(iVar29 <= iVar27);
    }
    else if (iVar1 == 2) {
      uStack_54 = (uint)(iVar29 == iVar27);
    }
    else if (iVar1 == 3) {
      uStack_54 = (uint)(iVar27 <= iVar29);
    }
    else if (iVar1 == 4) {
      uStack_54 = (uint)(iVar27 < iVar29);
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar19 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  puVar31 = (undefined1 *)0x142c65d98;
  for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar33 = FUN_140014c70();
    FUN_140014510(uVar33,0x142c65d98,0x1fe,lVar19);
  }
  lVar19 = FUN_1417ba150(*(undefined1 *)(param_1 + 0x10));
  puVar31 = (undefined1 *)0x142c65f98;
  for (lVar24 = 0x200; lVar24 != 0; lVar24 = lVar24 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar33 = FUN_140014c70();
    FUN_140014510(uVar33,0x142c65f98,0x1fe,lVar19);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x18);
  lVar19 = 4;
  uVar18 = *(uint *)(param_1 + 0xc);
  uVar20 = (ulonglong)uVar18;
  auStack_48[0] = 0x30d50;
  auStack_48[1] = 0x30d4f;
  auStack_48[2] = 0x30d4e;
  auStack_48[3] = 0x30d4d;
  auStack_48[4] = 0x30d4c;
  if (uVar18 < 5) {
    lVar24 = _DAT_142c0a268;
    if (uVar18 != 2) goto LAB_141b697b9;
  }
  else {
    uVar20 = 4;
LAB_141b697b9:
    lVar24 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar20]);
  }
  puVar31 = (undefined1 *)0x142c66198;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar24 != 0) {
    FUN_140014c70();
    uVar33 = FUN_140014c70();
    FUN_140014510(uVar33,0x142c66198,0x1fe,lVar24);
  }
  auStack_48[0] = 0x30d50;
  auStack_48[1] = 0x30d4f;
  uVar20 = (ulonglong)*(uint *)(param_1 + 0x14);
  if (4 < *(uint *)(param_1 + 0x14)) {
    uVar20 = 4;
  }
  auStack_48[2] = 0x30d4e;
  auStack_48[3] = 0x30d4d;
  auStack_48[4] = 0x30d4c;
  lVar24 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar20]);
  puVar31 = (undefined1 *)0x142c66398;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  if (lVar24 != 0) {
    FUN_140014c70();
    uVar33 = FUN_140014c70();
    FUN_140014510(uVar33,0x142c66398,0x1fe,lVar24);
  }
  _DAT_142c65d74 = iVar29;
  if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
    cVar16 = FUN_1416ac280();
  }
  if (cVar16 == '\0') {
LAB_141b69922:
    uVar28 = 0x30e73;
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar16 = *(char *)(_DAT_142e99c98 + 0x188), cVar16 == -1)) {
      cVar16 = FUN_1416ac280();
    }
    if (cVar16 == '\x04') goto LAB_141b69922;
    if ((*(int *)(param_1 + 0xc) - 1U & 0xfffffffd) == 0) {
      uVar28 = 0x30e75;
    }
    else {
      uVar28 = 0x30e74;
    }
  }
  uVar28 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar28);
  uVar21 = FUN_140014c70();
  FUN_140014c50(uVar21,auStack_284,0x2000,uVar28);
  puVar14 = auStack_4c8;
  puVar15 = (undefined8 *)&uStack_288;
  do {
    puVar26 = puVar15;
    puVar22 = puVar14;
    uVar28 = puVar26[1];
    uVar21 = puVar26[2];
    uVar11 = puVar26[3];
    *puVar22 = *puVar26;
    puVar22[1] = uVar28;
    uVar28 = puVar26[4];
    uVar12 = puVar26[5];
    puVar22[2] = uVar21;
    puVar22[3] = uVar11;
    uVar21 = puVar26[6];
    uVar11 = puVar26[7];
    puVar22[4] = uVar28;
    puVar22[5] = uVar12;
    uVar28 = puVar26[8];
    uVar12 = puVar26[9];
    puVar22[6] = uVar21;
    puVar22[7] = uVar11;
    uVar21 = puVar26[10];
    uVar11 = puVar26[0xb];
    puVar22[8] = uVar28;
    puVar22[9] = uVar12;
    uVar28 = puVar26[0xc];
    uVar12 = puVar26[0xd];
    puVar22[10] = uVar21;
    puVar22[0xb] = uVar11;
    uVar21 = puVar26[0xe];
    uVar11 = puVar26[0xf];
    puVar22[0xc] = uVar28;
    puVar22[0xd] = uVar12;
    puVar22[0xe] = uVar21;
    puVar22[0xf] = uVar11;
    lVar19 = lVar19 + -1;
    puVar14 = puVar22 + 0x10;
    puVar15 = puVar26 + 0x10;
  } while (lVar19 != 0);
  uVar28 = puVar26[0x11];
  iVar29 = *(int *)(param_1 + 4);
  uVar21 = puVar26[0x12];
  uVar11 = puVar26[0x13];
  puVar22[0x10] = puVar26[0x10];
  puVar22[0x11] = uVar28;
  uVar33 = *(undefined4 *)(puVar26 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar26 + 0xa4);
  uVar5 = *(undefined4 *)(puVar26 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar26 + 0xac);
  puVar22[0x12] = uVar21;
  puVar22[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar26 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar26 + 0xb4);
  uVar9 = *(undefined4 *)(puVar26 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar26 + 0xbc);
  *(undefined4 *)(puVar22 + 0x14) = uVar33;
  *(undefined4 *)((longlong)puVar22 + 0xa4) = uVar4;
  *(undefined4 *)(puVar22 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar22 + 0xac) = uVar6;
  *(undefined4 *)(puVar22 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar22 + 0xb4) = uVar8;
  *(undefined4 *)(puVar22 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar22 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar29 != 0);
LAB_141b69a08:
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

