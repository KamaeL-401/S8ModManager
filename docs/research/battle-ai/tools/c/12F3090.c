
/* WARNING: Removing unreachable block (ram,0x0001412f38ec) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412f3090(longlong param_1)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  uint uVar5;
  undefined *puVar6;
  code *pcVar7;
  byte bVar8;
  byte bVar9;
  int iVar10;
  longlong lVar11;
  ulonglong uVar12;
  undefined8 uVar13;
  longlong lVar14;
  undefined4 *puVar15;
  byte bVar16;
  uint *puVar17;
  undefined **ppuVar18;
  longlong lVar19;
  char *pcVar20;
  undefined8 unaff_RBX;
  ulonglong uVar21;
  longlong *plVar22;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  longlong lVar23;
  undefined *puVar24;
  byte bVar25;
  undefined4 uVar26;
  undefined **ppuVar27;
  undefined **ppuVar28;
  longlong unaff_GS_OFFSET;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 uVar29;
  char acStackX_8 [16];
  longlong lStackX_18;
  undefined8 uStackX_20;
  undefined *puStack_26f8;
  undefined8 uStack_26f0;
  undefined *puStack_26e8;
  undefined4 *puStack_26e0;
  undefined4 uStack_26d8;
  undefined8 uStack_26d4;
  undefined4 uStack_26cc;
  undefined1 uStack_26c8;
  undefined8 *puStack_26c0;
  longlong *plStack_26b8;
  ulonglong uStack_26b0;
  longlong lStack_26a8;
  undefined **ppuStack_26a0;
  undefined4 uStack_2698;
  undefined **ppuStack_2690;
  undefined4 uStack_2688;
  undefined **ppuStack_2680;
  undefined4 uStack_2678;
  undefined4 uStack_2674;
  undefined8 uStack_2670;
  undefined1 auStack_2668 [8];
  undefined1 *puStack_2660;
  undefined *puStack_2658;
  undefined4 uStack_2650;
  undefined *puStack_2648;
  longlong lStack_2640;
  undefined **ppuStack_2610;
  undefined8 uStack_2608;
  undefined1 *puStack_2600;
  undefined1 auStack_25f8 [56];
  undefined **ppuStack_25c0;
  longlong lStack_25b8;
  longlong lStack_25b0;
  ulonglong uStack_25a0;
  undefined4 uStack_2598;
  undefined4 uStack_2594;
  undefined4 uStack_2590;
  undefined **ppuStack_2588;
  undefined **ppuStack_2578;
  char *pcStack_2528;
  undefined4 uStack_2520;
  undefined4 uStack_24d0;
  undefined4 uStack_24c8;
  undefined4 uStack_2498;
  undefined4 uStack_2494;
  undefined4 uStack_2490;
  undefined **ppuStack_2488;
  undefined *apuStack_2478 [1160];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x1412f30ac;
  lVar11 = FUN_141229490();
  lVar11 = -lVar11;
  uStack_2608 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002780 + lVar11) = unaff_RBX;
  *(undefined8 *)(&stack0x00002788 + lVar11) = unaff_RSI;
  *(undefined8 *)(&stack0x00002790 + lVar11) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar11);
  *(undefined **)((longlong)&uStackX_20 + lVar11) = &UNK_14258c038;
  *(undefined8 *)(&stack0x00000028 + lVar11) = 0;
  lStack_26a8 = param_1;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f3114;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)(&stack0x00000028 + lVar11) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3137;
    uVar13 = FUN_140011170(0x1434c8668);
    *(undefined8 *)(&stack0x00000028 + lVar11) = uVar13;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3152;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined **)(acStackX_8 + lVar11 + 8) = &UNK_14258c038;
  *(undefined8 *)((longlong)&lStackX_18 + lVar11) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f3173;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)&lStackX_18 + lVar11) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3196;
    uVar13 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)&lStackX_18 + lVar11) = uVar13;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31b1;
    LeaveCriticalSection(0x142e9a720);
  }
  lVar14 = param_1 + 0x20;
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31c3;
  FUN_1412f41e0(lVar14,1);
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31d0;
  FUN_1412f4120(lVar14,(longlong)&uStackX_20 + lVar11);
  puStack_26f8 = &UNK_14258c038;
  uStack_26f0 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31e1;
  FUN_140010d10(&puStack_26f8);
  puStack_26e8 = &UNK_14258c038;
  puStack_26e0 = (undefined4 *)0x0;
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31f3;
  FUN_140010d10(&puStack_26e8);
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f31fd;
  FUN_140010a20(&puStack_26f8);
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3206;
  FUN_140010a20(&puStack_26e8);
  uStack_26d8 = 0;
  uStack_26d4 = 0;
  uStack_26cc = 0xffffffff;
  uStack_26c8 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3224;
  uVar12 = func_0x0001400163c0(0);
  uVar26 = 0x14000;
  ppuVar27 = (undefined **)0x0;
  uStack_26b0 = uVar12;
  do {
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f323d;
    FUN_14001a2a0(&lStack_25b8);
    lVar19 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar19 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar19 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xc40 + lVar19) +
               lVar19;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f327b;
    lStack_25b0 = FUN_140186360();
    lStack_25b8 = (longlong)&uStackX_20 + lVar11;
    lStack_25b0 = lStack_25b0 + 0x119398;
    uStack_2598 = 1;
    uStack_2594 = 1;
    uStack_2590 = 1;
    pcStack_2528 = acStackX_8 + lVar11 + 8;
    uStack_2520 = 1;
    ppuStack_2588 = &puStack_26e8;
    uStack_2498 = uStack_26d4._4_4_;
    uStack_24d0 = (undefined4)uStack_26d4;
    uStack_2494 = uStack_26cc;
    uStack_2490 = uStack_26d8;
    ppuStack_2578 = &puStack_26f8;
    uStack_24c8 = SUB84(ppuVar27,0);
    uStack_25a0 = uVar12;
    ppuVar28 = ppuVar27;
    if (lVar19 != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3328;
      FUN_141720190(apuStack_2478,lVar19);
      ppuVar28 = apuStack_2478;
    }
    ppuStack_2488 = ppuVar28;
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3350;
    FUN_140031e60(&lStack_25b8,1);
    puVar17 = *(uint **)((longlong)&lStackX_18 + lVar11);
    if (puVar17 == (uint *)0x0) {
      uVar21 = 0x14000;
    }
    else {
      uVar21 = (ulonglong)*puVar17;
    }
    if (*(longlong *)(_DAT_1434c8648 + uVar21 * 8) == 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3afe;
      FUN_1412f41e0(lVar14,1);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3b0b;
      FUN_1400179f0(&lStack_25b8);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3b13;
      FUN_1412f2b10(param_1);
      lVar14 = *(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x10);
      if (lVar14 != 0) {
        plVar22 = *(longlong **)(lVar14 + 0x1b8);
        pcVar7 = *(code **)(*plVar22 + 0x108);
        *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f3b3c;
        (*pcVar7)(plVar22,1);
      }
      plVar22 = *(longlong **)(lVar14 + 0x1c8);
      pcVar7 = *(code **)(*plVar22 + 0x108);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3b51;
      (*pcVar7)(plVar22,1);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3b5b;
      FUN_1400180b0(&puStack_26f8);
      *(undefined **)(acStackX_8 + lVar11 + 8) = &UNK_14258c038;
      puVar15 = *(undefined4 **)((longlong)&lStackX_18 + lVar11);
      if ((puVar15 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3b92;
          EnterCriticalSection(0x142e9a720);
          puVar15 = *(undefined4 **)((longlong)&lStackX_18 + lVar11);
        }
        if (puVar15 == (undefined4 *)0x0) {
          uVar29 = 0x14000;
        }
        else {
          uVar29 = *puVar15;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3baf;
        FUN_140015010(0x1434c8620,uVar29);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3bc0;
        FUN_140015180(0x1434c8668,*(undefined8 *)((longlong)&lStackX_18 + lVar11));
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f3bd6;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *(undefined ***)((longlong)&lStackX_18 + lVar11) = ppuVar27;
      *(undefined **)((longlong)&uStackX_20 + lVar11) = &UNK_14258c038;
      puVar15 = *(undefined4 **)(&stack0x00000028 + lVar11);
      if ((puVar15 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c0a;
          EnterCriticalSection(0x142e9a720);
          puVar15 = *(undefined4 **)(&stack0x00000028 + lVar11);
        }
        if (puVar15 != (undefined4 *)0x0) {
          uVar26 = *puVar15;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c26;
        FUN_140015010(0x1434c8620,uVar26);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c37;
        FUN_140015180(0x1434c8668,*(undefined8 *)(&stack0x00000028 + lVar11));
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c4d;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c5d;
      FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar11));
      return;
    }
    if (puVar17 == (uint *)0x0) {
      uVar21 = 0x14000;
    }
    else {
      uVar21 = (ulonglong)*puVar17;
    }
    ppuVar28 = ppuVar27;
    if (*(longlong *)(_DAT_1434c8648 + uVar21 * 8) != 0) {
      if ((puStack_26e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f33b3;
          EnterCriticalSection(0x142e9a720);
          puVar17 = *(uint **)((longlong)&lStackX_18 + lVar11);
        }
        if ((puStack_26e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar29 = *puStack_26e0;
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f33d9;
          FUN_140015010(0x1434c8620,uVar29);
          puVar17 = *(uint **)((longlong)&lStackX_18 + lVar11);
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f33f4;
          LeaveCriticalSection(0x142e9a720);
          puVar17 = *(uint **)((longlong)&lStackX_18 + lVar11);
        }
      }
      ppuVar18 = ppuVar27;
      if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar17 < _DAT_1434c8660)) {
          ppuVar18 = *(undefined ***)(_DAT_1434c8630 + (ulonglong)*puVar17 * 8);
        }
      }
      puVar6 = *ppuVar18;
      *(undefined8 *)(&stack0x00000000 + lVar11) = 0x10000;
      pcVar20 = acStackX_8 + lVar11;
      pcVar20[0] = '\0';
      pcVar20[1] = '\0';
      pcVar20[2] = '\0';
      pcVar20[3] = '\0';
      acStackX_8[lVar11 + 4] = '\0';
      *(undefined **)(&stack0xfffffffffffffff8 + lVar11) = &UNK_142594c78;
      uVar2 = *(ushort *)(puVar6 + 8);
      if (((ushort)(uVar2 - 1) < 400) && (99 < (ushort)(uVar2 - 0x12d))) {
        if (0xf9 < (ulonglong)uVar2) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d7b;
          FUN_140584f70();
          pcVar7 = (code *)swi(3);
          (*pcVar7)();
          return;
        }
        plVar22 = *(longlong **)(_DAT_142ea6840 + 0x3868 + (ulonglong)uVar2 * 8);
        if (plVar22 == (longlong *)0x0) goto LAB_1412f3513;
        pcVar7 = *(code **)(*plVar22 + 0x10);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f34a8;
        iVar10 = (*pcVar7)(plVar22);
        if (iVar10 == 0) goto LAB_1412f3513;
        *(short *)(&stack0x00000000 + lVar11) = (short)plVar22[1];
        (&stack0x00000002)[lVar11] = *(undefined1 *)((longlong)plVar22 + 10);
        (&stack0x00000003)[lVar11] = *(undefined1 *)((longlong)plVar22 + 0xb);
        *(undefined2 *)(&stack0x00000004 + lVar11) = *(undefined2 *)((longlong)plVar22 + 0xc);
        (&stack0x00000006)[lVar11] = *(undefined1 *)((longlong)plVar22 + 0xe);
        (&stack0x00000007)[lVar11] = *(undefined1 *)((longlong)plVar22 + 0xf);
        acStackX_8[lVar11] = (char)plVar22[2];
        acStackX_8[lVar11 + 1] = *(char *)((longlong)plVar22 + 0x11);
        acStackX_8[lVar11 + 2] = *(char *)((longlong)plVar22 + 0x12);
        acStackX_8[lVar11 + 3] = *(char *)((longlong)plVar22 + 0x13);
        acStackX_8[lVar11 + 4] = *(char *)((longlong)plVar22 + 0x14);
        acStackX_8[lVar11 + 5] = *(char *)((longlong)plVar22 + 0x15);
      }
      else {
LAB_1412f3513:
        *(undefined2 *)(&stack0x00000000 + lVar11) = *(undefined2 *)(puVar6 + 8);
        bVar9 = puVar6[0xe];
        if (bVar9 == 0) {
          (&stack0x00000003)[lVar11] = 1;
        }
        else {
          if (0x1a < bVar9) {
            bVar9 = 0x1a;
          }
          (&stack0x00000003)[lVar11] = bVar9;
        }
        *(undefined2 *)(&stack0x00000004 + lVar11) = *(undefined2 *)(puVar6 + 0x10);
        if (*(longlong *)(puVar6 + 0x18) == 0) {
          (&stack0x00000006)[lVar11] = 0;
        }
        else {
          (&stack0x00000006)[lVar11] = *(undefined1 *)(*(longlong *)(puVar6 + 0x18) + 8);
        }
        bVar9 = puVar6[0x20];
        if (3 < (byte)puVar6[0x20]) {
          bVar9 = 3;
        }
        (&stack0x00000007)[lVar11] = bVar9;
        acStackX_8[lVar11] = puVar6[0x22];
        bVar9 = puVar6[0x23];
        if (10 < (byte)puVar6[0x23]) {
          bVar9 = 10;
        }
        acStackX_8[lVar11 + 1] = bVar9;
        acStackX_8[lVar11 + 2] = puVar6[0x24];
        bVar9 = puVar6[0x25];
        if (0x32 < (byte)puVar6[0x25]) {
          bVar9 = 0x32;
        }
        acStackX_8[lVar11 + 3] = bVar9;
        bVar9 = puVar6[0x26];
        if (100 < (byte)puVar6[0x26]) {
          bVar9 = 100;
        }
        acStackX_8[lVar11 + 4] = bVar9;
      }
      uVar21 = 4;
      lVar14 = **(longlong **)(unaff_GS_OFFSET + 0x58);
      if (*(int *)(lVar14 + 4) < _DAT_142e99268) goto LAB_1412f3c84;
LAB_1412f35e8:
      lVar19 = _DAT_142e99258;
      uVar29 = SUB84(ppuVar28,0);
      if (_DAT_142e99258 != 0) {
        auStack_2668[0] = 2;
        puStack_2660 = &stack0xfffffffffffffff8 + lVar11;
        puStack_2648 = &UNK_142592798;
        lStack_2640 = _DAT_142e99258;
        ppuStack_2610 = &puStack_2648;
        ppuStack_26a0 = &puStack_2648;
        puStack_2658 = puVar6;
        uStack_2650 = uVar29;
        if (*(int *)(uVar21 + lVar14) < _DAT_142e99268) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d0d;
          FUN_141228924(&DAT_142e99268);
          if (_DAT_142e99268 == -1) {
            _DAT_142e99210 = (longlong *)0x0;
            uRam0000000142e99218 = 0;
            _DAT_142e99230 = 0;
            _DAT_142e99238 = (longlong *)0x0;
            _DAT_142e99260 = 0;
            *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d65;
            _DAT_142e99220 = ppuVar28;
            _DAT_142e99228 = ppuVar28;
            _DAT_142e99240 = ppuVar28;
            _DAT_142e99248 = ppuVar28;
            _DAT_142e99250 = ppuVar28;
            FUN_141228cf0(FUN_141fa7a00);
            *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d71;
            FUN_1412288c4(&DAT_142e99268);
          }
        }
        uStack_2698 = 0x79;
        pcVar7 = *(code **)(*_DAT_142e99210 + 0x40);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3663;
        ppuStack_2690 = ppuVar28;
        uStack_2678 = uVar29;
        uVar13 = (*pcVar7)(_DAT_142e99210,0x480,0x10);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f366f;
        lVar14 = FUN_1412e73e0(uVar13,auStack_2668);
        uStack_2670 = lVar14;
        if (lVar14 != 0) {
          pcVar20 = (char *)(lVar14 + 0x71);
          lVar23 = (longlong)&UNK_141fe5dc8 - (longlong)pcVar20;
          do {
            cVar1 = pcVar20[lVar23];
            *pcVar20 = cVar1;
            pcVar20 = pcVar20 + 1;
          } while (cVar1 != '\0');
          puStack_2600 = auStack_25f8;
          uVar29 = extraout_XMM0_Da;
          ppuStack_25c0 = ppuVar28;
          if (ppuStack_2610 != (undefined **)0x0) {
            pcVar7 = *(code **)*ppuStack_2610;
            *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f36cc;
            ppuStack_25c0 = (undefined **)(*pcVar7)(ppuStack_2610,auStack_25f8);
            uVar29 = extraout_XMM0_Da_00;
          }
          *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f36e2;
          FUN_141be50f0(uVar29,lVar14,auStack_25f8);
        }
        iVar10 = ((int)_DAT_142e99240 + 1) - _DAT_142e99248;
        if (0 < iVar10) {
          uVar21 = (longlong)iVar10 + 0x3fU & 0xffffffffffffffc0;
          uStack_2688 = 0x35;
          pcVar7 = *(code **)(*_DAT_142e99238 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3733;
          ppuStack_2680 = ppuVar28;
          _DAT_142e99250 =
               (undefined **)
               (*pcVar7)(_DAT_142e99238,_DAT_142e99250,((longlong)_DAT_142e99248 + uVar21) * 0x10);
          _DAT_142e99248 = (undefined **)((longlong)_DAT_142e99248 + uVar21);
        }
        ppuVar27 = _DAT_142e99250 + (longlong)_DAT_142e99240 * 2;
        *(undefined4 *)ppuVar27 = uStack_2678;
        *(undefined4 *)((longlong)ppuVar27 + 4) = uStack_2674;
        *(undefined4 *)(ppuVar27 + 1) = (undefined4)uStack_2670;
        *(undefined4 *)((longlong)ppuVar27 + 0xc) = uStack_2670._4_4_;
        _DAT_142e99240 = (undefined **)((longlong)_DAT_142e99240 + 1);
        if (ppuStack_2610 != (undefined **)0x0) {
          pcVar7 = *(code **)(*ppuStack_2610 + 0x20);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3782;
          (*pcVar7)(ppuStack_2610,
                    CONCAT71((int7)((ulonglong)&puStack_2648 >> 8),ppuStack_2610 != &puStack_2648));
          ppuStack_2610 = ppuVar28;
        }
        lVar14 = *(longlong *)(lVar19 + 0x50);
        if (lVar14 != 0) {
          LOCK();
          *(undefined4 *)(lVar14 + 0x70) = 1;
          UNLOCK();
          uVar13 = *(undefined8 *)(lVar14 + 0x60);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f37a4;
          SetEvent(uVar13);
          uVar13 = *(undefined8 *)(*(longlong *)(lVar14 + 8) + 0x20);
          *(undefined1 **)((longlong)&uStack_30 + lVar11) = &LAB_1412f37b7;
          WaitForSingleObject(uVar13,0xffffffff);
        }
      }
      if ((int)CONCAT71((int7)((ulonglong)ppuVar28 >> 8),*(short *)(&stack0x00000000 + lVar11) != 0)
          == 0) goto LAB_1412f3aca;
      uVar2 = *(ushort *)(puVar6 + 8);
      ppuVar18 = ppuVar28;
      if ((ushort)(uVar2 - 1) < 400) {
        if (400 < (ulonglong)uVar2) {
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d81;
          FUN_140584f70();
          goto LAB_1412f3d82;
        }
        ppuVar18 = *(undefined ***)(_DAT_142e98bc8 + 0x574290 + (ulonglong)uVar2 * 8);
      }
      *(undefined **)(&stack0x00000038 + lVar11) = &UNK_1426886e8;
      *(undefined4 *)(&stack0x00000040 + lVar11) = 0;
      *(short *)(&stack0x00000044 + lVar11) = (short)ppuVar28;
      (&stack0x00000046)[lVar11] = 0;
      *(short *)(&stack0x00000048 + lVar11) = (short)ppuVar28;
      *(undefined ***)(&stack0x00000050 + lVar11) = ppuVar28;
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3860;
      FUN_141713460(ppuVar18,&stack0x00000038 + lVar11);
      lVar14 = _DAT_142ea6840;
      uVar2 = *(ushort *)(&stack0x00000000 + lVar11);
      uVar12 = (ulonglong)uVar2;
      *(ushort *)(&stack0x00000040 + lVar11) = uVar2;
      (&stack0x00000046)[lVar11] = (&stack0x00000003)[lVar11];
      uVar3 = *(ushort *)(&stack0x00000004 + lVar11);
      ppuVar27 = (undefined **)(ulonglong)uVar3;
      *(ushort *)(&stack0x00000048 + lVar11) = uVar3;
      bVar9 = (&stack0x00000006)[lVar11];
      if ((byte)(bVar9 - 1) < 0x96) {
        if (0x96 < (ulonglong)bVar9) {
LAB_1412f3d82:
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3d87;
          FUN_140584f70();
          pcVar7 = (code *)swi(3);
          (*pcVar7)();
          return;
        }
        puVar24 = *(undefined **)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar9 * 8);
      }
      else {
        puVar24 = (undefined *)0x0;
      }
      *(undefined **)(&stack0x00000050 + lVar11) = puVar24;
      bVar9 = (&stack0x00000007)[lVar11];
      if (3 < (byte)(&stack0x00000007)[lVar11]) {
        bVar9 = 3;
      }
      bVar16 = acStackX_8[lVar11 + 1];
      if (10 < (byte)acStackX_8[lVar11 + 1]) {
        bVar16 = 10;
      }
      bVar25 = acStackX_8[lVar11 + 3];
      if (0x32 < (byte)acStackX_8[lVar11 + 3]) {
        bVar25 = 0x32;
      }
      bVar8 = acStackX_8[lVar11 + 4];
      if (100 < (byte)acStackX_8[lVar11 + 4]) {
        bVar8 = 100;
      }
      if (((((((*(ushort *)(ppuVar18 + 1) == uVar2) &&
              (*(char *)((longlong)ppuVar18 + 0xe) == (&stack0x00000003)[lVar11])) &&
             (*(char *)((longlong)ppuVar18 + 0x21) == '\0')) &&
            ((*(ushort *)(ppuVar18 + 2) == uVar3 && (*(byte *)((longlong)ppuVar18 + 0x26) == bVar8))
            )) && ((*(char *)((longlong)ppuVar18 + 0x22) == acStackX_8[lVar11] &&
                   ((*(byte *)((longlong)ppuVar18 + 0x23) == bVar16 &&
                    (*(char *)((longlong)ppuVar18 + 0x24) == acStackX_8[lVar11 + 2])))))) &&
          (*(byte *)((longlong)ppuVar18 + 0x25) == bVar25)) &&
         (((ppuVar18[3] == puVar24 && (*(byte *)(ppuVar18 + 4) == bVar9)) &&
          ((undefined **)ppuVar18[6] == ppuVar28)))) {
        uVar4 = *(undefined2 *)(puVar6 + 8);
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3991;
        FUN_141f24870(_DAT_142ea6840,uVar4);
        goto LAB_1412f3ac3;
      }
      pcVar7 = *(code **)(*(longlong *)(&stack0xfffffffffffffff8 + lVar11) + 0x10);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f39aa;
      iVar10 = (*pcVar7)(&stack0xfffffffffffffff8 + lVar11);
      if (iVar10 == 0) goto LAB_1412f3ac3;
      uVar2 = *(ushort *)(&stack0x00000000 + lVar11);
      if ((399 < (ushort)(uVar2 - 1)) || ((ushort)(uVar2 - 0x12d) < 100)) {
        plVar22 = (longlong *)0x0;
        goto LAB_1412f39f1;
      }
      uVar21 = (ulonglong)uVar2;
      if (0xf9 < uVar21) {
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c83;
        FUN_140584f70();
LAB_1412f3c84:
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3c90;
        FUN_141228924(&DAT_142e99268);
        ppuVar28 = ppuVar27;
        if (_DAT_142e99268 == -1) {
          _DAT_142e99210 = (longlong *)0x0;
          uRam0000000142e99218 = 0;
          _DAT_142e99230 = 0;
          _DAT_142e99238 = (longlong *)0x0;
          _DAT_142e99260 = 0;
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3cea;
          _DAT_142e99220 = ppuVar27;
          _DAT_142e99228 = ppuVar27;
          _DAT_142e99240 = ppuVar27;
          _DAT_142e99248 = ppuVar27;
          _DAT_142e99250 = ppuVar27;
          FUN_141228cf0(FUN_141fa7a00);
          *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3cf6;
          FUN_1412288c4(&DAT_142e99268);
        }
        goto LAB_1412f35e8;
      }
      plVar22 = *(longlong **)(lVar14 + 0x3868 + uVar21 * 8);
LAB_1412f39f1:
      *(ushort *)(plVar22 + 1) = uVar2;
      *(undefined1 *)((longlong)plVar22 + 10) = (&stack0x00000002)[lVar11];
      *(undefined1 *)((longlong)plVar22 + 0xb) = (&stack0x00000003)[lVar11];
      *(undefined2 *)((longlong)plVar22 + 0xc) = *(undefined2 *)(&stack0x00000004 + lVar11);
      *(undefined1 *)((longlong)plVar22 + 0xe) = (&stack0x00000006)[lVar11];
      *(undefined1 *)((longlong)plVar22 + 0xf) = (&stack0x00000007)[lVar11];
      *(char *)(plVar22 + 2) = acStackX_8[lVar11];
      *(char *)((longlong)plVar22 + 0x11) = acStackX_8[lVar11 + 1];
      *(char *)((longlong)plVar22 + 0x12) = acStackX_8[lVar11 + 2];
      *(char *)((longlong)plVar22 + 0x13) = acStackX_8[lVar11 + 3];
      *(char *)((longlong)plVar22 + 0x14) = acStackX_8[lVar11 + 4];
      *(char *)((longlong)plVar22 + 0x15) = acStackX_8[lVar11 + 5];
      pcVar7 = *(code **)(*plVar22 + 0x10);
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3a5b;
      plStack_26b8 = plVar22;
      iVar10 = (*pcVar7)(plVar22);
      if (iVar10 != 0) {
        if ((*(uint **)(lVar14 + 0x4040) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1412f3a91:
          puStack_26c0 = (undefined8 *)0x0;
        }
        else {
          uVar5 = **(uint **)(lVar14 + 0x4040);
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar5)) goto LAB_1412f3a91;
          puStack_26c0 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
        }
        for (; puStack_26c0 != (undefined8 *)0x0; puStack_26c0 = (undefined8 *)puStack_26c0[1]) {
          if ((longlong *)*puStack_26c0 == plVar22) goto LAB_1412f3ac3;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3ac2;
        FUN_14001a0c0(lVar14 + 0x4038,&plStack_26b8);
      }
LAB_1412f3ac3:
      ppuVar28 = (undefined **)0x0;
      uVar12 = uStack_26b0;
LAB_1412f3aca:
      param_1 = lStack_26a8;
      lVar14 = lStack_26a8 + 0x20;
      *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3adf;
      FUN_1412f41e0(lVar14,1);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar11) = 0x1412f3aec;
    FUN_1400179f0(&lStack_25b8);
    ppuVar27 = ppuVar28;
  } while( true );
}

