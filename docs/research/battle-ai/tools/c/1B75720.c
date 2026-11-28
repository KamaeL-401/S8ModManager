
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b75720(longlong param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  char cVar5;
  ushort uVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong lVar11;
  undefined8 *puVar12;
  undefined8 uVar13;
  uint uVar14;
  longlong *plVar15;
  longlong *plVar16;
  undefined1 *puVar17;
  longlong *plVar18;
  longlong *plVar19;
  longlong *plVar20;
  undefined4 uVar21;
  undefined1 auStack_528 [32];
  longlong lStack_508;
  longlong lStack_500;
  longlong *plStack_4f8;
  longlong *plStack_4f0;
  undefined8 uStack_4e0;
  undefined8 auStack_4d8 [72];
  undefined4 uStack_298;
  undefined2 auStack_294 [280];
  undefined4 uStack_64;
  undefined2 uStack_60;
  undefined4 uStack_5c;
  ulonglong uStack_38;
  
  uStack_4e0 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_528;
  uStack_298 = 100000;
  plVar15 = (longlong *)0x0;
  auStack_294[0] = 0;
  uStack_64 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  lStack_508 = param_1;
  uVar6 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar16 = plVar15;
  if ((ushort)(uVar6 - 1) < 0x1450) {
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar6 * 8);
    if ((plVar20 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) {
      plVar16 = (longlong *)plVar20[3];
    }
  }
  else {
    plVar20 = (longlong *)0x0;
  }
  uVar6 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
  plVar19 = plVar15;
  if ((ushort)(uVar6 - 1) < 0x1450) {
    plVar18 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar6 * 8);
    if ((plVar18 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar5 != '\0')) {
      plVar19 = (longlong *)plVar18[3];
    }
  }
  else {
    plVar18 = (longlong *)0x0;
  }
  if ((plVar16 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar5 != '\0')) {
    FUN_1417110d0(plVar16,&lStack_500);
LAB_141b75840:
    param_1 = lStack_508;
    if (plStack_4f8 != (longlong *)0x0) {
      plVar16 = (longlong *)*plStack_4f8;
      if ((plVar16 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar5 != '\0')) {
        uVar14 = 0;
        plVar16 = plVar16 + 4;
        do {
          plVar10 = (longlong *)*plVar16;
          if ((plVar10 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0')) {
            if (((longlong *)plVar10[0x12] == (longlong *)0x0) ||
               (cVar5 = (**(code **)(*(longlong *)plVar10[0x12] + 0x48))(), cVar5 == '\0')) {
              plVar10 = (longlong *)0x0;
            }
            else {
              plVar10 = *(longlong **)(plVar10[0x12] + 0x10);
            }
            if (plVar10 == plVar19) {
              plVar15 = (longlong *)0x1;
            }
            uStack_64 = SUB84(plVar15,0);
          }
          uVar14 = uVar14 + 1;
          plVar16 = plVar16 + 1;
        } while (uVar14 < 6);
      }
      do {
        plStack_4f8 = (longlong *)plStack_4f8[1];
        if (plStack_4f8 == plStack_4f0) break;
        cVar5 = (**(code **)(lStack_500 + 8))(&lStack_500);
      } while (cVar5 == '\0');
      goto LAB_141b75840;
    }
  }
  FUN_141720240(&DAT_142c64650);
  lVar7 = FUN_141b44550(plVar20);
  puVar17 = (undefined1 *)0x142c65d98;
  for (lVar11 = 0x200; lVar11 != 0; lVar11 = lVar11 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  if (lVar7 != 0) {
    FUN_140014c70();
    uVar21 = FUN_140014c70();
    FUN_140014510(uVar21,0x142c65d98,0x1fe,lVar7);
  }
  lVar7 = FUN_141b44550(plVar18);
  puVar17 = (undefined1 *)0x142c65f98;
  for (lVar11 = 0x200; lVar11 != 0; lVar11 = lVar11 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  if (lVar7 != 0) {
    FUN_140014c70();
    uVar21 = FUN_140014c70();
    FUN_140014510(uVar21,0x142c65f98,0x1fe,lVar7);
  }
  if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
    cVar5 = FUN_1416ac280();
  }
  if (cVar5 == '\x02') {
LAB_141b759e5:
    uVar13 = 0x30d6d;
    if (*(int *)(param_1 + 4) != 0) {
      uVar13 = 0x30d6e;
    }
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
      cVar5 = FUN_1416ac280();
    }
    if (cVar5 == '\x03') goto LAB_141b759e5;
    uVar13 = 0x30d67;
    if (*(int *)(param_1 + 4) != 0) {
      uVar13 = 0x30d68;
    }
  }
  lVar7 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar13);
  puVar17 = (undefined1 *)0x142c66198;
  for (lVar11 = 0x200; lVar11 != 0; lVar11 = lVar11 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  if (lVar7 != 0) {
    FUN_140014c70();
    uVar21 = FUN_140014c70();
    FUN_140014510(uVar21,0x142c66198,0x1fe,lVar7);
  }
  if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
    cVar5 = FUN_1416ac280();
  }
  if (cVar5 != '\0') {
    if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
      cVar5 = FUN_1416ac280();
    }
    if (cVar5 != '\x04') {
      if (*(int *)(param_1 + 4) == 0) {
        uVar13 = 0x30e11;
      }
      else {
        uVar13 = 0x30e12;
      }
      goto LAB_141b75ab8;
    }
  }
  uVar13 = 0x30e10;
LAB_141b75ab8:
  uVar13 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar13);
  uVar8 = FUN_140014c70();
  FUN_140014c50(uVar8,auStack_294,0x2000,uVar13);
  lVar7 = 4;
  puVar3 = auStack_4d8;
  puVar4 = (undefined8 *)&uStack_298;
  do {
    puVar12 = puVar4;
    puVar9 = puVar3;
    uVar13 = puVar12[1];
    *puVar9 = *puVar12;
    puVar9[1] = uVar13;
    uVar13 = puVar12[3];
    puVar9[2] = puVar12[2];
    puVar9[3] = uVar13;
    uVar13 = puVar12[5];
    puVar9[4] = puVar12[4];
    puVar9[5] = uVar13;
    uVar13 = puVar12[7];
    puVar9[6] = puVar12[6];
    puVar9[7] = uVar13;
    uVar13 = puVar12[9];
    puVar9[8] = puVar12[8];
    puVar9[9] = uVar13;
    uVar13 = puVar12[0xb];
    puVar9[10] = puVar12[10];
    puVar9[0xb] = uVar13;
    uVar13 = puVar12[0xd];
    puVar9[0xc] = puVar12[0xc];
    puVar9[0xd] = uVar13;
    uVar13 = puVar12[0xf];
    puVar9[0xe] = puVar12[0xe];
    puVar9[0xf] = uVar13;
    lVar7 = lVar7 + -1;
    puVar3 = puVar9 + 0x10;
    puVar4 = puVar12 + 0x10;
  } while (lVar7 != 0);
  uVar13 = puVar12[0x11];
  puVar9[0x10] = puVar12[0x10];
  puVar9[0x11] = uVar13;
  uVar13 = puVar12[0x13];
  puVar9[0x12] = puVar12[0x12];
  puVar9[0x13] = uVar13;
  uVar21 = *(undefined4 *)((longlong)puVar12 + 0xa4);
  uVar1 = *(undefined4 *)(puVar12 + 0x15);
  uVar2 = *(undefined4 *)((longlong)puVar12 + 0xac);
  *(undefined4 *)(puVar9 + 0x14) = *(undefined4 *)(puVar12 + 0x14);
  *(undefined4 *)((longlong)puVar9 + 0xa4) = uVar21;
  *(undefined4 *)(puVar9 + 0x15) = uVar1;
  *(undefined4 *)((longlong)puVar9 + 0xac) = uVar2;
  uVar21 = *(undefined4 *)((longlong)puVar12 + 0xb4);
  uVar1 = *(undefined4 *)(puVar12 + 0x17);
  uVar2 = *(undefined4 *)((longlong)puVar12 + 0xbc);
  *(undefined4 *)(puVar9 + 0x16) = *(undefined4 *)(puVar12 + 0x16);
  *(undefined4 *)((longlong)puVar9 + 0xb4) = uVar21;
  *(undefined4 *)(puVar9 + 0x17) = uVar1;
  *(undefined4 *)((longlong)puVar9 + 0xbc) = uVar2;
  FUN_141b46c80(_DAT_142e9c960,auStack_4d8,*(int *)(param_1 + 4) != 0);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_528);
  return;
}

