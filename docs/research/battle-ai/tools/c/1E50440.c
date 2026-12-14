
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e50440(char param_1)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  longlong *plVar4;
  code *pcVar5;
  uint *puVar6;
  uint uVar7;
  longlong lVar8;
  bool bVar9;
  char cVar10;
  int iVar11;
  longlong lVar12;
  uint *puVar13;
  undefined8 uVar14;
  longlong *plVar15;
  uint *puVar16;
  longlong lVar17;
  uint uVar18;
  uint uVar19;
  longlong lVar20;
  ulonglong uVar21;
  longlong *plVar22;
  undefined8 unaff_RBX;
  ulonglong uVar23;
  uint *puVar24;
  uint *puVar25;
  uint uVar26;
  undefined8 unaff_RSI;
  uint *puVar27;
  undefined8 unaff_RDI;
  longlong lVar28;
  longlong *plVar29;
  undefined8 *puVar30;
  undefined1 *puVar31;
  uint *puVar32;
  undefined8 *puVar33;
  uint *puVar34;
  bool bVar35;
  undefined4 uVar36;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 extraout_XMM0_Da_01;
  undefined4 extraout_XMM0_Da_02;
  undefined4 extraout_XMM0_Da_03;
  uint auStackX_8 [2];
  undefined1 auStackX_10 [8];
  undefined1 auStackX_18 [16];
  uint uStack_48c0;
  uint *puStack_48a8;
  uint *puStack_48a0;
  uint *puStack_4898;
  undefined *puStack_4890;
  uint *puStack_4888;
  longlong *plStack_4880;
  longlong *plStack_4878;
  uint *puStack_4870;
  uint *puStack_4868;
  uint *puStack_4860;
  longlong lStack_4858;
  uint *puStack_4850;
  longlong *plStack_4848;
  longlong *plStack_4840;
  undefined8 uStack_4838;
  uint *puStack_4830;
  uint *puStack_4828;
  uint *puStack_4820;
  uint *puStack_4818;
  undefined8 *puStack_4810;
  undefined *puStack_4808;
  undefined4 *puStack_4800;
  longlong lStack_47f8;
  undefined8 uStack_47f0;
  undefined1 auStack_47e8 [8192];
  undefined1 auStack_27e8 [8];
  uint *puStack_27e0;
  uint *puStack_27d0;
  uint *puStack_27c8;
  uint *puStack_27c0;
  undefined8 uStack_27b8;
  ulonglong uStack_27b0;
  undefined8 uStack_27a8;
  undefined8 uStack_27a0;
  undefined8 uStack_2798;
  undefined8 uStack_2790;
  undefined1 auStack_2788 [88];
  undefined8 uStack_2730;
  undefined8 uStack_2728;
  undefined8 uStack_2720;
  undefined8 uStack_2718;
  undefined8 uStack_26d8;
  undefined4 uStack_26d0;
  undefined2 uStack_26cc;
  undefined8 uStack_26c8;
  undefined1 auStack_26b8 [256];
  undefined **ppuStack_25b8;
  longlong lStack_25b0;
  undefined8 uStack_25a0;
  undefined4 uStack_2598;
  undefined4 uStack_2518;
  undefined4 uStack_24a0;
  undefined1 *puStack_2488;
  undefined1 auStack_2478 [9280];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  if (param_1 != '\0') {
    return;
  }
  uStack_30 = 0x141e50463;
  lVar12 = FUN_141229490();
  lVar12 = -lVar12;
  uStack_47f0 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00004928 + lVar12) = unaff_RBX;
  *(undefined8 *)(&stack0x00004930 + lVar12) = unaff_RSI;
  *(undefined8 *)(&stack0x00004938 + lVar12) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar12);
  plVar22 = *(longlong **)(_DAT_142e98bc8 + 0x1ee2b8);
  if (plVar22 == (longlong *)0x0) goto LAB_141e51f5c;
  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e504b3;
  FUN_141e5f5c0();
  uStack_27b0 = uStack_27b0 & 0xffffffffffff0000;
  uStack_27a8 = 0;
  uStack_27a0 = 0;
  uStack_2798 = 0;
  uStack_2790._0_4_ = (uint)uStack_2790 & 0xffffff00;
  uStack_2790 = CONCAT44(0xffffffff,(uint)uStack_2790);
  uStack_2730 = 0;
  uStack_2728 = 0;
  uStack_2720 = 0;
  uStack_2718 = 0;
  uStack_26d8 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5050a;
  FUN_1400b3c30(auStack_2788);
  puVar31 = auStack_47e8;
  for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  puVar31 = auStack_27e8;
  for (lVar20 = 0x28; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar31 = 0;
    puVar31 = puVar31 + 1;
  }
  puStack_27c0 = (uint *)0x0;
  uStack_27b8 = 0;
  uStack_27b0 = uStack_27b0 & 0xffffffffffff0000;
  uStack_27a8 = 0;
  uStack_27a0 = 0;
  uStack_2798 = 0;
  uStack_2790._0_4_ = (uint)uStack_2790 & 0xffffff00;
  uStack_2790 = CONCAT44(0xffffffff,(uint)uStack_2790);
  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50569;
  FUN_1400b3c30(auStack_2788);
  uStack_26d0 = 0xffffffff;
  uStack_26cc = 0;
  uStack_26c8 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5058b;
  FUN_1400b3d40(auStack_47e8);
  *(undefined2 *)(&stack0x00000040 + lVar12) = 0;
  *(undefined8 *)(&stack0x00000048 + lVar12) = 0;
  *(undefined8 *)(&stack0x00000050 + lVar12) = 0;
  uVar7 = uStack_48c0 >> 8;
  lVar20 = _DAT_142e98bc8 + 0x1edea0;
  bVar1 = *(byte *)(_DAT_142e98bc8 + 0x1ee030);
  plVar29 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  *(longlong **)(&stack0x00000038 + lVar12) = plVar29;
  plVar4 = *(longlong **)(_DAT_142e98bc8 + 0x1ee010);
  if (plVar4 == (longlong *)0x0) {
LAB_141e505f4:
    (&stack0x00000028)[lVar12] = 0;
  }
  else {
    pcVar5 = *(code **)(*plVar4 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e505df;
    cVar10 = (*pcVar5)(plVar4);
    if (cVar10 == '\0') goto LAB_141e505f4;
    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e505eb;
    cVar10 = FUN_1400b5a50(plVar4);
    (&stack0x00000028)[lVar12] = 1;
    if (cVar10 != '\0') goto LAB_141e505f4;
  }
  if (plVar29 != (longlong *)0x0) {
    pcVar5 = *(code **)(*plVar29 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5060b;
    cVar10 = (*pcVar5)(plVar29);
    if (cVar10 != '\0') {
      lVar28 = (ulonglong)bVar1 * 0xa8;
      plVar4 = *(longlong **)(lVar28 + 0x1edf10 + _DAT_142e98bc8);
      lStack_47f8 = lVar28;
      if (plVar4 != (longlong *)0x0) {
        pcVar5 = *(code **)(*plVar4 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50643;
        cVar10 = (*pcVar5)(plVar4);
        if (cVar10 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50655;
          cVar10 = FUN_141e4b470(1);
          if (cVar10 == '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50662;
            cVar10 = FUN_141e4b470(1,0);
            if (cVar10 == '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5066f;
              cVar10 = FUN_141e4b470(0,1);
              if (cVar10 == '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50680;
                cVar10 = FUN_141e4b470(0,0);
                if ((cVar10 == '\0') && ((longlong *)plVar29[3] == plVar4)) goto LAB_141e50692;
              }
              goto LAB_141e51f50;
            }
          }
LAB_141e50692:
          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e506a8;
          puVar13 = (uint *)func_0x000141d602a0(_DAT_142e98bc8 + 0x1edeb8 + lVar28);
          if (puVar13 != (uint *)0x0) {
            pcVar5 = *(code **)(*(longlong *)puVar13 + 0x48);
            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e506c1;
            cVar10 = (*pcVar5)(puVar13);
            if ((cVar10 != '\0') &&
               (plVar29 = *(longlong **)(puVar13 + 4), plVar29 != (longlong *)0x0)) {
              pcVar5 = *(code **)(*plVar29 + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e506df;
              cVar10 = (*pcVar5)(plVar29);
              if ((cVar10 != '\0') && (2 < (byte)((char)plVar29[1] - 0xcU))) {
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50701;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c67198 = (undefined2)puVar13[2];
                _DAT_142c6719a = 0;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5071c;
                FUN_1400b3d40(auStack_47e8);
                *(undefined2 *)(&stack0x00000040 + lVar12) = 0;
                *(undefined8 *)(&stack0x00000048 + lVar12) = 0;
                *(undefined8 *)(&stack0x00000050 + lVar12) = 0;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5074b;
                uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc6b);
                puVar31 = auStack_47e8;
                for (lVar28 = 0x2000; lVar28 != 0; lVar28 = lVar28 + -1) {
                  *puVar31 = 0;
                  puVar31 = puVar31 + 1;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5076a;
                uVar36 = FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                lVar8 = _DAT_142e98bc8;
                lVar28 = *(longlong *)(_DAT_142e98bc8 + 0x1ee118);
                puVar33 = *(undefined8 **)(lVar28 + 8);
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50799;
                puStack_27e0 = puVar13;
                puStack_27c0 = puVar13;
                uVar14 = FUN_1400d41e0(uVar36,lVar28,puVar33,auStack_47e8);
                lVar17 = *(longlong *)(lVar8 + 0x1ee120);
                if (lVar17 == 0x7b4dc992aa063) {
LAB_141e51f92:
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f9e;
                  FUN_141227b78(&UNK_142575aa0);
LAB_141e51f9f:
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51fab;
                  FUN_141227b78(&UNK_142575aa0);
                  pcVar5 = (code *)swi(3);
                  (*pcVar5)();
                  return;
                }
                *(longlong *)(lVar8 + 0x1ee120) = lVar17 + 1;
                *(undefined8 *)(lVar28 + 8) = uVar14;
                *puVar33 = uVar14;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e507d3;
                FUN_141e4f430();
                plStack_4848 = (longlong *)0x0;
                plStack_4840 = (longlong *)0x0;
                uVar23 = 0;
                uStack_4838 = 0;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e507ed;
                FUN_1400b48c0(&plStack_4848,0x14);
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e507f9;
                FUN_141e697a0(lVar20,&plStack_4848);
                plVar29 = plStack_4848;
                if (plStack_4848 == plStack_4840) {
                  if (plStack_4848 != (longlong *)0x0) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50814;
                    lVar20 = FUN_140014ed0();
                    plVar22 = *(longlong **)(lVar20 + 0x28);
                    pcVar5 = *(code **)(*plVar22 + 0x58);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50821;
                    (*pcVar5)(plVar22,plVar29);
                  }
                  goto LAB_141e51f50;
                }
                puVar6 = *(uint **)(*plStack_4848 + 8);
                uVar21 = (longlong)plStack_4840 - (longlong)plStack_4848 >> 3;
                if (uVar21 < 3) {
                  plStack_4878 = (longlong *)0x0;
                }
                else {
                  plStack_4878 = *(longlong **)(plStack_4848[1] + 8);
                }
                if (uVar21 < 4) {
                  plStack_4880 = (longlong *)0x0;
                }
                else {
                  plStack_4880 = *(longlong **)(plStack_4848[2] + 8);
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5086e;
                FUN_141e5f5c0();
                puStack_4808 = &UNK_1426f6cc0;
                puStack_4800 = (undefined4 *)0x0;
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e50893;
                  EnterCriticalSection(0x142e9a720);
                }
                if (_DAT_1434c86a0 == _DAT_1434c8698) {
                  puStack_4800 = (undefined4 *)0x0;
                }
                else {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e508b5;
                  puStack_4800 = (undefined4 *)FUN_140011170(0x1434c8668);
                }
                if (_DAT_142e9a6ec != 0) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e508cf;
                  LeaveCriticalSection(0x142e9a720);
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e508d9;
                FUN_140010a20(&puStack_4808);
                uVar21 = (ulonglong)((longlong)plStack_4840 + (7 - (longlong)plStack_4848)) >> 3;
                if (plStack_4840 < plStack_4848) {
                  uVar21 = uVar23;
                }
                plVar29 = plStack_4848;
                if (uVar21 != 0) {
                  do {
                    lVar20 = *(longlong *)(*plVar22 + 0x50);
                    uVar14 = *(undefined8 *)(*plVar29 + 8);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5091b;
                    lVar20 = func_0x000141e3ff30(lVar20 + 0x108,uVar14);
                    lVar20 = *(longlong *)(lVar20 + 8);
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e5093c;
                      EnterCriticalSection(0x142e9a720);
                    }
                    if (puStack_4800 == (undefined4 *)0x0) {
                      uVar36 = 0x14000;
                    }
                    else {
                      uVar36 = *puStack_4800;
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5095d;
                    plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar36,1);
                    if (plVar15 != (longlong *)0x0) {
                      *plVar15 = lVar20 + 0x6b0;
                    }
                    if (_DAT_142e9a6ec != 0) {
                      *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e5097b;
                      LeaveCriticalSection(0x142e9a720);
                    }
                    plVar29 = plVar29 + 1;
                    uVar23 = uVar23 + 1;
                  } while (uVar23 != uVar21);
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5099b;
                FUN_1406d7580(&ppuStack_25b8);
                lVar20 = _DAT_142c0a268;
                if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
                   (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
                  lVar20 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
                  lVar20 = (ulonglong)
                           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xa0a + lVar20) +
                           lVar20;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e509d9;
                lStack_25b0 = FUN_140186360();
                ppuStack_25b8 = &puStack_4808;
                lStack_25b0 = lStack_25b0 + 0x123f28;
                uStack_25a0 = 0x142c78d70;
                uStack_24a0 = 0x525;
                if (lVar20 == 0) {
                  puStack_2488 = (undefined1 *)0x0;
                }
                else {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50a1d;
                  FUN_141720190(auStack_2478,lVar20);
                  puStack_2488 = auStack_2478;
                }
                uStack_2598 = 0;
                uStack_2518 = 0x4a6;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50a52;
                FUN_14074a140(&ppuStack_25b8);
                if (puVar13 == puVar6) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50a70;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = (undefined2)puVar13[2];
                  _DAT_142c6719a = 0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50a91;
                  FUN_1400b3d40(auStack_47e8);
                  uStack_48c0 = uVar7 << 8;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ab1;
                  uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc6c);
                  puVar31 = auStack_47e8;
                  for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                    *puVar31 = 0;
                    puVar31 = puVar31 + 1;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ad0;
                  FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                  lVar17 = _DAT_142e98bc8;
                  *(uint **)(&stack0x00000048 + lVar12) = puVar13;
                  *(uint **)(&stack0x00000050 + lVar12) = puVar13;
                  *(undefined2 *)(&stack0x00000040 + lVar12) = 0x43;
                  uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                  uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                  uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                         *(undefined4 *)(&stack0x00000050 + lVar12));
                  uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                         *(undefined4 *)(&stack0x00000058 + lVar12));
                  uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                  lVar20 = *(longlong *)(_DAT_142e98bc8 + 0x1ee118);
                  puVar33 = *(undefined8 **)(lVar20 + 8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50b38;
                  puStack_27e0 = puVar13;
                  puStack_27c0 = puVar13;
                  uVar14 = FUN_1400d41e0(uStack_48c0,lVar20,puVar33,auStack_47e8);
                  lVar28 = *(longlong *)(lVar17 + 0x1ee120);
                  if (lVar28 == 0x7b4dc992aa063) goto LAB_141e51f9f;
                  *(longlong *)(lVar17 + 0x1ee120) = lVar28 + 1;
                  *(undefined8 *)(lVar20 + 8) = uVar14;
                  *puVar33 = uVar14;
LAB_141e50b66:
                  puVar24 = *(uint **)(&stack0x00000038 + lVar12);
                }
                else {
                  if (puVar6 == (uint *)0x0) goto LAB_141e50b66;
                  pcVar5 = *(code **)(*(longlong *)puVar6 + 0x48);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50bea;
                  cVar10 = (*pcVar5)(puVar6);
                  if ((cVar10 == '\0') || (*(longlong **)(puVar6 + 6) != plVar4)) {
                    pcVar5 = *(code **)(*(longlong *)puVar6 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50e74;
                    cVar10 = (*pcVar5)(puVar6);
                    if (cVar10 != '\0') {
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50e88;
                      FUN_141720240(&DAT_142c64650);
                      _DAT_142c67198 = (undefined2)puVar13[2];
                      _DAT_142c6719a = (ulonglong)(ushort)puVar6[2];
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ebb;
                      FUN_1400b3d40(auStack_47e8);
                      uStack_48c0 = uVar7 << 8;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ed7;
                      uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc6f);
                      puVar31 = auStack_47e8;
                      for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                        *puVar31 = 0;
                        puVar31 = puVar31 + 1;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ef6;
                      FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                      lVar17 = _DAT_142e98bc8;
                      *(uint **)(&stack0x00000048 + lVar12) = puVar13;
                      *(uint **)(&stack0x00000050 + lVar12) = puVar6;
                      *(undefined2 *)(&stack0x00000040 + lVar12) = 0x8b;
                      uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                      uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                      uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                             *(undefined4 *)(&stack0x00000050 + lVar12));
                      uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                             *(undefined4 *)(&stack0x00000058 + lVar12));
                      uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                      lVar20 = *(longlong *)(_DAT_142e98bc8 + 0x1ee118);
                      puVar33 = *(undefined8 **)(lVar20 + 8);
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50f6b;
                      puStack_27d0 = puVar13;
                      puStack_27c8 = puVar6;
                      puStack_27c0 = puVar13;
                      uVar14 = FUN_1400d41e0(0,lVar20,puVar33,auStack_47e8);
                      lVar28 = *(longlong *)(lVar17 + 0x1ee120);
                      if (lVar28 == 0x7b4dc992aa063) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51fd2;
                        FUN_141227b78(&UNK_142575aa0);
                        pcVar5 = (code *)swi(3);
                        (*pcVar5)();
                        return;
                      }
                      *(longlong *)(lVar17 + 0x1ee120) = lVar28 + 1;
                      *(undefined8 *)(lVar20 + 8) = uVar14;
                      *puVar33 = uVar14;
                    }
                    goto LAB_141e50b66;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50c08;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = (undefined2)puVar13[2];
                  _DAT_142c6719a = (ulonglong)(ushort)puVar6[2];
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50c3f;
                  FUN_1400b3d40(auStack_47e8);
                  uStack_48c0 = uVar7 << 8;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50c5b;
                  uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc6d);
                  puVar31 = auStack_47e8;
                  for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                    *puVar31 = 0;
                    puVar31 = puVar31 + 1;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50c7a;
                  FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                  lVar20 = _DAT_142e98bc8;
                  puVar24 = *(uint **)(&stack0x00000038 + lVar12);
                  puStack_27d0 = puVar13;
                  puStack_27c8 = puVar6;
                  if ((puVar24 != puVar13) && (puVar24 == puVar6)) {
                    puStack_27d0 = puVar6;
                    puStack_27c8 = puVar13;
                  }
                  *(uint **)(&stack0x00000048 + lVar12) = puVar13;
                  *(uint **)(&stack0x00000050 + lVar12) = puVar6;
                  *(undefined2 *)(&stack0x00000040 + lVar12) = 0x9d;
                  uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                  uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                  uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                         *(undefined4 *)(&stack0x00000050 + lVar12));
                  uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                         *(undefined4 *)(&stack0x00000058 + lVar12));
                  uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                  lVar28 = *(longlong *)(_DAT_142e98bc8 + 0x1ee118);
                  puVar33 = *(undefined8 **)(lVar28 + 8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50d09;
                  puStack_27c0 = puVar13;
                  uVar14 = FUN_1400d41e0(0,lVar28,puVar33,auStack_47e8);
                  lVar17 = *(longlong *)(lVar20 + 0x1ee120);
                  if (lVar17 == 0x7b4dc992aa063) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51fb8;
                    FUN_141227b78(&UNK_142575aa0);
                    pcVar5 = (code *)swi(3);
                    (*pcVar5)();
                    return;
                  }
                  *(longlong *)(lVar20 + 0x1ee120) = lVar17 + 1;
                  *(undefined8 *)(lVar28 + 8) = uVar14;
                  *puVar33 = uVar14;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50d40;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = (undefined2)puVar6[2];
                  _DAT_142c6719a = (ulonglong)(ushort)puVar13[2];
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50d71;
                  FUN_1400b3d40(auStack_47e8);
                  uStack_48c0 = uVar7 << 8;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50d8c;
                  uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc6e);
                  puVar31 = auStack_47e8;
                  for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                    *puVar31 = 0;
                    puVar31 = puVar31 + 1;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50dab;
                  FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                  lVar20 = _DAT_142e98bc8;
                  puStack_27d0 = puVar13;
                  puStack_27c8 = puVar6;
                  if ((puVar24 != puVar13) && (puVar24 == puVar6)) {
                    puStack_27d0 = puVar6;
                    puStack_27c8 = puVar13;
                  }
                  *(uint **)(&stack0x00000048 + lVar12) = puVar6;
                  *(uint **)(&stack0x00000050 + lVar12) = puVar13;
                  *(undefined2 *)(&stack0x00000040 + lVar12) = 0x8b;
                  uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                  uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                  uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                         *(undefined4 *)(&stack0x00000050 + lVar12));
                  uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                         *(undefined4 *)(&stack0x00000058 + lVar12));
                  uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                  lVar28 = *(longlong *)(_DAT_142e98bc8 + 0x1ee118);
                  puVar33 = *(undefined8 **)(lVar28 + 8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50e38;
                  puStack_27c0 = puVar6;
                  uVar14 = FUN_1400d41e0(uStack_48c0,lVar28,puVar33,auStack_47e8);
                  lVar17 = *(longlong *)(lVar20 + 0x1ee120);
                  if (lVar17 == 0x7b4dc992aa063) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51fc5;
                    FUN_141227b78(&UNK_142575aa0);
                    pcVar5 = (code *)swi(3);
                    (*pcVar5)();
                    return;
                  }
                  *(longlong *)(lVar20 + 0x1ee120) = lVar17 + 1;
                  *(undefined8 *)(lVar28 + 8) = uVar14;
                  *puVar33 = uVar14;
                }
                puVar25 = (uint *)0x0;
                if (((&stack0x00000028)[lVar12] != '\0') && (puVar6 == puVar24)) {
                  lVar20 = *plStack_4848;
                  *(undefined8 *)(&stack0x00000030 + lVar12) = 0;
                  puStack_4890 = &UNK_142578a30;
                  puStack_4870 = puVar25;
                  puStack_4868 = puVar25;
                  puStack_4860 = puVar25;
                  lStack_4858 = lVar20;
                  if (_DAT_142e9a6ec != 0) {
                    *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e50bbf;
                    EnterCriticalSection(0x142e9a720);
                  }
                  puStack_4888 = puVar25;
                  if (_DAT_1434c86a0 != _DAT_1434c8698) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50fa6;
                    puStack_4888 = (uint *)FUN_140011170(0x1434c8668);
                  }
                  if (_DAT_142e9a6ec != 0) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50fc0;
                    LeaveCriticalSection(0x142e9a720);
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50fca;
                  FUN_140010a20(&puStack_4890);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e50ff6;
                  puStack_48a8 = puVar25;
                  puStack_48a0 = puVar25;
                  puStack_4898 = puVar25;
                  puStack_4820 = puVar25;
                  iVar11 = FUN_1417b88d0(*(undefined8 *)(&stack0x00000038 + lVar12),1,&puStack_4890,
                                         0);
                  puVar24 = puVar25;
                  puVar34 = puVar25;
                  if (0 < iVar11) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51007;
                    puVar16 = (uint *)FUN_1417437c0(&puStack_4890);
                    lVar20 = lStack_4858;
                    bVar35 = false;
                    puVar27 = puVar25;
                    if ((puStack_4888 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      if ((_DAT_1434c8630 != 0) && (*puStack_4888 < _DAT_1434c8660)) {
                        puVar27 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puStack_4888 * 8);
                      }
                    }
                    puVar32 = puVar25;
                    bVar9 = false;
                    if (puVar27 != (uint *)0x0) {
                      do {
                        bVar35 = bVar9;
                        puVar24 = *(uint **)puVar27;
                        if (puVar24 != (uint *)0x0) {
                          pcVar5 = *(code **)(*(longlong *)puVar24 + 0x48);
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51058;
                          cVar10 = (*pcVar5)(puVar24);
                          if ((cVar10 != '\0') && (puVar24 != puVar13)) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5106e;
                            lVar28 = FUN_141e5f050(&plStack_4848,puVar24);
                            if ((lVar28 != 0) &&
                               (*(uint *)(*(longlong *)(lVar28 + 0x30) + 0x10) <
                                *(uint *)(*(longlong *)(lVar20 + 0x30) + 0x10))) {
                              if (puVar34 == puVar25) {
                                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e510a8;
                                FUN_14075e200(&puStack_48a8,puVar25,puVar27);
                                puVar34 = puStack_4898;
                              }
                              else {
                                *(undefined8 *)puVar25 = *(undefined8 *)puVar27;
                                puStack_48a0 = puVar25 + 2;
                              }
                              puVar25 = puStack_48a0;
                              if (puVar24 == puVar16) {
                                bVar35 = true;
                              }
                            }
                          }
                        }
                        puVar27 = *(uint **)(puVar27 + 2);
                        bVar9 = bVar35;
                      } while (puVar27 != (uint *)0x0);
                      puVar32 = *(uint **)(&stack0x00000030 + lVar12);
                      puVar24 = puStack_48a8;
                    }
                    uVar23 = (longlong)puVar25 - (longlong)puVar24 >> 3;
                    puVar25 = puVar32;
                    lVar20 = lStack_4858;
                    if (uVar23 != 0) {
                      uVar18 = 0;
                      *(undefined4 *)(&stack0x00000030 + lVar12) = 0;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e510f4;
                      FUN_1400342b0(&puStack_4870,0,&stack0x00000030 + lVar12);
                      if (!bVar35) {
                        if (plStack_4880 != (longlong *)0x0) {
                          uVar18 = (uint)*(ushort *)(plStack_4880 + 1);
                        }
                        if (plStack_4878 == (longlong *)0x0) {
                          uVar26 = 0;
                        }
                        else {
                          uVar26 = (uint)*(ushort *)(plStack_4878 + 1);
                        }
                        uVar19 = puVar6[2];
                        *(uint *)((longlong)auStackX_8 + lVar12) = uVar18;
                        *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar26;
                        *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51146;
                        iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                        puVar16 = *(uint **)(puVar24 + (longlong)iVar11 * 2);
                      }
                      *(uint **)(&stack0x00000030 + lVar12) = puStack_4868;
                      puVar25 = puStack_4868;
                      lVar20 = lStack_4858;
                      puStack_4820 = puVar16;
                    }
                  }
                  puVar27 = (uint *)0x0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51167;
                  FUN_140010a20(&puStack_4890);
                  puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51181;
                  puStack_4850 = puVar27;
                  iVar11 = FUN_1417b88d0(puVar16,2,&puStack_4890,0);
                  puVar32 = puStack_4888;
                  if (0 < iVar11) {
                    puVar16 = puVar24;
                    puStack_48a0 = puVar24;
                    if ((puStack_4888 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      if ((_DAT_1434c8630 != 0) && (*puStack_4888 < _DAT_1434c8660)) {
                        puVar27 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puStack_4888 * 8);
                      }
                    }
                    for (; puStack_4888 = puVar32, puVar27 != (uint *)0x0;
                        puVar27 = *(uint **)(puVar27 + 2)) {
                      puVar24 = *(uint **)puVar27;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e511df;
                      puStack_4828 = puVar24;
                      cVar10 = FUN_1416e7940(puVar24);
                      if ((cVar10 != '\0') && (puVar24 != puVar13)) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e511f4;
                        lVar28 = FUN_141e5f050(&plStack_4848,puVar24);
                        if ((lVar28 != 0) &&
                           (*(uint *)(*(longlong *)(lVar28 + 0x30) + 0x10) <
                            *(uint *)(*(longlong *)(lVar20 + 0x30) + 0x10))) {
                          if (puVar34 == puVar16) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5122b;
                            FUN_14075e200(&puStack_48a8,puVar16,&puStack_4828);
                            puVar16 = puStack_48a0;
                            puVar34 = puStack_4898;
                          }
                          else {
                            *(uint **)puVar16 = puVar24;
                            puStack_48a0 = puVar16 + 2;
                            puVar16 = puStack_48a0;
                          }
                        }
                      }
                      puVar24 = puStack_48a8;
                      puVar32 = puStack_4888;
                    }
                    uVar23 = (longlong)puVar16 - (longlong)puVar24 >> 3;
                    if (uVar23 != 0) {
                      *(undefined4 *)(&stack0x00000030 + lVar12) = 1;
                      if (puStack_4860 == puVar25) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51284;
                        FUN_1400342b0(&puStack_4870,puVar25,&stack0x00000030 + lVar12);
                      }
                      else {
                        *puVar25 = 1;
                        puStack_4868 = puVar25 + 1;
                      }
                      puVar25 = puStack_4868;
                      *(uint **)(&stack0x00000030 + lVar12) = puStack_4868;
                      uVar26 = 0;
                      uVar18 = uVar26;
                      if (plStack_4880 != (longlong *)0x0) {
                        uVar18 = (uint)*(ushort *)(plStack_4880 + 1);
                      }
                      if (plStack_4878 != (longlong *)0x0) {
                        uVar26 = (uint)*(ushort *)(plStack_4878 + 1);
                      }
                      uVar19 = puVar6[2];
                      *(uint *)((longlong)auStackX_8 + lVar12) = uVar18;
                      *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar26;
                      *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e512dd;
                      iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                      puStack_4850 = *(uint **)(puVar24 + (longlong)iVar11 * 2);
                    }
                    puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                  }
                  puVar27 = (uint *)0x0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e512fa;
                  FUN_140010a20(&puStack_4890);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5130f;
                  puStack_4828 = puVar27;
                  iVar11 = FUN_1417b88d0(puVar16,4,&puStack_4890,0);
                  if (0 < iVar11) {
                    puVar16 = puVar24;
                    puStack_48a0 = puVar24;
                    if ((puVar32 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      if ((_DAT_1434c8630 != 0) && (*puVar32 < _DAT_1434c8660)) {
                        puVar27 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar32 * 8);
                      }
                    }
                    for (; puVar27 != (uint *)0x0; puVar27 = *(uint **)(puVar27 + 2)) {
                      puVar24 = *(uint **)puVar27;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5136f;
                      puStack_4830 = puVar24;
                      cVar10 = FUN_1416e7940(puVar24);
                      if ((cVar10 != '\0') && (puVar24 != puVar13)) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51384;
                        lVar28 = FUN_141e5f050(&plStack_4848,puVar24);
                        if ((lVar28 != 0) &&
                           (*(uint *)(*(longlong *)(lVar28 + 0x30) + 0x10) <
                            *(uint *)(*(longlong *)(lVar20 + 0x30) + 0x10))) {
                          if (puVar34 == puVar16) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e513bb;
                            FUN_14075e200(&puStack_48a8,puVar16,&puStack_4830);
                            puVar16 = puStack_48a0;
                            puVar34 = puStack_4898;
                          }
                          else {
                            *(uint **)puVar16 = puVar24;
                            puStack_48a0 = puVar16 + 2;
                            puVar16 = puStack_48a0;
                          }
                        }
                      }
                      puVar24 = puStack_48a8;
                      puVar32 = puStack_4888;
                    }
                    uVar23 = (longlong)puVar16 - (longlong)puVar24 >> 3;
                    if (uVar23 != 0) {
                      *(undefined4 *)(&stack0x00000030 + lVar12) = 2;
                      if (puStack_4860 == puVar25) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51415;
                        FUN_1400342b0(&puStack_4870,puVar25,&stack0x00000030 + lVar12);
                      }
                      else {
                        *puVar25 = 2;
                        puStack_4868 = puVar25 + 1;
                      }
                      puVar25 = puStack_4868;
                      *(uint **)(&stack0x00000030 + lVar12) = puStack_4868;
                      uVar26 = 0;
                      uVar18 = uVar26;
                      if (plStack_4880 != (longlong *)0x0) {
                        uVar18 = (uint)*(ushort *)(plStack_4880 + 1);
                      }
                      if (plStack_4878 != (longlong *)0x0) {
                        uVar26 = (uint)*(ushort *)(plStack_4878 + 1);
                      }
                      uVar19 = puVar6[2];
                      *(uint *)((longlong)auStackX_8 + lVar12) = uVar18;
                      *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar26;
                      *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5146d;
                      iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                      puStack_4828 = *(uint **)(puVar24 + (longlong)iVar11 * 2);
                    }
                    puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                  }
                  puVar27 = (uint *)0x0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5148a;
                  FUN_140010a20(&puStack_4890);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5149c;
                  puStack_4830 = puVar27;
                  iVar11 = FUN_1417b8c00(puVar16,2,&puStack_4890);
                  if (0 < iVar11) {
                    puVar16 = puVar24;
                    puStack_48a0 = puVar24;
                    if ((puVar32 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      if ((_DAT_1434c8630 != 0) && (*puVar32 < _DAT_1434c8660)) {
                        puVar27 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar32 * 8);
                      }
                    }
                    for (; puVar27 != (uint *)0x0; puVar27 = *(uint **)(puVar27 + 2)) {
                      puVar24 = *(uint **)puVar27;
                      puStack_4818 = puVar24;
                      if (puVar24 != (uint *)0x0) {
                        pcVar5 = *(code **)(*(longlong *)puVar24 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e514f5;
                        cVar10 = (*pcVar5)(puVar24);
                        if ((cVar10 != '\0') && (puVar24 != puVar13)) {
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5150a;
                          lVar28 = FUN_141e5f050(&plStack_4848,puVar24);
                          if ((lVar28 != 0) &&
                             (*(uint *)(*(longlong *)(lVar28 + 0x30) + 0x10) <
                              *(uint *)(*(longlong *)(lVar20 + 0x30) + 0x10))) {
                            if (puVar34 == puVar16) {
                              *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51541;
                              FUN_14075e200(&puStack_48a8,puVar16,&puStack_4818);
                              puVar16 = puStack_48a0;
                              puVar34 = puStack_4898;
                            }
                            else {
                              *(uint **)puVar16 = puVar24;
                              puStack_48a0 = puVar16 + 2;
                              puVar16 = puStack_48a0;
                            }
                          }
                        }
                      }
                      puVar24 = puStack_48a8;
                      puVar32 = puStack_4888;
                    }
                    uVar23 = (longlong)puVar16 - (longlong)puVar24 >> 3;
                    if (uVar23 != 0) {
                      *(undefined4 *)(&stack0x00000030 + lVar12) = 4;
                      if (puStack_4860 == puVar25) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5159b;
                        FUN_1400342b0(&puStack_4870,puVar25,&stack0x00000030 + lVar12);
                      }
                      else {
                        *puVar25 = 4;
                        puStack_4868 = puVar25 + 1;
                      }
                      puVar25 = puStack_4868;
                      *(uint **)(&stack0x00000030 + lVar12) = puStack_4868;
                      uVar26 = 0;
                      uVar18 = uVar26;
                      if (plStack_4880 != (longlong *)0x0) {
                        uVar18 = (uint)*(ushort *)(plStack_4880 + 1);
                      }
                      if (plStack_4878 != (longlong *)0x0) {
                        uVar26 = (uint)*(ushort *)(plStack_4878 + 1);
                      }
                      uVar19 = puVar6[2];
                      *(uint *)((longlong)auStackX_8 + lVar12) = uVar18;
                      *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar26;
                      *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e515f3;
                      iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                      puStack_4830 = *(uint **)(puVar24 + (longlong)iVar11 * 2);
                    }
                    puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                  }
                  puVar33 = (undefined8 *)0x0;
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51610;
                  FUN_140010a20(&puStack_4890);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51625;
                  puStack_4810 = puVar33;
                  iVar11 = FUN_1417b8c00(puVar16,1,&puStack_4890);
                  lVar20 = lStack_4858;
                  puVar27 = puVar24;
                  plVar22 = plStack_4880;
                  uVar36 = extraout_XMM0_Da;
                  if (0 < iVar11) {
                    puVar30 = puVar33;
                    if ((puVar32 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                      if ((_DAT_1434c8630 != 0) && (*puVar32 < _DAT_1434c8660)) {
                        puVar30 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar32 * 8);
                      }
                    }
                    puStack_48a0 = puVar24;
                    if (puVar30 != (undefined8 *)0x0) {
                      do {
                        puVar25 = (uint *)*puVar30;
                        puStack_4818 = puVar25;
                        if (puVar25 != (uint *)0x0) {
                          pcVar5 = *(code **)(*(longlong *)puVar25 + 0x48);
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51685;
                          cVar10 = (*pcVar5)();
                          uVar36 = extraout_XMM0_Da_00;
                          if ((cVar10 != '\0') && (puVar25 != puVar13)) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5169a;
                            lVar28 = FUN_141e5f050(&plStack_4848,puVar25);
                            uVar36 = extraout_XMM0_Da_01;
                            if ((lVar28 != 0) &&
                               (*(uint *)(*(longlong *)(lVar28 + 0x30) + 0x10) <
                                *(uint *)(*(longlong *)(lVar20 + 0x30) + 0x10))) {
                              if (puVar34 == puVar24) {
                                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e516d1;
                                uVar36 = FUN_14075e200(&puStack_48a8,puVar24,&puStack_4818);
                                puVar24 = puStack_48a0;
                                puVar34 = puStack_4898;
                              }
                              else {
                                *(uint **)puVar24 = puVar25;
                                puStack_48a0 = puVar24 + 2;
                                puVar24 = puStack_48a0;
                              }
                            }
                          }
                        }
                        puVar30 = (undefined8 *)puVar30[1];
                      } while (puVar30 != (undefined8 *)0x0);
                      puVar25 = *(uint **)(&stack0x00000030 + lVar12);
                      puVar27 = puStack_48a8;
                      puVar33 = puStack_4810;
                    }
                    uVar23 = (longlong)puVar24 - (longlong)puVar27 >> 3;
                    if (uVar23 == 0) {
                      puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                      plVar22 = plStack_4880;
                    }
                    else {
                      *(undefined4 *)(&stack0x00000030 + lVar12) = 5;
                      if (puStack_4860 == puVar25) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51730;
                        FUN_1400342b0(&puStack_4870,puVar25,&stack0x00000030 + lVar12);
                      }
                      else {
                        *puVar25 = 5;
                        puStack_4868 = puVar25 + 1;
                      }
                      puVar25 = puStack_4868;
                      plVar22 = plStack_4880;
                      uVar18 = 0;
                      if (plStack_4880 == (longlong *)0x0) {
                        uVar26 = 0;
                      }
                      else {
                        uVar26 = (uint)*(ushort *)(plStack_4880 + 1);
                      }
                      if (plStack_4878 != (longlong *)0x0) {
                        uVar18 = (uint)*(ushort *)(plStack_4878 + 1);
                      }
                      uVar19 = puVar6[2];
                      *(uint *)((longlong)auStackX_8 + lVar12) = uVar26;
                      *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar18;
                      *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51780;
                      iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                      puVar33 = *(undefined8 **)(puVar27 + (longlong)iVar11 * 2);
                      puVar16 = *(uint **)(&stack0x00000038 + lVar12);
                      uVar36 = extraout_XMM0_Da_02;
                    }
                  }
                  uVar23 = (longlong)puVar25 - (longlong)puStack_4870 >> 2;
                  if (uVar23 != 0) {
                    if (plVar22 == (longlong *)0x0) {
                      uVar18 = 0;
                    }
                    else {
                      uVar18 = (uint)*(ushort *)(plVar22 + 1);
                    }
                    if (plStack_4878 == (longlong *)0x0) {
                      uVar26 = 0;
                    }
                    else {
                      uVar26 = (uint)*(ushort *)(plStack_4878 + 1);
                    }
                    uVar19 = puVar6[2];
                    *(uint *)((longlong)auStackX_8 + lVar12) = uVar18;
                    *(uint *)(auStackX_18 + lVar12 + -0x18) = uVar26;
                    *(uint *)(&stack0xfffffffffffffff8 + lVar12) = (uint)(ushort)uVar19;
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e517f8;
                    iVar11 = FUN_1417f35d0(3,uVar23 & 0xffffffff,1,0x186a2);
                    if (uVar23 <= (ulonglong)(longlong)iVar11) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f91;
                      FUN_14001d5f0();
                      goto LAB_141e51f92;
                    }
                    uVar18 = puStack_4870[iVar11];
                    if (uVar18 == 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51a0a;
                      FUN_141720240(&DAT_142c64650);
                      puVar24 = puStack_4820;
                      _DAT_142c67198 = (undefined2)puStack_4820[2];
                      _DAT_142c6719a = (ulonglong)(ushort)puVar16[2];
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51a40;
                      FUN_1400b3d40(auStack_47e8);
                      uVar14 = 0x5cc71;
LAB_141e51a45:
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51a5c;
                      uVar14 = FUN_14171cec0(&DAT_142c64650,uVar14);
                      puVar31 = auStack_47e8;
                      for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                        *puVar31 = 0;
                        puVar31 = puVar31 + 1;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51a7b;
                      FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                      *(uint **)(&stack0x00000050 + lVar12) = puVar16;
                      *(uint **)(&stack0x00000048 + lVar12) = puVar24;
                      puStack_27d0 = puVar16;
                      puStack_27c0 = puVar24;
                    }
                    else {
                      if (uVar18 == 1) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e519c1;
                        FUN_141720240(&DAT_142c64650);
                        puVar24 = puStack_4850;
                        _DAT_142c67198 = (undefined2)puStack_4850[2];
                        _DAT_142c6719a = (ulonglong)(ushort)puVar16[2];
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e519f7;
                        FUN_1400b3d40(auStack_47e8);
                        uVar14 = 0x5cc72;
                        goto LAB_141e51a45;
                      }
                      if (uVar18 == 2) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5196f;
                        FUN_141720240(&DAT_142c64650);
                        puVar25 = puStack_4828;
                        puVar24 = *(uint **)(&stack0x00000038 + lVar12);
                        _DAT_142c67198 = (undefined2)puStack_4828[2];
                        _DAT_142c6719a = (ulonglong)(ushort)puVar24[2];
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e519ab;
                        FUN_1400b3d40(auStack_47e8);
                        uVar14 = 0x5cc73;
                      }
                      else {
                        if (uVar18 != 4) {
                          uVar36 = extraout_XMM0_Da_03;
                          if (uVar18 == 5) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5183f;
                            FUN_141e5f5c0();
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5184b;
                            FUN_141720240(&DAT_142c64650);
                            _DAT_142c67198 = *(undefined2 *)(puVar33 + 1);
                            _DAT_142c6719a = (ulonglong)(ushort)puVar16[2];
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51885;
                            uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc74);
                            puVar31 = auStack_26b8;
                            for (lVar20 = 0x100; lVar20 != 0; lVar20 = lVar20 + -1) {
                              *puVar31 = 0;
                              puVar31 = puVar31 + 1;
                            }
                            *(uint **)(auStackX_18 + lVar12 + -0x18) = puVar16;
                            *(undefined8 **)(&stack0xfffffffffffffff8 + lVar12) = puVar33;
                            uVar2 = *(undefined2 *)(puVar33 + 1);
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e518b7;
                            uVar36 = FUN_14074f5c0(uVar2,uVar14,auStack_26b8,0x45);
                          }
                          goto LAB_141e51ae8;
                        }
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e518c8;
                        FUN_141720240(&DAT_142c64650);
                        puVar25 = puStack_4830;
                        puVar24 = *(uint **)(&stack0x00000038 + lVar12);
                        _DAT_142c67198 = (undefined2)puStack_4830[2];
                        _DAT_142c6719a = (ulonglong)(ushort)puVar24[2];
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51904;
                        FUN_1400b3d40(auStack_47e8);
                        uVar14 = 0x5cc7f;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51920;
                      uVar14 = FUN_14171cec0(&DAT_142c64650,uVar14);
                      puVar31 = auStack_47e8;
                      for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                        *puVar31 = 0;
                        puVar31 = puVar31 + 1;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e5193f;
                      FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                      *(uint **)(&stack0x00000048 + lVar12) = puVar25;
                      *(uint **)(&stack0x00000050 + lVar12) = puVar24;
                      puStack_27d0 = puVar24;
                      puStack_27c0 = puVar25;
                    }
                    uStack_48c0 = uVar7 << 8;
                    *(undefined2 *)(&stack0x00000040 + lVar12) = 0x9d;
                    uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                    uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                    uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                    uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                           *(undefined4 *)(&stack0x00000050 + lVar12));
                    uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                           *(undefined4 *)(&stack0x00000058 + lVar12));
                    uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x1ee118);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51ae7;
                    puStack_27c8 = puStack_27c0;
                    uVar36 = FUN_1400d3e20((undefined8 *)(_DAT_142e98bc8 + 0x1ee118),uVar14,
                                           auStack_47e8);
                  }
LAB_141e51ae8:
                  if (puVar27 != (uint *)0x0) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51aff;
                    FUN_140745a50(uVar36,puVar27,(longlong)puVar34 - (longlong)puVar27 >> 3);
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b09;
                  FUN_1400152f0(&puStack_4890);
                  puVar24 = puStack_4870;
                  if (puStack_4870 != (uint *)0x0) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b18;
                    lVar20 = FUN_140014ed0();
                    plVar22 = *(longlong **)(lVar20 + 0x28);
                    pcVar5 = *(code **)(*plVar22 + 0x58);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b25;
                    (*pcVar5)(plVar22,puVar24);
                  }
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b2f;
                FUN_141e5f5c0();
                puVar24 = *(uint **)(&stack0x00000038 + lVar12);
                if (puVar24 == puVar13) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b3e;
                  lVar20 = FUN_140685840();
                  *(undefined8 *)((longlong)auStackX_8 + lVar12) = 0;
                  *(undefined8 *)(auStackX_18 + lVar12 + -0x18) = 0;
                  (&stack0xfffffffffffffff8)[lVar12] = 0;
                  uVar36 = *(undefined4 *)(lVar20 + 0x3424);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51b62;
                  FUN_14179e360(puVar24,0xb,uVar36,1);
                }
                uVar18 = 0;
                if (((puVar6 == puVar24) && (*plStack_4848 != 0)) &&
                   (lVar20 = *(longlong *)(*plStack_4848 + 0x20), lVar20 != 0)) {
                  cVar10 = *(char *)(lVar20 + 0x10);
                  if (cVar10 == '\x01') {
                    uVar14 = 1;
                  }
                  else if (cVar10 == '\x02') {
                    uVar14 = 2;
                  }
                  else {
                    if (cVar10 != '\x03') goto LAB_141e51bce;
                    uVar14 = 3;
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51ba9;
                  lVar20 = FUN_140685840();
                  *(undefined8 *)((longlong)auStackX_8 + lVar12) = 0;
                  *(undefined8 *)(auStackX_18 + lVar12 + -0x18) = 0;
                  (&stack0xfffffffffffffff8)[lVar12] = 0;
                  uVar36 = *(undefined4 *)(lVar20 + 0x3428);
                  *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e51bce;
                  FUN_14179e360(puVar24,uVar14,uVar36,1);
                }
LAB_141e51bce:
                puStack_4850 = (uint *)0x300000000;
                *(undefined4 *)(&stack0x00000030 + lVar12) = 0;
                puVar33 = (undefined8 *)0x3;
                uVar23 = 0;
                puStack_4810 = puVar33;
                do {
                  plVar22 = (longlong *)
                            (lStack_47f8 + ((uVar23 & 0xff) + 0x14948) * 0x18 + _DAT_142e98bc8);
                  lVar20 = plVar22[1];
                  lVar28 = *plVar22;
                  if (lVar28 != lVar20) {
                    uVar18 = 0;
                    do {
                      puVar24 = *(uint **)(lVar28 + 8);
                      iVar11 = 0;
                      uVar26 = uVar18;
                      if (puVar24 != (uint *)0x0) {
                        pcVar5 = *(code **)(*(longlong *)puVar24 + 0x48);
                        *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51c49;
                        cVar10 = (*pcVar5)(puVar24);
                        if (cVar10 != '\0') {
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51c56;
                          lVar17 = FUN_140685840();
                          iVar3 = *(int *)(lVar17 + 0x1c5c);
                          uVar19 = uVar18;
                          if (puVar24 == puVar13) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51c66;
                            lVar17 = FUN_140685840();
                            uVar19 = *(uint *)(lVar17 + 0x1c54);
                          }
                          if (puVar24 == puVar6) {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51c7d;
                            lVar17 = FUN_140685840();
                            iVar11 = *(int *)(lVar17 + 0x1c58);
                          }
                          pcVar5 = *(code **)(*(longlong *)puVar24 + 0x48);
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51c93;
                          cVar10 = (*pcVar5)(puVar24);
                          if (cVar10 == '\0') {
                            bVar35 = false;
                          }
                          else {
                            bVar35 = puVar24 == *(uint **)(_DAT_142e98bc8 + 0xe0);
                          }
                          auStackX_18[lVar12] = 0;
                          auStackX_10[lVar12] = 0;
                          *(undefined1 *)((longlong)auStackX_8 + lVar12) = 0;
                          *(undefined8 *)(auStackX_18 + lVar12 + -0x18) = 0;
                          (&stack0xfffffffffffffff8)[lVar12] = 0;
                          *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e51cd4;
                          FUN_14175cbd0(puVar24,1,iVar3 + uVar19 + iVar11,bVar35);
                        }
                      }
                      do {
                        if ((uVar26 < 2) &&
                           (plVar22 = *(longlong **)(lVar28 + 8 + (ulonglong)(uVar26 + 1) * 8),
                           plVar22 != (longlong *)0x0)) {
                          pcVar5 = *(code **)(*plVar22 + 0x48);
                          *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51cf3;
                          cVar10 = (*pcVar5)(plVar22);
                          if (cVar10 != '\0') {
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51cfc;
                            lVar17 = FUN_140685840();
                            uVar36 = *(undefined4 *)(lVar17 + 0x1c5c);
                            pcVar5 = *(code **)(*plVar22 + 0x48);
                            *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51d0c;
                            cVar10 = (*pcVar5)(plVar22);
                            if (cVar10 == '\0') {
                              bVar35 = false;
                            }
                            else {
                              bVar35 = plVar22 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
                            }
                            auStackX_18[lVar12] = 0;
                            auStackX_10[lVar12] = 0;
                            *(undefined1 *)((longlong)auStackX_8 + lVar12) = 0;
                            *(undefined8 *)(auStackX_18 + lVar12 + -0x18) = 0;
                            (&stack0xfffffffffffffff8)[lVar12] = 0;
                            *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e51d4d;
                            FUN_14175cbd0(plVar22,1,uVar36,bVar35);
                          }
                        }
                        uVar26 = uVar26 + 1;
                      } while (uVar26 != 2);
                      lVar28 = lVar28 + 0x70;
                    } while (lVar28 != lVar20);
                    uVar18 = *(uint *)(&stack0x00000030 + lVar12);
                    puVar33 = puStack_4810;
                  }
                  lVar20 = _DAT_142e98bc8;
                  uVar18 = uVar18 + 1;
                  *(uint *)(&stack0x00000030 + lVar12) = uVar18;
                  uVar23 = (ulonglong)uVar18;
                } while (uVar18 != (uint)puVar33);
                plVar22 = *(longlong **)(_DAT_142e98bc8 + 0x5566b0);
                plVar29 = *(longlong **)(_DAT_142e98bc8 + 0x556770);
                if (puVar6 == (uint *)0x0) {
LAB_141e51db6:
                  plVar4 = plStack_4878;
                  if (plStack_4878 != (longlong *)0x0) {
                    pcVar5 = *(code **)(*plStack_4878 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51dc8;
                    cVar10 = (*pcVar5)(plStack_4878);
                    if ((cVar10 != '\0') && ((short)plVar4[1] == 0x1b8)) goto LAB_141e51df0;
                  }
                  plVar4 = plStack_4880;
                  if (plStack_4880 != (longlong *)0x0) {
                    pcVar5 = *(code **)(*plStack_4880 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51de5;
                    cVar10 = (*pcVar5)(plStack_4880);
                    if ((cVar10 != '\0') && ((short)plVar4[1] == 0x1b8)) goto LAB_141e51df0;
                  }
                }
                else {
                  pcVar5 = *(code **)(*(longlong *)puVar6 + 0x48);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51dab;
                  cVar10 = (*pcVar5)(puVar6);
                  if ((cVar10 == '\0') || ((short)puVar6[2] != 0x1b8)) goto LAB_141e51db6;
LAB_141e51df0:
                  if (plVar22 != (longlong *)0x0) {
                    pcVar5 = *(code **)(*plVar22 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51dfe;
                    cVar10 = (*pcVar5)(plVar22);
                    if ((cVar10 != '\0') && (*(char *)((longlong)plVar22 + 0xf9) != '\0')) {
                      *(undefined1 *)(lVar20 + 0x1ed591) = 1;
                    }
                  }
                }
                if (puVar6 != (uint *)0x0) {
                  pcVar5 = *(code **)(*(longlong *)puVar6 + 0x48);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51e20;
                  cVar10 = (*pcVar5)(puVar6);
                  if (((cVar10 != '\0') && ((short)puVar6[2] == 0x290)) &&
                     (plVar29 != (longlong *)0x0)) {
                    pcVar5 = *(code **)(*plVar29 + 0x48);
                    *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51e3e;
                    cVar10 = (*pcVar5)(plVar29);
                    if ((cVar10 != '\0') && (*(char *)((longlong)plVar29 + 0xf9) != '\0')) {
                      *(undefined1 *)(lVar20 + 0x1ed592) = 1;
                    }
                  }
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51e5e;
                FUN_141720240(&DAT_142c64650);
                _DAT_142c67198 = (undefined2)puVar13[2];
                _DAT_142c6719a = 0;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51e7d;
                FUN_1400b3d40(auStack_47e8);
                uStack_48c0 = uVar7 << 8;
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51e98;
                uVar14 = FUN_14171cec0(&DAT_142c64650,0x5cc75);
                puVar31 = auStack_47e8;
                for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
                  *puVar31 = 0;
                  puVar31 = puVar31 + 1;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51eb7;
                FUN_1417204c0(auStack_47e8,uVar14,0xfff);
                *(uint **)(&stack0x00000048 + lVar12) = puVar13;
                *(uint **)(&stack0x00000050 + lVar12) = puVar13;
                *(undefined2 *)(&stack0x00000040 + lVar12) = 0x2e;
                uStack_27b0 = *(ulonglong *)(&stack0x00000040 + lVar12);
                uStack_27a8 = *(undefined8 *)(&stack0x00000048 + lVar12);
                uStack_27a0 = CONCAT44(*(undefined4 *)(&stack0x00000054 + lVar12),
                                       *(undefined4 *)(&stack0x00000050 + lVar12));
                uStack_2798 = CONCAT44(*(undefined4 *)(&stack0x0000005c + lVar12),
                                       *(undefined4 *)(&stack0x00000058 + lVar12));
                uStack_2790 = CONCAT44(0xffffffff,uStack_48c0);
                uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x1ee118);
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f1c;
                puStack_27e0 = puVar13;
                puStack_27c0 = puVar13;
                FUN_1400d3e20((undefined8 *)(_DAT_142e98bc8 + 0x1ee118),uVar14,auStack_47e8);
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f29;
                FUN_1400179f0(&ppuStack_25b8);
                *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f33;
                FUN_1406b10b0(&puStack_4808);
                plVar22 = plStack_4848;
                if (plStack_4848 != (longlong *)0x0) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f42;
                  lVar20 = FUN_140014ed0();
                  plVar29 = *(longlong **)(lVar20 + 0x28);
                  pcVar5 = *(code **)(*plVar29 + 0x58);
                  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f4f;
                  (*pcVar5)(plVar29,plVar22);
                }
              }
            }
          }
        }
      }
    }
  }
LAB_141e51f50:
  *(undefined1 **)((longlong)&uStack_30 + lVar12) = &LAB_141e51f5c;
  FUN_1400b3de0(auStack_2788);
LAB_141e51f5c:
  *(undefined8 *)((longlong)&uStack_30 + lVar12) = 0x141e51f6b;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar12));
  return;
}

