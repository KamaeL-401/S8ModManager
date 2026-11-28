
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14194a050(longlong *param_1)

{
  char *pcVar1;
  undefined1 auVar2 [16];
  byte bVar3;
  code *pcVar4;
  longlong **pplVar5;
  char cVar6;
  char cVar7;
  undefined1 uVar8;
  char cVar9;
  char cVar10;
  undefined1 uVar11;
  short sVar12;
  short sVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  longlong lVar17;
  undefined8 uVar18;
  undefined8 *puVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  longlong lVar22;
  longlong lVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  longlong *plVar26;
  longlong lVar27;
  longlong *plVar28;
  undefined1 (*pauVar29) [16];
  undefined1 (*pauVar30) [16];
  longlong *plVar31;
  undefined8 uVar32;
  undefined1 *puVar33;
  uint uVar34;
  undefined8 unaff_RBX;
  ulonglong uVar35;
  longlong *plVar36;
  uint uVar37;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  bool bVar38;
  undefined8 unaff_XMM6_Qa;
  undefined8 unaff_XMM6_Qb;
  longlong lStackX_8;
  char acStackX_10 [8];
  uint auStackX_18 [4];
  longlong *plStack_a438;
  longlong **applStack_a430 [2];
  longlong *plStack_a420;
  char cStack_a418;
  longlong lStack_a410;
  undefined *puStack_a408;
  undefined8 uStack_a400;
  undefined8 *apuStack_a3f8 [2];
  undefined8 uStack_a3e8;
  longlong *plStack_a3e0;
  longlong *plStack_a3d8;
  undefined8 uStack_a3d0;
  uint auStack_a3b8 [2];
  undefined8 *apuStack_a3b0 [2];
  undefined *puStack_a3a0;
  uint *puStack_a398;
  longlong alStack_a390 [3];
  longlong *plStack_a378;
  longlong *plStack_a370;
  longlong *plStack_a368;
  longlong *plStack_a360;
  longlong *plStack_a358;
  undefined8 uStack_a350;
  undefined8 uStack_a348;
  longlong *plStack_a340;
  undefined8 uStack_a338;
  undefined1 auStack_a328 [16];
  undefined4 uStack_a318;
  uint uStack_a314;
  longlong lStack_a310;
  undefined1 auStack_a308 [16];
  undefined *puStack_a2f8;
  uint *puStack_a2f0;
  undefined8 uStack_a2e8;
  undefined1 auStack_a2e0 [8];
  longlong *aplStack_a2d8 [2];
  longlong *plStack_a2c8;
  longlong *plStack_a2c0;
  undefined8 uStack_a2b8;
  undefined8 uStack_a2b0;
  undefined8 uStack_a2a8;
  undefined8 uStack_a2a0;
  undefined1 auStack_a298 [16];
  undefined1 auStack_a288 [16];
  undefined8 uStack_a278;
  undefined *puStack_a270;
  undefined8 uStack_a268;
  undefined1 auStack_a260 [16];
  undefined1 auStack_a250 [16];
  undefined1 auStack_a240 [16];
  undefined1 auStack_a230 [24];
  undefined1 auStack_a218 [32];
  longlong *plStack_a1f8;
  longlong *plStack_a1f0;
  undefined8 uStack_a1e8;
  undefined4 uStack_a1e0;
  undefined4 uStack_a1dc;
  undefined8 uStack_a1d8;
  undefined8 uStack_a1d0;
  longlong **pplStack_a1c8;
  undefined1 auStack_a1c0 [16];
  undefined1 auStack_a1b0 [16];
  undefined **ppuStack_a1a0;
  undefined **ppuStack_a198;
  undefined1 *puStack_a190;
  undefined4 uStack_a188;
  undefined1 uStack_a184;
  undefined1 uStack_a183;
  undefined2 uStack_a182;
  undefined8 uStack_a178;
  undefined1 auStack_a168 [792];
  undefined1 uStack_9e50;
  byte bStack_9e4f;
  longlong *aplStack_5408 [6];
  undefined1 auStack_53d8 [752];
  undefined1 auStack_50e8 [800];
  undefined1 auStack_4dc8 [48];
  undefined1 auStack_4d98 [752];
  longlong *aplStack_4aa8 [100];
  longlong *aplStack_4788 [100];
  longlong *aplStack_4468 [100];
  longlong *aplStack_4148 [100];
  undefined1 auStack_3e28 [15840];
  ulonglong uStack_48;
  undefined8 uStack_30;
  
  uStack_30 = 0x14194a06c;
  lVar17 = FUN_141229490();
  lVar17 = -lVar17;
  uStack_a178 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x0000a4a0 + lVar17) = unaff_RBX;
  *(undefined8 *)(&stack0x0000a4a8 + lVar17) = unaff_RSI;
  *(undefined8 *)(&stack0x0000a4b0 + lVar17) = unaff_RDI;
  *(undefined8 *)(&stack0x0000a458 + lVar17) = unaff_XMM6_Qa;
  *(undefined8 *)(&stack0x0000a460 + lVar17) = unaff_XMM6_Qb;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar17);
  if ((longlong *)*param_1 == (longlong *)0x0) goto LAB_14194cc9f;
  pcVar4 = *(code **)(*(longlong *)*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a0c0;
  cVar6 = (*pcVar4)();
  if (cVar6 == '\0') goto LAB_14194cc9f;
  if ((longlong *)param_1[3] != (longlong *)0x0) {
    pcVar4 = *(code **)(*(longlong *)param_1[3] + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a0d7;
    cVar6 = (*pcVar4)();
    if (cVar6 != '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a0e4;
      cVar6 = FUN_14189c900(param_1 + 3);
      if (cVar6 != '\0') goto LAB_14194cc9f;
    }
  }
  if ((longlong *)param_1[3] == (longlong *)0x0) {
LAB_14194a0ff:
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a108;
    cVar6 = FUN_14189c900(param_1 + 3);
    if (cVar6 == '\0') goto LAB_14194cc9f;
  }
  else {
    pcVar4 = *(code **)(*(longlong *)param_1[3] + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a0fb;
    cVar6 = (*pcVar4)();
    if (cVar6 == '\0') goto LAB_14194a0ff;
  }
  lStack_a310 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
  lVar27 = *param_1;
  plVar21 = (longlong *)0x0;
  plStack_a438 = (longlong *)0x0;
  lStack_a410 = lVar27;
  if ((longlong *)param_1[3] != (longlong *)0x0) {
    pcVar4 = *(code **)(*(longlong *)param_1[3] + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a144;
    cVar6 = (*pcVar4)();
    if (cVar6 != '\0') {
      plStack_a438 = (longlong *)param_1[3];
    }
  }
  plStack_a3e0 = (longlong *)0x0;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a160;
  cVar6 = FUN_14189c900(param_1 + 3);
  plVar26 = plVar21;
  if (cVar6 != '\0') {
    plVar26 = (longlong *)param_1[4];
    plStack_a3e0 = plVar26;
  }
  lVar22 = param_1[1];
  *(longlong *)(&stack0x00000050 + lVar17) = lVar22;
  if ((longlong *)param_1[2] == (longlong *)0x0) {
LAB_14194a18e:
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a196;
    plVar28 = (longlong *)FUN_1417121d0(lVar22);
  }
  else {
    pcVar4 = *(code **)(*(longlong *)param_1[2] + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a184;
    cVar6 = (*pcVar4)();
    if (cVar6 == '\0') goto LAB_14194a18e;
    plVar28 = (longlong *)param_1[2];
  }
  *(longlong **)(&stack0x00000040 + lVar17) = plVar28;
  if (plVar28 == (longlong *)0x0) {
LAB_14194a1c9:
    (&stack0x0000002b)[lVar17] = 0;
  }
  else {
    pcVar4 = *(code **)(*plVar28 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a1ac;
    cVar6 = (*pcVar4)(plVar28);
    if ((cVar6 == '\0') || (((char)plVar28[0x3c] == '\0' && ((*(byte *)(plVar28 + 0x51) & 4) == 0)))
       ) goto LAB_14194a1c9;
    (&stack0x0000002b)[lVar17] = 1;
  }
  if (plVar28 == (longlong *)0x0) {
LAB_14194a1ee:
    (&stack0x00000049)[lVar17] = 0;
  }
  else {
    pcVar4 = *(code **)(*plVar28 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a1dc;
    cVar6 = (*pcVar4)(plVar28);
    if ((cVar6 == '\0') ||
       (bVar3 = *(byte *)(plVar28 + 0x51), (&stack0x00000049)[lVar17] = 1, (bVar3 & 4) == 0))
    goto LAB_14194a1ee;
  }
  *(undefined8 *)(&stack0x00000038 + lVar17) = 0;
  if (plStack_a438 == (longlong *)0x0) {
LAB_14194a270:
    plVar21 = (longlong *)plVar26[0x18];
    *(longlong **)(&stack0x00000038 + lVar17) = plVar21;
  }
  else {
    pcVar4 = *(code **)(*plStack_a438 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a20a;
    cVar6 = (*pcVar4)(plStack_a438);
    if (cVar6 == '\0') goto LAB_14194a270;
    plVar28 = *(longlong **)(lVar27 + 0x20);
    if (plVar28 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plVar28 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a220;
      cVar6 = (*pcVar4)(plVar28);
      if (cVar6 != '\0') {
        plVar21 = (longlong *)plVar28[0x13];
        *(longlong **)(&stack0x00000038 + lVar17) = plVar21;
      }
    }
    plVar28 = *(longlong **)(&stack0x00000040 + lVar17);
  }
  if (plStack_a438 != (longlong *)0x0) {
    pcVar4 = *(code **)(*plStack_a438 + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a244;
    cVar6 = (*pcVar4)(plStack_a438);
    if (cVar6 != '\0') {
      plVar26 = *(longlong **)(lVar27 + 0x18);
    }
  }
  *(longlong **)(&stack0x00000030 + lVar17) = plVar26;
  (&stack0x00000028)[lVar17] = 0;
  (&stack0x00000029)[lVar17] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a262;
  cVar6 = FUN_141339a40(1);
  if (cVar6 == '\0') {
    if (plStack_a438 != (longlong *)0x0) {
      pcVar4 = *(code **)(*plStack_a438 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a28d;
      cVar6 = (*pcVar4)(plStack_a438);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a299;
        plVar31 = (longlong *)FUN_1417121d0(plStack_a438);
        if (plVar31 != (longlong *)0x0) {
          pcVar4 = *(code **)(*plVar31 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a2a7;
          cVar6 = (*pcVar4)(plVar31);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a2b3;
            lVar22 = FUN_1417121d0(plStack_a438);
            if (*(longlong **)(lVar22 + 0x1d0) != (longlong *)0x0) {
              pcVar4 = *(code **)(**(longlong **)(lVar22 + 0x1d0) + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a2c5;
              cVar6 = (*pcVar4)();
              if ((cVar6 != '\0') && (plVar28 != (longlong *)0x0)) {
                pcVar4 = *(code **)(*plVar28 + 0x48);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a2d7;
                cVar6 = (*pcVar4)(plVar28);
                if (cVar6 != '\0') {
                  lVar22 = plVar28[1];
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a2e7;
                  lVar23 = FUN_1417121d0(plStack_a438);
                  uVar11 = (&stack0x00000028)[lVar17];
                  if ((char)lVar22 == *(char *)(*(longlong *)(lVar23 + 0x1d0) + 8)) {
                    uVar11 = 1;
                  }
                  (&stack0x00000028)[lVar17] = uVar11;
                }
              }
            }
          }
        }
      }
    }
  }
  else {
    (&stack0x00000029)[lVar17] = 1;
  }
  lVar22 = param_1[0x6a];
  (&stack0x00000048)[lVar17] = (char)lVar22;
  cVar6 = *(char *)((longlong)param_1 + 0x351);
  (&stack0x0000004a)[lVar17] = cVar6;
  if (cVar6 == '\0') {
    uStack_a318 = 0;
  }
  else {
    lVar23 = param_1[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a327;
    uStack_a318 = FUN_141e68510(lVar23);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a340;
  cVar6 = FUN_141746ee0(plVar21,lVar27);
  cStack_a418 = cVar6;
  if ((longlong *)param_1[99] == (longlong *)0x0) {
    bVar38 = false;
  }
  else {
    pcVar4 = *(code **)(*(longlong *)param_1[99] + 0x48);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a35d;
    cVar7 = (*pcVar4)();
    bVar38 = cVar7 != '\0';
  }
  cVar9 = '\x01';
  (&stack0x0000002a)[lVar17] = 0;
  uStack_a278 = 0;
  uStack_a2e8 = 0;
  puStack_a408 = &UNK_1425af5d8;
  uStack_a400 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a393;
  FUN_140010d10(&puStack_a408);
  *(undefined **)(&stack0xfffffffffffffff8 + lVar17) = &UNK_14189e780;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a3bc;
  FUN_141228d34(auStack_53d8,0x48,10,&UNK_14189e750);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a3c9;
  FUN_14189bce0(aplStack_5408);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a3d6;
  FUN_1405ea0e0(auStack_a298);
  puStack_a270 = &UNK_14258bfa8;
  uStack_a268 = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a3fc;
  FUN_140010d10(&puStack_a270);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a40c;
  FUN_1418f2b70(&puStack_a270,plVar26);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a418;
  FUN_1400b4550(auStack_a240);
  *(undefined1 **)((longlong)auStackX_18 + lVar17) = &stack0x0000002a + lVar17;
  acStackX_10[lVar17] = cVar6;
  *(undefined8 *)((longlong)&lStackX_8 + lVar17) = *(undefined8 *)(&stack0x00000040 + lVar17);
  *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) =
       *(undefined8 *)(&stack0x00000050 + lVar17);
  *(longlong **)(&stack0xfffffffffffffff8 + lVar17) = plStack_a438;
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a45d;
  cVar7 = FUN_1418f3f80(auStack_a240,lVar27,*(undefined8 *)(&stack0x00000038 + lVar17),(char)lVar22)
  ;
  if (cVar7 != '\0') {
    plStack_a2c8 = (longlong *)0x0;
    plStack_a2c0 = (longlong *)0x0;
    uStack_a2a0 = 0;
    if (plStack_a438 == (longlong *)0x0) {
LAB_14194a499:
      if (plStack_a3e0 != (longlong *)0x0) {
        pcVar4 = *(code **)(*plStack_a3e0 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a4a8;
        cVar7 = (*pcVar4)();
        if (cVar7 != '\0') {
          plStack_a2c0 = plStack_a3e0;
        }
      }
    }
    else {
      pcVar4 = *(code **)(*plStack_a438 + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a488;
      cVar7 = (*pcVar4)();
      if (cVar7 == '\0') goto LAB_14194a499;
      plStack_a2c8 = plStack_a438;
    }
    uStack_a2b8 = *(undefined8 *)(&stack0x00000050 + lVar17);
    if ((&stack0x0000002b)[lVar17] != '\0') {
      uStack_a2b8 = 0;
    }
    uVar18 = 0;
    if ((&stack0x0000002b)[lVar17] != '\0') {
      uVar18 = *(undefined8 *)(&stack0x00000040 + lVar17);
    }
    uStack_a2a8 = CONCAT44(uStack_a2a8._4_4_,1);
    plStack_a1f8 = plStack_a2c8;
    plStack_a1f0 = plStack_a2c0;
    uStack_a2b0._0_4_ = (undefined4)uVar18;
    uStack_a2b0._4_4_ = (undefined4)((ulonglong)uVar18 >> 0x20);
    uStack_a1e0 = (undefined4)uStack_a2b0;
    uStack_a1dc = uStack_a2b0._4_4_;
    uStack_a1d8 = uStack_a2a8;
    uStack_a1d0 = uStack_a2a0;
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a52c;
    uStack_a2b0 = uVar18;
    uStack_a1e8 = uStack_a2b8;
    FUN_14189d110(aplStack_5408,&plStack_a1f8);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a53c;
    uVar18 = FUN_1400e5620(aplStack_a2d8,&puStack_a408);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a554;
    FUN_141462cc0(uVar18,aplStack_5408,0,0xffffffff);
    if (cVar6 == '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a95f;
      plVar21 = (longlong *)func_0x00014189d480(aplStack_5408);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a972;
      plStack_a420 = plVar21;
      uStack_a3e8 = func_0x00014189d490(aplStack_5408);
      if ((&stack0x00000028)[lVar17] == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a98a;
        FUN_140010af0(&puStack_a3a0);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a997;
        FUN_14001c770(&puStack_a2f8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a9a4;
        cVar7 = FUN_1416e7940(plStack_a438);
        bVar3 = (&stack0x00000029)[lVar17];
        uVar18 = *(undefined8 *)(&stack0x00000050 + lVar17);
        *(uint *)((longlong)auStackX_18 + lVar17) = (uint)bVar3;
        pcVar1 = acStackX_10 + lVar17;
        pcVar1[0] = '\x01';
        pcVar1[1] = '\0';
        pcVar1[2] = '\0';
        pcVar1[3] = '\0';
        *(undefined ***)((longlong)&lStackX_8 + lVar17) = &puStack_a2f8;
        *(longlong **)((longlong)auStackX_18 + lVar17 + -0x18) = plStack_a420;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar17) =
             *(undefined8 *)(&stack0x00000040 + lVar17);
        if (cVar7 == '\0') {
          plVar21 = (longlong *)0x0;
          plVar28 = plStack_a3e0;
        }
        else {
          plVar21 = plStack_a438;
          plVar28 = (longlong *)0x0;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a9f5;
        FUN_14145dcc0(&puStack_a3a0,plVar21,plVar28,uVar18);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa08;
        FUN_1418f8300(auStack_a298,&puStack_a3a0,(uint)bVar3);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa15;
        FUN_14009f250(&puStack_a2f8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa1f;
        FUN_1400152f0(&puStack_a3a0);
        plVar21 = plStack_a420;
      }
    }
    else {
      puStack_a3a0 = &UNK_14258bfe8;
      puStack_a398 = (uint *)0x0;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a575;
      FUN_140010d10(&puStack_a3a0);
      puStack_a2f8 = &UNK_14258bfa8;
      puStack_a2f0 = (uint *)0x0;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a597;
      FUN_140010d10(&puStack_a2f8);
      if (bVar38) {
LAB_14194a5b6:
        uVar11 = 1;
      }
      else {
        uVar18 = *(undefined8 *)(lStack_a310 + 0x10);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a5ad;
        cVar6 = FUN_1417ba640(uVar18);
        if (cVar6 != '\0') goto LAB_14194a5b6;
        uVar11 = 0;
      }
      applStack_a430[0] = aplStack_a2d8;
      plStack_a3d8 = alStack_a390;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a5df;
      puVar19 = (undefined8 *)FUN_14001c6e0(aplStack_a2d8,&puStack_a270);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a5f3;
      apuStack_a3f8[0] = puVar19;
      puVar20 = (undefined8 *)FUN_1400e5620(alStack_a390,&puStack_a408);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a603;
      apuStack_a3b0[0] = puVar20;
      uVar8 = FUN_1417b0580(lStack_a410);
      pplStack_a1c8 = aplStack_5408;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a623;
      FUN_1400e5620(auStack_a1c0,puVar20);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a633;
      FUN_14001c6e0(auStack_a1b0,puVar19);
      ppuStack_a1a0 = &puStack_a3a0;
      ppuStack_a198 = &puStack_a2f8;
      puStack_a190 = &stack0x00000028 + lVar17;
      uStack_a188 = 10;
      uStack_a182 = 1;
      *puVar20 = &UNK_1425af5d8;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a68a;
      uStack_a184 = uVar8;
      uStack_a183 = uVar11;
      FUN_140015250(puVar20);
      *puVar19 = &UNK_14258bfa8;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a69d;
      FUN_140015250(puVar19);
      uVar11 = (&stack0x00000029)[lVar17];
      uStack_a182 = CONCAT11(uVar11,(undefined1)uStack_a182);
      *(undefined **)(&stack0xfffffffffffffff8 + lVar17) = &UNK_14189e780;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a6d2;
      FUN_141228d34(auStack_4d98,0x48,10,&UNK_14189e750);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a6df;
      FUN_14189bce0(auStack_4dc8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a6f3;
      FUN_141899a90(aplStack_5408,auStack_4dc8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a703;
      uVar18 = FUN_1405ea270(&plStack_a378,&pplStack_a1c8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a70b;
      iVar14 = FUN_141431570(uVar18);
      if (iVar14 == 0) {
        cVar6 = (&stack0x00000048)[lVar17];
        do {
          if (bVar38) {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a729;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a73a;
            uVar18 = FUN_14171cec0(&DAT_142c64650,0xeb63);
            *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
            *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 0x7fffffff;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a75b;
            iVar14 = FUN_140016710(uVar18,0x4d0,0x4ac,0);
            if (iVar14 != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194a774;
              FUN_14192a140(lStack_a410,0,0,0);
LAB_14194a91e:
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a92a;
              FUN_14189d0d0(auStack_4dc8);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a937;
              FUN_1400eb200(&pplStack_a1c8);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a944;
              FUN_14009f250(&puStack_a2f8);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a94e;
              FUN_14009f3c0(&puStack_a3a0);
              goto LAB_14194cc5b;
            }
          }
          else {
            uVar18 = *(undefined8 *)(lStack_a310 + 0x10);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a78b;
            cVar7 = FUN_1417ba640(uVar18);
            if (cVar7 == '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a7f2;
              cVar7 = func_0x000141899750(auStack_4dc8,aplStack_5408);
              if (cVar7 != '\0') {
                if (puStack_a398 == (uint *)0x0) {
                  uVar37 = 0x14000;
                }
                else {
                  uVar37 = *puStack_a398;
                }
                if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar37 * 8) == 0) {
                  if (puStack_a2f0 == (uint *)0x0) {
                    uVar37 = 0x14000;
                  }
                  else {
                    uVar37 = *puStack_a2f0;
                  }
                  if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar37 * 8) == 0)
                  goto LAB_14194a91e;
                }
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a84b;
              uVar18 = FUN_14171cec0(&DAT_142c64650,0xebbe);
              *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
              *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 0x7fffffff;
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a86c;
              iVar14 = FUN_140016710(uVar18,0x4d0,0x4ac,0);
            }
            else {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a79b;
              FUN_141720240(&DAT_142c64650);
              uVar18 = 0xeb6f;
              if (cVar6 == '\0') {
                uVar18 = 0xeb6e;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a7b5;
              uVar18 = FUN_14171cec0(&DAT_142c64650,uVar18);
              *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
              *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 0x7fffffff;
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a7d6;
              iVar14 = FUN_140016710(uVar18,0x4d0,0x4ac,0);
            }
            if (iVar14 != 0) goto LAB_14194a91e;
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a884;
          uVar18 = FUN_1405ea270(&plStack_a378,&pplStack_a1c8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a88c;
          iVar14 = FUN_141431570(uVar18);
        } while (iVar14 == 0);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a8a0;
      plVar21 = (longlong *)func_0x00014189d480(aplStack_5408);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a8b3;
      plStack_a420 = plVar21;
      uStack_a3e8 = func_0x00014189d490(aplStack_5408);
      if ((&stack0x00000028)[lVar17] == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a8d9;
        FUN_1418f8050(auStack_a298,&puStack_a3a0,&puStack_a2f8,uVar11);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a8e6;
      FUN_14189d0d0(auStack_4dc8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a8f3;
      FUN_1400eb200(&pplStack_a1c8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a900;
      FUN_14009f250(&puStack_a2f8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194a90a;
      FUN_14009f3c0(&puStack_a3a0);
      plVar26 = *(longlong **)(&stack0x00000030 + lVar17);
      lVar27 = lStack_a410;
      cVar6 = cStack_a418;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa2b;
    cVar7 = FUN_1417b8470(plVar21);
    if (cVar7 != '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa3b;
      cVar7 = FUN_1417b8470(lVar27);
      if (cVar7 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa47;
        lVar22 = func_0x000141712a60(lVar27);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa56;
        lVar23 = func_0x000141712a60(lStack_a310);
        plVar21 = plStack_a420;
        if (lVar23 == lVar22) {
          uVar18 = *(undefined8 *)(&stack0x00000038 + lVar17);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aa68;
          cVar7 = FUN_1417b8470(uVar18);
          plVar21 = plStack_a420;
          if ((cVar7 == '\0') && ((&stack0x0000002a)[lVar17] == '\0')) {
            pcVar1 = acStackX_10 + lVar17;
            pcVar1[0] = '\0';
            pcVar1[1] = '\0';
            pcVar1[2] = '\0';
            pcVar1[3] = '\0';
            pcVar1[4] = '\0';
            pcVar1[5] = '\0';
            pcVar1[6] = '\0';
            pcVar1[7] = '\0';
            *(undefined8 *)((longlong)&lStackX_8 + lVar17) = 0;
            *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
            *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 1;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aaa2;
            cVar9 = FUN_1418fc720(uVar18,*(undefined8 *)(&stack0x00000050 + lVar17),
                                  *(undefined8 *)(&stack0x00000040 + lVar17),0);
            plVar21 = plStack_a420;
          }
        }
      }
    }
    plVar28 = (longlong *)0x0;
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aabc;
    cVar7 = FUN_1417b8470(uStack_a3e8);
    if (cVar7 != '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aac8;
      cVar7 = FUN_1417b8470(lVar27);
      if ((cVar7 == '\0') && ((&stack0x0000002a)[lVar17] == '\0')) {
        pcVar1 = acStackX_10 + lVar17;
        pcVar1[0] = '\0';
        pcVar1[1] = '\0';
        pcVar1[2] = '\0';
        pcVar1[3] = '\0';
        pcVar1[4] = '\0';
        pcVar1[5] = '\0';
        pcVar1[6] = '\0';
        pcVar1[7] = '\0';
        *(undefined8 *)((longlong)&lStackX_8 + lVar17) = 0;
        *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab02;
        cVar9 = FUN_1418fc720(*(undefined8 *)(&stack0x00000038 + lVar17),
                              *(undefined8 *)(&stack0x00000050 + lVar17),
                              *(undefined8 *)(&stack0x00000040 + lVar17),1);
      }
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab12;
    cVar7 = FUN_141899380(aplStack_5408);
    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab1d;
    cVar10 = FUN_1417b8470(plVar21);
    if (cVar10 == '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab2a;
      cVar10 = FUN_1417b8470(uStack_a3e8);
      if (cVar10 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab37;
        cVar10 = FUN_1417b8470(lStack_a410);
        if (((cVar10 == '\0') && (cVar7 != '\0')) && ((&stack0x0000002a)[lVar17] == '\0')) {
          pcVar1 = acStackX_10 + lVar17;
          pcVar1[0] = '\0';
          pcVar1[1] = '\0';
          pcVar1[2] = '\0';
          pcVar1[3] = '\0';
          pcVar1[4] = '\0';
          pcVar1[5] = '\0';
          pcVar1[6] = '\0';
          pcVar1[7] = '\0';
          *(undefined8 *)((longlong)&lStackX_8 + lVar17) = 0;
          *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
          *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 1;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab75;
          cVar9 = FUN_1418fc720(*(undefined8 *)(&stack0x00000038 + lVar17),
                                *(undefined8 *)(&stack0x00000050 + lVar17),
                                *(undefined8 *)(&stack0x00000040 + lVar17),2);
        }
      }
    }
    if (cVar9 == '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab8a;
      cVar9 = FUN_1417b8470(plVar21);
      if (cVar9 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ab9b;
        cVar9 = FUN_1417b8470(uStack_a3e8);
        if (cVar9 == '\0') {
          if (cVar7 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abb8;
            FUN_14189bce0(aplStack_5408);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abc4;
            FUN_140010af0(aplStack_a2d8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abca;
            applStack_a430[0] = (longlong **)func_0x0001417b8190();
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abde;
            FUN_14001a0c0(aplStack_a2d8,applStack_a430);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abea;
            func_0x0001400e3ee0(&plStack_a1f8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194abf6;
            cVar9 = FUN_1416e7940(plStack_a438);
            if (cVar9 == '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ac0c;
              cVar9 = FUN_1416e7940(plStack_a3e0);
              if (cVar9 != '\0') {
                plStack_a1f0 = plStack_a3e0;
              }
            }
            else {
              plStack_a1f8 = plStack_a438;
            }
            uStack_a2b8 = *(undefined8 *)(&stack0x00000050 + lVar17);
            uStack_a1d8 = CONCAT44(uStack_a1d8._4_4_,1);
            plStack_a2c8 = plStack_a1f8;
            plStack_a2c0 = plStack_a1f0;
            uStack_a2b0 = CONCAT44(uStack_a1dc,uStack_a1e0);
            uStack_a2a8 = uStack_a1d8;
            uStack_a2a0 = uStack_a1d0;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ac75;
            uStack_a1e8 = uStack_a2b8;
            FUN_14189d110(aplStack_5408,&plStack_a2c8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ac82;
            uVar18 = FUN_1400e5620(applStack_a430,&puStack_a408);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ac9e;
            FUN_141462cc0(uVar18,aplStack_5408,aplStack_a2d8,0xffffffff);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194acaa;
            plStack_a420 = (longlong *)func_0x00014189d480(aplStack_5408);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194acba;
            uStack_a3e8 = func_0x00014189d490(aplStack_5408);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194acca;
            FUN_1400152f0(aplStack_a2d8);
          }
          goto LAB_14194acca;
        }
      }
    }
    else {
LAB_14194acca:
      applStack_a430[0] = aplStack_5408;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ace2;
      FUN_14001a0c0(&puStack_a408,applStack_a430);
      lVar22 = lStack_a310;
      lVar27 = lStack_a410;
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194acf6;
        cVar6 = FUN_1416e7940(lStack_a310);
        lVar27 = lStack_a410;
        if (cVar6 == '\0') goto LAB_14194ad34;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad06;
        cVar6 = FUN_1417b8470(lStack_a410);
        if ((cVar6 == '\0') && ((&stack0x0000002a)[lVar17] == '\0')) goto LAB_14194ad34;
        uVar18 = *(undefined8 *)(&stack0x00000038 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad2e;
        FUN_141927020(lVar22,uVar18,aplStack_5408,auStack_a240);
      }
      else {
LAB_14194ad34:
        uVar18 = *(undefined8 *)(&stack0x00000038 + lVar17);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad45;
      cVar6 = func_0x000140162920(auStack_a240);
      if (cVar6 == '\0') {
        (&stack0xfffffffffffffff8)[lVar17] = 0;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad62;
        FUN_1400b3e80(auStack_a240,0,1);
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194ad6e;
        FUN_1400b4980(auStack_a240);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad80;
      cVar6 = FUN_1418fd750(aplStack_5408,uVar18,lVar27);
      if (cVar6 == '\0') {
        uVar18 = *(undefined8 *)(&stack0x00000040 + lVar17);
        plVar21 = plStack_a420;
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ad91;
        FUN_140010af0(apuStack_a3f8);
        if ((&stack0x0000002b)[lVar17] == '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aded;
          FUN_14170fb20(*(undefined8 *)(&stack0x00000050 + lVar17),&plStack_a378,0);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194adfe;
          func_0x0001400b4710(&plStack_a378,&plStack_a2c8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae0c;
          func_0x0001400b46d0(&plStack_a378,&plStack_a3d8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae1d;
          cVar6 = func_0x0001400afe10(&plStack_a2c8,&plStack_a3d8);
          while (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae2d;
            plVar21 = (longlong *)func_0x0001400afe60(&plStack_a2c8);
            applStack_a430[0] = (longlong **)*plVar21;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae41;
            FUN_14001a0c0(apuStack_a3f8,applStack_a430);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae4d;
            FUN_1400afe20(&plStack_a2c8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae5d;
            cVar6 = func_0x0001400afe10(&plStack_a2c8,&plStack_a3d8);
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae6a;
          func_0x0001400b1220(&plStack_a3d8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae77;
          func_0x0001400b1220(&plStack_a2c8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae81;
          func_0x0001400af750(&plStack_a378);
          uVar18 = *(undefined8 *)(&stack0x00000040 + lVar17);
        }
        else {
          applStack_a430[0] = &plStack_a2c8;
          uVar18 = *(undefined8 *)(&stack0x00000040 + lVar17);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194adb8;
          uVar24 = FUN_1417109c0(uVar18,&plStack_a2c8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194adc7;
          uVar25 = FUN_141710a40(uVar18,&plStack_a3d8);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194add7;
          FUN_1400b1da0(apuStack_a3f8,uVar25,uVar24);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ae93;
        uVar24 = FUN_1400d9100(applStack_a430,apuStack_a3f8);
        *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) = uVar18;
        plVar21 = plStack_a420;
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar17) =
             *(undefined8 *)(&stack0x00000050 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aebc;
        FUN_1418fce50(plStack_a420,1,uVar24,(&stack0x0000004a)[lVar17]);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aec6;
        FUN_1400152f0(apuStack_a3f8);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aed9;
      cVar6 = FUN_1417b8470(lVar27);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aee2;
        uVar24 = FUN_1417ea330();
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aeea;
        cVar6 = func_0x0001417e0250(uVar24);
        if (cVar6 != '\x03') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194aefa;
          iVar14 = func_0x000141384c30(_DAT_142e996f8);
          if (iVar14 == 0) {
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194af03;
            func_0x00014173e5a0();
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af0d;
      cVar6 = FUN_1417b8470(*(undefined8 *)(&stack0x00000038 + lVar17));
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af19;
        cVar6 = FUN_1417b9540(plVar26);
        if ((cVar6 != '\0') && (cVar7 == '\0')) {
          *(undefined8 *)(&stack0xfffffffffffffff8 + lVar17) = uVar18;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af3f;
          FUN_1418f4750(plStack_a438,plStack_a3e0,plVar21,*(undefined8 *)(&stack0x00000050 + lVar17)
                       );
        }
      }
      bVar38 = false;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af52;
      uVar18 = func_0x000141713f00(*(undefined8 *)(&stack0x00000050 + lVar17));
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af5a;
      cVar6 = FUN_1416e7940(uVar18);
      if (cVar6 == '\0') {
LAB_14194af84:
        bVar38 = true;
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af63;
        lVar22 = FUN_140685840();
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af70;
        iVar14 = func_0x0001417122f0(*(undefined8 *)(&stack0x00000050 + lVar17));
        if (iVar14 < *(int *)(lVar22 + 0x468)) goto LAB_14194af84;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af80;
        cVar6 = func_0x000141713ee0(plVar26);
        if (cVar6 != '\0') goto LAB_14194af84;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194af93;
      FUN_14189d070(aplStack_4148);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194afa0;
      FUN_14189d070(aplStack_4468);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194afad;
      FUN_14189d070(aplStack_4788);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194afba;
      FUN_14189d070(aplStack_4aa8);
      if (((bVar38) || ((&stack0x00000028)[lVar17] != '\0')) || ((&stack0x00000029)[lVar17] != '\0')
         ) {
        plVar26 = *(longlong **)(&stack0x00000050 + lVar17);
        plVar21 = *(longlong **)(&stack0x00000038 + lVar17);
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194afe3;
        FUN_1405e1220(&plStack_a378);
        plVar26 = *(longlong **)(&stack0x00000050 + lVar17);
        plStack_a360 = *(longlong **)(&stack0x00000040 + lVar17);
        plStack_a358 = plStack_a438;
        uStack_a348 = CONCAT44(uStack_a348._4_4_,2);
        plVar21 = *(longlong **)(&stack0x00000038 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b016;
        plStack_a368 = plVar26;
        plStack_a340 = plVar21;
        uStack_a338 = func_0x00014189d480(aplStack_5408);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b02d;
        FUN_14001c4b0(auStack_a328,&puStack_a408);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b039;
        cVar6 = func_0x00014001ad90(auStack_a298);
        if (cVar6 == '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b051;
          uVar18 = func_0x000140010ab0(auStack_a298,applStack_a430);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b059;
          puVar19 = (undefined8 *)func_0x00014000b8f0(uVar18);
          plStack_a378 = (longlong *)*puVar19;
          plStack_a370 = (longlong *)0x0;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b07a;
          FUN_1418fbb30(&plStack_a378,aplStack_4148,0xffffffff);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b086;
          cVar6 = FUN_14189be90(aplStack_4148);
          if (cVar6 != '\0') {
            applStack_a430[0] = aplStack_4148;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b0a2;
            FUN_14001a0c0(&puStack_a408,applStack_a430);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b0b2;
            FUN_14001c4b0(auStack_a328,&puStack_a408);
          }
          *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b0be;
          FUN_1400b47f0(auStack_a298);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b0ca;
        cVar6 = func_0x00014001ad90(auStack_a298);
        if (cVar6 == '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b0e2;
          uVar18 = func_0x000140010ab0(auStack_a298,applStack_a430);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b0ea;
          puVar19 = (undefined8 *)func_0x00014000b8f0(uVar18);
          plStack_a378 = (longlong *)*puVar19;
          plStack_a370 = (longlong *)0x0;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b10b;
          FUN_1418fbb30(&plStack_a378,aplStack_4468,0xffffffff);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b117;
          cVar6 = FUN_14189be90(aplStack_4468);
          if (cVar6 != '\0') {
            applStack_a430[0] = aplStack_4468;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b133;
            FUN_14001a0c0(&puStack_a408,applStack_a430);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b143;
            FUN_14001c4b0(auStack_a328,&puStack_a408);
          }
          *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b14f;
          FUN_1400b47f0(auStack_a298);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b15b;
        cVar6 = func_0x00014001ad90(auStack_a288);
        if (cVar6 == '\0') {
          plStack_a378 = (longlong *)0x0;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b177;
          uVar18 = func_0x000140010ab0(auStack_a288,applStack_a430);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b17f;
          plStack_a370 = (longlong *)func_0x00014000b8f0(uVar18);
          plStack_a370 = (longlong *)*plStack_a370;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b19c;
          FUN_1418fbb30(&plStack_a378,aplStack_4788,0xffffffff);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b1a8;
          cVar6 = FUN_14189be90(aplStack_4788);
          if (cVar6 != '\0') {
            applStack_a430[0] = aplStack_4788;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b1c4;
            FUN_14001a0c0(&puStack_a408,applStack_a430);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b1d4;
            FUN_14001c4b0(auStack_a328,&puStack_a408);
          }
          *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b1e0;
          FUN_1400b47f0(auStack_a288);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b1ec;
        cVar6 = func_0x00014001ad90(auStack_a288);
        if (cVar6 == '\0') {
          plStack_a378 = (longlong *)0x0;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b208;
          uVar18 = func_0x000140010ab0(auStack_a288,applStack_a430);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b210;
          plStack_a370 = (longlong *)func_0x00014000b8f0(uVar18);
          plStack_a370 = (longlong *)*plStack_a370;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b22d;
          FUN_1418fbb30(&plStack_a378,aplStack_4aa8,0xffffffff);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b239;
          cVar6 = FUN_14189be90(aplStack_4aa8);
          if (cVar6 != '\0') {
            applStack_a430[0] = aplStack_4aa8;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b255;
            FUN_14001a0c0(&puStack_a408,applStack_a430);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b265;
            FUN_14001c4b0(auStack_a328,&puStack_a408);
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b271;
          FUN_1400b47f0(auStack_a288);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b27b;
        FUN_1405ea030(&plStack_a378);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b293;
      FUN_1400ea540(auStack_3e28);
      if (bVar38) goto LAB_14194b6d1;
      if ((&stack0x00000029)[lVar17] == '\0') {
        if ((&stack0x00000028)[lVar17] == '\0') {
LAB_14194b6d1:
          plVar28 = *(longlong **)(&stack0x00000040 + lVar17);
          goto LAB_14194b6d6;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b307;
        cVar6 = FUN_1416e7940(plStack_a438);
        if (cVar6 == '\0') goto LAB_14194b6d1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b317;
        uVar18 = FUN_1417121d0(plStack_a438);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b31f;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 == '\0') goto LAB_14194b6d1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b32f;
        uVar18 = FUN_1417121d0(plStack_a438);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b337;
        uVar18 = func_0x00014170f9f0(uVar18);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b33f;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 == '\0') goto LAB_14194b6d1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b34f;
        uVar18 = FUN_1417121d0(plVar26);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b357;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 == '\0') goto LAB_14194b6d1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b367;
        uVar18 = FUN_1417121d0(plStack_a438);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b36f;
        uVar18 = func_0x00014170f9f0(uVar18);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b377;
        cVar6 = func_0x000141711650(uVar18);
        plVar21 = (longlong *)0x0;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b382;
        uVar18 = FUN_1417121d0(plVar26);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b38a;
        cVar7 = func_0x000141711650(uVar18);
        if (cVar7 != cVar6) goto LAB_14194b6d1;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b39e;
        FUN_14189d070(auStack_50e8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3ab;
        uVar37 = FUN_14189e660(aplStack_5408);
        plVar31 = (longlong *)(ulonglong)uVar37;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3c0;
        func_0x000140010ab0(&puStack_a270,auStack_a3b8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3d1;
        func_0x000140010aa0(&puStack_a270,&stack0x00000030 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3df;
        cVar6 = func_0x0001400109c0(auStack_a3b8,&stack0x00000030 + lVar17);
        plVar36 = plVar28;
        if (cVar6 != '\0') {
          do {
            iVar14 = (int)plVar28;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3f0;
            puVar19 = (undefined8 *)func_0x00014000b8f0(auStack_a3b8);
            plVar26 = (longlong *)*puVar19;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b3fb;
            cVar6 = FUN_1416e7940(plVar26);
            if (cVar6 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b40b;
              uVar18 = func_0x000141713cf0(plVar26);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b413;
              cVar6 = FUN_1416e7940(uVar18);
              if (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b41f;
                uVar18 = func_0x000141713cf0(plVar26);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b427;
                uVar18 = func_0x000141712a70(uVar18);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b432;
                cVar6 = FUN_1416e7940(uVar18);
                if (cVar6 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b43b;
                  plVar21 = (longlong *)FUN_140685840();
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b446;
                  uVar37 = func_0x0001417122f0(uVar18);
                  if (uVar37 < *(uint *)((longlong)plVar21 + 0x404)) break;
                }
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b45e;
              FUN_14189bce0(auStack_50e8);
              iVar16 = (int)plVar31;
              uVar34 = 0x14 - iVar16;
              plVar21 = (longlong *)(ulonglong)uVar34;
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b46d;
              iVar14 = FUN_141712da0(plVar26);
              uVar37 = uVar34;
              if (iVar14 < (int)uVar34) {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b47e;
                uVar37 = FUN_141712da0(plVar26);
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b486;
              lVar22 = FUN_140685840();
              if ((int)uVar37 < *(int *)(lVar22 + 0x408)) {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b4a4;
                iVar14 = FUN_141712da0(plVar26);
                if (iVar14 < (int)uVar34) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b4b0;
                  uVar37 = FUN_141712da0(plVar26);
                  plVar21 = (longlong *)(ulonglong)uVar37;
                }
              }
              else {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b494;
                lVar22 = FUN_140685840();
                plVar21 = (longlong *)(ulonglong)*(uint *)(lVar22 + 0x408);
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b4ba;
              cVar6 = FUN_1417b9540(plVar26);
              if (cVar6 == '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b4d1;
                FUN_1405e12a0(&plStack_a378);
                plStack_a378 = *(longlong **)(&stack0x00000050 + lVar17);
                plStack_a370 = plStack_a438;
                plStack_a360 = *(longlong **)(&stack0x00000038 + lVar17);
                plStack_a358 = plStack_a420;
                uStack_a350 = uStack_a3e8;
                uStack_a338 = CONCAT44(uStack_a338._4_4_,(int)plVar21);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b513;
                plStack_a368 = plVar26;
                FUN_14001c4b0(&uStack_a348,&puStack_a408);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b523;
                FUN_1418fb3b0(&plStack_a378,auStack_50e8);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b52f;
                cVar6 = FUN_14189be90(auStack_50e8);
                if (cVar6 != '\0') {
                  iVar14 = (int)plVar36;
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b545;
                  uVar18 = func_0x0001400eca00(auStack_3e28,(longlong)iVar14);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b554;
                  FUN_141899a90(auStack_50e8,uVar18);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b560;
                  uVar37 = FUN_14189be10(auStack_50e8);
                  plVar21 = (longlong *)(ulonglong)uVar37;
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b571;
                  applStack_a430[0] =
                       (longlong **)func_0x0001400eca00(auStack_3e28,(longlong)iVar14);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b582;
                  FUN_14001a0c0(&puStack_a408,applStack_a430);
                  plVar36 = (longlong *)(ulonglong)(iVar14 + 1);
                  plVar31 = (longlong *)(ulonglong)(iVar16 + uVar37);
                }
                *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b590;
                FUN_1405ea300(&plStack_a378);
              }
              else {
                plVar31 = (longlong *)(ulonglong)(uint)(iVar16 + (int)plVar21);
                plVar28 = plVar21;
              }
              iVar14 = (int)plVar28;
              if (0x13 < (int)plVar31) break;
            }
            iVar14 = (int)plVar28;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b59e;
            func_0x000140014480(auStack_a3b8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b5ac;
            cVar6 = func_0x0001400109c0(auStack_a3b8,&stack0x00000030 + lVar17);
          } while (cVar6 != '\0');
          if (iVar14 < 1) {
            plVar26 = *(longlong **)(&stack0x00000050 + lVar17);
          }
          else {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b5c9;
            FUN_14189bce0(auStack_50e8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b5d2;
            FUN_1405e12a0(&plStack_a378);
            plVar26 = *(longlong **)(&stack0x00000050 + lVar17);
            plStack_a370 = plStack_a438;
            plStack_a360 = *(longlong **)(&stack0x00000038 + lVar17);
            plStack_a358 = plStack_a420;
            uStack_a350 = uStack_a3e8;
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b602;
            plStack_a378 = plVar26;
            plStack_a368 = (longlong *)FUN_1417b75a0();
            uStack_a338 = CONCAT44(uStack_a338._4_4_,iVar14);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b61a;
            FUN_14001c4b0(&uStack_a348,&puStack_a408);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b62a;
            FUN_1418fb3b0(&plStack_a378,auStack_50e8);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b636;
            cVar6 = FUN_14189be90(auStack_50e8);
            if (cVar6 != '\0') {
              plVar21 = (longlong *)(longlong)(int)plVar36;
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b64c;
              uVar18 = func_0x0001400eca00(auStack_3e28,plVar21);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b65b;
              FUN_141899a90(auStack_50e8,uVar18);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b66a;
              applStack_a430[0] = (longlong **)func_0x0001400eca00(auStack_3e28,plVar21);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b67b;
              FUN_14001a0c0(&puStack_a408,applStack_a430);
            }
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b685;
            FUN_1405ea300(&plStack_a378);
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b69a;
        uVar18 = func_0x0001400eca00(auStack_3e28,0);
        *(undefined8 *)(&stack0xfffffffffffffff8 + lVar17) = uVar18;
        uVar18 = *(undefined8 *)(&stack0x00000038 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b6b5;
        FUN_1418f45f0(plVar36,uVar18,lVar27,plVar26);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b6c2;
        FUN_14189d0d0(auStack_50e8);
        plVar28 = *(longlong **)(&stack0x00000040 + lVar17);
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b2bf;
        func_0x0001405e90f0(&plStack_a378,aplStack_5408,&puStack_a408,auStack_a298);
        plStack_a378 = plStack_a438;
        plVar28 = *(longlong **)(&stack0x00000040 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b2e7;
        plStack_a368 = plVar26;
        plStack_a360 = plVar28;
        plStack_a358 = plVar21;
        FUN_1418fe490(auStack_3e28,param_1,&plStack_a378);
LAB_14194b6d6:
        uVar18 = *(undefined8 *)(&stack0x00000038 + lVar17);
        plVar31 = plStack_a438;
      }
      uVar35 = (ulonglong)plVar21 & 0xffffffffffffff00;
      auStack_a3b8[0] = (uint)uVar35;
      uStack_a314 = (uint)plVar31 & 0xffffff00;
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b6f1;
      uVar24 = func_0x000141713f00(plVar26);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b6f9;
      cVar6 = FUN_1416e7940(uVar24);
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b705;
        cVar6 = FUN_1416e7940(plVar28);
        uVar35 = (ulonglong)(cVar6 == '\0');
        auStack_a3b8[0] = (uint)(cVar6 == '\0');
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b721;
      FUN_1405e13a0(auStack_a168);
      applStack_a430[0] = (longlong **)0x0;
      plVar21 = plStack_a420;
      if ((char)uVar35 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b739;
        FUN_1405e1320(&plStack_a378);
        plVar21 = plStack_a420;
        plStack_a368 = plStack_a438;
        plStack_a360 = plStack_a3e0;
        plStack_a358 = plStack_a420;
        uStack_a350 = uStack_a3e8;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b76f;
        plStack_a378 = plVar26;
        plStack_a370 = plVar28;
        uStack_a348 = uVar18;
        FUN_14001c4b0(&plStack_a340,&puStack_a408);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b77f;
        FUN_1418f9420(&plStack_a378,auStack_a168);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b78b;
        uVar18 = func_0x00014189d480(auStack_a168);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b793;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7a3;
          uStack_a278 = func_0x00014189d480(auStack_a168);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7b6;
        uVar18 = func_0x00014189d490(auStack_a168);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7be;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7ce;
          uStack_a2e8 = func_0x00014189d490(auStack_a168);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7e2;
        FUN_14001c4b0(&puStack_a408,&plStack_a340);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7ee;
        cVar6 = func_0x0001400b1ed0(uStack_9e50);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b7f7;
          uVar18 = func_0x0001400160b0();
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b806;
          applStack_a430[0] = (longlong **)FUN_1416e7350(uVar18,uStack_9e50);
        }
        uStack_a314 = 0;
        if (bStack_9e4f != 0) {
          uStack_a314 = (uint)bStack_9e4f;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b829;
        FUN_1405ea480(&plStack_a378);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b838;
      FUN_140010af0(apuStack_a3b0);
      uVar37 = 0;
      do {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b84e;
        uVar18 = func_0x00014189d7e0(aplStack_5408,uVar37);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b859;
        cVar6 = FUN_14189df70(uVar18);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b865;
          uVar24 = func_0x00014189d1e0(uVar18);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b86d;
          cVar6 = FUN_1416e7940(uVar24);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b879;
            plStack_a3d8 = (longlong *)func_0x00014189d1e0(uVar18);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b88a;
            FUN_14001a0c0(apuStack_a3b0,&plStack_a3d8);
          }
          uVar34 = 0;
          do {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b89a;
            uVar24 = func_0x00014189d1f0(uVar18,uVar34);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b8a2;
            cVar6 = FUN_1416e7940(uVar24);
            if (cVar6 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b8b0;
              apuStack_a3f8[0] = (undefined8 *)func_0x00014189d1f0(uVar18,uVar34);
              *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194b8c1;
              FUN_14001a0c0(apuStack_a3b0,apuStack_a3f8);
            }
            uVar34 = uVar34 + 1;
          } while (uVar34 < 2);
        }
        uVar37 = uVar37 + 1;
      } while (uVar37 < 10);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b8e8;
      FUN_14192a140(lStack_a410,0,(&stack0x00000048)[lVar17],apuStack_a3b0);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b8f2;
      FUN_1400152f0(apuStack_a3b0);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b8fe;
      FUN_14001c770(auStack_a250);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b90b;
      FUN_14001c770(auStack_a260);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b91a;
      func_0x000140010ab0(&puStack_a408,&stack0x00000030 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b927;
      func_0x000140010aa0(&puStack_a408,&plStack_a3d8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b935;
      cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      while (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b94a;
        puVar19 = (undefined8 *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
        uVar18 = *puVar19;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b955;
        cVar6 = FUN_14189be90(uVar18);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b965;
          alStack_a390[0] = FUN_14189de40(uVar18);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b971;
          cVar6 = FUN_1416e7940(alStack_a390[0]);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b981;
            cVar6 = func_0x00014189bf30(uVar18);
            if (cVar6 == '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba02;
              func_0x000140010ab0(auStack_a260,auStack_a2e0);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba12;
              func_0x000140010aa0(auStack_a260,apuStack_a3f8);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba22;
              cVar6 = func_0x0001400109c0(auStack_a2e0,apuStack_a3f8);
              while (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba3c;
                plVar26 = (longlong *)func_0x00014000b8f0(auStack_a2e0);
                if (*plVar26 == alStack_a390[0]) goto LAB_14194ba75;
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba51;
                func_0x000140014480(auStack_a2e0);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba61;
                cVar6 = func_0x0001400109c0(auStack_a2e0,apuStack_a3f8);
              }
              puVar33 = auStack_a260;
            }
            else {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b995;
              func_0x000140010ab0(auStack_a250,&lStack_a410);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b9a5;
              func_0x000140010aa0(auStack_a250,apuStack_a3b0);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b9b2;
              cVar6 = func_0x0001400109c0(&lStack_a410,apuStack_a3b0);
              while (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b9bf;
                plVar26 = (longlong *)func_0x00014000b8f0(&lStack_a410);
                if (*plVar26 == alStack_a390[0]) goto LAB_14194ba75;
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b9d5;
                func_0x000140014480(&lStack_a410);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194b9e2;
                cVar6 = func_0x0001400109c0(&lStack_a410,apuStack_a3b0);
              }
              puVar33 = auStack_a250;
            }
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194ba75;
            FUN_14001a0c0(puVar33,alStack_a390);
          }
        }
LAB_14194ba75:
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba7f;
        func_0x000140014480(&stack0x00000030 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ba8d;
        cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      }
      plVar26 = (longlong *)0x0;
      if ((&stack0x0000002a)[lVar17] != '\0') {
        pcVar1 = acStackX_10 + lVar17;
        pcVar1[0] = '\0';
        pcVar1[1] = '\0';
        pcVar1[2] = '\0';
        pcVar1[3] = '\0';
        *(undefined1 *)((longlong)&lStackX_8 + lVar17) = 0;
        *(undefined8 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
        *(undefined4 *)(&stack0xfffffffffffffff8 + lVar17) = 0;
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194baca;
        FUN_141759ca0(lStack_a310,0x5b,0,1);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bada;
      func_0x000140010ab0(auStack_a250,alStack_a390);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194baea;
      func_0x000140010aa0(auStack_a250,apuStack_a3f8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194baf7;
      cVar6 = func_0x0001400109c0(alStack_a390,apuStack_a3f8);
      while (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb09;
        puVar19 = (undefined8 *)func_0x00014000b8f0(alStack_a390);
        uVar18 = *puVar19;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb1d;
        func_0x000140010ab0(auStack_a260,&stack0x00000030 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb2d;
        func_0x000140010aa0(auStack_a260,&plStack_a3d8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb3b;
        cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
        while (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb4a;
          puVar19 = (undefined8 *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
          uVar24 = *puVar19;
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb55;
          cVar6 = func_0x00014170fa30(uVar24);
          if (cVar6 == '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb5e;
            lVar27 = FUN_140685840();
            *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 0;
            *(undefined8 *)(&stack0xfffffffffffffff8 + lVar17) = 0;
            uVar15 = *(undefined4 *)(lVar27 + 0x40c);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194bb7d;
            FUN_141773630(uVar18,uVar24,uVar15,0);
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb87;
          func_0x000140014480(&stack0x00000030 + lVar17);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bb95;
          cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bba2;
        func_0x000140014480(alStack_a390);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbaf;
        cVar6 = func_0x0001400109c0(alStack_a390,apuStack_a3f8);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbc3;
      FUN_1405dfa10(auStack_a308);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbd2;
      func_0x000140010ab0(&puStack_a408,&stack0x00000030 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbdf;
      func_0x000140010aa0(&puStack_a408,&plStack_a3d8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbed;
      cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      while (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bbfb;
        puVar19 = (undefined8 *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
        uVar18 = *puVar19;
        plVar28 = plVar26;
        do {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc0b;
          puVar19 = (undefined8 *)func_0x00014189d7e0(uVar18,plVar28);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc16;
          cVar6 = FUN_14189df70(puVar19);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc22;
            uVar15 = func_0x00014189e650(uVar18);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc2c;
            func_0x00014189e790(puVar19,uVar15);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194bc40;
            apuStack_a3f8[0] = puVar19;
            FUN_14001a0c0(auStack_a308,apuStack_a3f8);
          }
          uVar37 = (int)plVar28 + 1;
          plVar28 = (longlong *)(ulonglong)uVar37;
        } while (uVar37 < 10);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc51;
        func_0x000140014480(&stack0x00000030 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc5f;
        cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      }
      if ((&stack0x00000028)[lVar17] != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc76;
        cVar6 = FUN_1416e7940(plStack_a438);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc86;
          uVar18 = FUN_1417121d0(plStack_a438);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc8e;
          cVar6 = FUN_1416e7940(uVar18);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bc9e;
            uVar18 = FUN_1417121d0(plStack_a438);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bca6;
            uVar18 = func_0x00014170f9f0(uVar18);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bcae;
            cVar6 = FUN_1416e7940(uVar18);
            if (cVar6 != '\0') {
              uVar18 = *(undefined8 *)(&stack0x00000050 + lVar17);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bcc3;
              uVar24 = FUN_1417121d0(uVar18);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bccb;
              cVar6 = FUN_1416e7940(uVar24);
              if (cVar6 != '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bcdb;
                uVar24 = FUN_1417121d0(plStack_a438);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bce3;
                uVar24 = func_0x00014170f9f0(uVar24);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bceb;
                cVar6 = func_0x000141711650(uVar24);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bcf6;
                uVar18 = FUN_1417121d0(uVar18);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bcfe;
                cVar7 = func_0x000141711650(uVar18);
                if (cVar7 == cVar6) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd12;
                  func_0x00014001af60(&plStack_a2c8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd1c;
                  func_0x00014001af60(alStack_a390);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd2e;
                  func_0x000140010ab0(auStack_a308,&stack0x00000030 + lVar17);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd3e;
                  func_0x000140010aa0(auStack_a308,&plStack_a3d8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd4c;
                  cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
                  if (cVar6 != '\0') {
LAB_14194bd54:
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd5e;
                    plVar28 = (longlong *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
                    lVar27 = *plVar28;
                    if (lVar27 != 0) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd72;
                      cVar6 = FUN_14189df70(lVar27);
                      if (cVar6 != '\0') {
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd82;
                        uVar18 = func_0x00014189d1e0(lVar27);
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd8d;
                        cVar6 = FUN_1416e7940(uVar18);
                        if (cVar6 != '\0') {
                          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bd9d;
                          uVar24 = func_0x000141712a60(uVar18);
                          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bda8;
                          cVar6 = FUN_1416e7940(uVar24);
                          if (cVar6 != '\0') {
                            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bdb8;
                            iVar14 = func_0x000141898ee0(lVar27);
                            if (iVar14 == 1) {
                              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bdc9;
                              uVar18 = func_0x000141712a70(uVar18);
                              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bdd4;
                              cVar6 = FUN_1416e7940(uVar18);
                              if (cVar6 != '\0') {
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bde4;
                                iVar14 = FUN_141898bf0(lVar27);
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bdef;
                                iVar16 = func_0x00014189d220(lVar27);
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bdfb;
                                puVar19 = (undefined8 *)func_0x00014000b8f0(alStack_a390);
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be07;
                                puVar20 = (undefined8 *)func_0x0001400afe60(alStack_a390);
                                for (; puVar19 != puVar20; puVar19 = puVar19 + 2) {
                                  uVar24 = *puVar19;
                                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be18;
                                  cVar6 = func_0x000141710250(uVar24);
                                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be23;
                                  cVar7 = func_0x000141710250(uVar18);
                                  if (cVar6 == cVar7) goto LAB_14194c1eb;
                                }
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be46;
                                func_0x0001405e1560(apuStack_a3f8,uVar18,iVar14,iVar16);
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be53;
                                func_0x0001405f5af0(alStack_a390,apuStack_a3f8);
                              }
                            }
                            else {
                              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be60;
                              iVar14 = func_0x000141898ee0(lVar27);
                              if (iVar14 == 2) {
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be71;
                                uVar18 = func_0x000141712a60(plVar21);
                                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be79;
                                cVar6 = FUN_1416e7940(uVar18);
                                if (cVar6 != '\0') {
                                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be89;
                                  uVar18 = func_0x000141712a60(plVar21);
                                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be91;
                                  cVar6 = func_0x000141711650(uVar18);
                                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194be9c;
                                  cVar7 = func_0x000141711650(uVar24);
                                  if (cVar7 != cVar6) {
                                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194beac;
                                    iVar14 = FUN_141898bf0(lVar27);
                                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194beb7;
                                    iVar16 = func_0x00014189d220(lVar27);
                                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bec6;
                                    puVar19 = (undefined8 *)func_0x00014000b8f0(&plStack_a2c8);
                                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bed5;
                                    puVar20 = (undefined8 *)func_0x0001400afe60(&plStack_a2c8);
                                    for (; puVar19 != puVar20; puVar19 = puVar19 + 2) {
                                      uVar18 = *puVar19;
                                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bee8;
                                      cVar6 = func_0x000141711650(uVar18);
                                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bef3;
                                      cVar7 = func_0x000141711650(uVar24);
                                      if (cVar6 == cVar7) goto LAB_14194c1eb;
                                    }
                                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf16;
                                    func_0x0001405e1560(apuStack_a3b0,uVar24,iVar14,iVar16);
                                    *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194bf26
                                    ;
                                    func_0x0001405f5af0(&plStack_a2c8,apuStack_a3b0);
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                    goto LAB_14194bf26;
                  }
LAB_14194bf4a:
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf53;
                  pauVar29 = (undefined1 (*) [16])func_0x00014000b8f0(alStack_a390);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf5f;
                  pauVar30 = (undefined1 (*) [16])func_0x0001400afe60(alStack_a390);
                  for (; pauVar29 != pauVar30; pauVar29 = pauVar29 + 1) {
                    auVar2 = *pauVar29;
                    (&stack0xfffffffffffffff8)[lVar17] = 0;
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf9a;
                    FUN_1417b0170(auVar2._0_8_,-auVar2._8_4_,0,0);
                    *(undefined1 *)((longlong)&lStackX_8 + lVar17) = 0;
                    *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 1;
                    (&stack0xfffffffffffffff8)[lVar17] = 0;
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bfc2;
                    FUN_1417b01f0(auVar2._0_8_,-auVar2._12_4_);
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bfd7;
                  plVar21 = (longlong *)func_0x00014000b8f0(&plStack_a2c8);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bfe6;
                  plVar28 = (longlong *)func_0x0001400afe60(&plStack_a2c8);
                  for (; plVar21 != plVar28; plVar21 = plVar21 + 2) {
                    plStack_a3d8 = (longlong *)*plVar21;
                    uStack_a3d0 = plVar21[1];
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c001;
                    uVar18 = func_0x000141713cf0(plStack_a3d8);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c00c;
                    cVar6 = FUN_1416e7940(uVar18);
                    if (cVar6 != '\0') {
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c018;
                      uVar18 = func_0x000141712a70(uVar18);
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c023;
                      cVar6 = FUN_1416e7940(uVar18);
                      if (cVar6 != '\0') {
                        (&stack0xfffffffffffffff8)[lVar17] = 0;
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c03f;
                        FUN_1417b0170(uVar18,-(int)uStack_a3d0,0,0);
                        iVar14 = -uStack_a3d0._4_4_;
                        *(undefined1 *)((longlong)&lStackX_8 + lVar17) = 0;
                        *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 1;
                        (&stack0xfffffffffffffff8)[lVar17] = 0;
                        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c061;
                        FUN_1417b01f0(uVar18,iVar14);
                      }
                    }
                  }
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c073;
                  FUN_1405f5b10(alStack_a390);
                  *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c080;
                  FUN_1405f5b10(&plStack_a2c8);
                }
              }
            }
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c08c;
      func_0x00014001af60(auStack_a218);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c099;
      func_0x00014001af60(auStack_a230);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0ab;
      func_0x000140010ab0(auStack_a308,&stack0x00000030 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0bb;
      func_0x000140010aa0(auStack_a308,&plStack_a3d8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0c9;
      cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      if (cVar6 != '\0') {
LAB_14194c0d1:
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0db;
        plVar21 = (longlong *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
        lVar27 = *plVar21;
        if (lVar27 != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0ef;
          cVar6 = FUN_14189df70(lVar27);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c0ff;
            uVar18 = func_0x00014189d1e0(lVar27);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c10a;
            cVar6 = FUN_1416e7940(uVar18);
            if (cVar6 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c11a;
              uVar24 = func_0x000141712a60(uVar18);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c125;
              cVar6 = FUN_1416e7940(uVar24);
              if (cVar6 != '\0') {
                if ((&stack0x00000028)[lVar17] == '\0') {
LAB_14194c156:
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c15e;
                  cVar6 = func_0x000141713ee0(uVar24);
                  if (cVar6 == '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c200;
                    uVar18 = func_0x000141712a70(uVar18);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c20b;
                    cVar6 = FUN_1416e7940(uVar18);
                    if (cVar6 != '\0') {
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c217;
                      iVar14 = FUN_141898bf0(lVar27);
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c222;
                      iVar16 = func_0x00014189d220(lVar27);
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c231;
                      puVar19 = (undefined8 *)func_0x00014000b8f0(auStack_a230);
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c240;
                      puVar20 = (undefined8 *)func_0x0001400afe60(auStack_a230);
                      for (; puVar19 != puVar20; puVar19 = puVar19 + 2) {
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c250;
                        cVar6 = func_0x000141710250(uVar18);
                        uVar24 = *puVar19;
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c25b;
                        cVar7 = func_0x000141710250(uVar24);
                        if (cVar7 == cVar6) goto LAB_14194c423;
                      }
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c27e;
                      func_0x0001405e1560(apuStack_a3b0,uVar18,iVar14,iVar16);
                      *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c28e;
                      func_0x0001405f5af0(auStack_a230,apuStack_a3b0);
                    }
                  }
                  else {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c16e;
                    iVar14 = FUN_141898bf0(lVar27);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c179;
                    iVar16 = func_0x00014189d220(lVar27);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c188;
                    puVar19 = (undefined8 *)func_0x00014000b8f0(auStack_a218);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c197;
                    puVar20 = (undefined8 *)func_0x0001400afe60(auStack_a218);
                    for (; puVar19 != puVar20; puVar19 = puVar19 + 2) {
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c1a8;
                      cVar6 = func_0x000141711650(uVar24);
                      uVar18 = *puVar19;
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c1b3;
                      cVar7 = func_0x000141711650(uVar18);
                      if (cVar7 == cVar6) goto LAB_14194c423;
                    }
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c1d6;
                    func_0x0001405e1560(apuStack_a3f8,uVar24,iVar14,iVar16);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c1e6;
                    func_0x0001405f5af0(auStack_a218,apuStack_a3f8);
                  }
                }
                else {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c13c;
                  iVar14 = func_0x000141898ee0(lVar27);
                  if (iVar14 != 1) {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c14d;
                    iVar14 = func_0x000141898ee0(lVar27);
                    if (iVar14 != 2) goto LAB_14194c156;
                  }
                }
              }
            }
          }
        }
        goto LAB_14194c28e;
      }
LAB_14194c2ae:
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2ba;
      plVar21 = (longlong *)func_0x00014000b8f0(auStack_a218);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2c9;
      plVar28 = (longlong *)func_0x0001400afe60(auStack_a218);
      for (; plVar21 != plVar28; plVar21 = plVar21 + 2) {
        plVar31 = (longlong *)*plVar21;
        uStack_a3d0 = plVar21[1];
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2e5;
        plStack_a3d8 = plVar31;
        uVar18 = func_0x000141713cf0(plVar31);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2f0;
        cVar6 = FUN_1416e7940(uVar18);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2fc;
          uVar18 = func_0x000141712a70(uVar18);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c304;
          cVar6 = FUN_1416e7940(uVar18);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c315;
            func_0x0001416fce90(plVar31,-(int)uStack_a3d0);
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c322;
            func_0x0001416fcdf0(plVar31,-uStack_a3d0._4_4_);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c337;
      pauVar29 = (undefined1 (*) [16])func_0x00014000b8f0(auStack_a230);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c346;
      pauVar30 = (undefined1 (*) [16])func_0x0001400afe60(auStack_a230);
      for (; pauVar29 != pauVar30; pauVar29 = pauVar29 + 1) {
        auVar2 = *pauVar29;
        (&stack0xfffffffffffffff8)[lVar17] = 0;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c37a;
        FUN_1417b0170(auVar2._0_8_,-auVar2._8_4_,0,0);
        *(undefined1 *)((longlong)&lStackX_8 + lVar17) = 0;
        *(undefined1 *)((longlong)auStackX_18 + lVar17 + -0x18) = 1;
        (&stack0xfffffffffffffff8)[lVar17] = 0;
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3a2;
        FUN_1417b01f0(auVar2._0_8_,-auVar2._12_4_);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3b7;
      puVar19 = (undefined8 *)func_0x0001416e62c0(_DAT_142e98bc8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3c6;
      apuStack_a3f8[0] = puVar19;
      func_0x000141d5ead0(puVar19);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3d3;
      uVar18 = func_0x000141d60370(puVar19,0);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3e0;
      func_0x000141d5e160(uVar18,0);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3ec;
      func_0x000141d5e1e0(uVar18,uStack_a3e8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c3f8;
      cVar6 = FUN_1416e7940(plStack_a438);
      plVar21 = plStack_a3e0;
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c43c;
        cVar6 = FUN_1416e7940(plStack_a3e0);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c44e;
          func_0x000141d5e7a0(uVar18,plVar21,0);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c45a;
          iVar14 = FUN_14189c5e0(aplStack_5408);
          *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c468;
          func_0x0001416fce40(plVar21,-iVar14);
          goto LAB_14194c468;
        }
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c407;
        FUN_141d5e1f0(uVar18,plStack_a438);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c413;
        iVar14 = FUN_14189c5e0(aplStack_5408);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c421;
        func_0x000141710f60(plStack_a438,-iVar14);
LAB_14194c468:
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c472;
        func_0x000141d5e270(uVar18,iVar14);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c483;
      func_0x000140010ab0(auStack_a308,&stack0x00000030 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c493;
      func_0x000140010aa0(auStack_a308,&plStack_a3d8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c4a1;
      cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
      plVar28 = plStack_a420;
      plVar21 = plVar26;
      while (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c4ba;
        plVar31 = (longlong *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
        lVar27 = *plVar31;
        if (lVar27 != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c4ce;
          cVar6 = FUN_14189df70(lVar27);
          if (cVar6 != '\0') {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c4de;
            iVar14 = func_0x000141898ee0(lVar27);
            if (iVar14 == 1) {
              cVar6 = '\0';
LAB_14194c55d:
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c568;
              plVar31 = (longlong *)FUN_141d5e280(uVar18,cVar6);
              if (cVar6 == '\0') {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c57b;
                uVar24 = func_0x00014189d1e0(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c583;
                sVar12 = func_0x000141711640(uVar24);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c58e;
                sVar13 = func_0x000141711640(plVar28);
                uVar24 = 2;
                if (sVar12 != sVar13) {
                  uVar24 = 1;
                }
              }
              else {
                uVar24 = 3;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c59f;
              func_0x000141d5e350(plVar31,uVar24);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5a7;
              uVar24 = func_0x00014189d1e0(lVar27);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5b2;
              func_0x000141d5e360(plVar31,uVar24);
              plVar36 = plVar26;
              if (plVar21 == (longlong *)0x0) {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5bf;
                uVar24 = func_0x00014189d1e0(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5c7;
                cVar6 = FUN_1417b8470(uVar24);
                if (cVar6 != '\0') {
                  plVar21 = plVar31;
                }
              }
              do {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5da;
                uVar24 = func_0x00014189d1f0(lVar27,plVar36);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5e2;
                cVar6 = FUN_1416e7940(uVar24);
                if (cVar6 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c5f0;
                  uVar24 = func_0x00014189d1f0(lVar27,plVar36);
                  *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c5fd;
                  func_0x000141d5e3a0(plVar31,plVar36,uVar24);
                }
                uVar37 = (int)plVar36 + 1;
                plVar36 = (longlong *)(ulonglong)uVar37;
              } while (uVar37 < 2);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c60c;
              uVar15 = func_0x00014189d220(lVar27);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c616;
              func_0x000141d5e3f0(plVar31,uVar15);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c61e;
              uVar24 = func_0x00014189d210(lVar27);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c626;
              uVar11 = func_0x00014170e360(uVar24);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c631;
              FUN_141d5e400(plVar31,uVar11);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c639;
              uVar24 = func_0x00014189d230(lVar27);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c644;
              func_0x000141d5e450(plVar31,uVar24);
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c64c;
              uVar24 = func_0x00014189d240(lVar27);
              *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c657;
              func_0x000141d5e460(plVar31,uVar24);
            }
            else {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c4ef;
              iVar14 = func_0x000141898ee0(lVar27);
              if (iVar14 == 2) {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c500;
                uVar24 = func_0x00014189d1e0(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c50b;
                uVar25 = func_0x000141712a60(uVar24);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c513;
                cVar6 = FUN_1416e7940(uVar25);
                if (cVar6 != '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c523;
                  uVar25 = func_0x000141712a60(plVar28);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c52b;
                  cVar6 = FUN_1416e7940(uVar25);
                  if (cVar6 != '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c53b;
                    uVar25 = func_0x000141712a60(plVar28);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c543;
                    cVar6 = func_0x000141711650(uVar25);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c54e;
                    uVar24 = func_0x000141712a60(uVar24);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c556;
                    cVar7 = func_0x000141711650(uVar24);
                    cVar6 = (cVar7 != cVar6) + '\x01';
                    goto LAB_14194c55d;
                  }
                }
              }
            }
          }
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c661;
        func_0x000140014480(&stack0x00000030 + lVar17);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c66f;
        cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
        puVar19 = apuStack_a3f8[0];
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c683;
      FUN_141d5e470(uVar18);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c68d;
      uVar24 = func_0x000141d60370(puVar19,1);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c69a;
      func_0x000141d5e160(uVar24,1);
      uVar18 = *(undefined8 *)(&stack0x00000050 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c6aa;
      FUN_141d5e1f0(uVar24,uVar18);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c6b9;
      func_0x000141d5e1e0(uVar24,uStack_a2e8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c6c5;
      cVar6 = FUN_14189be90(auStack_a168);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c6d5;
        iVar14 = FUN_14189c5e0(auStack_a168);
        if ((&stack0x0000002b)[lVar17] == '\0') {
          *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c6f6;
          func_0x000141710f60(uVar18,-iVar14);
        }
        else {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c6ec;
          func_0x0001416fce40(*(undefined8 *)(&stack0x00000040 + lVar17));
        }
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c700;
        func_0x000141d5e270(uVar24,iVar14);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c711;
      func_0x000140010ab0(auStack_a308,&stack0x00000030 + lVar17);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c724;
      func_0x000140010aa0(auStack_a308,&uStack_a2e8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c735;
      cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&uStack_a2e8);
      uVar25 = uStack_a278;
      if (cVar6 != '\0') {
        do {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c74e;
          plVar28 = (longlong *)func_0x00014000b8f0(&stack0x00000030 + lVar17);
          lVar27 = *plVar28;
          if (lVar27 != 0) {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c762;
            cVar6 = FUN_14189df70(lVar27);
            if (cVar6 != '\0') {
              *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c772;
              iVar14 = func_0x000141898ee0(lVar27);
              if (iVar14 == 3) {
                cVar6 = '\0';
LAB_14194c804:
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c80f;
                plVar28 = (longlong *)FUN_141d5e280(uVar24,cVar6);
                if (cVar6 == '\0') {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c822;
                  cVar6 = FUN_1416e7940(uVar25);
                  if (cVar6 != '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c82e;
                    uVar18 = func_0x00014189d1e0(lVar27);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c836;
                    sVar12 = func_0x000141711640(uVar18);
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c841;
                    sVar13 = func_0x000141711640(uVar25);
                    uVar18 = 2;
                    if (sVar12 == sVar13) goto LAB_14194c84a;
                  }
                  uVar18 = 1;
                }
                else {
                  uVar18 = 3;
                }
LAB_14194c84a:
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c852;
                func_0x000141d5e350(plVar28,uVar18);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c85a;
                uVar18 = func_0x00014189d1e0(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c865;
                func_0x000141d5e360(plVar28,uVar18);
                plVar31 = plVar26;
                if (plVar21 == (longlong *)0x0) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c872;
                  uVar18 = func_0x00014189d1e0(lVar27);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c87a;
                  cVar6 = FUN_1417b8470(uVar18);
                  if (cVar6 != '\0') {
                    plVar21 = plVar28;
                  }
                }
                do {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c88d;
                  uVar18 = func_0x00014189d1f0(lVar27,plVar31);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c895;
                  cVar6 = FUN_1416e7940(uVar18);
                  if (cVar6 != '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8a3;
                    uVar18 = func_0x00014189d1f0(lVar27,plVar31);
                    *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c8b0;
                    func_0x000141d5e3a0(plVar28,plVar31,uVar18);
                  }
                  uVar37 = (int)plVar31 + 1;
                  plVar31 = (longlong *)(ulonglong)uVar37;
                } while (uVar37 < 2);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8bf;
                uVar15 = func_0x00014189d220(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8c9;
                func_0x000141d5e3f0(plVar28,uVar15);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8d1;
                uVar18 = func_0x00014189d210(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8d9;
                uVar11 = func_0x00014170e360(uVar18);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8e4;
                FUN_141d5e400(plVar28,uVar11);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8ec;
                uVar18 = func_0x00014189d230(lVar27);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8f7;
                func_0x000141d5e450(plVar28,uVar18);
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c8ff;
                uVar18 = func_0x00014189d240(lVar27);
                *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c90a;
                func_0x000141d5e460(plVar28,uVar18);
              }
              else {
                *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c786;
                iVar14 = func_0x000141898ee0(lVar27);
                if (iVar14 == 4) {
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c797;
                  uVar18 = func_0x00014189d1e0(lVar27);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7a2;
                  uVar32 = func_0x000141712a60(uVar18);
                  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7aa;
                  cVar6 = FUN_1416e7940(uVar32);
                  if (cVar6 != '\0') {
                    *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7ba;
                    cVar6 = FUN_1416e7940(uVar25);
                    if (cVar6 != '\0') {
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7ca;
                      uVar32 = func_0x000141712a60(uVar25);
                      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7d2;
                      cVar6 = FUN_1416e7940(uVar32);
                      if (cVar6 != '\0') {
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7e2;
                        uVar32 = func_0x000141712a60(uVar25);
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7ea;
                        cVar6 = func_0x000141711650(uVar32);
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7f5;
                        uVar18 = func_0x000141712a60(uVar18);
                        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c7fd;
                        cVar7 = func_0x000141711650(uVar18);
                        cVar6 = (cVar7 != cVar6) + '\x01';
                        goto LAB_14194c804;
                      }
                    }
                  }
                }
              }
            }
          }
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c914;
          func_0x000140014480(&stack0x00000030 + lVar17);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c925;
          cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&uStack_a2e8);
        } while (cVar6 != '\0');
        uVar18 = *(undefined8 *)(&stack0x00000050 + lVar17);
        puVar19 = apuStack_a3f8[0];
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c942;
      cVar6 = FUN_1416e7940(uStack_a278);
      if (cVar6 != '\0') {
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c94e;
        FUN_141d5e470(uVar24);
      }
      pplVar5 = applStack_a430[0];
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c95a;
      cVar6 = FUN_1416e7940(applStack_a430[0]);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c966;
        uVar24 = func_0x000141d60420(puVar19);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c970;
        uVar24 = func_0x000141d5f770(uVar24,1);
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c97b;
        func_0x000141d5e4f0(uVar24,pplVar5);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c987;
      cVar6 = FUN_1416e7940(plStack_a438);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c993;
        uVar24 = FUN_1417121d0(plStack_a438);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c99b;
        cVar6 = FUN_1416e7940(uVar24);
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9a7;
          lVar27 = FUN_1417121d0(plStack_a438);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9af;
          lVar22 = FUN_1417b75a0();
          if (lVar22 != lVar27) {
            *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194c9be;
            func_0x00014170c920(uVar18,1);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9c6;
      cVar6 = FUN_1416e7940(plStack_a438);
      plVar21 = plStack_a3e0;
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9db;
        cVar6 = FUN_1416e7940(plStack_a3e0);
        plStack_a438 = plVar26;
        if (cVar6 != '\0') {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9e7;
          lVar27 = FUN_14170ff80(plVar21);
          if (lVar27 != 0) {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c9f4;
            plStack_a438 = (longlong *)FUN_14170ff80(plVar21);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca08;
      uVar24 = FUN_1417a5940(plStack_a438,uVar18,(&stack0x00000049)[lVar17]);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca13;
      cVar6 = FUN_1416e7940(uVar24);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca1f;
        uVar11 = func_0x00014170c470(uVar24);
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194ca2a;
        FUN_141d5e500(puVar19,uVar11);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca2f;
      uVar24 = func_0x0001400160b0();
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca37;
      uVar24 = func_0x0001416e7750(uVar24);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca3f;
      uVar24 = func_0x000141710390(uVar24);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca4a;
      func_0x000141d5e550(puVar19,uVar24);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca57;
      func_0x000141d5e570(puVar19,0x1e);
      uVar24 = 2;
      if ((&stack0x0000002b)[lVar17] == '\0') {
        uVar24 = 1;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca70;
      func_0x000141d5e580(puVar19,uVar24);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca7d;
      func_0x000141d5e590(puVar19,(&stack0x00000029)[lVar17]);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca85;
      FUN_141d5e5a0(puVar19);
      cVar6 = (&stack0x0000004a)[lVar17];
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ca95;
      func_0x000141d5e770(puVar19,cVar6);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194caa3;
      func_0x000141d5e780(puVar19,uStack_a318);
      if (cVar6 != '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194caac;
        uVar24 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cab4;
        uVar24 = func_0x0001416e7740(uVar24);
        *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194cabe;
        func_0x0001416ec2a0(uVar24,1);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cad1;
      uVar24 = FUN_1405f5c10(aplStack_a2d8,auStack_a308);
      acStackX_10[lVar17] = (&stack0x00000028)[lVar17];
      *(char *)((longlong)&lStackX_8 + lVar17) = (char)uStack_a314;
      *(longlong ***)((longlong)auStackX_18 + lVar17 + -0x18) = pplVar5;
      (&stack0xfffffffffffffff8)[lVar17] = (char)auStack_a3b8[0];
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb05;
      cVar6 = FUN_1418f7a10(uVar18,*(undefined8 *)(&stack0x00000040 + lVar17),
                            *(undefined8 *)(&stack0x00000038 + lVar17),uVar24);
      if (cVar6 == '\0') {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbca;
        FUN_1413a9e40(0);
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb19;
        uVar18 = func_0x0001416e62c0(_DAT_142e98bc8);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb26;
        func_0x000141d5e790(uVar18,1);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb2b;
        uVar24 = func_0x0001400160b0();
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb33;
        uVar24 = func_0x0001416e6170(uVar24);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb3b;
        uVar24 = func_0x00014170bde0(uVar24);
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb43;
        FUN_141e88a60();
        *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb4b;
        iVar14 = FUN_141d5f7c0(puVar19);
        if (iVar14 == 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb9e;
          func_0x0001416f0dd0(uVar24,10);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cba5;
          FUN_1405f8ff0(0);
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbaa;
          lVar27 = FUN_1405f9010();
          if (lVar27 != 0) {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbb7;
            uVar18 = func_0x0001405e8f30(lVar27);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbc1;
            FUN_141e0d5d0(uVar18,1);
          }
        }
        else {
          *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb57;
          iVar14 = FUN_1413a9e40(1);
          if (iVar14 == 2) {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb75;
            func_0x0001416f0dd0(uVar24,0xb);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb7c;
            FUN_1405f8ff0(0);
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb81;
            uVar18 = FUN_14000f740();
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb8f;
            FUN_141d14e50(uVar18,0,0xffffffff);
          }
          else {
            *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cb66;
            func_0x000141d5e790(uVar18,0);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbd7;
      FUN_1405f5b10(auStack_a230);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbe4;
      FUN_1405f5b10(auStack_a218);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbf1;
      FUN_1405df960(auStack_a308);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cbfe;
      FUN_14009f250(auStack_a260);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc0b;
      FUN_14009f250(auStack_a250);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc18;
      FUN_1405ea3b0(auStack_a168);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc25;
      FUN_1400ea580(auStack_3e28);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc32;
      FUN_14189d0d0(aplStack_4aa8);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc3f;
      FUN_14189d0d0(aplStack_4788);
      *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc4c;
      FUN_14189d0d0(aplStack_4468);
      *(undefined1 **)((longlong)&uStack_30 + lVar17) = &LAB_14194cc59;
      FUN_14189d0d0(aplStack_4148);
    }
  }
LAB_14194cc5b:
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc67;
  FUN_1400b4510(auStack_a240);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc74;
  FUN_14009f250(&puStack_a270);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc81;
  FUN_1405ea140(auStack_a298);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc8e;
  FUN_14189d0d0(aplStack_5408);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194cc98;
  FUN_1400e5570(&puStack_a408);
LAB_14194cc9f:
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194ccae;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar17));
  return;
LAB_14194c1eb:
  *(int *)(puVar19 + 1) = *(int *)(puVar19 + 1) + iVar14;
  *(int *)((longlong)puVar19 + 0xc) = *(int *)((longlong)puVar19 + 0xc) + iVar16;
LAB_14194bf26:
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf30;
  func_0x000140014480(&stack0x00000030 + lVar17);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194bf3e;
  cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
  plVar21 = plStack_a420;
  if (cVar6 == '\0') goto LAB_14194bf4a;
  goto LAB_14194bd54;
LAB_14194c423:
  *(int *)(puVar19 + 1) = *(int *)(puVar19 + 1) + iVar14;
  *(int *)((longlong)puVar19 + 0xc) = *(int *)((longlong)puVar19 + 0xc) + iVar16;
LAB_14194c28e:
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c298;
  func_0x000140014480(&stack0x00000030 + lVar17);
  *(undefined8 *)((longlong)&uStack_30 + lVar17) = 0x14194c2a6;
  cVar6 = func_0x0001400109c0(&stack0x00000030 + lVar17,&plStack_a3d8);
  if (cVar6 == '\0') goto LAB_14194c2ae;
  goto LAB_14194c0d1;
}

