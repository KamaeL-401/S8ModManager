
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b78120(longlong param_1)

{
  longlong *plVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  char cVar14;
  ushort uVar15;
  longlong lVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  longlong *plVar22;
  int iVar23;
  undefined1 *puVar24;
  uint uVar25;
  bool bVar26;
  undefined4 uVar27;
  undefined1 auStack_508 [32];
  longlong lStack_4e8;
  undefined *puStack_4e0;
  uint *puStack_4d8;
  longlong lStack_4d0;
  undefined8 uStack_4c8;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_4c8 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_508;
  uStack_278 = 100000;
  plVar22 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  puStack_4e0 = &UNK_14258bfe8;
  lStack_4d0 = param_1;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4d8 = (uint *)0x0;
  }
  else {
    puStack_4d8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar4 = puStack_4d8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c8628 != 0) {
      FUN_140015010(0x1434c8620,*puVar4);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  lStack_4e8 = param_1;
  bVar7 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0xc),&puStack_4e0);
  bVar8 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x10),&puStack_4e0);
  bVar9 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x14),&puStack_4e0);
  bVar10 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x18),&puStack_4e0);
  bVar11 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x1c),&puStack_4e0);
  bVar12 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x20),&puStack_4e0);
  bVar13 = FUN_14064e1e0(&lStack_4e8,*(undefined4 *)(param_1 + 0x24),&puStack_4e0);
  iVar23 = (uint)bVar7 + (uint)bVar8 + (uint)bVar9 + (uint)bVar10 + (uint)bVar11 + (uint)bVar12 +
           (uint)bVar13;
  if (*(int *)(param_1 + 4) == 0) {
    if (puVar4 == (uint *)0x0) {
      uVar25 = 0x14000;
    }
    else {
      uVar25 = *puVar4;
    }
    bVar26 = iVar23 == *(int *)(_DAT_1434c8648 + (ulonglong)uVar25 * 8);
  }
  else {
    bVar26 = iVar23 != 0;
  }
  uStack_44 = (uint)bVar26;
  FUN_141720240(&DAT_142c64650);
  uVar21 = 0x30d67;
  if (*(int *)(param_1 + 4) != 0) {
    uVar21 = 0x30d68;
  }
  lVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  puVar24 = (undefined1 *)0x142c65d98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar16);
  }
  uVar15 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((((ushort)(uVar15 - 1) < 0x1450) &&
      (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar15 * 8),
      plVar1 != (longlong *)0x0)) &&
     (cVar14 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar14 != '\0')) {
    lVar16 = FUN_141b44550(plVar1);
  }
  else {
    lVar16 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar16 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + lVar16) +
               lVar16;
    }
  }
  puVar24 = (undefined1 *)0x142c65f98;
  for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
    *puVar24 = 0;
    puVar24 = puVar24 + 1;
  }
  if (lVar16 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar16);
  }
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (plVar22 = (longlong *)0x0, *puVar4 < _DAT_1434c8660)) {
      plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
    }
  }
  if (plVar22 != (longlong *)0x0) {
    uVar25 = 2;
    do {
      plVar1 = (longlong *)*plVar22;
      if ((plVar1 != (longlong *)0x0) &&
         (cVar14 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar14 != '\0')) {
        cVar14 = (**(code **)(*plVar1 + 0x48))(plVar1);
        if (cVar14 == '\0') {
          lVar16 = _DAT_142c0a268;
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar16 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
            lVar16 = (ulonglong)
                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 + lVar16) +
                     lVar16;
          }
        }
        else {
          lVar16 = FUN_141b44ad0(plVar1);
        }
        if (uVar25 < 10) {
          puVar24 = (undefined1 *)((ulonglong)uVar25 * 0x200 + 0x142c65d98);
          for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
            *puVar24 = 0;
            puVar24 = puVar24 + 1;
          }
          if (lVar16 != 0) {
            FUN_140014c70();
            uVar27 = FUN_140014c70();
            FUN_140014510(uVar27,(ulonglong)uVar25 * 0x200 + 0x142c65d98,0x1fe,lVar16);
          }
        }
        uVar25 = uVar25 + 1;
      }
      plVar22 = (longlong *)plVar22[1];
      param_1 = lStack_4d0;
    } while (plVar22 != (longlong *)0x0);
  }
  uVar25 = 0x14000;
  uVar21 = 0x30e00;
  if (puVar4 != (uint *)0x0) {
    uVar25 = *puVar4;
  }
  switch(*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar25 * 8)) {
  case 2:
    uVar21 = 0x30e01;
    break;
  case 3:
    uVar21 = 0x30e02;
    break;
  case 4:
    uVar21 = 0x30e03;
    break;
  case 5:
    uVar21 = 0x30e04;
    break;
  case 6:
    uVar21 = 0x30e05;
    break;
  case 7:
    uVar21 = 0x30e06;
  }
  uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar21);
  uVar17 = FUN_140014c70();
  FUN_140014c50(uVar17,auStack_274,0x2000,uVar21);
  lVar16 = 4;
  puVar5 = (undefined8 *)&uStack_278;
  puVar6 = auStack_4b8;
  do {
    puVar20 = puVar6;
    puVar18 = puVar5;
    uVar21 = puVar18[1];
    *puVar20 = *puVar18;
    puVar20[1] = uVar21;
    uVar21 = puVar18[3];
    puVar20[2] = puVar18[2];
    puVar20[3] = uVar21;
    uVar21 = puVar18[5];
    puVar20[4] = puVar18[4];
    puVar20[5] = uVar21;
    uVar21 = puVar18[7];
    puVar20[6] = puVar18[6];
    puVar20[7] = uVar21;
    uVar21 = puVar18[9];
    puVar20[8] = puVar18[8];
    puVar20[9] = uVar21;
    uVar21 = puVar18[0xb];
    puVar20[10] = puVar18[10];
    puVar20[0xb] = uVar21;
    uVar21 = puVar18[0xd];
    puVar20[0xc] = puVar18[0xc];
    puVar20[0xd] = uVar21;
    uVar21 = puVar18[0xf];
    puVar20[0xe] = puVar18[0xe];
    puVar20[0xf] = uVar21;
    lVar16 = lVar16 + -1;
    puVar5 = puVar18 + 0x10;
    puVar6 = puVar20 + 0x10;
  } while (lVar16 != 0);
  uVar21 = puVar18[0x11];
  puVar20[0x10] = puVar18[0x10];
  puVar20[0x11] = uVar21;
  uVar21 = puVar18[0x13];
  puVar20[0x12] = puVar18[0x12];
  puVar20[0x13] = uVar21;
  uVar27 = *(undefined4 *)((longlong)puVar18 + 0xa4);
  uVar2 = *(undefined4 *)(puVar18 + 0x15);
  uVar3 = *(undefined4 *)((longlong)puVar18 + 0xac);
  *(undefined4 *)(puVar20 + 0x14) = *(undefined4 *)(puVar18 + 0x14);
  *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar27;
  *(undefined4 *)(puVar20 + 0x15) = uVar2;
  *(undefined4 *)((longlong)puVar20 + 0xac) = uVar3;
  uVar27 = *(undefined4 *)((longlong)puVar18 + 0xb4);
  uVar2 = *(undefined4 *)(puVar18 + 0x17);
  uVar3 = *(undefined4 *)((longlong)puVar18 + 0xbc);
  *(undefined4 *)(puVar20 + 0x16) = *(undefined4 *)(puVar18 + 0x16);
  *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar27;
  *(undefined4 *)(puVar20 + 0x17) = uVar2;
  *(undefined4 *)((longlong)puVar20 + 0xbc) = uVar3;
  FUN_141b46c80(_DAT_142e9c960,auStack_4b8,*(int *)(param_1 + 4) != 0);
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar4);
    FUN_140015180(0x1434c8668,puVar4);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_508);
  return;
}

