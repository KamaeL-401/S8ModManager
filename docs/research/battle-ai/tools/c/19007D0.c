
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419007d0(longlong *param_1,longlong *param_2,int param_3,undefined1 param_4,char param_5,
                  undefined1 *param_6,longlong param_7,char param_8)

{
  int *piVar1;
  code *pcVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  short *psVar5;
  char cVar6;
  char cVar7;
  undefined1 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  longlong *plVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  longlong *plVar17;
  undefined8 uVar18;
  longlong lVar19;
  undefined2 *puVar20;
  longlong lVar21;
  longlong *plVar22;
  undefined8 unaff_RBX;
  undefined1 *puVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  longlong lStackX_8;
  undefined1 auStackX_10 [24];
  undefined8 *puStack_6818;
  longlong lStack_6810;
  undefined8 *puStack_6808;
  longlong lStack_6800;
  longlong lStack_67f8;
  longlong lStack_67f0;
  undefined2 uStack_67e8;
  undefined2 uStack_67e6;
  undefined4 uStack_67e4;
  undefined1 *puStack_67e0;
  undefined8 uStack_67d8;
  undefined8 uStack_67d0;
  uint uStack_67c8;
  undefined4 uStack_67c4;
  undefined1 auStack_67c0 [4];
  int iStack_67bc;
  undefined4 uStack_67b8;
  undefined1 uStack_67b4;
  undefined8 uStack_67b0;
  undefined1 uStack_67a8;
  undefined2 uStack_67a7;
  int aiStack_6798 [2];
  undefined1 uStack_6790;
  undefined8 uStack_6788;
  undefined1 uStack_6780;
  undefined4 auStack_6778 [2];
  longlong lStack_6770;
  undefined4 uStack_6768;
  undefined4 auStack_6760 [2];
  longlong lStack_6758;
  undefined4 uStack_6750;
  undefined8 uStack_6748;
  undefined *puStack_6740;
  longlong lStack_6738;
  undefined **ppuStack_6708;
  undefined *puStack_6700;
  longlong lStack_66f8;
  undefined **ppuStack_66c8;
  undefined *puStack_66c0;
  longlong lStack_66b8;
  undefined **ppuStack_6688;
  undefined4 uStack_6678;
  undefined2 uStack_6674;
  undefined1 auStack_6672 [130];
  undefined4 uStack_65f0;
  undefined1 auStack_65ec [520];
  undefined4 uStack_63e4;
  undefined1 auStack_63d8 [8192];
  undefined1 auStack_43d8 [8];
  longlong *plStack_43d0;
  longlong *plStack_43b0;
  undefined8 uStack_43a8;
  undefined2 uStack_43a0;
  undefined8 uStack_4398;
  undefined8 uStack_4390;
  undefined8 uStack_4388;
  undefined1 uStack_4380;
  undefined4 uStack_437c;
  undefined1 auStack_4378 [88];
  undefined8 uStack_4320;
  undefined8 uStack_4318;
  undefined8 uStack_4310;
  undefined8 uStack_4308;
  undefined8 uStack_42c8;
  undefined4 uStack_42c0;
  undefined2 uStack_42bc;
  undefined8 uStack_42b8;
  undefined1 auStack_42a8 [8200];
  longlong *plStack_22a0;
  longlong *plStack_2280;
  undefined1 auStack_2248 [208];
  undefined1 auStack_2178 [8200];
  undefined1 *puStack_170;
  undefined1 *puStack_150;
  undefined8 uStack_140;
  undefined1 *puStack_138;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined8 uStack_120;
  undefined1 auStack_118 [208];
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_40 = 0x1419007f6;
  lVar12 = FUN_141229490();
  lVar12 = -lVar12;
  uStack_6748 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00006880 + lVar12) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12);
  (&stack0x0000002c)[lVar12] = param_4;
  lVar19 = param_7;
  *(int *)(&stack0x00000044 + lVar12) = param_3;
  pcVar2 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190083a;
  cVar6 = (*pcVar2)();
  if ((cVar6 == '\0') || (param_2 == (longlong *)0x0)) goto LAB_141901734;
  pcVar2 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900854;
  cVar6 = (*pcVar2)(param_2);
  if (cVar6 == '\0') goto LAB_141901734;
  plVar22 = (longlong *)param_2[4];
  plVar17 = (longlong *)0x0;
  if (plVar22 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar22 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900871;
    cVar6 = (*pcVar2)(plVar22);
    if (cVar6 != '\0') {
      plVar17 = (longlong *)plVar22[0x13];
    }
  }
  *(int *)(&param_5 + lVar12) = param_3;
  cVar6 = param_8;
  if (lVar19 != 0) {
    if (*(longlong **)(lVar19 + 0x30) != (longlong *)0x0) {
      pcVar2 = *(code **)(**(longlong **)(lVar19 + 0x30) + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419008a1;
      cVar7 = (*pcVar2)();
      if ((cVar7 != '\0') && (cVar6 == '\x05')) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419008af;
        lVar13 = FUN_140685840();
        *(int *)(&param_5 + lVar12) = *(int *)(lVar13 + 0x44c) + param_3;
      }
    }
    if (*(longlong **)(lVar19 + 0x30) != (longlong *)0x0) {
      pcVar2 = *(code **)(**(longlong **)(lVar19 + 0x30) + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419008ca;
      cVar7 = (*pcVar2)();
      if (cVar7 != '\0') {
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1419008eb;
        FUN_14173f730(lVar19,(cVar6 != '\x05') + 0x4288ca,0x32);
      }
    }
  }
  cVar6 = param_5;
  if (param_5 != '\0') goto LAB_141900d05;
  pcVar2 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900903;
  cVar7 = (*pcVar2)(param_1);
  if ((cVar7 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
LAB_141900962:
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900967;
    plVar14 = (longlong *)FUN_14000f740();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900972;
    FUN_141d0f360(plVar14);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190097a;
    FUN_141d0f2d0(plVar14);
    lVar13 = *plVar14;
    piVar1 = (int *)(lVar13 + 0x1c0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900991;
    FUN_141629440(lVar13,0x15e,piVar1);
    *(uint *)(plVar14 + 1) = (uint)(*piVar1 == 0);
    *(undefined4 *)((longlong)&param_7 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419009a6;
    cVar6 = FUN_141c67f90();
    if (cVar6 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419009b3;
      lVar13 = FUN_14000f0b0();
      lVar13 = *(longlong *)(lVar13 + 0x48);
      if (lVar13 != 0) {
        auStack_6778[0] = 0x15e;
        lStack_6770 = (longlong)&param_7 + lVar12;
        uStack_6768 = 0;
        puStack_6740 = &UNK_1425c3930;
        ppuStack_6708 = &puStack_6740;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419009ee;
        lStack_6738 = lVar13;
        uVar15 = FUN_14000f0b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900a05;
        FUN_140127690(uVar15,&UNK_1425c3ad0,auStack_6778,&puStack_6740);
        lVar13 = *(longlong *)(lVar13 + 0x50);
        if (lVar13 != 0) {
          LOCK();
          *(undefined4 *)(lVar13 + 0x70) = 1;
          UNLOCK();
          uVar15 = *(undefined8 *)(lVar13 + 0x60);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900a20;
          SetEvent(uVar15);
          uVar15 = *(undefined8 *)(*(longlong *)(lVar13 + 8) + 0x20);
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141900a33;
          WaitForSingleObject(uVar15,0xffffffff);
        }
      }
    }
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900a59;
    FUN_141565f40(_DAT_142e99738 + 0x140,8,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900a5e;
    uVar24 = FUN_1405bd7e0();
    puStack_6818 = (undefined8 *)0x0;
    lStack_6810 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900a70;
    puVar16 = (undefined8 *)FUN_1400b4a00(uVar24,0,0);
    uStack_43a0 = 0;
    uStack_4398 = 0;
    uStack_4390 = 0;
    uStack_4388 = 0;
    uStack_4380 = 0;
    uStack_437c = 0xffffffff;
    uStack_4320 = 0;
    uStack_4318 = 0;
    uStack_4310 = 0;
    uStack_4308 = 0;
    uStack_42c8 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900acb;
    puStack_6818 = puVar16;
    FUN_1400b3c30(auStack_4378);
    puVar23 = auStack_63d8;
    for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    puVar23 = auStack_43d8;
    for (lVar13 = 0x28; lVar13 != 0; lVar13 = lVar13 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    plStack_43b0 = (longlong *)0x0;
    uStack_43a8 = 0;
    uStack_43a0 = 0;
    uStack_4398 = 0;
    uStack_4390 = 0;
    uStack_4388 = 0;
    uStack_4380 = 0;
    uStack_437c = 0xffffffff;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900b2e;
    FUN_1400b3c30(auStack_4378);
    uStack_42c0 = 0xffffffff;
    uStack_42bc = 0;
    uStack_42b8 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900b60;
    plStack_43d0 = param_2;
    plStack_43b0 = param_2;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)plVar17[1];
    _DAT_142c67198 = (undefined2)param_2[1];
    _DAT_142c6719c = 0;
    _DAT_142c671a0 = 0;
    _DAT_142c65d70 = *(undefined4 *)(&param_5 + lVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900b96;
    iVar9 = FUN_141746e90(param_2);
    if (iVar9 == 2) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900baa;
      FUN_1413f91e0(auStack_63d8,0x1d);
      uVar15 = 0x4288a0;
    }
    else if (iVar9 == 1) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900bc5;
      FUN_1413f91e0(auStack_63d8,0x1d);
      uVar15 = 0x4288a1;
    }
    else {
      uVar15 = 0x4287f2;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900bdd;
    uVar15 = FUN_14171cec0(&DAT_142c64650,uVar15);
    puVar23 = auStack_63d8;
    for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c02;
    uVar24 = FUN_1417204c0(auStack_63d8,uVar15,0xfff);
    puVar3 = (undefined8 *)puVar16[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c18;
    uVar15 = FUN_1400d41e0(uVar24,puVar16,puVar3,auStack_63d8);
    if (lStack_6810 != 0x7b4dc992aa063) {
      lStack_6810 = lStack_6810 + 1;
      puVar16[1] = uVar15;
      *puVar3 = uVar15;
      (&stack0xffffffffffffffe8)[lVar12] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c55;
      FUN_1400b3e80(&puStack_6818,0,1);
      puVar3 = puStack_6818;
      puVar16 = (undefined8 *)*puStack_6818;
      *puStack_6818 = puStack_6818;
      puStack_6818[1] = puStack_6818;
      lStack_6810 = 0;
      while (puVar16 != puVar3) {
        puVar4 = (undefined8 *)*puVar16;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c7f;
        FUN_1400b3de0(puVar16 + 0x40e);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c85;
        lVar13 = FUN_140014ed0();
        plVar17 = *(longlong **)(lVar13 + 0x28);
        pcVar2 = *(code **)(*plVar17 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900c92;
        (*pcVar2)(plVar17,puVar16);
        puVar16 = puVar4;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ca7;
      FUN_1400b3de0(auStack_4378);
      puVar16 = (undefined8 *)*puVar3;
      *puVar3 = puVar3;
      puVar3[1] = puVar3;
      while (puVar16 != puVar3) {
        puVar4 = (undefined8 *)*puVar16;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ccf;
        FUN_1400b3de0(puVar16 + 0x40e);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900cd5;
        lVar13 = FUN_140014ed0();
        plVar17 = *(longlong **)(lVar13 + 0x28);
        pcVar2 = *(code **)(*plVar17 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ce2;
        (*pcVar2)(plVar17,puVar16);
        puVar16 = puVar4;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900cf0;
      lVar13 = FUN_140014ed0();
      plVar17 = *(longlong **)(lVar13 + 0x28);
      pcVar2 = *(code **)(*plVar17 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900cfd;
      (*pcVar2)(plVar17,puVar3);
      cVar6 = param_5;
      goto LAB_141900d05;
    }
LAB_14190176b:
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901777;
    FUN_141227b78(&UNK_142575aa0);
LAB_141901778:
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901784;
    FUN_141227b78(&UNK_142575aa0);
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  pcVar2 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900920;
  cVar7 = (*pcVar2)(param_2);
  if ((cVar7 != '\0') && (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_141900962;
  if (plVar17 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900946;
    cVar7 = (*pcVar2)(plVar17);
    if ((cVar7 != '\0') && (plVar17 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) goto LAB_141900962;
  }
LAB_141900d05:
  plVar17 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (cVar6 == '\x01') {
    if (plVar17 != (longlong *)0x0) {
      pcVar2 = *(code **)(*plVar17 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d2e;
      cVar7 = (*pcVar2)(plVar17);
      if (cVar7 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d3b;
        plVar17 = (longlong *)FUN_14000f740();
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d46;
        FUN_141d0f360(plVar17);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d4e;
        FUN_141d0f2d0(plVar17);
        lVar13 = *plVar17;
        piVar1 = (int *)(lVar13 + 0x1c0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d65;
        FUN_141629440(lVar13,0x15e,piVar1);
        *(uint *)(plVar17 + 1) = (uint)(*piVar1 == 0);
        *(undefined4 *)((longlong)&param_7 + lVar12 + 4) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d7e;
        cVar6 = FUN_141c67f90();
        if (cVar6 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900d8b;
          lVar13 = FUN_14000f0b0();
          lVar13 = *(longlong *)(lVar13 + 0x48);
          if (lVar13 != 0) {
            auStack_6760[0] = 0x15e;
            lStack_6758 = (longlong)&param_7 + lVar12 + 4;
            uStack_6750 = 0;
            puStack_6700 = &UNK_1425c3930;
            ppuStack_66c8 = &puStack_6700;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900dd4;
            lStack_66f8 = lVar13;
            uVar15 = FUN_14000f0b0();
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900dee;
            FUN_140127690(uVar15,&UNK_1425c3ad0,auStack_6760,&puStack_6700);
            lVar13 = *(longlong *)(lVar13 + 0x50);
            if (lVar13 != 0) {
              LOCK();
              *(undefined4 *)(lVar13 + 0x70) = 1;
              UNLOCK();
              uVar15 = *(undefined8 *)(lVar13 + 0x60);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e09;
              SetEvent(uVar15);
              uVar15 = *(undefined8 *)(*(longlong *)(lVar13 + 8) + 0x20);
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141900e1c;
              WaitForSingleObject(uVar15,0xffffffff);
            }
          }
        }
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e42;
        FUN_141565f40(_DAT_142e99738 + 0x140,8,0,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e47;
        uVar24 = FUN_1405bd7e0();
        puStack_6808 = (undefined8 *)0x0;
        lStack_6800 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e59;
        puVar16 = (undefined8 *)FUN_1400b4a00(uVar24,0,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e6c;
        puStack_6808 = puVar16;
        FUN_1400b3cd0(auStack_42a8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900e87;
        plStack_22a0 = param_2;
        plStack_2280 = param_2;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c6719a = *(undefined2 *)(param_6 + 8);
        _DAT_142c67198 = (undefined2)param_2[1];
        _DAT_142c6719c = 0;
        _DAT_142c671a0 = 0;
        _DAT_142c65d70 = *(undefined4 *)(&param_5 + lVar12);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ec5;
        iVar9 = FUN_141746e90(param_2);
        if (iVar9 == 2) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ed9;
          FUN_1413f91e0(auStack_42a8,0x1d);
          uVar15 = 0x4288a0;
        }
        else if (iVar9 == 1) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900ef4;
          FUN_1413f91e0(auStack_42a8,0x1d);
          uVar15 = 0x4288a1;
        }
        else {
          uVar15 = 0x42885f;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f0c;
        uVar15 = FUN_14171cec0(&DAT_142c64650,uVar15);
        puVar23 = auStack_42a8;
        for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
          *puVar23 = 0;
          puVar23 = puVar23 + 1;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f31;
        uVar24 = FUN_1417204c0(auStack_42a8,uVar15,0xfff);
        puVar3 = (undefined8 *)puVar16[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f47;
        uVar15 = FUN_1400d41e0(uVar24,puVar16,puVar3,auStack_42a8);
        if (lStack_6800 == 0x7b4dc992aa063) goto LAB_141901778;
        lStack_6800 = lStack_6800 + 1;
        puVar16[1] = uVar15;
        *puVar3 = uVar15;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f7c;
        FUN_1400b3de0(auStack_2248);
        (&stack0xffffffffffffffe8)[lVar12] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f90;
        FUN_1400b3e80(&puStack_6808,0,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900f99;
        FUN_1400b4980(&puStack_6808);
        puVar3 = puStack_6808;
        puVar16 = (undefined8 *)*puStack_6808;
        *puStack_6808 = puStack_6808;
        puStack_6808[1] = puStack_6808;
        while (puVar16 != puVar3) {
          puVar4 = (undefined8 *)*puVar16;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900fbf;
          FUN_1400b3de0(puVar16 + 0x40e);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900fc5;
          lVar13 = FUN_140014ed0();
          plVar17 = *(longlong **)(lVar13 + 0x28);
          pcVar2 = *(code **)(*plVar17 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900fd2;
          (*pcVar2)(plVar17,puVar16);
          puVar16 = puVar4;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900fe0;
        lVar13 = FUN_140014ed0();
        plVar17 = *(longlong **)(lVar13 + 0x28);
        pcVar2 = *(code **)(*plVar17 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141900fed;
        (*pcVar2)(plVar17,puVar3);
        cVar6 = param_5;
      }
    }
LAB_141900ff5:
    uVar24 = *(undefined4 *)(&param_5 + lVar12);
  }
  else {
    if ((cVar6 != '\x02') || (plVar17 == (longlong *)0x0)) goto LAB_141900ff5;
    pcVar2 = *(code **)(*plVar17 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419011ce;
    cVar7 = (*pcVar2)(plVar17);
    if (cVar7 == '\0') goto LAB_141900ff5;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419011db;
    plVar14 = (longlong *)FUN_14000f740();
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419011e6;
    FUN_141d0f360(plVar14);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419011ee;
    FUN_141d0f2d0(plVar14);
    lVar13 = *plVar14;
    piVar1 = (int *)(lVar13 + 0x1c0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901205;
    FUN_141629440(lVar13,0x15e,piVar1);
    *(uint *)(plVar14 + 1) = (uint)(*piVar1 == 0);
    *(undefined4 *)(&param_8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190121a;
    cVar6 = FUN_141c67f90();
    if (cVar6 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901227;
      lVar13 = FUN_14000f0b0();
      lVar13 = *(longlong *)(lVar13 + 0x48);
      if (lVar13 != 0) {
        uStack_67e8 = 0x15e;
        uStack_67e6 = 0;
        puStack_67e0 = &param_8 + lVar12;
        uStack_67d8 = (longlong *)((ulonglong)uStack_67d8 & 0xffffffff00000000);
        puStack_66c0 = &UNK_1425c3930;
        ppuStack_6688 = &puStack_66c0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901271;
        lStack_66b8 = lVar13;
        uVar15 = FUN_14000f0b0();
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190128b;
        FUN_140127690(uVar15,&UNK_1425c3ad0,&uStack_67e8,&puStack_66c0);
        lVar13 = *(longlong *)(lVar13 + 0x50);
        if (lVar13 != 0) {
          LOCK();
          *(undefined4 *)(lVar13 + 0x70) = 1;
          UNLOCK();
          uVar15 = *(undefined8 *)(lVar13 + 0x60);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419012a6;
          SetEvent(uVar15);
          uVar15 = *(undefined8 *)(*(longlong *)(lVar13 + 8) + 0x20);
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1419012b9;
          WaitForSingleObject(uVar15,0xffffffff);
        }
      }
    }
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 1;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419012df;
    FUN_141565f40(_DAT_142e99738 + 0x140,8,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419012e4;
    FUN_1405bd7e0();
    lStack_67f8 = 0;
    lStack_67f0 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419012f6;
    lVar13 = FUN_1400b4a00(0,0,0);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901309;
    lStack_67f8 = lVar13;
    FUN_1400b3cd0(auStack_2178);
    puVar23 = param_6;
    uVar25 = 0;
    uStack_67d0 = 0;
    uStack_67c8 = uStack_67c8 & 0xffffff00;
    uStack_67c4 = 0xffffffff;
    uStack_67e8 = 0x8b;
    puStack_67e0 = param_6;
    uStack_140 = CONCAT44(uStack_67e4,CONCAT22(uStack_67e6,0x8b));
    puStack_138 = param_6;
    uStack_67d8._0_4_ = SUB84(plVar17,0);
    uStack_67d8._4_4_ = (undefined4)((ulonglong)plVar17 >> 0x20);
    uStack_130 = (undefined4)uStack_67d8;
    uStack_12c = uStack_67d8._4_4_;
    uStack_128 = 0;
    uStack_124 = 0;
    uStack_120 = CONCAT44(0xffffffff,uStack_67c8);
    puStack_170 = param_6;
    puStack_150 = param_6;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901371;
    uStack_67d8 = plVar17;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c6719a = (undefined2)plVar17[1];
    _DAT_142c67198 = *(undefined2 *)(puVar23 + 8);
    _DAT_142c671a0 = (undefined2)uVar25;
    uVar24 = *(undefined4 *)(&param_5 + lVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419013ab;
    _DAT_142c65d70 = uVar24;
    _DAT_142c6719c = uVar25;
    iVar9 = FUN_141746e90(param_2);
    if (iVar9 != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1419013c0;
      FUN_1413f91e0(auStack_2178,0x1d);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419013d1;
    uVar15 = FUN_14171cec0(&DAT_142c64650,0x428860);
    puVar23 = auStack_2178;
    for (lVar21 = 0x2000; lVar21 != 0; lVar21 = lVar21 + -1) {
      *puVar23 = 0;
      puVar23 = puVar23 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419013f6;
    uVar25 = FUN_1417204c0(auStack_2178,uVar15,0xfff);
    puVar16 = *(undefined8 **)(lVar13 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190140c;
    uVar15 = FUN_1400d41e0(uVar25,lVar13,puVar16,auStack_2178);
    if (lStack_67f0 == 0x7b4dc992aa063) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190176a;
      FUN_141227b78(&UNK_142575aa0);
      goto LAB_14190176b;
    }
    lStack_67f0 = lStack_67f0 + 1;
    *(undefined8 *)(lVar13 + 8) = uVar15;
    *puVar16 = uVar15;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901441;
    FUN_1400b3de0(auStack_118);
    (&stack0xffffffffffffffe8)[lVar12] = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901455;
    FUN_1400b3e80(&lStack_67f8,0,1);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190145e;
    FUN_1400b4980(&lStack_67f8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901468;
    FUN_1400b4980(&lStack_67f8);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190146e;
    lVar13 = FUN_140014ed0();
    plVar17 = *(longlong **)(lVar13 + 0x28);
    pcVar2 = *(code **)(*plVar17 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190147c;
    (*pcVar2)(plVar17,lStack_67f8);
    cVar6 = param_5;
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901002;
  cVar7 = FUN_1417abb60(plVar22);
  if (cVar7 != '\0') {
    lVar13 = param_2[3];
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901013;
    cVar7 = FUN_1417b9540(lVar13);
    if (cVar7 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190102f;
      FUN_14124e4c0(auStack_6672,0,0x80);
      uStack_65f0 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190104b;
      FUN_14124e4c0(auStack_65ec,0,0x208);
      uStack_63e4 = 0xffffffff;
      uStack_6678 = 1;
      uStack_6674 = (undefined2)param_2[1];
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901076;
      FUN_141720240(&DAT_142c64650);
      DAT_142c671c0 = (undefined1)plVar22[1];
      _DAT_142c67198 = (undefined2)param_2[1];
      pcVar2 = *(code **)(_DAT_142c64650 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419010aa;
      _DAT_142c65d70 = uVar24;
      uVar15 = (*pcVar2)(&DAT_142c64650,0x3aa30);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419010b2;
      uVar18 = FUN_140014c70();
      *(undefined8 *)(&stack0xffffffffffffffe8 + lVar12) = uVar15;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419010d3;
      FUN_140014c50(uVar18,auStack_65ec,0x208,&UNK_142090108);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_1419010e9;
      FUN_141389590(0x142edbb60,&uStack_6678,1);
    }
  }
  if (cVar6 != '\x01') {
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141901102;
    FUN_14192a140(param_1,param_2,(&stack0x0000002c)[lVar12],0);
  }
  (&stack0xfffffffffffffff8)[lVar12] = 0;
  (&stack0xfffffffffffffff0)[lVar12] = 1;
  (&stack0xffffffffffffffe8)[lVar12] = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901122;
  FUN_1417b01f0(plVar22,uVar24,0,0);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901133;
  FUN_1417843e0(plVar22,-*(int *)(&stack0x00000044 + lVar12));
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901138;
  lVar13 = FUN_140685840();
  aiStack_6798[0] = -*(int *)(lVar13 + 0x4bc);
  iVar9 = 0;
  aiStack_6798[1] = 0;
  uStack_6790 = 0;
  uStack_6788 = 0;
  uStack_6780 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901160;
  uVar24 = FUN_141785b60(plVar22,aiStack_6798);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190116b;
  iVar10 = FUN_1419329c0(uVar24,param_2,1);
  if ((lVar19 != 0) && (*(longlong **)(lVar19 + 0x30) != (longlong *)0x0)) {
    pcVar2 = *(code **)(**(longlong **)(lVar19 + 0x30) + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190118a;
    cVar6 = (*pcVar2)();
    if (cVar6 != '\0') {
      if (param_8 == '\a') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419011a8;
        lVar19 = FUN_140685840();
        iVar9 = *(int *)(lVar19 + 0x444);
      }
      else if (param_8 == '\x06') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901492;
        lVar13 = FUN_140685840();
        iVar9 = *(int *)(lVar13 + 0x448);
        *(undefined1 *)((longlong)&lStackX_8 + lVar12) = 0;
        auStackX_10[lVar12 + -0x10] = 0;
        (&stack0xfffffffffffffff8)[lVar12] = 0;
        (&stack0xfffffffffffffff0)[lVar12] = 0;
        uVar8 = *(undefined1 *)(lVar19 + 0x3c);
        uVar15 = *(undefined8 *)(lVar19 + 0x30);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419014ba;
        iVar11 = FUN_141790b20(uVar15,uVar8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419014c1;
        lVar19 = FUN_140685840();
        iVar9 = ((*(int *)(lVar19 + 0x450) * iVar11 + 100) * iVar9) / 100;
      }
      iVar10 = iVar10 - iVar9;
      if (iVar10 < 1) {
        iVar10 = 0;
      }
    }
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419014f5;
  cVar6 = FUN_1417abb60(plVar22);
  if (cVar6 == '\0') {
LAB_14190150a:
    uStack_67a8 = 0;
  }
  else {
    lVar19 = param_2[3];
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901502;
    cVar6 = FUN_1417b9540(lVar19);
    if (cVar6 == '\0') goto LAB_14190150a;
    uStack_67a8 = 1;
  }
  auStack_67c0[0] = 3;
  iStack_67bc = -iVar10;
  uStack_67b8 = 0;
  uStack_67b4 = 0;
  uStack_67b0 = 0;
  uStack_67a7 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901537;
  FUN_141783ca0(plVar22,auStack_67c0);
  *(ushort *)(plVar22 + 0x24) = *(ushort *)(plVar22 + 0x24) | 0x400;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190154a;
  uVar15 = FUN_1417f4470();
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901552;
  puVar20 = (undefined2 *)FUN_140014490(uVar15);
  *(undefined2 **)((longlong)&param_6 + lVar12) = puVar20;
  *puVar20 = 0;
  plVar22 = param_1;
  if ((short)param_1[1] != (short)param_2[1]) goto LAB_1419015a4;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901570;
  cVar6 = FUN_1417116d0(param_2);
  if (cVar6 != '\x01') {
    if ((short)param_1[1] == (short)param_2[1]) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190158e;
      cVar6 = FUN_1417116d0(param_2);
      if (cVar6 == '\x01') goto LAB_1419015a4;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14190159a;
      uVar8 = FUN_1417b0580(param_1);
      uVar15 = 0x51;
    }
    else {
LAB_1419015a4:
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419015ac;
      cVar6 = FUN_1417116d0(param_1);
      if (cVar6 != '\x01') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419015b8;
        cVar6 = FUN_1417116d0(param_2);
        if (cVar6 == '\x01') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419015c4;
          uVar8 = FUN_1417b0580(param_1);
          uVar15 = 0x52;
          goto LAB_14190160e;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419015d3;
        uVar8 = FUN_1417b0580(param_1);
        *(undefined4 *)(auStackX_10 + lVar12 + -0x10) = 0;
        (&stack0xfffffffffffffff8)[lVar12] = uVar8;
        *(longlong *)(&stack0xfffffffffffffff0 + lVar12) = (longlong)&param_6 + lVar12;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419015fe;
        FUN_141759ca0(param_1,0x52,0);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901606;
      uVar8 = FUN_1417b0580(param_2);
      uVar15 = 0x53;
      plVar22 = param_2;
    }
LAB_14190160e:
    *(undefined4 *)(auStackX_10 + lVar12 + -0x10) = 0;
    (&stack0xfffffffffffffff8)[lVar12] = uVar8;
    *(longlong *)(&stack0xfffffffffffffff0 + lVar12) = (longlong)&param_6 + lVar12;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141901632;
    FUN_141759ca0(plVar22,uVar15,0,1);
  }
  if ((short)param_1[1] == (short)param_2[1]) {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901645;
    uVar8 = FUN_1417b0580(param_1);
    uVar15 = 0x6d;
    plVar22 = param_1;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901655;
    uVar8 = FUN_1417b0580(param_1);
    auStackX_10[lVar12] = uVar8;
    *(longlong *)((longlong)&lStackX_8 + lVar12) = (longlong)&param_6 + lVar12;
    *(undefined8 *)(auStackX_10 + lVar12 + -0x10) = 0;
    *(undefined4 *)(&stack0xfffffffffffffff8 + lVar12) = 0;
    *(undefined4 *)(&stack0xfffffffffffffff0 + lVar12) = 1;
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901689;
    FUN_1417b2f20(param_1,1,0x6e);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901691;
    uVar8 = FUN_1417b0580(param_2);
    uVar15 = 0x6f;
    plVar22 = param_2;
  }
  auStackX_10[lVar12] = uVar8;
  *(longlong *)((longlong)&lStackX_8 + lVar12) = (longlong)&param_6 + lVar12;
  *(undefined8 *)(auStackX_10 + lVar12 + -0x10) = 0;
  *(undefined4 *)(&stack0xfffffffffffffff8 + lVar12) = 0;
  *(undefined4 *)(&stack0xfffffffffffffff0 + lVar12) = 1;
  *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419016c7;
  FUN_1417b2f20(plVar22,1,uVar15,0);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419016cf;
  uVar8 = FUN_1417b0580(param_2);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x1419016d7;
  lVar19 = FUN_140685840();
  auStackX_10[lVar12 + -0x10] = 0;
  (&stack0xfffffffffffffff8)[lVar12] = 0;
  (&stack0xfffffffffffffff0)[lVar12] = uVar8;
  *(longlong *)(&stack0xffffffffffffffe8 + lVar12) = (longlong)&param_6 + lVar12;
  uVar24 = *(undefined4 *)(lVar19 + 0x440);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901704;
  FUN_14179e1b0(param_2,5,uVar24,0);
  psVar5 = *(short **)((longlong)&param_6 + lVar12);
  if ((psVar5 != (short *)0x0) && (*psVar5 != 0)) {
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14190171e;
    FUN_14000fd60(psVar5,0,1);
  }
  (&stack0xffffffffffffffe8)[lVar12] = 0;
  *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_141901734;
  FUN_141902dc0(param_1,param_2,0,0);
LAB_141901734:
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x141901743;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12));
  return;
}

