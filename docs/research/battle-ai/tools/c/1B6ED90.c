
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b6ed90(longlong param_1)

{
  uint uVar1;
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
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  longlong lVar20;
  undefined8 *puVar21;
  undefined8 uVar22;
  longlong *plVar23;
  longlong *plVar24;
  undefined1 *puVar25;
  longlong *plVar26;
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
  plVar24 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar16 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar23 = plVar24;
  if ((ushort)(uVar16 - 1) < 0x1450) {
    plVar26 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
    if ((plVar26 != (longlong *)0x0) &&
       (cVar15 = (**(code **)(*plVar26 + 0x48))(plVar26), cVar15 != '\0')) {
      plVar23 = (longlong *)plVar26[3];
    }
  }
  else {
    plVar26 = (longlong *)0x0;
  }
  if ((plVar23 != (longlong *)0x0) &&
     (cVar15 = (**(code **)(*plVar23 + 0x48))(plVar23), cVar15 != '\0')) {
    if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = **(uint **)(_DAT_142e98bc8 + 0x30);
      if ((_DAT_1434c8630 != 0) && (plVar24 = (longlong *)0x0, uVar1 < _DAT_1434c8660)) {
        plVar24 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; plVar24 != (longlong *)0x0; plVar24 = (longlong *)plVar24[1]) {
      plVar3 = (longlong *)*plVar24;
      if ((((plVar3 != (longlong *)0x0) &&
           (cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 != '\0')) &&
          ((longlong *)plVar3[0x3a] != (longlong *)0x0)) &&
         ((cVar15 = (**(code **)(*(longlong *)plVar3[0x3a] + 0x48))(), cVar15 != '\0' &&
          ((longlong *)plVar3[0x3a] == plVar23)))) {
        uStack_34 = 1;
        break;
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar17 = FUN_141b44550(plVar26);
  puVar25 = (undefined1 *)0x142c65d98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar17);
  }
  uVar22 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar22 = 0x30d66;
  }
  lVar17 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  puVar25 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar25 = 0;
    puVar25 = puVar25 + 1;
  }
  if (lVar17 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar17);
  }
  if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
    cVar15 = FUN_1416ac280();
  }
  if (cVar15 != '\0') {
    if ((_DAT_142e99c98 == 0) || (cVar15 = *(char *)(_DAT_142e99c98 + 0x188), cVar15 == -1)) {
      cVar15 = FUN_1416ac280();
    }
    if (cVar15 != '\x04') {
      if (*(int *)(param_1 + 4) == 0) {
        uVar22 = 0x30e38;
      }
      else {
        uVar22 = 0x30e39;
      }
      goto LAB_141b6efdc;
    }
  }
  uVar22 = 0x30e37;
LAB_141b6efdc:
  uVar22 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar22);
  uVar18 = FUN_140014c70();
  FUN_140014c50(uVar18,auStack_264,0x2000,uVar22);
  lVar17 = 4;
  puVar13 = auStack_4a8;
  puVar14 = (undefined8 *)&uStack_268;
  do {
    puVar21 = puVar14;
    puVar19 = puVar13;
    uVar22 = puVar21[1];
    uVar18 = puVar21[2];
    uVar11 = puVar21[3];
    *puVar19 = *puVar21;
    puVar19[1] = uVar22;
    uVar22 = puVar21[4];
    uVar12 = puVar21[5];
    puVar19[2] = uVar18;
    puVar19[3] = uVar11;
    uVar18 = puVar21[6];
    uVar11 = puVar21[7];
    puVar19[4] = uVar22;
    puVar19[5] = uVar12;
    uVar22 = puVar21[8];
    uVar12 = puVar21[9];
    puVar19[6] = uVar18;
    puVar19[7] = uVar11;
    uVar18 = puVar21[10];
    uVar11 = puVar21[0xb];
    puVar19[8] = uVar22;
    puVar19[9] = uVar12;
    uVar22 = puVar21[0xc];
    uVar12 = puVar21[0xd];
    puVar19[10] = uVar18;
    puVar19[0xb] = uVar11;
    uVar18 = puVar21[0xe];
    uVar11 = puVar21[0xf];
    puVar19[0xc] = uVar22;
    puVar19[0xd] = uVar12;
    puVar19[0xe] = uVar18;
    puVar19[0xf] = uVar11;
    lVar17 = lVar17 + -1;
    puVar13 = puVar19 + 0x10;
    puVar14 = puVar21 + 0x10;
  } while (lVar17 != 0);
  uVar22 = puVar21[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar18 = puVar21[0x12];
  uVar11 = puVar21[0x13];
  puVar19[0x10] = puVar21[0x10];
  puVar19[0x11] = uVar22;
  uVar27 = *(undefined4 *)(puVar21 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar5 = *(undefined4 *)(puVar21 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar19[0x12] = uVar18;
  puVar19[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar21 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar9 = *(undefined4 *)(puVar21 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar19 + 0x14) = uVar27;
  *(undefined4 *)((longlong)puVar19 + 0xa4) = uVar4;
  *(undefined4 *)(puVar19 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar19 + 0xac) = uVar6;
  *(undefined4 *)(puVar19 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar19 + 0xb4) = uVar8;
  *(undefined4 *)(puVar19 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar19 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_4d8);
  return;
}

