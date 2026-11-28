
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141750ce0(longlong *param_1,longlong *param_2,char param_3,longlong param_4,
                  longlong *param_5,longlong *param_6)

{
  undefined2 uVar1;
  short sVar2;
  code *pcVar3;
  char cVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  undefined2 uVar10;
  ushort uVar11;
  int iVar12;
  uint uVar13;
  undefined4 uVar14;
  longlong lVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  longlong *plVar19;
  longlong lVar20;
  longlong lVar21;
  undefined8 *puVar22;
  undefined8 uVar23;
  ulonglong uVar24;
  longlong *plVar25;
  longlong *plVar26;
  undefined **ppuVar27;
  uint uVar28;
  undefined8 unaff_RBX;
  undefined4 *puVar29;
  longlong lVar30;
  undefined *puVar31;
  byte bVar32;
  longlong lVar33;
  undefined1 auStackX_8 [16];
  longlong lStackX_18;
  longlong lStackX_20;
  longlong *plStack_2428;
  char cStack_2420;
  undefined *puStack_2418;
  undefined4 *puStack_2410;
  char cStack_2408;
  longlong *plStack_2400;
  longlong *aplStack_23f8 [2];
  undefined *puStack_23e8;
  longlong *plStack_23e0;
  undefined8 uStack_23d8;
  undefined1 auStack_23c8 [8];
  undefined *puStack_23c0;
  uint *puStack_23b8;
  undefined *puStack_23b0;
  undefined8 uStack_23a8;
  longlong *plStack_23a0;
  undefined *puStack_2398;
  undefined8 uStack_2390;
  undefined *puStack_2380;
  undefined8 uStack_2378;
  int iStack_2370;
  longlong lStack_2368;
  undefined1 auStack_2360 [24];
  longlong lStack_2348;
  longlong lStack_2340;
  longlong lStack_2338;
  undefined4 uStack_2330;
  undefined4 uStack_232c;
  longlong lStack_2328;
  undefined1 auStack_2318 [16];
  undefined1 auStack_2308 [16];
  undefined1 auStack_22f8 [16];
  longlong lStack_22e8;
  longlong lStack_22e0;
  longlong *plStack_22d8;
  undefined8 uStack_22d0;
  undefined *puStack_22c8;
  longlong *plStack_22c0;
  undefined1 auStack_2298 [32];
  undefined1 auStack_2278 [32];
  undefined1 auStack_2258 [8];
  undefined1 auStack_2250 [8];
  undefined1 auStack_2248 [8];
  undefined1 auStack_2240 [8];
  undefined1 auStack_2238 [8];
  undefined1 auStack_2230 [8];
  undefined1 auStack_2228 [8];
  undefined1 auStack_2220 [8];
  undefined1 auStack_2218 [8];
  undefined1 auStack_2210 [8];
  undefined1 auStack_2208 [8];
  undefined8 uStack_2200;
  undefined1 auStack_21f8 [64];
  undefined1 auStack_21b8 [64];
  undefined4 uStack_2178;
  undefined2 uStack_2174;
  undefined1 auStack_20ec [8060];
  undefined8 uStack_170;
  undefined8 uStack_150;
  undefined1 auStack_140 [40];
  undefined1 auStack_118 [208];
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x141750cfe;
  lVar15 = FUN_141229490();
  lVar15 = -lVar15;
  uStack_2200 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002488 + lVar15) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar15);
  *(longlong **)((longlong)&lStackX_20 + lVar15) = param_1;
  plVar19 = param_6;
  plVar25 = param_5;
  plStack_22d8 = param_5;
  plStack_23a0 = param_6;
  cStack_2420 = param_3;
  plStack_2400 = param_2;
  lStack_22e8 = param_4;
  if (param_1 == (longlong *)0x0) goto LAB_14175318e;
  pcVar3 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750d68;
  cVar4 = (*pcVar3)();
  if ((cVar4 == '\0') || (plStack_2400 == (longlong *)0x0)) goto LAB_14175318e;
  pcVar3 = *(code **)(*plStack_2400 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750d83;
  cVar4 = (*pcVar3)();
  if (cVar4 == '\0') goto LAB_14175318e;
  aplStack_23f8[0] = *(longlong **)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x18);
  plStack_2428 = (longlong *)plStack_2400[3];
  if (plStack_2428 == (longlong *)0x0) goto LAB_14175318e;
  pcVar3 = *(code **)(*plStack_2428 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750db3;
  cVar4 = (*pcVar3)();
  if ((cVar4 == '\0') || ((longlong *)plStack_2428[0x18] == (longlong *)0x0)) goto LAB_14175318e;
  pcVar3 = *(code **)(*(longlong *)plStack_2428[0x18] + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750dd5;
  cVar4 = (*pcVar3)();
  if ((cVar4 == '\0') ||
     (plVar26 = *(longlong **)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x10),
     plVar26 == (longlong *)0x0)) goto LAB_14175318e;
  pcVar3 = *(code **)(*plVar26 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750df5;
  cVar4 = (*pcVar3)();
  if (cVar4 == '\0') goto LAB_14175318e;
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e07;
  uVar16 = FUN_1417100c0(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e13;
  cStack_2408 = FUN_1417b95b0(aplStack_23f8[0]);
  puStack_2418 = &UNK_142578a30;
  puStack_2410 = (undefined4 *)0x0;
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e30;
  FUN_140010d10(&puStack_2418);
  puStack_23c0 = &UNK_14258bfe8;
  puStack_23b8 = (uint *)0x0;
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e49;
  FUN_140010d10(&puStack_23c0);
  puStack_23b0 = &UNK_142578a30;
  uStack_23a8 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e5b;
  FUN_140010d10(&puStack_23b0);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e66;
  cVar4 = FUN_1400153a0(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
  if (cVar4 == '\0') {
    plVar19 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    *(longlong **)(&stack0x00000040 + lVar15) = plVar19;
    lVar30 = 0;
    iStack_2370 = 0;
    plVar26 = (longlong *)0x0;
    if (plVar19 == (longlong *)0x0) {
LAB_141750fea:
      lStack_2368 = 0;
    }
    else {
      pcVar3 = *(code **)(*plVar19 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750fd7;
      cVar4 = (*pcVar3)();
      plVar26 = *(longlong **)(&stack0x00000040 + lVar15);
      if (cVar4 == '\0') goto LAB_141750fea;
      lStack_2368 = plVar26[4];
    }
    lStack_22e0 = lVar30;
    if (plVar26 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar26 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750ff9;
      cVar4 = (*pcVar3)();
      if (cVar4 != '\0') {
        lStack_22e0 = *(longlong *)(*(longlong *)(&stack0x00000040 + lVar15) + 0x18);
      }
    }
    puStack_2380 = &UNK_142578a30;
    uStack_2378 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751023;
    FUN_140010d10(&puStack_2380);
    uVar17 = *(undefined8 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x10);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175103b;
    uVar18 = FUN_1416e7520(_DAT_142e98bc8,4);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751046;
    cVar4 = FUN_14173e150(uVar17,uVar18);
    uVar28 = 0x14000;
    lVar33 = lVar30;
    if (cVar4 == '\0') {
      uVar17 = *(undefined8 *)((longlong)&lStackX_20 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751060;
      uVar5 = FUN_1417116d0(uVar17);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751073;
      FUN_14175b800(&puStack_2380,uVar17,1,uVar5);
      if (*(longlong **)(&stack0x00000040 + lVar15) != (longlong *)0x0) {
        pcVar3 = *(code **)(**(longlong **)(&stack0x00000040 + lVar15) + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751083;
        cVar4 = (*pcVar3)();
        lVar33 = 0;
        if (cVar4 != '\0') {
          *(undefined8 *)((longlong)&param_5 + lVar15) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751099;
          uVar17 = func_0x000140010ab0(&puStack_2380,auStack_23c8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417510b2;
          plVar19 = (longlong *)
                    func_0x00014005bf70(&uStack_22d0,uVar17,(longlong)&param_5 + lVar15,
                                        &stack0x00000040 + lVar15);
          if (*plVar19 != 0) {
            lVar33 = 1;
            iStack_2370 = 1;
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417510d0;
            FUN_14001c5a0(&puStack_2380,&stack0x00000040 + lVar15);
          }
        }
      }
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 1;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417510ee;
      FUN_1417533a0(*(undefined8 *)((longlong)&lStackX_20 + lVar15),&puStack_2380,plStack_2400,
                    &puStack_2418);
      if ((int)lVar33 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417510fc;
        uVar17 = FUN_14000f0b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175110b;
        lVar20 = FUN_141be4e80(uVar17,&UNK_142082b30);
        *(int *)(lVar20 + 0xbf8) = *(int *)(lVar20 + 0xbf8) + 1;
        lVar20 = *(longlong *)
                  (*(longlong *)(*(longlong *)(&stack0x00000040 + lVar15) + 0x20) + 0x98);
        *(longlong *)((longlong)&param_5 + lVar15) = lVar20;
        if (puStack_2410 == (undefined4 *)0x0) {
          uVar14 = 0x14000;
        }
        else {
          uVar14 = *puStack_2410;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751148;
        lVar21 = func_0x000140010d90(0x1434c8620,(longlong)&param_5 + lVar15,uVar14);
        if ((lVar21 == 0) && (*(longlong *)((longlong)&lStackX_20 + lVar15) != lVar20)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751160;
          FUN_141720240(&DAT_142c64650);
          *(undefined2 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
          *(undefined2 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          uVar10 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751185;
          func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
          uVar17 = 0x3aa51;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751198;
          FUN_141720240(&DAT_142c64650);
          *(undefined2 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
          *(undefined2 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          uVar10 = *(undefined2 *)(lVar20 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417511b8;
          func_0x00014171fe20(&DAT_142c64650,uVar10,0,0);
          uVar17 = 0x3a983;
        }
        DAT_142c671ac = (undefined1)plStack_2428[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417511d7;
        uVar17 = FUN_14171cec0(&DAT_142c64650,uVar17);
        puStack_2398 = &UNK_142578a30;
        uStack_2390 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417511f2;
        FUN_140010d10(&puStack_2398);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751201;
        FUN_14001a0c0(&puStack_2398,(longlong)&lStackX_20 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175120f;
        FUN_14001a0c0(&puStack_2398,&stack0x00000040 + lVar15);
        puStack_23e8 = &UNK_14258bfa8;
        plStack_23e0 = (longlong *)0x0;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751227;
        FUN_140010d10(&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751235;
        FUN_14001a0c0(&puStack_23e8,&plStack_2428);
        *(undefined8 *)((longlong)&param_5 + lVar15) =
             *(undefined8 *)(*(longlong *)(&stack0x00000040 + lVar15) + 0x18);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751251;
        FUN_14001a0c0(&puStack_23e8,(longlong)&param_5 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751261;
        iVar12 = FUN_141753210(uVar17,&puStack_23e8,&puStack_2398);
        if (iVar12 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751275;
          FUN_141720240(&DAT_142c64650);
          uVar10 = *(undefined2 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 8);
          *(undefined2 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
          *(undefined2 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          uVar1 = *(undefined2 *)(*(longlong *)(&stack0x00000040 + lVar15) + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512a1;
          func_0x00014171fe20(&DAT_142c64650,uVar1,uVar10,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512ad;
          func_0x0001400b3be0(auStack_140);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512b9;
          FUN_1400b3c00(auStack_118);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512c6;
          FUN_1400b3d40(&uStack_2178);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512d3;
          FUN_1400b3d40(&uStack_2178);
          uStack_170 = *(undefined8 *)(&stack0x00000040 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417512f7;
          uStack_150 = uStack_170;
          uVar17 = FUN_14171cec0(&DAT_142c64650,0xbe6f2);
          puVar29 = &uStack_2178;
          for (lVar20 = 0x2000; lVar20 != 0; lVar20 = lVar20 + -1) {
            *(undefined1 *)puVar29 = 0;
            puVar29 = (undefined4 *)((longlong)puVar29 + 1);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175131c;
          FUN_1417204c0(&uStack_2178,uVar17,0xfff);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751328;
          FUN_1400b4550(auStack_2308);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175133c;
          func_0x0001400d3290(auStack_2308,&uStack_2178);
          (&stack0xffffffffffffffe8)[lVar15] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751356;
          FUN_1400b3e80(auStack_2308,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751364;
          FUN_14001c660(&puStack_2418,&stack0x00000040 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751371;
          FUN_1400b4980(auStack_2308);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175137d;
          FUN_140010c20(auStack_2308);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175138a;
          FUN_1400b3de0(auStack_118);
        }
        puStack_23e8 = &UNK_14258bfa8;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175139f;
        FUN_140015250(&puStack_23e8);
        puStack_2398 = &UNK_142578a30;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417513b4;
        FUN_140015250(&puStack_2398);
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417513c3;
    FUN_14001a0c0(&puStack_2418,(longlong)&lStackX_20 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417513d1;
    func_0x000140010ab0(&puStack_2418,(longlong)&lStackX_18 + lVar15);
    plVar19 = *(longlong **)((longlong)&lStackX_18 + lVar15);
    while (plVar19 != (longlong *)0x0) {
      plVar26 = (longlong *)*plVar19;
      if (plVar26 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar26 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417513f1;
        cVar4 = (*pcVar3)(plVar26);
        if (cVar4 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417513fd;
          cVar4 = FUN_140015460(plVar26);
          if (cVar4 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751409;
            cVar4 = FUN_140015420(plVar26);
            if (cVar4 == '\0') goto LAB_141751424;
          }
          *(longlong *)((longlong)&param_5 + lVar15) = plVar26[4];
          *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141751424;
          FUN_14001a0c0(&puStack_23c0,(longlong)&param_5 + lVar15);
        }
LAB_141751424:
        plVar19 = *(longlong **)((longlong)&lStackX_18 + lVar15);
      }
      plVar19 = (longlong *)plVar19[1];
      *(longlong **)((longlong)&lStackX_18 + lVar15) = plVar19;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751441;
    cVar4 = FUN_140015420(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
    if (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751453;
      uVar17 = FUN_1417100c0(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751462;
      FUN_14170fa70(uVar17,auStack_2298);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751476;
      func_0x0001400b4890(&puStack_22c8,auStack_2298);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751487;
      func_0x0001400b4890(&puStack_23e8,auStack_2278);
      if (plStack_22c0 != plStack_23e0) {
        do {
          lVar20 = *plStack_22c0;
          *(longlong *)((longlong)&param_5 + lVar15) = lVar20;
          plVar19 = *(longlong **)(lVar20 + 0x98);
          if (plVar19 == (longlong *)0x0) {
LAB_1417514be:
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417514cc;
            FUN_14001a0c0(&puStack_23c0,(longlong)&param_5 + lVar15);
          }
          else {
            pcVar3 = *(code **)(*plVar19 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417514ba;
            cVar4 = (*pcVar3)();
            if (cVar4 == '\0') goto LAB_1417514be;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417514d8;
          FUN_1400afe20(&puStack_22c8);
        } while (plStack_22c0 != plStack_23e0);
      }
      puStack_23e8 = &UNK_1425955e0;
      puStack_22c8 = &UNK_1425955e0;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751503;
      func_0x0001400b11e0(auStack_2278);
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_14175150f;
      func_0x0001400b11e0(auStack_2298);
    }
    (&stack0x00000038)[lVar15] = 0;
    *(undefined8 *)((longlong)&param_5 + lVar15) = *(undefined8 *)(&stack0x00000040 + lVar15);
    if (puStack_2410 == (undefined4 *)0x0) {
      uVar14 = 0x14000;
    }
    else {
      uVar14 = *puStack_2410;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751540;
    lVar20 = func_0x000140010d90(0x1434c8620,(longlong)&param_5 + lVar15,uVar14);
    if (lVar20 == 0) {
      if (puStack_23b8 == (uint *)0x0) {
        uVar13 = 0x14000;
      }
      else {
        uVar13 = *puStack_23b8;
      }
      if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar13 * 8) != 0) {
        if (puStack_23b8 != (uint *)0x0) {
          uVar28 = *puStack_23b8;
        }
        if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar28 * 8) == 1) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751593;
          FUN_141720240(&DAT_142c64650);
          lVar20 = *(longlong *)((longlong)&lStackX_20 + lVar15);
          _DAT_142c67198 = *(undefined2 *)(lVar20 + 8);
          DAT_142c671c0 = *(undefined1 *)(*(longlong *)(lVar20 + 0x20) + 8);
          sVar2 = *(short *)(*(longlong *)(lVar20 + 0x10) + 10);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417515cd;
          uVar17 = func_0x0001417165d0(0x142c64340,sVar2 + 0x4bc7);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417515df;
          FUN_14171fea0(&DAT_142c64650,uVar17,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417515f0;
          uVar17 = FUN_14171cec0(&DAT_142c64650,0x3ab08);
          *(undefined8 *)((longlong)&param_5 + lVar15) = uVar17;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417515fe;
          FUN_140010f10(&puStack_23e8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175160d;
          func_0x000140010810(&puStack_23e8,(longlong)&param_5 + lVar15);
          (&stack0xfffffffffffffff0)[lVar15] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751627;
          FUN_14000f990(&puStack_23e8,0,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751631;
          FUN_140010c50(&puStack_23e8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175163a;
          FUN_140010c20(&puStack_23e8);
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751644;
          FUN_141720240(&DAT_142c64650);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175164e;
          uVar10 = func_0x000141711640(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751660;
          func_0x00014171fe00(&DAT_142c64650,uVar10,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175166a;
          uVar17 = func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751672;
          uVar5 = func_0x000141710250(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751684;
          func_0x00014171fdb0(&DAT_142c64650,uVar5,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175168e;
          uVar17 = func_0x000141711310(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751696;
          uVar17 = func_0x000141708680(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417516a8;
          FUN_14171fea0(&DAT_142c64650,uVar17,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417516b1;
          iVar12 = func_0x00014001c520(&puStack_23c0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417516c3;
          func_0x00014171f640(&DAT_142c64650,iVar12 + -1,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417516d4;
          uVar17 = func_0x000141720360(&DAT_142c64650,0x3ab08);
          (&stack0xfffffffffffffff0)[lVar15] = 0;
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
          *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417516ed;
          FUN_14000fd60(uVar17,0,0,1);
        }
        (&stack0x00000038)[lVar15] = 1;
      }
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417516fb;
    cVar4 = FUN_1416e7940(aplStack_23f8[0]);
    if ((cVar4 != '\0') && (aplStack_23f8[0] != plStack_2428)) {
      *(longlong *)(&stack0xfffffffffffffff0 + lVar15) = (longlong)&lStackX_20 + lVar15;
      *(longlong ***)(&stack0xffffffffffffffe8 + lVar15) = aplStack_23f8;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175173e;
      plVar19 = (longlong *)
                func_0x00014059ac20(&puStack_22c8,&stack0x00000038 + lVar15,&puStack_2418,
                                    &stack0x00000040 + lVar15);
      lStack_2348 = *plVar19;
      lStack_2340 = plVar19[1];
      lStack_2338 = plVar19[2];
      uStack_2330 = (undefined4)plVar19[3];
      uStack_232c = *(undefined4 *)((longlong)plVar19 + 0x1c);
      lStack_2328 = plVar19[4];
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175176a;
      func_0x00014059fcd0(auStack_21f8,&lStack_2348);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175177c;
      iVar12 = FUN_140073780(auStack_21f8,*(undefined8 *)((longlong)&lStackX_20 + lVar15));
      if (iVar12 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751790;
        FUN_141720240(&DAT_142c64650);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175179a;
        uVar10 = func_0x000141711640(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517ac;
        func_0x00014171fe00(&DAT_142c64650,uVar10,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517b6;
        uVar17 = func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517be;
        uVar5 = func_0x000141710250(uVar17);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517d0;
        func_0x00014171fdb0(&DAT_142c64650,uVar5,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517d9;
        uVar5 = func_0x000141711650(plStack_2428);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517eb;
        func_0x00014171fd60(&DAT_142c64650,uVar5,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417517f7;
        FUN_1400b3cd0(&uStack_2178);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751801;
        func_0x0001400b3bc0(&lStack_2348);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175180b;
        uVar17 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751816;
        lStack_2340 = func_0x0001416e7710(uVar17,0x1396);
        lStack_2338 = *(longlong *)(&stack0x00000040 + lVar15);
        lStack_2348 = CONCAT62(lStack_2348._2_6_,0xb9);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751842;
        func_0x0001413feed0(&uStack_2178,1,lStack_2340);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751852;
        func_0x0001413fef10(&uStack_2178,lStack_2340);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751862;
        func_0x0001413fef60(&uStack_2178,&lStack_2348);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175186c;
        uVar17 = func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751874;
        cVar4 = func_0x0001417a4060(uVar17);
        uVar17 = 0xbe6f4;
        if (cVar4 == '\0') {
          uVar17 = 0xbe6f3;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175188e;
        uVar17 = func_0x00014171fe60(&DAT_142c64650,uVar17);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175189d;
        FUN_1413fef20(&uStack_2178,uVar17);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518a6;
        FUN_1400b4550(&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518b7;
        func_0x0001400d3290(&puStack_23e8,&uStack_2178);
        (&stack0xffffffffffffffe8)[lVar15] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518cd;
        FUN_1400b3e80(&puStack_23e8,0,1,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518d7;
        FUN_1400b4510(&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518e4;
        func_0x0001400b4030(&uStack_2178);
      }
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417518f1;
      FUN_14000ee20(auStack_21f8);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417518fa;
    cVar4 = FUN_1416e7940(aplStack_23f8[0]);
    if ((cVar4 != '\0') && (aplStack_23f8[0] != plStack_2428)) {
      if ((&stack0x00000038)[lVar15] == '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751924;
        FUN_140010af0(&puStack_2398);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175192e;
        FUN_140010af0(&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175193d;
        func_0x000140010ab0(&puStack_2418,(longlong)&lStackX_18 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175194b;
        func_0x000140010aa0(&puStack_2418,(longlong)&param_5 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175195a;
        cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,(longlong)&param_5 + lVar15);
        while (cVar4 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175196a;
          puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
          *(undefined8 *)((longlong)&param_6 + lVar15) = *puVar22;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751977;
          cVar4 = FUN_1417b8470();
          if (cVar4 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751985;
            iVar12 = FUN_1417af950(*(undefined8 *)((longlong)&param_6 + lVar15));
            if (iVar12 == 3) {
              ppuVar27 = &puStack_2398;
            }
            else {
              if (iVar12 != 2) goto LAB_1417519a3;
              ppuVar27 = &puStack_23e8;
            }
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417519a3;
            FUN_14001a0c0(ppuVar27,(longlong)&param_6 + lVar15);
          }
LAB_1417519a3:
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519ad;
          func_0x000140014480((longlong)&lStackX_18 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519bc;
          cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,(longlong)&param_5 + lVar15);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519c9;
        cVar4 = func_0x00014001ad90(&puStack_2398);
        if (cVar4 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519df;
          func_0x000140010ab0(&puStack_2398,(longlong)&lStackX_18 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519ed;
          func_0x000140010aa0(&puStack_2398,(longlong)&param_5 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417519ff;
          cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,(longlong)&param_5 + lVar15);
          lVar20 = lVar30;
          while (cVar4 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a0d;
            plVar19 = (longlong *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
            lVar21 = *plVar19;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a1a;
            iVar12 = FUN_1417b7f70(lVar21,0);
            if (-1 < iVar12) {
              lVar20 = lVar21;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a2b;
            func_0x000140014480((longlong)&lStackX_18 + lVar15);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a3a;
            cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a46;
          cVar4 = FUN_1416e7940(lVar20);
          if (cVar4 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a5a;
            FUN_1400cd770(&uStack_2178);
            uStack_2178 = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a6c;
            uStack_2174 = func_0x000141711640(lVar20);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a7f;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a87;
            uVar10 = func_0x000141711640(lVar20);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751a99;
            func_0x00014171fe00(&DAT_142c64650,uVar10,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751aa2;
            uVar5 = func_0x000141711650(plStack_2428);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ab4;
            func_0x00014171fd60(&DAT_142c64650,uVar5,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751abd;
            lVar20 = func_0x00014001c520(&puStack_2398);
            if (lVar20 == 1) {
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ad9;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3ab0a);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ae1;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_1420111dc;
            }
            else {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751af3;
              iVar12 = func_0x00014001c520(&puStack_2398);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b05;
              func_0x00014171f640(&DAT_142c64650,iVar12 + -1,0);
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b1b;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3ab0b);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b23;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_142011214;
            }
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b44;
            FUN_140014c50(uVar18,auStack_20ec,0x208,puVar31);
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141751b5a;
            FUN_141389590(0x142edbb60,&uStack_2178,1);
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b63;
        cVar4 = func_0x00014001ad90(&puStack_23e8);
        if (cVar4 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b79;
          func_0x000140010ab0(&puStack_23e8,(longlong)&lStackX_18 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b87;
          func_0x000140010aa0(&puStack_23e8,(longlong)&param_5 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751b99;
          cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,(longlong)&param_5 + lVar15);
          lVar20 = lVar30;
          while (cVar4 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751baa;
            plVar19 = (longlong *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
            lVar21 = *plVar19;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751bb7;
            iVar12 = FUN_1417b7f70(lVar21,0);
            if (-1 < iVar12) {
              lVar20 = lVar21;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751bc8;
            func_0x000140014480((longlong)&lStackX_18 + lVar15);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751bd7;
            cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751be3;
          cVar4 = FUN_1416e7940(lVar20);
          if (cVar4 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751bf7;
            FUN_1400cd770(&uStack_2178);
            uStack_2178 = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c09;
            uStack_2174 = func_0x000141711640(lVar20);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c1c;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c24;
            uVar10 = func_0x000141711640(lVar20);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c36;
            func_0x00014171fe00(&DAT_142c64650,uVar10,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c3f;
            uVar5 = func_0x000141711650(plStack_2428);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c51;
            func_0x00014171fd60(&DAT_142c64650,uVar5,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c5a;
            lVar20 = func_0x00014001c520(&puStack_23e8);
            if (lVar20 == 1) {
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c76;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3ab0c);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c7e;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_1420111f4;
            }
            else {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751c90;
              iVar12 = func_0x00014001c520(&puStack_23e8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ca2;
              func_0x00014171f640(&DAT_142c64650,iVar12 + -1,0);
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751cb8;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3ab0d);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751cc0;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_14201126c;
            }
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ce1;
            FUN_140014c50(uVar18,auStack_20ec,0x208,puVar31);
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141751cf7;
            FUN_141389590(0x142edbb60,&uStack_2178,1);
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d01;
        iVar12 = FUN_1417af950(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
        if (1 < iVar12 - 2U) {
          *(longlong ***)(&stack0xffffffffffffffe8 + lVar15) = aplStack_23f8;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d32;
          plVar19 = (longlong *)
                    func_0x00014059ac50(&puStack_22c8,&puStack_2418,&stack0x00000040 + lVar15,
                                        &lStack_22e0);
          lStack_2348 = *plVar19;
          lStack_2340 = plVar19[1];
          lStack_2338 = plVar19[2];
          uStack_2330 = (undefined4)plVar19[3];
          uStack_232c = *(undefined4 *)((longlong)plVar19 + 0x1c);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d51;
          func_0x00014059fd10(auStack_21b8,&lStack_2348);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d63;
          iVar12 = FUN_140073780(auStack_21b8,*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          if (iVar12 != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d74;
            iVar12 = func_0x00014001c520(&puStack_2418);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d83;
            FUN_1400cd770(&uStack_2178);
            uStack_2178 = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751d97;
            uStack_2174 = func_0x000141711640(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751daa;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751db4;
            uVar10 = func_0x000141711640(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751dc6;
            func_0x00014171fe00(&DAT_142c64650,uVar10,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751dcf;
            uVar17 = func_0x000141712a60(plStack_2400);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751dd7;
            uVar5 = func_0x000141711650(uVar17);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751de9;
            func_0x00014171fd60(&DAT_142c64650,uVar5,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751dfa;
            func_0x00014171f640(&DAT_142c64650,iVar12,0);
            if (iVar12 == 1) {
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e15;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3aa38);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e1d;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_142011234;
            }
            else {
              pcVar3 = *(code **)(_DAT_142c64650 + 8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e2e;
              uVar17 = (*pcVar3)(&DAT_142c64650,0x3aa7c);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e36;
              uVar18 = FUN_140014c70();
              puVar31 = &UNK_14201129c;
            }
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uVar17;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e57;
            FUN_140014c50(uVar18,auStack_20ec,0x208,puVar31);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e6d;
            FUN_141389590(0x142edbb60,&uStack_2178,1);
          }
          *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141751e7a;
          FUN_14000ee20(auStack_21b8);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e83;
        lVar20 = func_0x00014001c520(&puStack_23c0);
        if (lVar20 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751e95;
          iVar12 = func_0x00014001c520(&puStack_23c0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ea4;
          FUN_1400cd770(&uStack_2178);
          uStack_2178 = 1;
          uStack_2174 = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ec1;
          FUN_141720240(&DAT_142c64650);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751eca;
          uVar17 = func_0x000141712a60(plStack_2400);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ed2;
          uVar5 = func_0x000141711650(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ee4;
          func_0x00014171fd60(&DAT_142c64650,uVar5,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751eed;
          puVar22 = (undefined8 *)func_0x0001400b1d30(&puStack_23c0);
          uVar17 = *puVar22;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ef5;
          uVar5 = func_0x000141710250(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f07;
          func_0x00014171fdb0(&DAT_142c64650,uVar5,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f18;
          func_0x00014171f640(&DAT_142c64650,iVar12,0);
          if (iVar12 == 1) {
            pcVar3 = *(code **)(_DAT_142c64650 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f33;
            uVar17 = (*pcVar3)(&DAT_142c64650,0x3aa97);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f3b;
            uVar18 = FUN_140014c70();
            puVar31 = &UNK_142011284;
          }
          else {
            pcVar3 = *(code **)(_DAT_142c64650 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f4c;
            uVar17 = (*pcVar3)(&DAT_142c64650,0x3aa98);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f54;
            uVar18 = FUN_140014c70();
            puVar31 = &UNK_1420110d4;
          }
          *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uVar17;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f75;
          FUN_140014c50(uVar18,auStack_20ec,0x208,puVar31);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f8b;
          FUN_141389590(0x142edbb60,&uStack_2178,1);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751f95;
        FUN_1400152f0(&puStack_23e8);
        *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141751f9f;
        FUN_1400152f0(&puStack_2398);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751fb5;
      puVar22 = (undefined8 *)
                func_0x00014059ac70(&puStack_2398,&plStack_2400,&puStack_2418,
                                    &stack0x00000040 + lVar15);
      puStack_23e8 = (undefined *)*puVar22;
      plStack_23e0 = (longlong *)puVar22[1];
      uStack_23d8 = puVar22[2];
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751fd6;
      func_0x00014059fd80(auStack_21f8,&puStack_23e8);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751fe3;
      func_0x0001400b5cb0(auStack_2298);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141751ff7;
      func_0x0001400b5c70(auStack_2298,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752006;
      func_0x0001400b5c80(auStack_2298,5);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752014;
      func_0x0001400b5c90(auStack_2298,0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752022;
      func_0x0001400e2630(auStack_2298,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752030;
      func_0x0001405b1170(auStack_2298,0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752044;
      iVar12 = FUN_14059fd40(auStack_21f8,*(undefined8 *)((longlong)&lStackX_20 + lVar15),0);
      if (iVar12 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752058;
        lVar20 = func_0x000141712a60(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
        if (lVar20 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752067;
          uVar17 = func_0x000141712a60(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175206f;
          uVar17 = func_0x000141713cf0(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752077;
          cVar4 = FUN_1417b0580(uVar17);
          lVar30 = 0;
          if (cVar4 != '\0') {
            lVar30 = 1;
          }
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175208c;
        func_0x0001400b5ca0(auStack_2298,lVar30);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752095;
        func_0x00014001af60(&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520a4;
        func_0x000140010ab0(&puStack_2418,(longlong)&lStackX_18 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520b2;
        uVar17 = func_0x000140010aa0(&puStack_2418,(longlong)&param_6 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520bf;
        cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
        while (cVar4 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520cd;
          puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
          *(undefined8 *)((longlong)&param_5 + lVar15) = *puVar22;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520e3;
          func_0x00014001af40(&puStack_23e8,(longlong)&param_5 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417520f4;
          func_0x0001400ecbb0((longlong)&lStackX_18 + lVar15,auStack_23c8,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752102;
          uVar17 = func_0x000140010aa0(&puStack_2418,(longlong)&param_6 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175210f;
          cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752123;
        FUN_1400b5b30(auStack_2298,&puStack_23e8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175212c;
        uVar17 = func_0x000141713cf0(aplStack_23f8[0]);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175213e;
        FUN_1417b4510(auStack_2298,uVar17,0);
        *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752148;
        FUN_140010740(&puStack_23e8);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175215c;
      iVar12 = FUN_14059fd40(auStack_21f8,*(undefined8 *)((longlong)&lStackX_20 + lVar15),1);
      if (iVar12 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752172;
        func_0x000140010ab0(&puStack_2418,(longlong)&lStackX_18 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752180;
        uVar17 = func_0x000140010aa0(&puStack_2418,(longlong)&param_5 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175218d;
        cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
        while (cVar4 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175219b;
          puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
          uVar17 = *puVar22;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521a6;
          uVar5 = FUN_1417b0580(uVar17);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521b5;
          func_0x0001400b5ca0(auStack_2298,uVar5);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521be;
          uVar18 = func_0x000141713cf0(aplStack_23f8[0]);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521cd;
          FUN_1400e25e0(auStack_2298,uVar18);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521df;
          FUN_1417b4510(auStack_2298,uVar17,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521f0;
          func_0x0001400ecbb0((longlong)&lStackX_18 + lVar15,auStack_23c8);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417521fe;
          uVar17 = func_0x000140010aa0(&puStack_2418,(longlong)&param_5 + lVar15);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175220b;
          cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175221b;
      FUN_140010740(auStack_2298);
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752228;
      FUN_14000ee20(auStack_21f8);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752232;
    cVar4 = FUN_140015420(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752243;
    func_0x000140010ab0(&puStack_23c0,(longlong)&lStackX_18 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752251;
    uVar17 = func_0x000140010aa0(&puStack_23c0,(longlong)&param_5 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175225e;
    cVar6 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
    while (cVar6 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752270;
      plVar19 = (longlong *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
      lVar30 = *plVar19;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175227c;
      uVar17 = func_0x000141712a70(plStack_2400);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752287;
      uVar18 = func_0x00014170dea0(uVar17);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175228f;
      cVar6 = FUN_1416e7940(uVar18);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175229b;
        lVar20 = func_0x00014170dea0(uVar17);
        if (lVar20 == lVar30) {
          *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417522aa;
          func_0x000141703830(uVar17,1);
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417522b4;
      puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417522c0;
      uVar18 = FUN_1417100c0(plStack_2400);
      (&stack0x00000000)[lVar15] = 0;
      (&stack0xfffffffffffffff8)[lVar15] = 0;
      *(undefined4 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
      (&stack0xffffffffffffffe8)[lVar15] = 1;
      uVar17 = *puVar22;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417522e9;
      FUN_1417b49e0(uVar17,plStack_2428,uVar18,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417522f3;
      func_0x000140014480((longlong)&lStackX_18 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752301;
      uVar17 = func_0x000140010aa0(&puStack_23c0,(longlong)&param_5 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175230e;
      cVar6 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,uVar17);
    }
    if (cVar4 != '\0') {
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_14175232a;
      FUN_141779170(uVar16,0,1,0);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175232f;
    uVar16 = func_0x0001400160b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175233c;
    func_0x0001400b1400(uVar16,(longlong)&lStackX_18 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752341;
    uVar16 = func_0x0001400160b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175234e;
    func_0x000140010aa0(uVar16,(longlong)&param_5 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175235d;
    cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15,(longlong)&param_5 + lVar15);
    while (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175236b;
      puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&lStackX_18 + lVar15);
      uVar16 = *puVar22;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175237b;
      FUN_141931df0(uVar16,0,0,0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752385;
      func_0x000140014480((longlong)&lStackX_18 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752394;
      cVar4 = func_0x0001400109c0((longlong)&lStackX_18 + lVar15);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417523a6;
    FUN_14001a0c0(&puStack_2380,(longlong)&lStackX_20 + lVar15);
    if ((int)lVar33 != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417523b9;
      FUN_14001a0c0(&puStack_2380,&stack0x00000040 + lVar15);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417523c7;
    func_0x000140010ab0(&puStack_2380,(longlong)&param_6 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417523d4;
    uVar16 = func_0x000140010aa0(&puStack_2380,auStack_23c8);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417523e1;
    cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
    while (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417523fa;
      puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&lStackX_18 + lVar15) = *puVar22;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752407;
      cVar4 = FUN_1416e7940();
      if (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752419;
        uVar16 = func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_18 + lVar15));
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752424;
        cVar4 = FUN_1416e7940(uVar16);
        if (cVar4 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752436;
          cVar4 = FUN_140015420(*(undefined8 *)((longlong)&lStackX_18 + lVar15));
          if (cVar4 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752448;
            cVar4 = FUN_140015460(*(undefined8 *)((longlong)&lStackX_18 + lVar15));
            if (cVar4 == '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175245b;
              lVar30 = func_0x000141713f00(uVar16);
              if (lVar30 == *(longlong *)((longlong)&lStackX_20 + lVar15)) {
                bVar32 = 1;
              }
              else {
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752470;
                uVar17 = func_0x000141713f00(uVar16);
                *(undefined8 *)((longlong)&param_5 + lVar15) = uVar17;
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752485;
                uVar17 = func_0x000140010aa0(&puStack_2418,auStack_2208);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752498;
                uVar18 = func_0x000140010aa0(&puStack_2418,auStack_2210);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417524ab;
                uVar23 = func_0x000140010ab0(&puStack_2418,auStack_2218);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417524c2;
                uVar18 = func_0x00014005bf70(auStack_2220,uVar23,uVar18,(longlong)&param_5 + lVar15)
                ;
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417524cd;
                cVar4 = func_0x0001400109c0(uVar18,uVar17);
                bVar32 = 0;
                if (cVar4 != '\0') {
                  bVar32 = 1;
                }
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417524e7;
              uVar17 = func_0x000140010aa0(&puStack_2418,auStack_2238);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417524fa;
              uVar18 = func_0x000140010aa0(&puStack_2418,auStack_2230);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175250d;
              uVar23 = func_0x000140010ab0(&puStack_2418,auStack_2228);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752524;
              uVar18 = func_0x00014005bf70(auStack_2318,uVar23,uVar18,(longlong)&lStackX_18 + lVar15
                                          );
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175252f;
              bVar7 = func_0x0001400359a0(uVar18,uVar17);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175253a;
              lVar33 = func_0x000141713f00(uVar16);
              lVar30 = *(longlong *)((longlong)&lStackX_20 + lVar15);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175254b;
              uStack_22d0 = func_0x000141713f00(uVar16);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175255f;
              uVar16 = func_0x000140010aa0(&puStack_2418,auStack_2360);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752572;
              uVar17 = func_0x000140010aa0(&puStack_2418,auStack_2258);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752585;
              uVar18 = func_0x000140010ab0(&puStack_2418,auStack_2250);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175259e;
              uVar17 = func_0x00014005bf70(auStack_2248,uVar18,uVar17,&uStack_22d0);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417525a9;
              bVar8 = func_0x0001400359a0(uVar17,uVar16);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417525c0;
              uVar16 = func_0x000140010aa0(&puStack_2418,auStack_2240);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417525d3;
              uVar17 = func_0x000140010aa0(&puStack_2418,auStack_2308);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417525e3;
              uVar18 = func_0x000140010ab0(&puStack_2418,&puStack_2398);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417525f7;
              uVar17 = func_0x00014005bf70(&puStack_23e8,uVar18,uVar17,
                                           (longlong)&lStackX_18 + lVar15);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752602;
              bVar9 = func_0x0001400109c0(uVar17,uVar16);
              if (((bVar32 & bVar7) != 0) || ((bVar8 & lVar33 != lVar30 & bVar9) != 0)) {
                *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_14175261d;
                FUN_14001a0c0(&puStack_23b0,(longlong)&lStackX_18 + lVar15);
              }
            }
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752627;
      func_0x000140014480((longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752634;
      uVar16 = func_0x000140010aa0(&puStack_2380,auStack_23c8);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752641;
      cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
      param_4 = lStack_22e8;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752660;
    FUN_1400d9100(auStack_22f8,&puStack_2418);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175266d;
    uVar24 = func_0x00014001c520(auStack_22f8);
    if (1 < uVar24) {
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752683;
      FUN_14059fdb0(auStack_22f8,cStack_2420);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752694;
    func_0x000140010ab0(auStack_22f8,(longlong)&param_6 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526a4;
    uVar16 = func_0x000140010aa0(auStack_22f8,auStack_23c8);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526b1;
    cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
    lVar30 = 0;
    while (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526ca;
      puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&lStackX_18 + lVar15) = *puVar22;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526e0;
      lVar20 = func_0x00014001c550(&puStack_23b0,(longlong)&lStackX_18 + lVar15);
      lVar33 = lVar30;
      if (lVar20 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526ea;
        uVar16 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417526f4;
        lVar33 = FUN_1416e7520(uVar16,7);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752705;
      cVar4 = func_0x0001400b5ec0(plStack_2400);
      if (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175270e;
        uVar16 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752718;
        lVar33 = FUN_1416e7520(uVar16,9);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752725;
      uVar16 = func_0x000141712a60(*(undefined8 *)((longlong)&lStackX_18 + lVar15));
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752736;
      FUN_1413364c0(*(undefined8 *)((longlong)&lStackX_18 + lVar15),uVar16,plStack_2428);
      lVar20 = *(longlong *)((longlong)&lStackX_20 + lVar15);
      *(undefined4 *)(&stack0x00000000 + lVar15) = 0;
      (&stack0xfffffffffffffff8)[lVar15] = 0;
      *(undefined4 *)(&stack0xfffffffffffffff0 + lVar15) = 10;
      (&stack0xffffffffffffffe8)[lVar15] = 1;
      plVar19 = plVar25;
      if (*(longlong *)((longlong)&lStackX_18 + lVar15) != lVar20) {
        lVar20 = *(longlong *)((longlong)&lStackX_18 + lVar15);
        plVar19 = (longlong *)0x0;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752773;
      FUN_1417551d0(lVar20,plStack_2428,lVar33,plVar19);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175277f;
      func_0x00014170fe90(*(undefined8 *)((longlong)&lStackX_18 + lVar15),1);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175278b;
      func_0x00014170fec0(*(undefined8 *)((longlong)&lStackX_18 + lVar15),1);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752795;
      func_0x000140014480((longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417527a5;
      uVar16 = func_0x000140010aa0(auStack_22f8,auStack_23c8);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417527b2;
      cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417527c3;
    cVar4 = FUN_1417b0580(plStack_2400);
    if (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417527d1;
      uVar14 = FUN_14174bc20(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
      (&stack0x00000000)[lVar15] = 0;
      (&stack0xfffffffffffffff8)[lVar15] = 0;
      *(undefined8 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_1417527f9;
      FUN_1417b28c0(*(undefined8 *)((longlong)&lStackX_20 + lVar15),6,uVar14);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752802;
    uVar16 = func_0x000141713cf0(plStack_2428);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175280e;
    cVar4 = func_0x000141713ee0(plStack_2428);
    lVar33 = lVar30;
    if (cVar4 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752820;
      uVar17 = func_0x000141713cf0(plStack_2428);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752828;
      uVar17 = func_0x000141712a70(uVar17);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752830;
      lVar33 = FUN_1417b7dc0(uVar17);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175283c;
    uVar17 = FUN_1417100c0(plStack_2400);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752848;
    cVar4 = func_0x000141713ee0(plStack_2428);
    lVar20 = lVar30;
    if (cVar4 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752859;
      lVar20 = func_0x00014170ff00(uVar17);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752865;
    cVar4 = func_0x000141713ee0(plStack_2428);
    lVar21 = lVar30;
    if (cVar4 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752876;
      uVar17 = func_0x000141712a70(lVar20);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175287e;
      lVar21 = FUN_1417b7dc0(uVar17);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752889;
    cVar4 = FUN_1417b0580(uVar16);
    if (cVar4 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752895;
      cVar4 = FUN_1417b0580(lVar33);
      if (cVar4 != '\0') goto LAB_1417528b1;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528a1;
      cVar4 = FUN_1417b0580(lVar20);
      if (cVar4 != '\0') goto LAB_1417528b1;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528ad;
      cVar4 = FUN_1417b0580(lVar21);
      if (cVar4 != '\0') goto LAB_1417528b1;
    }
    else {
LAB_1417528b1:
      lVar30 = 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528c5;
    func_0x000140010ab0(&puStack_23b0,(longlong)&param_6 + lVar15);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528d2;
    uVar16 = func_0x000140010aa0(&puStack_23b0,auStack_23c8);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528df;
    cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
    if (cVar4 != '\0') {
      do {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417528fa;
        plVar25 = (longlong *)func_0x00014000b8f0((longlong)&param_6 + lVar15);
        lVar33 = *plVar25;
        if (lVar33 == *(longlong *)((longlong)&lStackX_20 + lVar15)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752914;
          lVar20 = func_0x000141712a70(plStack_2400);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752921;
          lVar21 = func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          auStackX_8[lVar15] = 0;
          (&stack0x00000000)[lVar15] = 0;
          (&stack0xfffffffffffffff8)[lVar15] = 1;
          (&stack0xfffffffffffffff0)[lVar15] = 0;
          (&stack0xffffffffffffffe8)[lVar15] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175294f;
          FUN_1417b0ba0(lVar33,lVar20);
          if (lVar21 != lVar20) {
            if (lVar30 == 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752965;
              uVar16 = func_0x000141712a70(lVar33);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175296d;
              cVar4 = FUN_1417abb60(uVar16);
              if (cVar4 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752979;
                uVar16 = func_0x000141712a60(lVar33);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752981;
                cVar4 = FUN_1417b95b0(uVar16);
                if (cVar4 != '\0') goto LAB_141752995;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175298d;
              cVar4 = FUN_1417b0580(lVar33);
              if (cVar4 == '\0') goto LAB_141752ccb;
            }
LAB_141752995:
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529a1;
            FUN_1400cd770(&uStack_2178);
            uStack_2178 = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529b0;
            uStack_2174 = func_0x000141711640(lVar33);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529c3;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529d9;
            func_0x00014171fe00(&DAT_142c64650,uStack_2174,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529e1;
            uVar5 = func_0x000141710250(lVar20);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417529f3;
            func_0x00014171fdb0(&DAT_142c64650,uVar5,0);
            pcVar3 = *(code **)(_DAT_142c64650 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a09;
            uVar16 = (*pcVar3)(&DAT_142c64650,0x3aa61);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a11;
            uVar17 = FUN_140014c70();
            *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = uVar16;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a32;
            FUN_140014c50(uVar17,auStack_20ec,0x208);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a48;
            FUN_141389590(0x142edbb60,&uStack_2178);
          }
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a56;
          FUN_14001c860(auStack_2360);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a63;
          FUN_14001c860(auStack_2318);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a6c;
          uVar16 = func_0x000141712a70(lVar33);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a7e;
          FUN_1400aebc0(auStack_2318,uVar16,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a86;
          uVar16 = func_0x000141712a60(lVar33);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752a91;
          cVar4 = FUN_1416e7940(uVar16);
          if (cVar4 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752aa8;
            FUN_14170f940(uVar16,auStack_21f8);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752abc;
            func_0x0001400b46a0(auStack_21f8,&puStack_22c8);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752acd;
            func_0x0001400b4670(auStack_21f8,&lStack_2348);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752ade;
            cVar4 = func_0x0001400afe10(&puStack_22c8,&lStack_2348);
            while (cVar4 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752afc;
              puVar22 = (undefined8 *)func_0x0001400afe60(&puStack_22c8);
              *(undefined8 *)((longlong)&param_5 + lVar15) = *puVar22;
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b14;
              uVar16 = func_0x000140010aa0(auStack_2318,&puStack_23e8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b27;
              uVar17 = func_0x000140010aa0(auStack_2318,&puStack_2398);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b3d;
              uVar18 = func_0x000140010ab0(auStack_2318,auStack_2308);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b54;
              uVar17 = func_0x00014005bf70(auStack_2240,uVar18,uVar17,(longlong)&param_5 + lVar15);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b5f;
              cVar4 = func_0x0001400109c0(uVar17,uVar16);
              if (cVar4 != '\0') {
                *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752b71;
                FUN_14001a0c0(auStack_2360,(longlong)&param_5 + lVar15);
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b7d;
              FUN_1400afe20(&puStack_22c8);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b8d;
              cVar4 = func_0x0001400afe10(&puStack_22c8,&lStack_2348);
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752b9e;
            func_0x0001400b11e0(&lStack_2348);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bab;
            func_0x0001400b11e0(&puStack_22c8);
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752bb8;
            func_0x0001400b4040(auStack_21f8);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bc1;
          cVar4 = func_0x00014001ad90(auStack_2360);
          if (cVar4 == '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c1c;
            uVar10 = func_0x000141711640(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c2f;
            uVar16 = func_0x000140010aa0(auStack_2360,auStack_2248);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c42;
            uVar17 = func_0x000140010ab0(auStack_2360,auStack_2250);
            *(undefined4 *)(&stack0xfffffffffffffff0 + lVar15) = 0;
            *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c5d;
            FUN_14059fe30(uVar17,uVar16,uVar10,0);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c6d;
            uVar16 = func_0x000140010ab0(auStack_2360,auStack_2258);
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c75;
            puVar22 = (undefined8 *)func_0x00014000b8f0(uVar16);
            uVar16 = *puVar22;
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bcd;
            cVar4 = FUN_1416e7940(lVar33);
            uVar16 = 0;
            if (cVar4 != '\0') {
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bdd;
              uVar17 = func_0x000141712a60(lVar33);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752be5;
              uVar17 = func_0x000141713cf0(uVar17);
              *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bed;
              cVar4 = FUN_1416e7940(uVar17);
              if (cVar4 != '\0') {
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752bfd;
                uVar16 = func_0x000141712a60(lVar33);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c05;
                uVar16 = func_0x000141713cf0(uVar16);
                *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c0d;
                uVar16 = func_0x000141712a70(uVar16);
              }
            }
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c82;
          func_0x000141712a70(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752c8a;
          func_0x000141712a60(lVar33);
          auStackX_8[lVar15] = 0;
          (&stack0x00000000)[lVar15] = 0;
          (&stack0xfffffffffffffff8)[lVar15] = 1;
          (&stack0xfffffffffffffff0)[lVar15] = 0;
          (&stack0xffffffffffffffe8)[lVar15] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752cb4;
          FUN_1417b0ba0(lVar33,uVar16);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752cc1;
          FUN_14009f3c0(auStack_2318);
          *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752ccb;
          FUN_14009f3c0(auStack_2360);
        }
LAB_141752ccb:
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752cd5;
        func_0x000140014480((longlong)&param_6 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752ce2;
        uVar16 = func_0x000140010aa0(&puStack_23b0,auStack_23c8);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752cef;
        cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
        plVar25 = plStack_22d8;
        param_4 = lStack_22e8;
      } while (cVar4 != '\0');
    }
    if (iStack_2370 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d19;
      cVar4 = FUN_1416e7940(*(undefined8 *)(&stack0x00000040 + lVar15));
      if (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d2b;
        lVar30 = func_0x000141712a60(*(undefined8 *)(&stack0x00000040 + lVar15));
        if (lStack_22e0 == lVar30) {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752dd5;
          lVar30 = func_0x000141712a70(*(undefined8 *)(&stack0x00000040 + lVar15));
          if (lStack_2368 == lVar30) goto LAB_141752e8b;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752de9;
          FUN_140127430(0xffffffff);
          *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 1;
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e07;
          func_0x000141568ae0(_DAT_142e99738,0x38,0,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e11;
          FUN_140596290(0xffffffff);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e1d;
          FUN_141720240(&DAT_142c64650);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e27;
          uVar10 = func_0x000141711640(*(undefined8 *)(&stack0x00000040 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e39;
          func_0x00014171fe00(&DAT_142c64650,uVar10,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e43;
          uVar16 = func_0x000141712a70(*(undefined8 *)(&stack0x00000040 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e4b;
          uVar5 = func_0x000141710250(uVar16);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e5d;
          func_0x00014171fdb0(&DAT_142c64650,uVar5,0);
          uVar16 = 0x3aa4f;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d42;
          lVar30 = func_0x000141712a70(*(undefined8 *)(&stack0x00000040 + lVar15));
          if (lStack_2368 != lVar30) {
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d52;
            FUN_140127430(0xffffffff);
            *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 1;
            *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d70;
            func_0x000141568ae0(_DAT_142e99738,0x38,0,0);
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752d7a;
            FUN_140596290(0xffffffff);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d86;
          FUN_141720240(&DAT_142c64650);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752d90;
          uVar10 = func_0x000141711640(*(undefined8 *)(&stack0x00000040 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752da2;
          func_0x00014171fe00(&DAT_142c64650,uVar10,0);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752dac;
          uVar16 = func_0x000141712a60(*(undefined8 *)(&stack0x00000040 + lVar15));
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752db4;
          uVar5 = func_0x000141711650(uVar16);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752dc6;
          func_0x00014171fd60(&DAT_142c64650,uVar5,0);
          uVar16 = 0x3aa50;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e6e;
        uVar16 = func_0x000141720360(&DAT_142c64650,uVar16);
        (&stack0xfffffffffffffff0)[lVar15] = 0;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
        *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752e8b;
        FUN_14000fd60(uVar16,0,0,1);
      }
LAB_141752e8b:
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e90;
      uVar16 = FUN_14000f0b0();
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752e9f;
      uVar16 = FUN_141be4e80(uVar16,&UNK_142082b20);
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752ea7;
      func_0x000140596aa0(uVar16);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752eb0;
    cVar4 = FUN_1416e7940(aplStack_23f8[0]);
    if ((cVar4 != '\0') && (aplStack_23f8[0] != plStack_2428)) {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752ed8;
      puVar22 = (undefined8 *)
                func_0x0001400ce0b0(&puStack_2398,&stack0x00000040 + lVar15,&plStack_2400);
      puStack_23e8 = (undefined *)*puVar22;
      plStack_23e0 = (longlong *)puVar22[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752eef;
      func_0x00014059fe70(auStack_21f8,&puStack_23e8);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752ef5;
      lVar30 = FUN_140685840();
      uVar14 = *(undefined4 *)(lVar30 + 0x29e0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f04;
      lVar30 = func_0x00014001c520(&puStack_23c0);
      if (lVar30 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f0e;
        lVar30 = FUN_140685840();
        uVar14 = *(undefined4 *)(lVar30 + 0x29dc);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f24;
      iVar12 = FUN_140073780(auStack_21f8,aplStack_23f8[0]);
      if (iVar12 == 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f38;
        iVar12 = FUN_140073780(auStack_21f8,plStack_2428);
        uVar5 = 0;
        if (iVar12 != 0) goto LAB_141752f3c;
      }
      else {
LAB_141752f3c:
        uVar5 = 1;
      }
      (&stack0xfffffffffffffff0)[lVar15] = uVar5;
      *(undefined8 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f5e;
      FUN_141773630(aplStack_23f8[0],plStack_2428,uVar14,0);
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752f6b;
      FUN_14000ee20(auStack_21f8);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f73;
    cVar4 = FUN_1416e7940(plVar25);
    if (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f7f;
      uVar10 = func_0x000141702830(plVar25);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f8c;
      func_0x0001417103a0(*(undefined8 *)((longlong)&lStackX_20 + lVar15),uVar10);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752f95;
      uVar16 = func_0x000141712a70(plStack_2400);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752fa0;
      cVar4 = FUN_1416e7940(uVar16);
      if (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752fac;
        uVar11 = func_0x000141702830(plVar25);
        *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752fb9;
        func_0x000141710f00(uVar16,-(uint)uVar11);
      }
    }
    plVar25 = plStack_23a0;
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752fc5;
    cVar4 = FUN_1416e7940(plStack_23a0);
    if (cVar4 != '\0') {
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752fd6;
      FUN_1417114e0(plVar25,*(undefined8 *)((longlong)&lStackX_20 + lVar15));
    }
    if (cStack_2408 != '\0') {
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141752fe5;
      FUN_1417463e0(0,0);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752fee;
    cVar4 = func_0x000141713ee0(plStack_2428);
    if (cVar4 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141752ffc;
      iVar12 = FUN_1417af950(*(undefined8 *)((longlong)&lStackX_20 + lVar15));
      if (iVar12 == 3) {
        uVar16 = 2;
        uVar14 = 4;
      }
      else {
        if (iVar12 != 2) goto LAB_141753037;
        uVar14 = 3;
        uVar16 = 1;
      }
      *(undefined4 *)(&stack0xfffffffffffffff0 + lVar15) = 1;
      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar15) = 0;
      *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141753037;
      FUN_141769850(plStack_2428,uVar16,uVar14,0);
    }
LAB_141753037:
    if (cStack_2420 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175304f;
      func_0x000140010ab0(&puStack_2418,(longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175305c;
      uVar16 = func_0x000140010aa0(&puStack_2418,&plStack_23a0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753069;
      cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
      while (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175307a;
        puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&param_6 + lVar15);
        uVar16 = *puVar22;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753087;
        func_0x00014170fec0(uVar16,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753091;
        func_0x00014170fe90(uVar16,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175309b;
        func_0x000140014480((longlong)&param_6 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530a8;
        uVar16 = func_0x000140010aa0(&puStack_2418,&plStack_23a0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530b5;
        cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530c7;
      func_0x000140010ab0(&puStack_23b0,(longlong)&param_6 + lVar15);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530d4;
      uVar16 = func_0x000140010aa0(&puStack_23b0,&plStack_23a0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530e1;
      cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
      while (cVar4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530ef;
        puVar22 = (undefined8 *)func_0x00014000b8f0((longlong)&param_6 + lVar15);
        uVar16 = *puVar22;
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x1417530fc;
        func_0x00014170fec0(uVar16,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753106;
        func_0x00014170fe90(uVar16,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753110;
        func_0x000140014480((longlong)&param_6 + lVar15);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175311d;
        uVar16 = func_0x000140010aa0(&puStack_23b0,&plStack_23a0);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175312a;
        cVar4 = func_0x0001400109c0((longlong)&param_6 + lVar15,uVar16);
      }
    }
    if (param_4 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175313f;
      FUN_14001c4b0(param_4,&puStack_2418);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175314c;
      FUN_14001c4b0(param_4 + 0x20,&puStack_23c0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753159;
      FUN_14001c4b0(param_4 + 0x10,&puStack_23b0);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753166;
    FUN_1400152f0(auStack_22f8);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753170;
    FUN_1400152f0(&puStack_2380);
  }
  else {
    plVar26 = (longlong *)plStack_2400[4];
    plStack_23a0 = &lStack_2348;
    uVar16 = *(undefined8 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x18);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750e90;
    uVar17 = FUN_1417109c0(uVar16,&lStack_2348);
    uVar16 = *(undefined8 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x18);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750ea8;
    uVar16 = FUN_141710a40(uVar16,&puStack_22c8);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750eb8;
    FUN_1400b1da0(&puStack_2418,uVar16,uVar17);
    (&stack0xffffffffffffffe8)[lVar15] = 0;
    uVar16 = *(undefined8 *)(*(longlong *)((longlong)&lStackX_20 + lVar15) + 0x18);
    *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750ed3;
    FUN_141769d60(uVar16,0,plVar26,1);
    if (plVar25 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar25 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750ee2;
      cVar4 = (*pcVar3)(plVar25);
      if (cVar4 != '\0') {
        uVar10 = *(undefined2 *)((longlong)plVar25 + 0x12);
        *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750ef6;
        func_0x0001417103a0(*(undefined8 *)((longlong)&lStackX_20 + lVar15),uVar10);
        if (plVar26 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plVar26 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750f04;
          cVar4 = (*pcVar3)(plVar26);
          if (cVar4 != '\0') {
            uVar11 = *(ushort *)((longlong)plVar25 + 0x12);
            *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141750f18;
            func_0x000141710f00(plVar26,-(uint)uVar11);
          }
        }
      }
    }
    if (plVar19 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar19 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750f26;
      cVar4 = (*pcVar3)(plVar19);
      if (cVar4 != '\0') {
        *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_141750f37;
        FUN_1417114e0(plVar19,*(undefined8 *)((longlong)&lStackX_20 + lVar15));
      }
    }
    if (param_3 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750f4a;
      func_0x000140010ab0(&puStack_2418,(longlong)&param_6 + lVar15);
      plVar25 = *(longlong **)((longlong)&param_6 + lVar15);
      while (plVar25 != (longlong *)0x0) {
        *(uint *)(*plVar25 + 800) = *(uint *)(*plVar25 + 800) | 3;
        plVar25 = *(longlong **)(*(longlong *)((longlong)&param_6 + lVar15) + 8);
        *(longlong **)((longlong)&param_6 + lVar15) = plVar25;
      }
    }
    if (param_4 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750f92;
      FUN_14001c4b0(param_4,&puStack_2418);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750f9f;
      FUN_14001c4b0(param_4 + 0x20,&puStack_23c0);
      *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141750fac;
      FUN_14001c4b0(param_4 + 0x10,&puStack_23b0);
    }
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175317a;
  FUN_1400152f0(&puStack_23b0);
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x141753184;
  FUN_14009f3c0(&puStack_23c0);
  *(undefined1 **)((longlong)&uStack_40 + lVar15) = &LAB_14175318e;
  FUN_1400152f0(&puStack_2418);
LAB_14175318e:
  *(undefined8 *)((longlong)&uStack_40 + lVar15) = 0x14175319d;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar15));
  return;
}

