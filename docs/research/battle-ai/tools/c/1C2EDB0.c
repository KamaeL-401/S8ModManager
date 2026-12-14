
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c2edb0(longlong param_1)

{
  short sVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  code *pcVar5;
  char cVar6;
  int iVar7;
  longlong lVar8;
  undefined8 *puVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  longlong *plVar13;
  short *psVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  undefined8 unaff_RBX;
  undefined1 **ppuVar17;
  undefined8 unaff_RSI;
  undefined4 *puVar18;
  uint uVar19;
  undefined8 unaff_RDI;
  undefined1 *puVar20;
  short *psVar21;
  ulonglong uVar22;
  longlong unaff_GS_OFFSET;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar23;
  undefined8 auStackX_8 [2];
  longlong alStackX_18 [2];
  undefined1 *apuStack_2480 [3];
  short asStack_2468 [4096];
  undefined1 auStack_468 [40];
  undefined8 uStack_440;
  undefined8 uStack_438;
  ulonglong uStack_430;
  undefined8 uStack_428;
  undefined8 uStack_420;
  undefined8 uStack_418;
  undefined8 uStack_410;
  undefined1 auStack_408 [88];
  undefined8 uStack_3b0;
  undefined8 uStack_3a8;
  undefined8 uStack_3a0;
  undefined8 uStack_398;
  undefined8 uStack_358;
  undefined4 uStack_350;
  undefined2 uStack_34c;
  undefined8 uStack_348;
  undefined1 auStack_338 [256];
  undefined1 auStack_238 [256];
  undefined1 auStack_138 [256];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x141c2edcc;
  lVar8 = FUN_141229490();
  lVar8 = -lVar8;
  apuStack_2480[2] = (undefined1 *)0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000024f0 + lVar8) = unaff_RBX;
  *(undefined8 *)(&stack0x000024f8 + lVar8) = unaff_RSI;
  *(undefined8 *)(&stack0x00002500 + lVar8) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar8);
  uVar19 = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar8) = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ee1a;
  puVar9 = (undefined8 *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
  *(undefined8 **)((longlong)alStackX_18 + lVar8) = puVar9;
  puVar2 = (undefined8 *)*puVar9;
  *puVar9 = puVar9;
  puVar9[1] = puVar9;
  *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
  while (puVar2 != puVar9) {
    puVar3 = (undefined8 *)*puVar2;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ee4f;
    FUN_1400b3de0(puVar2 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ee55;
    lVar10 = FUN_140014ed0();
    plVar4 = *(longlong **)(lVar10 + 0x28);
    pcVar5 = *(code **)(*plVar4 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ee62;
    (*pcVar5)(plVar4,puVar2);
    puVar2 = puVar3;
  }
  uStack_430 = uStack_430 & 0xffffffffffff0000;
  uStack_428 = 0;
  uStack_420 = 0;
  uStack_418 = 0;
  uStack_410._0_4_ = (uint)uStack_410 & 0xffffff00;
  uStack_410 = CONCAT44(0xffffffff,(uint)uStack_410);
  uStack_3b0 = 0;
  uStack_3a8 = 0;
  uStack_3a0 = 0;
  uStack_398 = 0;
  uStack_358 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2eebf;
  FUN_1400b3c30(auStack_408);
  psVar14 = asStack_2468;
  for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
    *(undefined1 *)psVar14 = 0;
    psVar14 = (short *)((longlong)psVar14 + 1);
  }
  puVar20 = auStack_468;
  for (lVar10 = 0x28; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar20 = 0;
    puVar20 = puVar20 + 1;
  }
  uStack_440 = 0;
  uStack_438 = 0;
  uStack_430 = uStack_430 & 0xffffffffffff0000;
  uStack_428 = 0;
  uStack_420 = 0;
  uStack_418 = 0;
  uStack_410._0_4_ = (uint)uStack_410 & 0xffffff00;
  uStack_410 = CONCAT44(0xffffffff,(uint)uStack_410);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ef1e;
  FUN_1400b3c30(auStack_408);
  uStack_350 = 0xffffffff;
  uStack_34c = 0;
  uStack_348 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ef40;
  FUN_1400b3d40(asStack_2468);
  *(undefined2 *)(&stack0x00000028 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000030 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000038 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000040 + lVar8) = 0;
  (&stack0x00000048)[lVar8] = 0;
  *(undefined4 *)(&stack0x0000004c + lVar8) = 0xffffffff;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ef6d;
  FUN_141720240(&DAT_142c64650);
  uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ef8e;
  uStack_438 = uStack_440;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2ef9f;
  uVar11 = FUN_14171cec0(&DAT_142c64650,0xbe6fb);
  psVar14 = asStack_2468;
  for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
    *(undefined1 *)psVar14 = 0;
    psVar14 = (short *)((longlong)psVar14 + 1);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2efc1;
  FUN_1417204c0(asStack_2468,uVar11,0xfff);
  uStack_430 = *(ulonglong *)(&stack0x00000028 + lVar8);
  uStack_428 = *(undefined8 *)(&stack0x00000030 + lVar8);
  uStack_420 = CONCAT44(*(undefined4 *)(&stack0x0000003c + lVar8),
                        *(undefined4 *)(&stack0x00000038 + lVar8));
  uStack_418 = CONCAT44(*(undefined4 *)(&stack0x00000044 + lVar8),
                        *(undefined4 *)(&stack0x00000040 + lVar8));
  uStack_410 = *(undefined8 *)(&stack0x00000048 + lVar8);
  puVar2 = (undefined8 *)puVar9[1];
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2effa;
  uVar11 = FUN_1400d41e0((int)uStack_410,puVar9,puVar2,asStack_2468);
  lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
  if (lVar10 == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f607;
    FUN_141227b78(&UNK_142575aa0);
    pcVar5 = (code *)swi(3);
    (*pcVar5)();
    return;
  }
  *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar10 + 1;
  puVar9[1] = uVar11;
  *puVar2 = uVar11;
  (&stack0xfffffffffffffff8)[lVar8] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f03c;
  FUN_1400b3e80((longlong)alStackX_18 + lVar8,0,0);
  puVar20 = auStack_338;
  for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar20 = 0;
    puVar20 = puVar20 + 1;
  }
  puVar20 = auStack_238;
  for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar20 = 0;
    puVar20 = puVar20 + 1;
  }
  apuStack_2480[0] = auStack_338;
  apuStack_2480[1] = auStack_238;
  *(undefined4 *)(&stack0x00000050 + lVar8) = 0x3aa8c;
  *(undefined4 *)(&stack0x00000054 + lVar8) = 0x3aa8d;
  lVar10 = **(longlong **)(unaff_GS_OFFSET + 0x58);
  ppuVar17 = apuStack_2480;
  puVar18 = (undefined4 *)(&stack0x00000050 + lVar8);
  do {
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f0ac;
    FUN_141720240(&DAT_142c64650);
    if (*(int *)(lVar10 + 4) < _DAT_142e99204) {
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f614;
      FUN_141228924(&DAT_142e99204);
      if (_DAT_142e99204 == -1) {
        *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f62d;
        FUN_141228cf0(&UNK_141fa7bf0);
        *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f639;
        FUN_1412288c4(&DAT_142e99204);
      }
    }
    uVar23 = *puVar18;
    pcVar5 = *(code **)(_DAT_142c64650 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f0cf;
    uVar11 = (*pcVar5)(&DAT_142c64650,uVar23);
    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = uVar11;
    puVar20 = *ppuVar17;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f0f0;
    FUN_140014c50(0x142e99208,puVar20,0x2000,&UNK_1420a0914);
    uVar19 = uVar19 + 1;
    puVar18 = puVar18 + 1;
    ppuVar17 = ppuVar17 + 1;
  } while (uVar19 < 2);
  puVar20 = auStack_138;
  for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar20 = 0;
    puVar20 = puVar20 + 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f11b;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f12c;
  uVar11 = FUN_14171cec0(&DAT_142c64650,0x3aa8b);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f134;
  uVar12 = FUN_140014c70();
  *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = uVar11;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f155;
  FUN_140014c50(uVar12,auStack_138,0x2000,&UNK_1420a090c);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f15a;
  lVar10 = FUN_140014ed0();
  plVar4 = *(longlong **)(lVar10 + 0x28);
  *(undefined4 *)(&stack0x00000050 + lVar8) = 0x37;
  uVar16 = 0;
  pcVar5 = *(code **)(*plVar4 + 0x28);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f17d;
  plVar13 = (longlong *)(*pcVar5)(plVar4,0x10,&stack0x00000050 + lVar8);
  *plVar13 = (longlong)auStack_338;
  plVar13[1] = (longlong)auStack_238;
  *(undefined8 *)((longlong)auStackX_8 + lVar8) = 0;
  *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f1b6;
  iVar7 = FUN_1417d8a00(plVar13,2,auStack_138,0);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f1bd;
  lVar10 = FUN_140014ed0();
  plVar4 = *(longlong **)(lVar10 + 0x28);
  pcVar5 = *(code **)(*plVar4 + 0x58);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f1ca;
  (*pcVar5)(plVar4,plVar13);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f1d4;
  FUN_1400b3d40(asStack_2468);
  *(undefined2 *)(&stack0x00000028 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000040 + lVar8) = 0;
  (&stack0x00000048)[lVar8] = 0;
  *(undefined4 *)(&stack0x0000004c + lVar8) = 0xffffffff;
  *(undefined8 *)(&stack0x00000030 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000038 + lVar8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f201;
  FUN_141720240(&DAT_142c64650);
  uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f222;
  uStack_438 = uStack_440;
  FUN_141720240(&DAT_142c64650);
  if (iVar7 == 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f23b;
    psVar14 = (short *)FUN_14171cec0(&DAT_142c64650,0xbe6fc);
    psVar21 = asStack_2468;
    for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
      *(undefined1 *)psVar21 = 0;
      psVar21 = (short *)((longlong)psVar21 + 1);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f250;
    FUN_140014c70();
    uVar15 = uVar16;
    if (psVar14 != (short *)0x0) {
      sVar1 = *psVar14;
      uVar15 = 0;
      psVar21 = psVar14;
      while (sVar1 != 0) {
        psVar21 = psVar21 + 1;
        uVar15 = (ulonglong)((int)uVar15 + 1);
        sVar1 = *psVar21;
      }
    }
    uVar15 = uVar15 + 1;
    uVar22 = 0xfff;
    if ((0xfff < uVar15) || (uVar22 = uVar15, uVar15 != 0)) {
      lVar10 = (longlong)asStack_2468 - (longlong)psVar14;
      do {
        *(short *)((longlong)psVar14 + lVar10) = *psVar14;
        psVar14 = psVar14 + 1;
        uVar16 = (ulonglong)((int)uVar16 + 1);
      } while (uVar16 < uVar22);
    }
    uStack_430 = *(ulonglong *)(&stack0x00000028 + lVar8);
    uStack_428 = *(undefined8 *)(&stack0x00000030 + lVar8);
    uStack_420 = *(undefined8 *)(&stack0x00000038 + lVar8);
    uStack_418 = *(undefined8 *)(&stack0x00000040 + lVar8);
    uStack_410 = *(undefined8 *)(&stack0x00000048 + lVar8);
    uVar23 = (undefined4)uStack_410;
    puVar2 = *(undefined8 **)((longlong)alStackX_18 + lVar8);
    puVar9 = (undefined8 *)*puVar2;
    *puVar2 = puVar2;
    puVar2[1] = puVar2;
    *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
    while (puVar9 != puVar2) {
      puVar3 = (undefined8 *)*puVar9;
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f2ff;
      FUN_1400b3de0(puVar9 + 0x40e);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f305;
      lVar10 = FUN_140014ed0();
      plVar4 = *(longlong **)(lVar10 + 0x28);
      pcVar5 = *(code **)(*plVar4 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f312;
      uVar23 = (*pcVar5)(plVar4,puVar9);
      puVar9 = puVar3;
    }
    puVar9 = (undefined8 *)puVar2[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f32e;
    uVar11 = FUN_1400d41e0(uVar23,puVar2,puVar9,asStack_2468);
    lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
    if (lVar10 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f64a;
      FUN_141227b78(&UNK_142575aa0);
      pcVar5 = (code *)swi(3);
      (*pcVar5)();
      return;
    }
    *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar10 + 1;
    puVar2[1] = uVar11;
    *puVar9 = uVar11;
    uVar12 = _DAT_142e99738;
    uVar11 = *(undefined8 *)(param_1 + 0x4d0);
    plVar4 = *(longlong **)(param_1 + 0x4c8);
    if (plVar4 != (longlong *)0x0) {
      pcVar5 = *(code **)(*plVar4 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f372;
      cVar6 = (*pcVar5)(plVar4);
      if (cVar6 != '\0') {
        *(undefined1 *)((longlong)auStackX_8 + lVar8) = 0;
        *(undefined4 *)((longlong)alStackX_18 + lVar8 + -0x18) = 1;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = 0;
        *(undefined1 **)((longlong)&uStack_30 + lVar8) = &LAB_141c2f39b;
        FUN_141563320(uVar12,0xc2,plVar4,uVar11);
      }
    }
    (&stack0xfffffffffffffff8)[lVar8] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f3af;
    FUN_1400b3e80((longlong)alStackX_18 + lVar8,0,0);
    **(undefined1 **)(param_1 + 0x4d8) = 2;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f3c8;
    psVar14 = (short *)FUN_14171cec0(&DAT_142c64650,0xbe6fd);
    psVar21 = asStack_2468;
    for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
      *(undefined1 *)psVar21 = 0;
      psVar21 = (short *)((longlong)psVar21 + 1);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f3dd;
    FUN_140014c70();
    uVar15 = uVar16;
    if (psVar14 != (short *)0x0) {
      sVar1 = *psVar14;
      uVar15 = 0;
      psVar21 = psVar14;
      while (sVar1 != 0) {
        psVar21 = psVar21 + 1;
        uVar15 = (ulonglong)((int)uVar15 + 1);
        sVar1 = *psVar21;
      }
    }
    uVar15 = uVar15 + 1;
    uVar22 = 0xfff;
    if ((0xfff < uVar15) || (uVar22 = uVar15, uVar15 != 0)) {
      lVar10 = (longlong)asStack_2468 - (longlong)psVar14;
      do {
        *(short *)((longlong)psVar14 + lVar10) = *psVar14;
        psVar14 = psVar14 + 1;
        uVar16 = (ulonglong)((int)uVar16 + 1);
      } while (uVar16 < uVar22);
    }
    uStack_430 = *(ulonglong *)(&stack0x00000028 + lVar8);
    uStack_428 = *(undefined8 *)(&stack0x00000030 + lVar8);
    uStack_420 = *(undefined8 *)(&stack0x00000038 + lVar8);
    uStack_418 = *(undefined8 *)(&stack0x00000040 + lVar8);
    uStack_410 = *(undefined8 *)(&stack0x00000048 + lVar8);
    uVar23 = (undefined4)uStack_410;
    puVar2 = *(undefined8 **)((longlong)alStackX_18 + lVar8);
    puVar9 = (undefined8 *)*puVar2;
    *puVar2 = puVar2;
    puVar2[1] = puVar2;
    *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
    while (puVar9 != puVar2) {
      puVar3 = (undefined8 *)*puVar9;
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f48f;
      FUN_1400b3de0(puVar9 + 0x40e);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f495;
      lVar10 = FUN_140014ed0();
      plVar4 = *(longlong **)(lVar10 + 0x28);
      pcVar5 = *(code **)(*plVar4 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f4a2;
      uVar23 = (*pcVar5)(plVar4,puVar9);
      puVar9 = puVar3;
    }
    puVar9 = (undefined8 *)puVar2[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f4be;
    uVar11 = FUN_1400d41e0(uVar23,puVar2,puVar9,asStack_2468);
    lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
    if (lVar10 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f5fa;
      FUN_141227b78(&UNK_142575aa0);
      pcVar5 = (code *)swi(3);
      (*pcVar5)();
      return;
    }
    *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar10 + 1;
    puVar2[1] = uVar11;
    *puVar9 = uVar11;
    uVar12 = _DAT_142e99738;
    uVar11 = *(undefined8 *)(param_1 + 0x4d0);
    plVar4 = *(longlong **)(param_1 + 0x4c8);
    if (plVar4 != (longlong *)0x0) {
      pcVar5 = *(code **)(*plVar4 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f502;
      cVar6 = (*pcVar5)(plVar4);
      if (cVar6 != '\0') {
        *(undefined1 *)((longlong)auStackX_8 + lVar8) = 0;
        *(undefined4 *)((longlong)alStackX_18 + lVar8 + -0x18) = 1;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = 0;
        *(undefined1 **)((longlong)&uStack_30 + lVar8) = &LAB_141c2f52b;
        FUN_141563320(uVar12,0xc2,plVar4,uVar11);
      }
    }
    (&stack0xfffffffffffffff8)[lVar8] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f53f;
    FUN_1400b3e80((longlong)alStackX_18 + lVar8,0,0);
    **(undefined1 **)(param_1 + 0x4d8) = 3;
  }
  *(undefined4 *)(param_1 + 0x4a4) = 0x37;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f560;
  FUN_1400b3de0(auStack_408);
  puVar2 = *(undefined8 **)((longlong)alStackX_18 + lVar8);
  puVar9 = (undefined8 *)*puVar2;
  *puVar2 = puVar2;
  puVar2[1] = puVar2;
  while (puVar9 != puVar2) {
    puVar3 = (undefined8 *)*puVar9;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f58f;
    FUN_1400b3de0(puVar9 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f595;
    lVar10 = FUN_140014ed0();
    plVar4 = *(longlong **)(lVar10 + 0x28);
    pcVar5 = *(code **)(*plVar4 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f5a2;
    (*pcVar5)(plVar4,puVar9);
    puVar9 = puVar3;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f5b0;
  lVar10 = FUN_140014ed0();
  plVar4 = *(longlong **)(lVar10 + 0x28);
  pcVar5 = *(code **)(*plVar4 + 0x58);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f5bd;
  (*pcVar5)(plVar4,puVar2);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c2f5cd;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar8));
  return;
}

