
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b70da0(longlong param_1)

{
  uint uVar1;
  int iVar2;
  longlong *plVar3;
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
  longlong *plVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  char cVar17;
  ushort uVar18;
  longlong lVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  longlong *plVar25;
  longlong *plVar26;
  undefined1 *puVar27;
  longlong *plVar28;
  undefined4 uVar29;
  undefined1 auStack_508 [32];
  char acStack_4e8 [16];
  longlong *plStack_4d8;
  longlong *plStack_4d0;
  undefined2 uStack_4c8;
  char *pcStack_4c0;
  undefined8 uStack_4b8;
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_508;
  plVar28 = (longlong *)0x0;
  uStack_268 = 100000;
  auStack_264[0] = 0;
  uStack_30 = 0;
  uStack_34 = 0;
  uStack_2c = 0;
  uVar18 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  if ((((ushort)(uVar18 - 1) < 0x1450) &&
      (plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar18 * 8),
      plVar3 != (longlong *)0x0)) &&
     (cVar17 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar17 != '\0')) {
    plVar14 = plVar28;
    plVar26 = plVar28;
    if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = **(uint **)(_DAT_142e98bc8 + 0x30);
      if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
        plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
      plVar4 = (longlong *)*plVar14;
      plVar25 = plVar28;
      if ((plVar4 != (longlong *)0x0) &&
         (cVar17 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar17 != '\0')) {
        plVar25 = (longlong *)plVar4[0x18];
      }
      if ((plVar25 != (longlong *)0x0) &&
         (cVar17 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar17 != '\0')) {
        pcStack_4c0 = acStack_4e8;
        uStack_4c8 = 1;
        uStack_4b8 = 0;
        plStack_4d8 = plVar25;
        plStack_4d0 = plVar3;
        FUN_14178f7d0(&plStack_4d8);
        if (((acStack_4e8[0] - 1U & 0xfc) == 0) && (acStack_4e8[0] != '\x03')) {
          if ((int)plVar26 != 0) {
            uStack_34 = 0;
            break;
          }
          plVar26 = (longlong *)0x1;
          uStack_34 = 1;
        }
      }
    }
    FUN_141720240(&DAT_142c64650);
    lVar19 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
    puVar27 = (undefined1 *)0x142c65d98;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar19 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65d98,0x1fe,lVar19);
    }
    if ((_DAT_142e99c98 == 0) || (cVar17 = *(char *)(_DAT_142e99c98 + 0x188), cVar17 == -1)) {
      cVar17 = FUN_1416ac280();
    }
    if (cVar17 == '\x01') {
      uVar24 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar24 = 0x30d68;
      }
    }
    else {
      uVar24 = 0x30d65;
      if (*(int *)(param_1 + 4) != 0) {
        uVar24 = 0x30d66;
      }
    }
    lVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
    puVar27 = (undefined1 *)0x142c65f98;
    for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
      *puVar27 = 0;
      puVar27 = puVar27 + 1;
    }
    if (lVar19 != 0) {
      FUN_140014c70();
      uVar29 = FUN_140014c70();
      FUN_140014510(uVar29,0x142c65f98,0x1fe,lVar19);
    }
    uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e58);
    uVar20 = FUN_140014c70();
    FUN_140014c50(uVar20,auStack_264,0x2000,uVar24);
    lVar19 = 4;
    puVar15 = auStack_4a8;
    puVar16 = (undefined8 *)&uStack_268;
    do {
      puVar23 = puVar16;
      puVar21 = puVar15;
      uVar24 = puVar23[1];
      uVar20 = puVar23[2];
      uVar12 = puVar23[3];
      *puVar21 = *puVar23;
      puVar21[1] = uVar24;
      uVar24 = puVar23[4];
      uVar13 = puVar23[5];
      puVar21[2] = uVar20;
      puVar21[3] = uVar12;
      uVar20 = puVar23[6];
      uVar12 = puVar23[7];
      puVar21[4] = uVar24;
      puVar21[5] = uVar13;
      uVar24 = puVar23[8];
      uVar13 = puVar23[9];
      puVar21[6] = uVar20;
      puVar21[7] = uVar12;
      uVar20 = puVar23[10];
      uVar12 = puVar23[0xb];
      puVar21[8] = uVar24;
      puVar21[9] = uVar13;
      uVar24 = puVar23[0xc];
      uVar13 = puVar23[0xd];
      puVar21[10] = uVar20;
      puVar21[0xb] = uVar12;
      uVar20 = puVar23[0xe];
      uVar12 = puVar23[0xf];
      puVar21[0xc] = uVar24;
      puVar21[0xd] = uVar13;
      puVar21[0xe] = uVar20;
      puVar21[0xf] = uVar12;
      lVar19 = lVar19 + -1;
      puVar15 = puVar21 + 0x10;
      puVar16 = puVar23 + 0x10;
    } while (lVar19 != 0);
    uVar24 = puVar23[0x11];
    iVar2 = *(int *)(param_1 + 4);
    uVar20 = puVar23[0x12];
    uVar12 = puVar23[0x13];
    puVar21[0x10] = puVar23[0x10];
    puVar21[0x11] = uVar24;
    uVar29 = *(undefined4 *)(puVar23 + 0x14);
    uVar5 = *(undefined4 *)((longlong)puVar23 + 0xa4);
    uVar6 = *(undefined4 *)(puVar23 + 0x15);
    uVar7 = *(undefined4 *)((longlong)puVar23 + 0xac);
    puVar21[0x12] = uVar20;
    puVar21[0x13] = uVar12;
    uVar8 = *(undefined4 *)(puVar23 + 0x16);
    uVar9 = *(undefined4 *)((longlong)puVar23 + 0xb4);
    uVar10 = *(undefined4 *)(puVar23 + 0x17);
    uVar11 = *(undefined4 *)((longlong)puVar23 + 0xbc);
    *(undefined4 *)(puVar21 + 0x14) = uVar29;
    *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar5;
    *(undefined4 *)(puVar21 + 0x15) = uVar6;
    *(undefined4 *)((longlong)puVar21 + 0xac) = uVar7;
    *(undefined4 *)(puVar21 + 0x16) = uVar8;
    *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar9;
    *(undefined4 *)(puVar21 + 0x17) = uVar10;
    *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar11;
    FUN_141b46c80(_DAT_142e9c960,auStack_4a8,iVar2 != 0);
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_508);
  return;
}

