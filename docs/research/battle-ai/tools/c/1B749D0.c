
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b749d0(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  char cVar9;
  ushort uVar10;
  longlong *plVar11;
  longlong lVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  longlong lVar17;
  longlong lVar18;
  undefined8 *puVar19;
  uint uVar20;
  int iVar21;
  longlong *plVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  uint uVar25;
  uint uVar26;
  longlong *plVar27;
  undefined4 uVar28;
  undefined1 auStack_518 [32];
  longlong *plStack_4f8;
  longlong *plStack_4f0;
  longlong lStack_4e8;
  undefined *puStack_4e0;
  uint *puStack_4d8;
  undefined8 uStack_4d0;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  uStack_4d0 = 0xfffffffffffffffe;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_288 = 100000;
  plVar27 = (longlong *)0x0;
  auStack_284[0] = 0;
  uStack_50 = 0;
  uVar26 = 0;
  uStack_4c = 0;
  lStack_4e8 = param_1;
  uVar10 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar22 = plVar27;
  if ((ushort)(uVar10 - 1) < 0x1450) {
    plVar23 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8);
    plStack_4f8 = plVar23;
    if ((plVar23 != (longlong *)0x0) &&
       (cVar9 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar9 != '\0')) {
      plVar22 = (longlong *)plVar23[3];
    }
  }
  else {
    plStack_4f8 = (longlong *)0x0;
  }
  puStack_4e0 = &UNK_142596880;
  plStack_4f0 = plVar22;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4d8 = (uint *)0x0;
  }
  else {
    puStack_4d8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar6 = puStack_4d8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar23 = (longlong *)(_DAT_142e98bc8 + 0x585528);
  uVar25 = 0x14000;
  if (plVar23 != (longlong *)(_DAT_142e98bc8 + 0x5855e0)) {
    do {
      plVar3 = (longlong *)*plVar23;
      if (((plVar3 != (longlong *)0x0) &&
          (cVar9 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar9 != '\0')) &&
         (*(char *)((longlong)plVar3 + 0x11) != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar6 == (uint *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar6;
        }
        plVar11 = (longlong *)FUN_140011050(0x1434c8620,uVar20,1);
        if (plVar11 != (longlong *)0x0) {
          *plVar11 = (longlong)plVar3;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      plVar23 = plVar23 + 1;
    } while (plVar23 != (longlong *)(_DAT_142e98bc8 + 0x5855e0));
  }
  plVar23 = plVar27;
  if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar20 = **(uint **)(_DAT_142e98bc8 + 0x10);
    if ((_DAT_1434c8630 != 0) && (uVar20 < _DAT_1434c8660)) {
      plVar23 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar20 * 8);
    }
  }
  for (; plVar23 != (longlong *)0x0; plVar23 = (longlong *)plVar23[1]) {
    plVar3 = (longlong *)*plVar23;
    if ((plVar3 != (longlong *)0x0) &&
       (cVar9 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar9 != '\0')) {
      plVar11 = plVar27;
      if (((longlong *)plVar3[0x12] != (longlong *)0x0) &&
         (cVar9 = (**(code **)(*(longlong *)plVar3[0x12] + 0x48))(), cVar9 != '\0')) {
        plVar11 = *(longlong **)(plVar3[0x12] + 0x10);
      }
      if (plVar11 != plVar22) {
        lVar12 = plVar3[3];
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar6 == (uint *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar6;
        }
        plVar22 = plVar27;
        if ((_DAT_1434c8630 != 0) && (uVar20 < _DAT_1434c8660)) {
          plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar20 * 8);
        }
        while (plVar22 != (longlong *)0x0) {
          if (*plVar22 == lVar12) {
            plVar3 = (longlong *)plVar22[1];
            FUN_140010dd0(0x1434c8620,plVar22,uVar20);
            plVar22 = plVar3;
          }
          else {
            plVar22 = (longlong *)plVar22[1];
          }
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    plVar22 = plStack_4f0;
    param_1 = lStack_4e8;
  }
  if (puVar6 != (uint *)0x0) {
    uVar25 = *puVar6;
  }
  iVar1 = *(int *)(param_1 + 0xc);
  iVar2 = *(int *)(param_1 + 0x10);
  iVar21 = (int)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar25 * 8);
  if (iVar1 == 0) {
    uVar26 = (uint)(iVar21 < iVar2);
  }
  else if (iVar1 == 1) {
    uVar26 = (uint)(iVar21 <= iVar2);
  }
  else if (iVar1 == 2) {
    uVar26 = (uint)(iVar21 == iVar2);
  }
  else if (iVar1 == 3) {
    uVar26 = (uint)(iVar2 <= iVar21);
  }
  else if (iVar1 == 4) {
    uVar26 = (uint)(iVar2 < iVar21);
  }
  uStack_54 = uVar26;
  FUN_141720240(&DAT_142c64650);
  lVar12 = FUN_141b44550(plStack_4f8);
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar17 = 0x200; lVar17 != 0; lVar17 = lVar17 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar12 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65d98,0x1fe,lVar12);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  auStack_48[0] = 0x30d50;
  auStack_48[1] = 0x30d4f;
  auStack_48[2] = 0x30d4e;
  auStack_48[3] = 0x30d4d;
  auStack_48[4] = 0x30d4c;
  lVar12 = 4;
  uVar13 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar13 = 4;
  }
  lVar17 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar13]);
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar28 = FUN_140014c70();
    FUN_140014510(uVar28,0x142c65f98,0x1fe,lVar17);
  }
  _DAT_142c65d74 = iVar21;
  uVar14 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e0a);
  uVar15 = FUN_140014c70();
  FUN_140014c50(uVar15,auStack_284,0x2000,uVar14);
  puVar7 = auStack_4c8;
  puVar8 = (undefined8 *)&uStack_288;
  do {
    puVar19 = puVar8;
    puVar16 = puVar7;
    uVar14 = puVar19[1];
    *puVar16 = *puVar19;
    puVar16[1] = uVar14;
    uVar14 = puVar19[3];
    puVar16[2] = puVar19[2];
    puVar16[3] = uVar14;
    uVar14 = puVar19[5];
    puVar16[4] = puVar19[4];
    puVar16[5] = uVar14;
    uVar14 = puVar19[7];
    puVar16[6] = puVar19[6];
    puVar16[7] = uVar14;
    uVar14 = puVar19[9];
    puVar16[8] = puVar19[8];
    puVar16[9] = uVar14;
    uVar14 = puVar19[0xb];
    puVar16[10] = puVar19[10];
    puVar16[0xb] = uVar14;
    uVar14 = puVar19[0xd];
    puVar16[0xc] = puVar19[0xc];
    puVar16[0xd] = uVar14;
    uVar14 = puVar19[0xf];
    puVar16[0xe] = puVar19[0xe];
    puVar16[0xf] = uVar14;
    lVar12 = lVar12 + -1;
    puVar7 = puVar16 + 0x10;
    puVar8 = puVar19 + 0x10;
  } while (lVar12 != 0);
  uVar14 = puVar19[0x11];
  puVar16[0x10] = puVar19[0x10];
  puVar16[0x11] = uVar14;
  uVar14 = puVar19[0x13];
  puVar16[0x12] = puVar19[0x12];
  puVar16[0x13] = uVar14;
  uVar28 = *(undefined4 *)((longlong)puVar19 + 0xa4);
  uVar4 = *(undefined4 *)(puVar19 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar19 + 0xac);
  *(undefined4 *)(puVar16 + 0x14) = *(undefined4 *)(puVar19 + 0x14);
  *(undefined4 *)((longlong)puVar16 + 0xa4) = uVar28;
  *(undefined4 *)(puVar16 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar16 + 0xac) = uVar5;
  uVar28 = *(undefined4 *)((longlong)puVar19 + 0xb4);
  uVar4 = *(undefined4 *)(puVar19 + 0x17);
  uVar5 = *(undefined4 *)((longlong)puVar19 + 0xbc);
  *(undefined4 *)(puVar16 + 0x16) = *(undefined4 *)(puVar19 + 0x16);
  *(undefined4 *)((longlong)puVar16 + 0xb4) = uVar28;
  *(undefined4 *)(puVar16 + 0x17) = uVar4;
  *(undefined4 *)((longlong)puVar16 + 0xbc) = uVar5;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,*(int *)(lStack_4e8 + 4) != 0);
  if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar6);
    FUN_140015180(0x1434c8668,puVar6);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_518);
  return;
}

