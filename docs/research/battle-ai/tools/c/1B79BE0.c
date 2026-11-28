
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b79be0(longlong param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  uint uVar16;
  ulonglong uVar17;
  longlong lVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  longlong *plVar24;
  longlong lVar25;
  uint uVar26;
  undefined1 *puVar27;
  bool bVar28;
  undefined4 uVar29;
  undefined1 auStack_4d8 [48];
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  uint uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  undefined4 auStack_28 [6];
  ulonglong uStack_10;
  
  uStack_10 = _DAT_142c03448 ^ (ulonglong)auStack_4d8;
  plVar24 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uVar26 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar16 = uVar26;
  plVar12 = plVar24;
  if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar1 = **(uint **)(_DAT_142e98bc8 + 0x30);
    if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
      plVar12 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
    }
  }
  while (plVar12 != (longlong *)0x0) {
    bVar28 = false;
    if ((longlong *)*plVar12 != (longlong *)0x0) {
      cVar15 = (**(code **)(*(longlong *)*plVar12 + 0x48))();
      bVar28 = cVar15 != '\0';
    }
    uVar16 = (uint)plVar24 + 1;
    if (!bVar28) {
      uVar16 = (uint)plVar24;
    }
    plVar24 = (longlong *)(ulonglong)uVar16;
    plVar12 = (longlong *)plVar12[1];
  }
  iVar2 = *(int *)(param_1 + 8);
  uVar1 = *(uint *)(param_1 + 0xc);
  if (iVar2 == 0) {
    uVar26 = (uint)((int)uVar16 < (int)uVar1);
  }
  else if (iVar2 == 1) {
    uVar26 = (uint)((int)uVar16 <= (int)uVar1);
  }
  else if (iVar2 == 2) {
    uVar26 = (uint)(uVar16 == uVar1);
  }
  else if (iVar2 == 3) {
    uVar26 = (uint)((int)uVar1 <= (int)uVar16);
  }
  else if (iVar2 == 4) {
    uVar26 = (uint)((int)uVar1 < (int)uVar16);
  }
  uStack_34 = uVar26;
  FUN_141720240(&DAT_142c64650);
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0xc);
  lVar25 = 4;
  auStack_28[0] = 0x30d50;
  uVar17 = (ulonglong)*(uint *)(param_1 + 8);
  if (4 < *(uint *)(param_1 + 8)) {
    uVar17 = 4;
  }
  auStack_28[1] = 0x30d4f;
  auStack_28[2] = 0x30d4e;
  auStack_28[3] = 0x30d4d;
  auStack_28[4] = 0x30d4c;
  lVar18 = FUN_14171cec0(&DAT_142c64650,auStack_28[uVar17]);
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
  uVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e0f);
  uVar20 = FUN_140014c70();
  FUN_140014c50(uVar20,auStack_264,0x2000,uVar19);
  puVar13 = (undefined8 *)&uStack_268;
  puVar14 = auStack_4a8;
  do {
    puVar23 = puVar14;
    puVar21 = puVar13;
    uVar19 = puVar21[1];
    uVar20 = puVar21[2];
    uVar10 = puVar21[3];
    *puVar23 = *puVar21;
    puVar23[1] = uVar19;
    uVar19 = puVar21[4];
    uVar11 = puVar21[5];
    puVar23[2] = uVar20;
    puVar23[3] = uVar10;
    uVar20 = puVar21[6];
    uVar10 = puVar21[7];
    puVar23[4] = uVar19;
    puVar23[5] = uVar11;
    uVar19 = puVar21[8];
    uVar11 = puVar21[9];
    puVar23[6] = uVar20;
    puVar23[7] = uVar10;
    uVar20 = puVar21[10];
    uVar10 = puVar21[0xb];
    puVar23[8] = uVar19;
    puVar23[9] = uVar11;
    uVar19 = puVar21[0xc];
    uVar11 = puVar21[0xd];
    puVar23[10] = uVar20;
    puVar23[0xb] = uVar10;
    uVar20 = puVar21[0xe];
    uVar10 = puVar21[0xf];
    puVar23[0xc] = uVar19;
    puVar23[0xd] = uVar11;
    puVar23[0xe] = uVar20;
    puVar23[0xf] = uVar10;
    lVar25 = lVar25 + -1;
    puVar13 = puVar21 + 0x10;
    puVar14 = puVar23 + 0x10;
  } while (lVar25 != 0);
  uVar19 = puVar21[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar20 = puVar21[0x12];
  uVar10 = puVar21[0x13];
  puVar23[0x10] = puVar21[0x10];
  puVar23[0x11] = uVar19;
  uVar29 = *(undefined4 *)(puVar21 + 0x14);
  uVar3 = *(undefined4 *)((longlong)puVar21 + 0xa4);
  uVar4 = *(undefined4 *)(puVar21 + 0x15);
  uVar5 = *(undefined4 *)((longlong)puVar21 + 0xac);
  puVar23[0x12] = uVar20;
  puVar23[0x13] = uVar10;
  uVar6 = *(undefined4 *)(puVar21 + 0x16);
  uVar7 = *(undefined4 *)((longlong)puVar21 + 0xb4);
  uVar8 = *(undefined4 *)(puVar21 + 0x17);
  uVar9 = *(undefined4 *)((longlong)puVar21 + 0xbc);
  *(undefined4 *)(puVar23 + 0x14) = uVar29;
  *(undefined4 *)((longlong)puVar23 + 0xa4) = uVar3;
  *(undefined4 *)(puVar23 + 0x15) = uVar4;
  *(undefined4 *)((longlong)puVar23 + 0xac) = uVar5;
  *(undefined4 *)(puVar23 + 0x16) = uVar6;
  *(undefined4 *)((longlong)puVar23 + 0xb4) = uVar7;
  *(undefined4 *)(puVar23 + 0x17) = uVar8;
  *(undefined4 *)((longlong)puVar23 + 0xbc) = uVar9;
  FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  FUN_1412286e0(uStack_10 ^ (ulonglong)auStack_4d8);
  return;
}

