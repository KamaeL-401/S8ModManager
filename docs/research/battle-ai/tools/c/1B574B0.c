
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b574b0(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
  uint *puVar3;
  undefined8 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  longlong lVar15;
  char cVar16;
  ushort uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  undefined8 *puVar22;
  longlong lVar23;
  uint uVar24;
  undefined8 *puVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  puVar25 = (undefined8 *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uVar24 = 0;
  uStack_2c = 0;
  uStack_34 = 1;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((((ushort)(uVar17 - 1) < 0x1450) &&
      (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8),
      plVar2 != (longlong *)0x0)) &&
     (cVar16 = (**(code **)(*plVar2 + 0x48))(plVar2), lVar15 = _DAT_142e9c960, cVar16 != '\0')) {
    if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
      uVar24 = **(uint **)(_DAT_142e9c960 + 0x3a8);
    }
    lVar23 = (ulonglong)uVar24 * 0x58;
    puVar3 = *(uint **)(lVar23 + 0x250 + _DAT_142e9c960);
    if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar24 = *puVar3;
      if ((_DAT_1434c8630 != 0) && (puVar25 = (undefined8 *)0x0, uVar24 < _DAT_1434c8660)) {
        puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar24 * 8);
      }
    }
    do {
      if (puVar25 == (undefined8 *)0x0) break;
      puVar4 = (undefined8 *)puVar25[1];
      if ((longlong *)*puVar25 == plVar2) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        puVar5 = *(undefined4 **)(lVar23 + 0x250 + lVar15);
        if (puVar5 == (undefined4 *)0x0) {
          uVar27 = 0x14000;
        }
        else {
          uVar27 = *puVar5;
        }
        FUN_140010dd0(0x1434c8620,puVar25,uVar27);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        uStack_34 = 1;
      }
      lVar18 = func_0x00014001c520(lVar15 + 0x248 + lVar23);
      puVar25 = puVar4;
    } while (lVar18 != 0);
    lVar15 = _DAT_142e9c960;
    FUN_141720240(&DAT_142c64650);
    cVar16 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if (cVar16 == '\0') {
      lVar23 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar23 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
    }
    else {
      lVar23 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    }
    puVar26 = (undefined1 *)0x142c65d98;
    for (lVar18 = 0x200; lVar18 != 0; lVar18 = lVar18 + -1) {
      *puVar26 = 0;
      puVar26 = puVar26 + 1;
    }
    if (lVar23 != 0) {
      FUN_140014c70();
      uVar27 = FUN_140014c70();
      FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar23);
    }
    uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30da2);
    uVar20 = FUN_140014c70();
    FUN_140014c50(uVar20,auStack_264,0x2000,uVar19);
    lVar23 = 4;
    puVar25 = auStack_4a8;
    puVar4 = (undefined8 *)&uStack_268;
    do {
      puVar22 = puVar4;
      puVar21 = puVar25;
      uVar19 = puVar22[1];
      uVar20 = puVar22[2];
      uVar13 = puVar22[3];
      *puVar21 = *puVar22;
      puVar21[1] = uVar19;
      uVar19 = puVar22[4];
      uVar14 = puVar22[5];
      puVar21[2] = uVar20;
      puVar21[3] = uVar13;
      uVar20 = puVar22[6];
      uVar13 = puVar22[7];
      puVar21[4] = uVar19;
      puVar21[5] = uVar14;
      uVar19 = puVar22[8];
      uVar14 = puVar22[9];
      puVar21[6] = uVar20;
      puVar21[7] = uVar13;
      uVar20 = puVar22[10];
      uVar13 = puVar22[0xb];
      puVar21[8] = uVar19;
      puVar21[9] = uVar14;
      uVar19 = puVar22[0xc];
      uVar14 = puVar22[0xd];
      puVar21[10] = uVar20;
      puVar21[0xb] = uVar13;
      uVar20 = puVar22[0xe];
      uVar13 = puVar22[0xf];
      puVar21[0xc] = uVar19;
      puVar21[0xd] = uVar14;
      puVar21[0xe] = uVar20;
      puVar21[0xf] = uVar13;
      lVar23 = lVar23 + -1;
      puVar25 = puVar21 + 0x10;
      puVar4 = puVar22 + 0x10;
    } while (lVar23 != 0);
    uVar19 = puVar22[0x11];
    iVar1 = *(int *)(param_1 + 4);
    uVar20 = puVar22[0x12];
    uVar13 = puVar22[0x13];
    puVar21[0x10] = puVar22[0x10];
    puVar21[0x11] = uVar19;
    uVar27 = *(undefined4 *)(puVar22 + 0x14);
    uVar6 = *(undefined4 *)((longlong)puVar22 + 0xa4);
    uVar7 = *(undefined4 *)(puVar22 + 0x15);
    uVar8 = *(undefined4 *)((longlong)puVar22 + 0xac);
    puVar21[0x12] = uVar20;
    puVar21[0x13] = uVar13;
    uVar9 = *(undefined4 *)(puVar22 + 0x16);
    uVar10 = *(undefined4 *)((longlong)puVar22 + 0xb4);
    uVar11 = *(undefined4 *)(puVar22 + 0x17);
    uVar12 = *(undefined4 *)((longlong)puVar22 + 0xbc);
    *(undefined4 *)(puVar21 + 0x14) = uVar27;
    *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar6;
    *(undefined4 *)(puVar21 + 0x15) = uVar7;
    *(undefined4 *)((longlong)puVar21 + 0xac) = uVar8;
    *(undefined4 *)(puVar21 + 0x16) = uVar9;
    *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar10;
    *(undefined4 *)(puVar21 + 0x17) = uVar11;
    *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar12;
    FUN_141b46c80(lVar15,auStack_4a8,iVar1 != 0);
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

