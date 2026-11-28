
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b77960(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint *puVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  char cVar16;
  ushort uVar17;
  longlong lVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  longlong *plVar25;
  int iVar26;
  undefined1 *puVar27;
  uint uVar28;
  undefined4 uVar29;
  undefined1 auStack_518 [32];
  undefined *puStack_4f8;
  uint *puStack_4f0;
  longlong *plStack_4e8;
  longlong *plStack_4e0;
  longlong lStack_4d8;
  undefined8 uStack_4d0;
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  uint uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  longlong **pplStack_48;
  longlong **pplStack_40;
  undefined4 uStack_38;
  ulonglong uStack_30;
  
  uStack_4d0 = 0xfffffffffffffffe;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_518;
  uStack_288 = 100000;
  plVar25 = (longlong *)0x0;
  auStack_284[0] = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  puStack_4f8 = &UNK_14258bfe8;
  lStack_4d8 = param_1;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_4f0 = (uint *)0x0;
  }
  else {
    puStack_4f0 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar7 = puStack_4f0;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c8628 != 0) {
      FUN_140015010(0x1434c8620,*puVar7);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plStack_4e0 = plVar25;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plStack_4e0 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  bVar10 = FUN_141b45980(*(undefined4 *)(param_1 + 8));
  plStack_4e8 = plVar25;
  if ((byte)(bVar10 - 1) < 0x78) {
    if (0x78 < (ulonglong)bVar10) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plStack_4e8 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar10 * 8);
  }
  pplStack_48 = &plStack_4e0;
  pplStack_40 = &plStack_4e8;
  bVar10 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0xc),&puStack_4f8);
  bVar11 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0x10),&puStack_4f8);
  bVar12 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0x14),&puStack_4f8);
  bVar13 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0x18),&puStack_4f8);
  bVar14 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0x1c),&puStack_4f8);
  bVar15 = FUN_14064e3e0(&pplStack_48,*(undefined4 *)(param_1 + 0x20),&puStack_4f8);
  iVar26 = (uint)bVar10 + (uint)bVar11 + (uint)bVar12 + (uint)bVar13 + (uint)bVar14 + (uint)bVar15;
  iVar1 = *(int *)(param_1 + 0x24);
  iVar2 = *(int *)(param_1 + 0x28);
  if (iVar1 == 0) {
    uStack_54 = (uint)(iVar26 < iVar2);
  }
  else if (iVar1 == 1) {
    uStack_54 = (uint)(iVar26 <= iVar2);
  }
  else if (iVar1 == 2) {
    uStack_54 = (uint)(iVar26 == iVar2);
  }
  else if (iVar1 == 3) {
    uStack_54 = (uint)(iVar2 <= iVar26);
  }
  else if (iVar1 == 4) {
    uStack_54 = (uint)(iVar2 < iVar26);
  }
  else {
    uStack_54 = 0;
  }
  FUN_141720240(&DAT_142c64650);
  uVar24 = 0x30d67;
  if (*(int *)(param_1 + 4) != 0) {
    uVar24 = 0x30d68;
  }
  lVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar29 = FUN_140014c70();
    FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar18);
  }
  lVar18 = FUN_141b447c0(plStack_4e8);
  puVar27 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar29 = FUN_140014c70();
    FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar18);
  }
  pplStack_48 = (longlong **)0x30d4f00030d50;
  pplStack_40 = (longlong **)0x30d4d00030d4e;
  uStack_38 = 0x30d4c;
  uVar19 = (ulonglong)*(uint *)(param_1 + 0x24);
  if (4 < *(uint *)(param_1 + 0x24)) {
    uVar19 = 4;
  }
  lVar18 = FUN_14171cec0(&DAT_142c64650,*(undefined4 *)((longlong)&pplStack_48 + uVar19 * 4));
  puVar27 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar27 = 0;
    puVar27 = puVar27 + 1;
  }
  if (lVar18 != 0) {
    FUN_140014c70();
    uVar29 = FUN_140014c70();
    FUN_140014510(uVar29,0x142c65f98,0x1fe,lVar18);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x28);
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (plVar25 = (longlong *)0x0, *puVar7 < _DAT_1434c8660)) {
      plVar25 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
    }
  }
  if (plVar25 != (longlong *)0x0) {
    uVar28 = 2;
    do {
      plVar3 = (longlong *)*plVar25;
      if ((plVar3 != (longlong *)0x0) &&
         (cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar16 != '\0')) {
        cVar16 = (**(code **)(*plVar3 + 0x48))(plVar3);
        if (cVar16 == '\0') {
          lVar18 = _DAT_142c0a268;
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar18 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
            lVar18 = (ulonglong)
                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x139 + lVar18) +
                     lVar18;
          }
        }
        else {
          lVar18 = FUN_141b44ad0(plVar3);
        }
        if (uVar28 < 10) {
          puVar27 = (undefined1 *)((ulonglong)uVar28 * 0x200 + 0x142c65d98);
          for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
            *puVar27 = 0;
            puVar27 = puVar27 + 1;
          }
          if (lVar18 != 0) {
            FUN_140014c70();
            uVar29 = FUN_140014c70();
            FUN_140014510(uVar29,(ulonglong)uVar28 * 0x200 + 0x142c65d98,0x1fe,lVar18);
          }
        }
        uVar28 = uVar28 + 1;
      }
      plVar25 = (longlong *)plVar25[1];
      param_1 = lStack_4d8;
    } while (plVar25 != (longlong *)0x0);
  }
  lVar18 = 4;
  uVar24 = 0x30e4d;
  if (puVar7 == (uint *)0x0) {
    uVar28 = 0x14000;
  }
  else {
    uVar28 = *puVar7;
  }
  lVar22 = *(longlong *)(_DAT_1434c8648 + (ulonglong)uVar28 * 8);
  if (lVar22 != 2) {
    if (lVar22 == 3) {
      uVar24 = 0x30e4e;
    }
    else if (lVar22 == 4) {
      uVar24 = 0x30e4f;
    }
    else if (lVar22 == 5) {
      uVar24 = 0x30e50;
    }
    else if (lVar22 == 6) {
      uVar24 = 0x30e51;
    }
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar20 = FUN_140014c70();
  FUN_140014c50(uVar20,auStack_284,0x2000,uVar24);
  puVar8 = (undefined8 *)&uStack_288;
  puVar9 = auStack_4c8;
  do {
    puVar23 = puVar9;
    puVar21 = puVar8;
    uVar24 = puVar21[1];
    *puVar23 = *puVar21;
    puVar23[1] = uVar24;
    uVar24 = puVar21[3];
    puVar23[2] = puVar21[2];
    puVar23[3] = uVar24;
    uVar24 = puVar21[5];
    puVar23[4] = puVar21[4];
    puVar23[5] = uVar24;
    uVar24 = puVar21[7];
    puVar23[6] = puVar21[6];
    puVar23[7] = uVar24;
    uVar24 = puVar21[9];
    puVar23[8] = puVar21[8];
    puVar23[9] = uVar24;
    uVar24 = puVar21[0xb];
    puVar23[10] = puVar21[10];
    puVar23[0xb] = uVar24;
    uVar24 = puVar21[0xd];
    puVar23[0xc] = puVar21[0xc];
    puVar23[0xd] = uVar24;
    uVar24 = puVar21[0xf];
    puVar23[0xe] = puVar21[0xe];
    puVar23[0xf] = uVar24;
    lVar18 = lVar18 + -1;
    puVar8 = puVar21 + 0x10;
    puVar9 = puVar23 + 0x10;
  } while (lVar18 != 0);
  uVar24 = puVar21[0x11];
  puVar23[0x10] = puVar21[0x10];
  puVar23[0x11] = uVar24;
  uVar24 = puVar21[0x13];
  puVar23[0x12] = puVar21[0x12];
  puVar23[0x13] = uVar24;
  uVar29 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar5 = *(undefined4 *)(puVar21 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xac);
  *(undefined4 *)(puVar23 + 0x14) = *(undefined4 *)(puVar21 + 0x14);
  *(undefined4 *)((longlong)puVar23 + 0xa4) = uVar29;
  *(undefined4 *)(puVar23 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar23 + 0xac) = uVar6;
  uVar29 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar5 = *(undefined4 *)(puVar21 + 0x17);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar23 + 0x16) = *(undefined4 *)(puVar21 + 0x16);
  *(undefined4 *)((longlong)puVar23 + 0xb4) = uVar29;
  *(undefined4 *)(puVar23 + 0x17) = uVar5;
  *(undefined4 *)((longlong)puVar23 + 0xbc) = uVar6;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,*(int *)(param_1 + 4) != 0);
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar7);
    FUN_140015180(0x1434c8668,puVar7);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_518);
  return;
}

