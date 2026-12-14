
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c2fd80(longlong param_1)

{
  short sVar1;
  undefined4 uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  code *pcVar6;
  uint uVar7;
  char cVar8;
  int iVar9;
  longlong lVar10;
  undefined8 *puVar11;
  longlong lVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  longlong *plVar15;
  short *psVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  undefined8 unaff_RBX;
  undefined1 **ppuVar19;
  undefined8 unaff_RSI;
  undefined4 *puVar20;
  uint uVar21;
  undefined8 unaff_RDI;
  undefined1 *puVar22;
  short *psVar23;
  ulonglong uVar24;
  longlong unaff_GS_OFFSET;
  undefined4 extraout_XMM0_Da;
  undefined8 auStackX_8 [2];
  longlong alStackX_18 [2];
  uint uStack_2488;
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
  
  uVar7 = uStack_2488;
  uStack_30 = 0x141c2fd9c;
  lVar10 = FUN_141229490();
  lVar10 = -lVar10;
  apuStack_2480[2] = (undefined1 *)0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000024f0 + lVar10) = unaff_RBX;
  *(undefined8 *)(&stack0x000024f8 + lVar10) = unaff_RSI;
  *(undefined8 *)(&stack0x00002500 + lVar10) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar10);
  uVar21 = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar10) = 0;
  *(undefined8 *)((longlong)alStackX_18 + lVar10 + 8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2fdea;
  puVar11 = (undefined8 *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
  *(undefined8 **)((longlong)alStackX_18 + lVar10) = puVar11;
  puVar3 = (undefined8 *)*puVar11;
  *puVar11 = puVar11;
  puVar11[1] = puVar11;
  *(undefined8 *)((longlong)alStackX_18 + lVar10 + 8) = 0;
  while (puVar3 != puVar11) {
    puVar4 = (undefined8 *)*puVar3;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2fe1f;
    FUN_1400b3de0(puVar3 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2fe25;
    lVar12 = FUN_140014ed0();
    plVar5 = *(longlong **)(lVar12 + 0x28);
    pcVar6 = *(code **)(*plVar5 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2fe32;
    (*pcVar6)(plVar5,puVar3);
    puVar3 = puVar4;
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
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2fe8f;
  FUN_1400b3c30(auStack_408);
  psVar16 = asStack_2468;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *(undefined1 *)psVar16 = 0;
    psVar16 = (short *)((longlong)psVar16 + 1);
  }
  puVar22 = auStack_468;
  for (lVar12 = 0x28; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  uStack_440 = 0;
  uStack_438 = 0;
  uStack_430 = uStack_430 & 0xffffffffffff0000;
  uStack_428 = 0;
  uStack_420 = 0;
  uStack_418 = 0;
  uStack_410._0_4_ = (uint)uStack_410 & 0xffffff00;
  uStack_410 = CONCAT44(0xffffffff,(uint)uStack_410);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2feee;
  FUN_1400b3c30(auStack_408);
  uStack_350 = 0xffffffff;
  uStack_34c = 0;
  uStack_348 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ff10;
  FUN_1400b3d40(asStack_2468);
  *(undefined2 *)(&stack0x00000038 + lVar10) = 0;
  *(undefined8 *)(&stack0x00000040 + lVar10) = 0;
  *(undefined8 *)(&stack0x00000048 + lVar10) = 0;
  *(undefined8 *)(&stack0x00000050 + lVar10) = 0;
  uStack_2488 = uStack_2488 & 0xffffff00;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ff3b;
  FUN_141720240(&DAT_142c64650);
  uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ff5c;
  uStack_438 = uStack_440;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ff6d;
  uVar13 = FUN_14171cec0(&DAT_142c64650,0xbe6f7);
  psVar16 = asStack_2468;
  for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
    *(undefined1 *)psVar16 = 0;
    psVar16 = (short *)((longlong)psVar16 + 1);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ff8f;
  FUN_1417204c0(asStack_2468,uVar13,0xfff);
  uStack_430 = *(ulonglong *)(&stack0x00000038 + lVar10);
  uStack_428 = *(undefined8 *)(&stack0x00000040 + lVar10);
  uStack_420 = CONCAT44(*(undefined4 *)(&stack0x0000004c + lVar10),
                        *(undefined4 *)(&stack0x00000048 + lVar10));
  uStack_418 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar10),
                        *(undefined4 *)(&stack0x00000050 + lVar10));
  uStack_410 = CONCAT44(0xffffffff,uStack_2488);
  puVar3 = (undefined8 *)puVar11[1];
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c2ffc7;
  uVar13 = FUN_1400d41e0(uStack_2488,puVar11,puVar3,asStack_2468);
  lVar12 = *(longlong *)((longlong)alStackX_18 + lVar10 + 8);
  if (lVar12 == 0x7b4dc992aa063) {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30457;
    FUN_141227b78(&UNK_142575aa0);
    pcVar6 = (code *)swi(3);
    (*pcVar6)();
    return;
  }
  *(longlong *)((longlong)alStackX_18 + lVar10 + 8) = lVar12 + 1;
  puVar11[1] = uVar13;
  *puVar3 = uVar13;
  (&stack0xfffffffffffffff8)[lVar10] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30009;
  FUN_1400b3e80((longlong)alStackX_18 + lVar10,0,0);
  puVar22 = auStack_338;
  for (lVar12 = 0x100; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  puVar22 = auStack_238;
  for (lVar12 = 0x100; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  apuStack_2480[0] = auStack_338;
  apuStack_2480[1] = auStack_238;
  *(undefined4 *)(&stack0x00000028 + lVar10) = 0x3aa86;
  *(undefined4 *)(&stack0x0000002c + lVar10) = 0x3aa87;
  lVar12 = **(longlong **)(unaff_GS_OFFSET + 0x58);
  ppuVar19 = apuStack_2480;
  puVar20 = (undefined4 *)(&stack0x00000028 + lVar10);
  do {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3007c;
    FUN_141720240(&DAT_142c64650);
    if (*(int *)(lVar12 + 4) < _DAT_142e99204) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30464;
      FUN_141228924(&DAT_142e99204);
      if (_DAT_142e99204 == -1) {
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3047d;
        FUN_141228cf0(&UNK_141fa7bf0);
        *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30489;
        FUN_1412288c4(&DAT_142e99204);
      }
    }
    uVar2 = *puVar20;
    pcVar6 = *(code **)(_DAT_142c64650 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3009f;
    uVar13 = (*pcVar6)(&DAT_142c64650,uVar2);
    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar10) = uVar13;
    puVar22 = *ppuVar19;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c300c0;
    FUN_140014c50(0x142e99208,puVar22,0x2000,&UNK_1420a08f4);
    uVar21 = uVar21 + 1;
    puVar20 = puVar20 + 1;
    ppuVar19 = ppuVar19 + 1;
  } while (uVar21 < 2);
  puVar22 = auStack_138;
  for (lVar12 = 0x100; lVar12 != 0; lVar12 = lVar12 + -1) {
    *puVar22 = 0;
    puVar22 = puVar22 + 1;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c300eb;
  FUN_141720240(&DAT_142c64650);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c300fc;
  uVar13 = FUN_14171cec0(&DAT_142c64650,0x3aa85);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30104;
  uVar14 = FUN_140014c70();
  *(undefined8 *)(&stack0xfffffffffffffff8 + lVar10) = uVar13;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30125;
  FUN_140014c50(uVar14,auStack_138,0x2000,&UNK_1420a08ec);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3012a;
  lVar12 = FUN_140014ed0();
  plVar5 = *(longlong **)(lVar12 + 0x28);
  *(undefined4 *)(&stack0x00000028 + lVar10) = 0x37;
  uVar18 = 0;
  *(undefined8 *)(&stack0x00000030 + lVar10) = 0;
  pcVar6 = *(code **)(*plVar5 + 0x28);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3014e;
  plVar15 = (longlong *)(*pcVar6)(plVar5,0x10,&stack0x00000028 + lVar10);
  *plVar15 = (longlong)auStack_338;
  plVar15[1] = (longlong)auStack_238;
  *(undefined8 *)((longlong)auStackX_8 + lVar10) = 0;
  *(undefined8 *)(&stack0xfffffffffffffff8 + lVar10) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30187;
  iVar9 = FUN_1417d8a00(plVar15,2,auStack_138,0);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3018e;
  lVar12 = FUN_140014ed0();
  plVar5 = *(longlong **)(lVar12 + 0x28);
  pcVar6 = *(code **)(*plVar5 + 0x58);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3019b;
  (*pcVar6)(plVar5,plVar15);
  if (iVar9 == 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c301ad;
    FUN_1400b3d40(asStack_2468);
    *(undefined2 *)(&stack0x00000038 + lVar10) = 0;
    *(undefined8 *)(&stack0x00000040 + lVar10) = 0;
    *(undefined8 *)(&stack0x00000048 + lVar10) = 0;
    *(undefined8 *)(&stack0x00000050 + lVar10) = 0;
    uStack_2488 = uVar7 & 0xffffff00;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c301d7;
    FUN_141720240(&DAT_142c64650);
    uStack_440 = *(undefined8 *)(param_1 + 0x4c8);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c301f8;
    uStack_438 = uStack_440;
    FUN_141720240(&DAT_142c64650);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30209;
    psVar16 = (short *)FUN_14171cec0(&DAT_142c64650,0xbe6f8);
    psVar23 = asStack_2468;
    for (lVar12 = 0x2000; lVar12 != 0; lVar12 = lVar12 + -1) {
      *(undefined1 *)psVar23 = 0;
      psVar23 = (short *)((longlong)psVar23 + 1);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3021e;
    FUN_140014c70();
    uVar17 = uVar18;
    if (psVar16 != (short *)0x0) {
      sVar1 = *psVar16;
      uVar17 = 0;
      psVar23 = psVar16;
      while (sVar1 != 0) {
        psVar23 = psVar23 + 1;
        uVar17 = (ulonglong)((int)uVar17 + 1);
        sVar1 = *psVar23;
      }
    }
    uVar17 = uVar17 + 1;
    uVar24 = 0xfff;
    if ((0xfff < uVar17) || (uVar24 = uVar17, uVar17 != 0)) {
      lVar12 = (longlong)asStack_2468 - (longlong)psVar16;
      do {
        *(short *)((longlong)psVar16 + lVar12) = *psVar16;
        psVar16 = psVar16 + 1;
        uVar18 = (ulonglong)((int)uVar18 + 1);
      } while (uVar18 < uVar24);
    }
    uStack_430 = *(ulonglong *)(&stack0x00000038 + lVar10);
    uStack_428 = *(undefined8 *)(&stack0x00000040 + lVar10);
    uStack_420 = *(undefined8 *)(&stack0x00000048 + lVar10);
    uStack_418 = *(undefined8 *)(&stack0x00000050 + lVar10);
    uStack_410 = CONCAT44(0xffffffff,uStack_2488);
    puVar3 = *(undefined8 **)((longlong)alStackX_18 + lVar10);
    puVar11 = (undefined8 *)*puVar3;
    *puVar3 = puVar3;
    puVar3[1] = puVar3;
    *(undefined8 *)((longlong)alStackX_18 + lVar10 + 8) = 0;
    while (puVar11 != puVar3) {
      puVar4 = (undefined8 *)*puVar11;
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c302cf;
      FUN_1400b3de0(puVar11 + 0x40e);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c302d5;
      lVar12 = FUN_140014ed0();
      plVar5 = *(longlong **)(lVar12 + 0x28);
      pcVar6 = *(code **)(*plVar5 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c302e2;
      uStack_2488 = (*pcVar6)(plVar5,puVar11);
      puVar11 = puVar4;
    }
    puVar11 = (undefined8 *)puVar3[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c302fe;
    uVar13 = FUN_1400d41e0(uStack_2488,puVar3,puVar11,asStack_2468);
    lVar12 = *(longlong *)((longlong)alStackX_18 + lVar10 + 8);
    if (lVar12 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3044a;
      FUN_141227b78(&UNK_142575aa0);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    *(longlong *)((longlong)alStackX_18 + lVar10 + 8) = lVar12 + 1;
    puVar3[1] = uVar13;
    *puVar11 = uVar13;
    uVar14 = _DAT_142e99738;
    uVar13 = *(undefined8 *)(param_1 + 0x4d0);
    plVar5 = *(longlong **)(param_1 + 0x4c8);
    if (plVar5 != (longlong *)0x0) {
      pcVar6 = *(code **)(*plVar5 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30342;
      cVar8 = (*pcVar6)(plVar5);
      if (cVar8 != '\0') {
        *(undefined1 *)((longlong)auStackX_8 + lVar10) = 0;
        *(undefined4 *)((longlong)alStackX_18 + lVar10 + -0x18) = 1;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar10) = 0;
        *(undefined1 **)((longlong)&uStack_30 + lVar10) = &LAB_141c3036b;
        FUN_141563320(uVar14,0xc2,plVar5,uVar13);
      }
    }
    (&stack0xfffffffffffffff8)[lVar10] = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3037f;
    FUN_1400b3e80((longlong)alStackX_18 + lVar10,0,0);
    **(undefined1 **)(param_1 + 0x4d8) = 1;
    *(undefined4 *)(param_1 + 0x4a4) = 0x37;
  }
  else {
    *(undefined4 *)(param_1 + 0x4a4) = 5;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c303ad;
  FUN_1400b3de0(auStack_408);
  puVar3 = *(undefined8 **)((longlong)alStackX_18 + lVar10);
  puVar11 = (undefined8 *)*puVar3;
  *puVar3 = puVar3;
  puVar3[1] = puVar3;
  while (puVar11 != puVar3) {
    puVar4 = (undefined8 *)*puVar11;
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c303df;
    FUN_1400b3de0(puVar11 + 0x40e);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c303e5;
    lVar12 = FUN_140014ed0();
    plVar5 = *(longlong **)(lVar12 + 0x28);
    pcVar6 = *(code **)(*plVar5 + 0x58);
    *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c303f2;
    (*pcVar6)(plVar5,puVar11);
    puVar11 = puVar4;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c30400;
  lVar12 = FUN_140014ed0();
  plVar5 = *(longlong **)(lVar12 + 0x28);
  pcVar6 = *(code **)(*plVar5 + 0x58);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3040d;
  (*pcVar6)(plVar5,puVar3);
  *(undefined8 *)((longlong)&uStack_30 + lVar10) = 0x141c3041d;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar10));
  return;
}

