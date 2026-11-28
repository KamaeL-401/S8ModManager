
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5b280(longlong param_1)

{
  longlong *plVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  char cVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  ushort uVar16;
  undefined8 uVar17;
  undefined8 *puVar18;
  longlong lVar19;
  undefined8 *puVar20;
  longlong lVar21;
  undefined8 uVar22;
  longlong *plVar23;
  undefined1 *puVar24;
  uint uVar25;
  undefined4 uVar26;
  undefined1 auStack_508 [32];
  longlong **pplStack_4e8;
  undefined *puStack_4e0;
  uint *puStack_4d8;
  longlong *plStack_4d0;
  longlong lStack_4c8;
  undefined8 uStack_4c0;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  uint uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_4c0 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_508;
  uStack_278 = 100000;
  plVar23 = (longlong *)0x0;
  auStack_274[0] = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  plStack_4d0 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  lStack_4c8 = param_1;
  if ((plStack_4d0 != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*plStack_4d0 + 0x48))(), cVar7 != '\0')) {
    puStack_4e0 = &UNK_14258c028;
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
    pplStack_4e8 = &plStack_4d0;
    bVar8 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0xc),&puStack_4e0);
    bVar9 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x10),&puStack_4e0);
    bVar10 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x14),&puStack_4e0);
    bVar11 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x18),&puStack_4e0);
    bVar12 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x1c),&puStack_4e0);
    bVar13 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x20),&puStack_4e0);
    bVar14 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x24),&puStack_4e0);
    bVar15 = FUN_14064e5b0(&pplStack_4e8,*(undefined4 *)(param_1 + 0x28),&puStack_4e0);
    uVar25 = (uint)bVar8 + (uint)bVar9 + (uint)bVar10 + (uint)bVar11 + (uint)bVar12 + (uint)bVar13 +
             (uint)bVar14 + (uint)bVar15;
    uStack_44 = (uint)(*(uint *)(param_1 + 8) <= uVar25);
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)plStack_4d0[1];
    lVar21 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar21 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar21 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x125 + lVar21) +
               lVar21;
    }
    puVar24 = (undefined1 *)0x142c65d98;
    for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar21 != 0) {
      FUN_140014c70();
      uVar26 = FUN_140014c70();
      FUN_140014510(uVar26,0x142c65d98,0x1fe,lVar21);
    }
    uVar22 = 0x30d67;
    if (*(int *)(param_1 + 4) != 0) {
      uVar22 = 0x30d68;
    }
    lVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
    puVar24 = (undefined1 *)0x142c65f98;
    for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
      *puVar24 = 0;
      puVar24 = puVar24 + 1;
    }
    if (lVar21 != 0) {
      FUN_140014c70();
      uVar26 = FUN_140014c70();
      FUN_140014510(uVar26,0x142c65f98,0x1fe,lVar21);
    }
    _DAT_142c65d70 = *(undefined4 *)(param_1 + 8);
    if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (plVar23 = (longlong *)0x0, *puVar4 < _DAT_1434c8660)) {
        plVar23 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
      }
    }
    _DAT_142c65d74 = uVar25;
    if (plVar23 != (longlong *)0x0) {
      uVar25 = 2;
      do {
        plVar1 = (longlong *)*plVar23;
        if (((plVar1 != (longlong *)0x0) &&
            (cVar7 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar7 != '\0')) && ((int)uVar25 < 10)) {
          uVar16 = *(short *)((longlong)plVar1 + 10) + 0x3196;
          lVar21 = _DAT_142c0a268;
          if (((uVar16 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
             (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
            lVar21 = (ulonglong)
                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar16 +
                              (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
                     (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
          }
          if (uVar25 < 10) {
            puVar24 = (undefined1 *)((ulonglong)uVar25 * 0x200 + 0x142c65d98);
            for (lVar19 = 0x200; lVar19 != 0; lVar19 = lVar19 + -1) {
              *puVar24 = 0;
              puVar24 = puVar24 + 1;
            }
            if (lVar21 != 0) {
              FUN_140014c70();
              uVar26 = FUN_140014c70();
              FUN_140014510(uVar26,(ulonglong)uVar25 * 0x200 + 0x142c65d98,0x1fe,lVar21);
            }
          }
          uVar25 = uVar25 + 1;
        }
        plVar23 = (longlong *)plVar23[1];
        param_1 = lStack_4c8;
      } while (plVar23 != (longlong *)0x0);
    }
    uVar22 = 0x30e5c;
    if (puVar4 == (uint *)0x0) {
      uVar25 = 0x14000;
    }
    else {
      uVar25 = *puVar4;
    }
    switch(*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar25 * 8)) {
    case 2:
      uVar22 = 0x30e5d;
      break;
    case 3:
      uVar22 = 0x30e5e;
      break;
    case 4:
      uVar22 = 0x30e5f;
      break;
    case 5:
      uVar22 = 0x30e60;
      break;
    case 6:
      uVar22 = 0x30e61;
      break;
    case 7:
      uVar22 = 0x30e62;
      break;
    case 8:
      uVar22 = 0x30e63;
    }
    uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
    uVar17 = FUN_140014c70();
    FUN_140014c50(uVar17,auStack_274,0x2000,uVar22);
    lVar21 = 4;
    puVar5 = (undefined8 *)&uStack_278;
    puVar6 = auStack_4b8;
    do {
      puVar20 = puVar6;
      puVar18 = puVar5;
      uVar22 = puVar18[1];
      *puVar20 = *puVar18;
      puVar20[1] = uVar22;
      uVar22 = puVar18[3];
      puVar20[2] = puVar18[2];
      puVar20[3] = uVar22;
      uVar22 = puVar18[5];
      puVar20[4] = puVar18[4];
      puVar20[5] = uVar22;
      uVar22 = puVar18[7];
      puVar20[6] = puVar18[6];
      puVar20[7] = uVar22;
      uVar22 = puVar18[9];
      puVar20[8] = puVar18[8];
      puVar20[9] = uVar22;
      uVar22 = puVar18[0xb];
      puVar20[10] = puVar18[10];
      puVar20[0xb] = uVar22;
      uVar22 = puVar18[0xd];
      puVar20[0xc] = puVar18[0xc];
      puVar20[0xd] = uVar22;
      uVar22 = puVar18[0xf];
      puVar20[0xe] = puVar18[0xe];
      puVar20[0xf] = uVar22;
      lVar21 = lVar21 + -1;
      puVar5 = puVar18 + 0x10;
      puVar6 = puVar20 + 0x10;
    } while (lVar21 != 0);
    uVar22 = puVar18[0x11];
    puVar20[0x10] = puVar18[0x10];
    puVar20[0x11] = uVar22;
    uVar22 = puVar18[0x13];
    puVar20[0x12] = puVar18[0x12];
    puVar20[0x13] = uVar22;
    uVar26 = *(undefined4 *)((longlong)puVar18 + 0xa4);
    uVar2 = *(undefined4 *)(puVar18 + 0x15);
    uVar3 = *(undefined4 *)((longlong)puVar18 + 0xac);
    *(undefined4 *)(puVar20 + 0x14) = *(undefined4 *)(puVar18 + 0x14);
    *(undefined4 *)((longlong)puVar20 + 0xa4) = uVar26;
    *(undefined4 *)(puVar20 + 0x15) = uVar2;
    *(undefined4 *)((longlong)puVar20 + 0xac) = uVar3;
    uVar26 = *(undefined4 *)((longlong)puVar18 + 0xb4);
    uVar2 = *(undefined4 *)(puVar18 + 0x17);
    uVar3 = *(undefined4 *)((longlong)puVar18 + 0xbc);
    *(undefined4 *)(puVar20 + 0x16) = *(undefined4 *)(puVar18 + 0x16);
    *(undefined4 *)((longlong)puVar20 + 0xb4) = uVar26;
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
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_508);
  return;
}

