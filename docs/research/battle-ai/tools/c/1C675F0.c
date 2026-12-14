
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c675f0(longlong *param_1,longlong *param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  longlong lVar10;
  ulonglong uVar11;
  uint uVar12;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  undefined1 *puVar13;
  undefined8 *puVar14;
  ulonglong uVar15;
  longlong alStackX_8 [2];
  ulonglong auStackX_18 [2];
  undefined *puStack_2408;
  undefined8 uStack_2400;
  short *psStack_23f8;
  longlong alStack_23f0 [7];
  longlong *plStack_23b8;
  undefined8 *puStack_23b0;
  undefined8 *puStack_23a8;
  longlong lStack_23a0;
  longlong alStack_2398 [7];
  longlong *plStack_2360;
  undefined4 uStack_2358;
  undefined2 uStack_2354;
  undefined8 uStack_2350;
  longlong alStack_2348 [7];
  longlong *plStack_2310;
  undefined1 uStack_2308;
  undefined1 auStack_22f6 [270];
  longlong alStack_21e8 [7];
  longlong *plStack_21b0;
  longlong alStack_21a8 [7];
  longlong *plStack_2170;
  undefined1 auStack_2168 [8192];
  ulonglong auStack_168 [8];
  undefined8 uStack_128;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined4 uStack_114;
  undefined8 uStack_110;
  short *psStack_108;
  short *psStack_100;
  short *psStack_f8;
  short *psStack_f0;
  undefined1 auStack_e8 [56];
  undefined8 *puStack_b0;
  undefined8 *puStack_a8;
  undefined8 *puStack_a0;
  undefined1 auStack_90 [56];
  undefined8 *puStack_58;
  undefined4 uStack_50;
  undefined2 uStack_4c;
  undefined8 uStack_48;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x141c6760c;
  lVar7 = FUN_141229490();
  lVar7 = -lVar7;
  *(undefined8 *)((longlong)auStackX_18 + lVar7 + -0x18) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00004498 + lVar7) = unaff_RBX;
  *(undefined8 *)(&stack0x000044a8 + lVar7) = unaff_RSI;
  *(undefined8 *)(&stack0x000044b0 + lVar7) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar7);
  *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c6764f;
  FUN_1400afec0(param_2);
  puVar1 = (undefined8 *)*param_1;
  puVar2 = (undefined8 *)*puVar1;
  while( true ) {
    if (puVar2 == puVar1) {
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f4d;
      FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar7));
      return;
    }
    uVar11 = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c6767e;
    FUN_14124e060(auStack_2168,puVar2 + 2,0x2000);
    auStack_168[0] = puVar2[0x402];
    auStack_168[1] = puVar2[0x403];
    auStack_168[2] = puVar2[0x404];
    auStack_168[3] = puVar2[0x405];
    auStack_168[4] = puVar2[0x406];
    auStack_168[5] = puVar2[0x407];
    auStack_168[6] = puVar2[0x408];
    auStack_168[7] = puVar2[0x409];
    uStack_128 = puVar2[0x40a];
    uStack_120 = *(undefined4 *)(puVar2 + 0x40b);
    uStack_11c = *(undefined4 *)((longlong)puVar2 + 0x205c);
    uStack_118 = *(undefined4 *)(puVar2 + 0x40c);
    uStack_114 = *(undefined4 *)((longlong)puVar2 + 0x2064);
    uStack_110 = puVar2[0x40d];
    *(short ***)((longlong)alStackX_8 + lVar7) = &psStack_108;
    psStack_108 = (short *)puVar2[0x40e];
    psStack_100 = (short *)puVar2[0x40f];
    psStack_f8 = (short *)puVar2[0x410];
    psStack_f0 = (short *)puVar2[0x411];
    *(undefined1 **)(&stack0xfffffffffffffff8 + lVar7) = auStack_e8;
    puStack_b0 = (undefined8 *)0x0;
    puVar14 = (undefined8 *)puVar2[0x419];
    if (puVar14 != (undefined8 *)0x0) {
      pcVar3 = *(code **)*puVar14;
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67761;
      puStack_b0 = (undefined8 *)(*pcVar3)(puVar14,auStack_e8);
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c6777b;
    FUN_1400afd90(&puStack_a8,puVar2 + 0x41a);
    *(undefined1 **)(&stack0xfffffffffffffff8 + lVar7) = auStack_90;
    puStack_58 = (undefined8 *)0x0;
    puVar14 = (undefined8 *)puVar2[0x424];
    if (puVar14 != (undefined8 *)0x0) {
      pcVar3 = *(code **)*puVar14;
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c677a7;
      puStack_58 = (undefined8 *)(*pcVar3)(puVar14,auStack_90);
    }
    uStack_50 = *(undefined4 *)(puVar2 + 0x425);
    uStack_4c = *(undefined2 *)((longlong)puVar2 + 0x212c);
    uStack_48 = puVar2[0x426];
    plStack_23b8 = (longlong *)0x0;
    puStack_23b0 = (undefined8 *)0x0;
    puStack_23a8 = (undefined8 *)0x0;
    lStack_23a0 = 0;
    plStack_2360 = (longlong *)0x0;
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c6783b;
    FUN_1400aebe0(&puStack_2408);
    plStack_2310 = (longlong *)0x0;
    uStack_2308 = 0;
    puVar13 = auStack_22f6;
    for (lVar10 = 0x100; lVar10 != 0; lVar10 = lVar10 + -1) {
      *puVar13 = 0;
      puVar13 = puVar13 + 1;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67863;
    FUN_1413fef90((longlong)auStackX_18 + lVar7);
    uVar8 = uVar11;
    uVar15 = uVar11;
    do {
      uVar12 = (uint)uVar15;
      uVar15 = uVar11;
      if (uVar12 < 5) {
        uVar15 = *(ulonglong *)((longlong)auStack_168 + uVar8);
      }
      *(ulonglong *)((longlong)auStackX_18 + uVar8 + lVar7) = uVar15;
      uVar15 = uVar11;
      if (uVar12 + 1 < 5) {
        uVar15 = *(ulonglong *)((longlong)auStack_168 + uVar8 + 8);
      }
      *(ulonglong *)((longlong)auStackX_18 + uVar8 + lVar7 + 8) = uVar15;
      uVar15 = uVar11;
      if (uVar12 + 2 < 5) {
        uVar15 = *(ulonglong *)((longlong)auStack_168 + uVar8 + 0x10);
      }
      *(ulonglong *)(&stack0x00000028 + uVar8 + lVar7) = uVar15;
      uVar15 = uVar11;
      if (uVar12 + 3 < 5) {
        uVar15 = *(ulonglong *)((longlong)auStack_168 + uVar8 + 0x18);
      }
      *(ulonglong *)(&stack0x00000030 + uVar8 + lVar7) = uVar15;
      uVar15 = uVar11;
      if (uVar12 + 4 < 5) {
        uVar15 = *(ulonglong *)((longlong)auStack_168 + uVar8 + 0x20);
      }
      *(ulonglong *)(&stack0x00000038 + uVar8 + lVar7) = uVar15;
      uVar15 = (ulonglong)(uVar12 + 5);
      uVar8 = uVar8 + 0x28;
    } while (uVar12 + 5 < 5);
    if (((psStack_108 == (short *)0x0) || (*psStack_108 == 0)) &&
       ((psStack_100 == (short *)0x0 ||
        (((*psStack_100 == 0 || (psStack_f8 == (short *)0x0)) || (*psStack_f8 == 0)))))) {
      *(ulonglong *)(&stack0x00000040 + lVar7) = auStack_168[5];
      *(ulonglong *)(&stack0x00000048 + lVar7) = auStack_168[6];
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67e46;
      FUN_1417204c0(&stack0x00000050 + lVar7,auStack_2168,0xfff);
      uStack_2358 = uStack_50;
      uStack_2354 = uStack_4c;
      uStack_2350 = uStack_48;
    }
    else if (((psStack_108 == (short *)0x0) || (*psStack_108 == 0)) ||
            ((psStack_100 != (short *)0x0 &&
             (((*psStack_100 != 0 && (psStack_f8 != (short *)0x0)) && (*psStack_f8 != 0)))))) {
      _DAT_143bb2278 = psStack_100;
      _DAT_143bb2280 = psStack_f8;
      _DAT_143bb2288 = psStack_f0;
      puStack_2408 = &DAT_143bb2278;
      psStack_23f8 = psStack_108;
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67def;
      FUN_140010830(alStack_23f0,auStack_e8);
      if ((psStack_f0 == (short *)0x0) || (uStack_2400 = 3, *psStack_f0 == 0)) {
        uStack_2400 = 2;
      }
    }
    else {
      _DAT_143bb2278 = _DAT_142c0a268;
      _DAT_143bb2280 = _DAT_142c0a268;
      _DAT_143bb2288 = _DAT_142c0a268;
      puStack_2408 = &DAT_143bb2278;
      psStack_23f8 = psStack_108;
      plStack_21b0 = (longlong *)0x0;
      if (puStack_b0 != (undefined8 *)0x0) {
        pcVar3 = *(code **)*puStack_b0;
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c679be;
        plStack_21b0 = (longlong *)(*pcVar3)(puStack_b0,alStack_21e8);
      }
      plVar4 = plStack_21b0;
      if ((plStack_21b0 == alStack_21e8) || (plStack_23b8 == alStack_23f0)) {
        plStack_2170 = (longlong *)0x0;
        if (plStack_21b0 != (longlong *)0x0) {
          if (plStack_21b0 == alStack_21e8) {
            pcVar3 = *(code **)(*plStack_21b0 + 8);
            *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67a22;
            plStack_2170 = (longlong *)(*pcVar3)(plStack_21b0,alStack_21a8);
            if (plStack_21b0 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_21b0 + 0x20);
              *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67a48;
              (*pcVar3)(plStack_21b0,
                        CONCAT71((int7)((ulonglong)alStack_21e8 >> 8),plStack_21b0 != alStack_21e8))
              ;
              plStack_21b0 = (longlong *)0x0;
            }
          }
          else {
            plStack_21b0 = (longlong *)0x0;
            plStack_2170 = plVar4;
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67a72;
        FUN_140010fd0(alStack_21e8,alStack_23f0);
        if (plStack_2170 != (longlong *)0x0) {
          if (plStack_2170 == alStack_21a8) {
            pcVar3 = *(code **)(*plStack_2170 + 8);
            *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67a97;
            plStack_23b8 = (longlong *)(*pcVar3)(plStack_2170,alStack_23f0);
            if (plStack_2170 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_2170 + 0x20);
              *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67abd;
              (*pcVar3)(plStack_2170,
                        CONCAT71((int7)((ulonglong)alStack_21a8 >> 8),plStack_2170 != alStack_21a8))
              ;
              plStack_2170 = (longlong *)0x0;
            }
          }
          else {
            plStack_23b8 = plStack_2170;
            plStack_2170 = (longlong *)0x0;
          }
        }
        if (plStack_2170 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plStack_2170 + 0x20);
          *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67af2;
          (*pcVar3)(plStack_2170,
                    CONCAT71((int7)((ulonglong)alStack_21a8 >> 8),plStack_2170 != alStack_21a8));
        }
      }
      else {
        plStack_21b0 = plStack_23b8;
        plStack_23b8 = plVar4;
      }
      if (plStack_21b0 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plStack_21b0 + 0x20);
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67b12;
        (*pcVar3)(plStack_21b0,
                  CONCAT71((int7)((ulonglong)alStack_21e8 >> 8),plStack_21b0 != alStack_21e8));
      }
      puVar6 = puStack_a0;
      puVar14 = puStack_a8;
      puVar5 = puStack_23b0;
      uStack_2400 = 0;
      uVar15 = (longlong)puStack_a0 - (longlong)puStack_a8 >> 4;
      uVar8 = (longlong)puStack_23a8 - (longlong)puStack_23b0 >> 4;
      uVar11 = lStack_23a0 - (longlong)puStack_23b0 >> 4;
      if (uVar11 < uVar15) {
        if (0xfffffffffffffff < uVar15) {
          *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f73;
          FUN_14001d610();
          break;
        }
        uVar8 = uVar15;
        if ((uVar11 <= 0xfffffffffffffff - (uVar11 >> 1)) &&
           (uVar8 = uVar11 + (uVar11 >> 1), uVar8 < uVar15)) {
          uVar8 = uVar15;
        }
        if (puStack_23b0 != (undefined8 *)0x0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67b96;
          lVar10 = FUN_140014ed0();
          plVar4 = *(longlong **)(lVar10 + 0x28);
          pcVar3 = *(code **)(*plVar4 + 0x58);
          *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67ba3;
          (*pcVar3)(plVar4,puVar5);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67bb3;
        FUN_1400aff70(&puStack_23b0,uVar8);
        puStack_23a8 = puStack_23b0;
        for (; puVar14 != puVar6; puVar14 = puVar14 + 2) {
          uVar9 = puVar14[1];
          *puStack_23a8 = *puVar14;
          puStack_23a8[1] = uVar9;
          puStack_23a8 = puStack_23a8 + 2;
        }
      }
      else if (uVar8 < uVar15) {
        puVar14 = puStack_a8 + uVar8 * 2;
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67bf4;
        FUN_14124e060(puStack_23b0,puStack_a8);
        for (; puVar14 != puVar6; puVar14 = puVar14 + 2) {
          uVar9 = puVar14[1];
          *puStack_23a8 = *puVar14;
          puStack_23a8[1] = uVar9;
          puStack_23a8 = puStack_23a8 + 2;
        }
      }
      else {
        puVar14 = puStack_23b0 + uVar15 * 2;
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67c2c;
        FUN_14124e060(puStack_23b0,puStack_a8,(longlong)puStack_a0 - (longlong)puStack_a8);
        puStack_23a8 = puVar14;
      }
      plStack_21b0 = (longlong *)0x0;
      if (puStack_58 != (undefined8 *)0x0) {
        pcVar3 = *(code **)*puStack_58;
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67c58;
        plStack_21b0 = (longlong *)(*pcVar3)(puStack_58,alStack_21e8);
      }
      plVar4 = plStack_21b0;
      if ((plStack_21b0 == alStack_21e8) || (plStack_2360 == alStack_2398)) {
        plStack_2170 = (longlong *)0x0;
        if (plStack_21b0 != (longlong *)0x0) {
          if (plStack_21b0 == alStack_21e8) {
            pcVar3 = *(code **)(*plStack_21b0 + 8);
            *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67cbc;
            plStack_2170 = (longlong *)(*pcVar3)(plStack_21b0,alStack_21a8);
            if (plStack_21b0 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_21b0 + 0x20);
              *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67ce2;
              (*pcVar3)(plStack_21b0,
                        CONCAT71((int7)((ulonglong)alStack_21e8 >> 8),plStack_21b0 != alStack_21e8))
              ;
              plStack_21b0 = (longlong *)0x0;
            }
          }
          else {
            plStack_21b0 = (longlong *)0x0;
            plStack_2170 = plVar4;
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67d0c;
        FUN_140010fd0(alStack_21e8,alStack_2398);
        if (plStack_2170 != (longlong *)0x0) {
          if (plStack_2170 == alStack_21a8) {
            pcVar3 = *(code **)(*plStack_2170 + 8);
            *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67d31;
            plStack_2360 = (longlong *)(*pcVar3)(plStack_2170,alStack_2398);
            if (plStack_2170 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_2170 + 0x20);
              *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67d57;
              (*pcVar3)(plStack_2170,
                        CONCAT71((int7)((ulonglong)alStack_21a8 >> 8),plStack_2170 != alStack_21a8))
              ;
              plStack_2170 = (longlong *)0x0;
            }
          }
          else {
            plStack_2360 = plStack_2170;
            plStack_2170 = (longlong *)0x0;
          }
        }
        if (plStack_2170 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plStack_2170 + 0x20);
          *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67d8c;
          (*pcVar3)(plStack_2170,
                    CONCAT71((int7)((ulonglong)alStack_21a8 >> 8),plStack_2170 != alStack_21a8));
        }
      }
      else {
        plStack_21b0 = plStack_2360;
        plStack_2360 = plVar4;
      }
      if (plStack_21b0 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plStack_21b0 + 0x20);
        *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67dac;
        (*pcVar3)(plStack_21b0,
                  CONCAT71((int7)((ulonglong)alStack_21e8 >> 8),plStack_21b0 != alStack_21e8));
      }
    }
    lVar10 = *param_2;
    puVar14 = *(undefined8 **)(lVar10 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67ec9;
    uVar9 = FUN_1400b10a0();
    if (param_2[1] == 0x766723d83959e) break;
    param_2[1] = param_2[1] + 1;
    *(undefined8 *)(lVar10 + 8) = uVar9;
    *puVar14 = uVar9;
    if (plStack_2310 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plStack_2310 + 0x20);
      *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f12;
      (*pcVar3)(plStack_2310,
                CONCAT71((int7)((ulonglong)alStack_2348 >> 8),plStack_2310 != alStack_2348));
      plStack_2310 = (longlong *)0x0;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f25;
    FUN_1400aed20(&puStack_2408);
    *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f32;
    FUN_1400b3de0(&psStack_108);
    puVar2 = (undefined8 *)*puVar2;
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar7) = 0x141c67f80;
  FUN_141227b78(&UNK_142575aa0);
  pcVar3 = (code *)swi(3);
  (*pcVar3)();
  return;
}

