
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c304a0(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  code *pcVar4;
  longlong lVar5;
  char cVar6;
  int iVar7;
  longlong lVar8;
  undefined8 *puVar9;
  longlong lVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  longlong *plVar13;
  undefined8 unaff_RBX;
  undefined1 **ppuVar14;
  undefined8 unaff_RSI;
  undefined4 *puVar15;
  uint uVar16;
  undefined1 *puVar17;
  longlong unaff_GS_OFFSET;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar18;
  undefined8 auStackX_8 [2];
  longlong alStackX_18 [2];
  uint uStack_2488;
  undefined1 *apuStack_2480 [3];
  undefined1 auStack_2468 [8192];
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
  
  uStack_30 = 0x141c304bb;
  lVar8 = FUN_141229490();
  lVar8 = -lVar8;
  apuStack_2480[2] = (undefined1 *)0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000024f0 + lVar8) = unaff_RBX;
  *(undefined8 *)(&stack0x000024f8 + lVar8) = unaff_RSI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar8);
  uVar16 = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar8) = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30501;
  puVar9 = (undefined8 *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
  *(undefined8 **)((longlong)alStackX_18 + lVar8) = puVar9;
  puVar1 = (undefined8 *)*puVar9;
  *puVar9 = puVar9;
  puVar9[1] = puVar9;
  *(undefined8 *)((longlong)alStackX_18 + lVar8 + 8) = 0;
  while (puVar1 != puVar9) {
    puVar2 = (undefined8 *)*puVar1;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3052f;
    FUN_1400b3de0(puVar1 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30535;
    lVar10 = FUN_140014ed0();
    plVar3 = *(longlong **)(lVar10 + 0x28);
    pcVar4 = *(code **)(*plVar3 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30542;
    (*pcVar4)(plVar3,puVar1);
    puVar1 = puVar2;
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
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3059f;
  FUN_1400b3c30(auStack_408);
  puVar17 = auStack_2468;
  for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  puVar17 = auStack_468;
  for (lVar10 = 0x28; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  uStack_440 = 0;
  uStack_438 = 0;
  uStack_430 = uStack_430 & 0xffffffffffff0000;
  uStack_428 = 0;
  uStack_420 = 0;
  uStack_418 = 0;
  uStack_410._0_4_ = (uint)uStack_410 & 0xffffff00;
  uStack_410 = CONCAT44(0xffffffff,(uint)uStack_410);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c305fe;
  FUN_1400b3c30(auStack_408);
  uStack_350 = 0xffffffff;
  uStack_34c = 0;
  uStack_348 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30620;
  FUN_1400b3d40(auStack_2468);
  *(undefined2 *)(&stack0x00000038 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000040 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000048 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000050 + lVar8) = 0;
  uStack_2488 = uStack_2488 & 0xffffff00;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3064b;
  FUN_141720240(&DAT_142c64650);
  uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3066c;
  uStack_438 = uStack_440;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3067d;
  uVar11 = FUN_14171cec0(&DAT_142c64650,0xbe6f5);
  puVar17 = auStack_2468;
  for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3069c;
  FUN_1417204c0(auStack_2468,uVar11,0xfff);
  uStack_430 = *(ulonglong *)(&stack0x00000038 + lVar8);
  uStack_428 = *(undefined8 *)(&stack0x00000040 + lVar8);
  uStack_420 = CONCAT44(*(undefined4 *)(&stack0x0000004c + lVar8),
                        *(undefined4 *)(&stack0x00000048 + lVar8));
  uStack_418 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar8),
                        *(undefined4 *)(&stack0x00000050 + lVar8));
  uStack_410 = CONCAT44(0xffffffff,uStack_2488);
  puVar1 = (undefined8 *)puVar9[1];
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c306d4;
  uVar11 = FUN_1400d41e0(uStack_2488,puVar9,puVar1,auStack_2468);
  lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
  if (lVar10 == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30b0b;
    FUN_141227b78(&UNK_142575aa0);
    pcVar4 = (code *)swi(3);
    (*pcVar4)();
    return;
  }
  *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar10 + 1;
  puVar9[1] = uVar11;
  *puVar1 = uVar11;
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3070b;
  FUN_1400b3d40(auStack_2468);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30717;
  FUN_141720240(&DAT_142c64650);
  uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30731;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30742;
  uVar11 = FUN_14171cec0(&DAT_142c64650,0xbe701);
  puVar17 = auStack_2468;
  for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar17 = 0;
    puVar17 = puVar17 + 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30761;
  uVar18 = FUN_1417204c0(auStack_2468,uVar11,0xfff);
  lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8);
  puVar1 = *(undefined8 **)(lVar10 + 8);
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30779;
  uVar11 = FUN_1400d41e0(uVar18,lVar10,puVar1,auStack_2468);
  lVar5 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
  if (lVar5 != 0x7b4dc992aa063) {
    *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar5 + 1;
    *(undefined8 *)(lVar10 + 8) = uVar11;
    *puVar1 = uVar11;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c307a6;
    FUN_1400b3d40(auStack_2468);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c307b2;
    FUN_141720240(&DAT_142c64650);
    uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c307cc;
    FUN_141720240(&DAT_142c64650);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c307dd;
    uVar11 = FUN_14171cec0(&DAT_142c64650,0xbe6f6);
    puVar17 = auStack_2468;
    for (lVar10 = 0x2000; lVar10 != 0; lVar10 = lVar10 + -1) {
      *puVar17 = 0;
      puVar17 = puVar17 + 1;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c307fc;
    uVar18 = FUN_1417204c0(auStack_2468,uVar11,0xfff);
    lVar10 = *(longlong *)((longlong)alStackX_18 + lVar8);
    puVar1 = *(undefined8 **)(lVar10 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30814;
    uVar11 = FUN_1400d41e0(uVar18,lVar10,puVar1,auStack_2468);
    lVar5 = *(longlong *)((longlong)alStackX_18 + lVar8 + 8);
    if (lVar5 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30b25;
      FUN_141227b78(&UNK_142575aa0);
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    *(longlong *)((longlong)alStackX_18 + lVar8 + 8) = lVar5 + 1;
    *(undefined8 *)(lVar10 + 8) = uVar11;
    *puVar1 = uVar11;
    uVar12 = _DAT_142e99738;
    uVar11 = *(undefined8 *)(param_1 + 0x4d0);
    plVar3 = *(longlong **)(param_1 + 0x4c8);
    if (plVar3 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plVar3 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30858;
      cVar6 = (*pcVar4)(plVar3);
      if (cVar6 != '\0') {
        *(undefined1 *)((longlong)auStackX_8 + lVar8) = 0;
        *(undefined4 *)((longlong)alStackX_18 + lVar8 + -0x18) = 2;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = 0;
        *(undefined1 **)((longlong)&uStack_30 + lVar8) = &LAB_141c30881;
        FUN_141563320(uVar12,0xc6,plVar3,uVar11);
      }
    }
    (&stack0xfffffffffffffff8)[lVar8] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30895;
    FUN_1400b3e80((longlong)alStackX_18 + lVar8,0,0);
    puVar17 = auStack_338;
    for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
      *puVar17 = 0;
      puVar17 = puVar17 + 1;
    }
    puVar17 = auStack_238;
    for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
      *puVar17 = 0;
      puVar17 = puVar17 + 1;
    }
    apuStack_2480[0] = auStack_338;
    apuStack_2480[1] = auStack_238;
    *(undefined4 *)(&stack0x00000028 + lVar8) = 0x3aa83;
    *(undefined4 *)(&stack0x0000002c + lVar8) = 0x3aa84;
    lVar10 = **(longlong **)(unaff_GS_OFFSET + 0x58);
    ppuVar14 = apuStack_2480;
    puVar15 = (undefined4 *)(&stack0x00000028 + lVar8);
    do {
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3090c;
      FUN_141720240(&DAT_142c64650);
      if (*(int *)(lVar10 + 4) < _DAT_142e99204) {
        *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30ad5;
        FUN_141228924(&DAT_142e99204);
        if (_DAT_142e99204 == -1) {
          *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30aee;
          FUN_141228cf0(&UNK_141fa7bf0);
          *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30afa;
          FUN_1412288c4(&DAT_142e99204);
        }
      }
      uVar18 = *puVar15;
      pcVar4 = *(code **)(_DAT_142c64650 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3092e;
      uVar11 = (*pcVar4)(&DAT_142c64650,uVar18);
      *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = uVar11;
      puVar17 = *ppuVar14;
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3094f;
      FUN_140014c50(0x142e99208,puVar17,0x2000,&UNK_1420a08a8);
      uVar16 = uVar16 + 1;
      puVar15 = puVar15 + 1;
      ppuVar14 = ppuVar14 + 1;
    } while (uVar16 < 2);
    puVar17 = auStack_138;
    for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
      *puVar17 = 0;
      puVar17 = puVar17 + 1;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3097a;
    FUN_141720240(&DAT_142c64650);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c3098b;
    uVar11 = FUN_14171cec0(&DAT_142c64650,0x3aa82);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30993;
    uVar12 = FUN_140014c70();
    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = uVar11;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c309b4;
    FUN_140014c50(uVar12,auStack_138,0x2000,&UNK_1420a08a0);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c309b9;
    lVar10 = FUN_140014ed0();
    plVar3 = *(longlong **)(lVar10 + 0x28);
    *(undefined4 *)(&stack0x00000028 + lVar8) = 0x37;
    *(undefined8 *)(&stack0x00000030 + lVar8) = 0;
    pcVar4 = *(code **)(*plVar3 + 0x28);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c309da;
    plVar13 = (longlong *)(*pcVar4)(plVar3,0x10,&stack0x00000028 + lVar8);
    *plVar13 = (longlong)auStack_338;
    plVar13[1] = (longlong)auStack_238;
    *(undefined8 *)((longlong)auStackX_8 + lVar8) = 0;
    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar8) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a12;
    iVar7 = FUN_1417d8a00(plVar13,2,auStack_138);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a19;
    lVar10 = FUN_140014ed0();
    plVar3 = *(longlong **)(lVar10 + 0x28);
    pcVar4 = *(code **)(*plVar3 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a26;
    (*pcVar4)(plVar3,plVar13);
    uVar18 = 7;
    if (iVar7 == 0) {
      uVar18 = 4;
    }
    *(undefined4 *)(param_1 + 0x4a4) = uVar18;
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a49;
    FUN_1400b3de0(auStack_408);
    puVar1 = *(undefined8 **)((longlong)alStackX_18 + lVar8);
    puVar9 = (undefined8 *)*puVar1;
    *puVar1 = puVar1;
    puVar1[1] = puVar1;
    while (puVar9 != puVar1) {
      puVar2 = (undefined8 *)*puVar9;
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a6f;
      FUN_1400b3de0(puVar9 + 0x40e);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a75;
      lVar10 = FUN_140014ed0();
      plVar3 = *(longlong **)(lVar10 + 0x28);
      pcVar4 = *(code **)(*plVar3 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a82;
      (*pcVar4)(plVar3,puVar9);
      puVar9 = puVar2;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a90;
    lVar10 = FUN_140014ed0();
    plVar3 = *(longlong **)(lVar10 + 0x28);
    pcVar4 = *(code **)(*plVar3 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30a9d;
    (*pcVar4)(plVar3,puVar1);
    *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30aad;
    FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar8));
    return;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar8) = 0x141c30b18;
  FUN_141227b78(&UNK_142575aa0);
  pcVar4 = (code *)swi(3);
  (*pcVar4)();
  return;
}

