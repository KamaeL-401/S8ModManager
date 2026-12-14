
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b84b10(longlong param_1)

{
  short sVar1;
  ushort uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  code *pcVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  ulonglong uVar11;
  char cVar12;
  short sVar13;
  undefined2 uVar14;
  undefined2 uVar15;
  ushort uVar16;
  int iVar17;
  uint uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  longlong *plVar21;
  longlong lVar22;
  uint *puVar23;
  undefined8 uVar24;
  short *psVar25;
  uint uVar26;
  short *psVar27;
  longlong *plVar28;
  uint uVar29;
  uint uVar30;
  uint uVar31;
  short *psVar32;
  longlong lVar33;
  longlong *plVar34;
  longlong *plVar35;
  longlong *plVar36;
  uint uVar37;
  longlong lVar38;
  longlong *plVar39;
  bool bVar40;
  undefined4 uVar41;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 extraout_XMM0_Da_01;
  undefined4 extraout_XMM0_Da_02;
  undefined4 extraout_XMM0_Da_03;
  undefined4 extraout_XMM0_Da_04;
  undefined4 extraout_XMM0_Da_05;
  float fVar42;
  float fVar43;
  undefined1 auStack_7d8 [32];
  undefined8 uStack_7b8;
  uint uStack_7b0;
  longlong *plStack_7a8;
  undefined2 uStack_798;
  undefined8 uStack_790;
  char cStack_788;
  undefined8 uStack_780;
  uint uStack_778;
  undefined4 uStack_770;
  longlong *plStack_768;
  longlong lStack_760;
  longlong *plStack_758;
  longlong *plStack_750;
  short *psStack_748;
  longlong lStack_740;
  longlong lStack_738;
  longlong lStack_730;
  longlong *plStack_728;
  longlong lStack_720;
  longlong *plStack_718;
  longlong *plStack_710;
  short *psStack_708;
  undefined8 uStack_700;
  longlong *plStack_6f8;
  longlong *plStack_6f0;
  undefined1 *puStack_6e8;
  longlong alStack_6d8 [70];
  longlong alStack_4a8 [70];
  undefined1 auStack_278 [560];
  ulonglong uStack_48;
  
  uStack_700 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_7d8;
  lStack_740 = param_1;
  FUN_14000f0b0();
  uVar14 = *(undefined2 *)(*(longlong *)(param_1 + 0x140) + 0x504);
  uStack_798 = uVar14;
  if (0xff < *(int *)(param_1 + 0x5150)) {
LAB_141b87800:
    *(undefined1 *)(param_1 + 0x5154) = 1;
    goto LAB_141b87808;
  }
  plVar28 = (longlong *)0x0;
  plVar36 = (longlong *)0x0;
  if (*(int *)(param_1 + 0x54c0) == -1) {
    lStack_730 = 0;
  }
  else {
    lStack_730 = param_1 + 0x150 + (longlong)*(int *)(param_1 + 0x54c0) * 0x50;
  }
  lVar38 = (longlong)*(int *)(param_1 + 0x5150) * 0x50 + param_1;
  lVar22 = lVar38 + 0x150;
  psVar32 = (short *)(lVar38 + 0x166);
  psVar25 = psVar32;
  plVar34 = plVar28;
  do {
    sVar13 = *psVar25;
    if ((sVar13 == 1) && (psVar25[5] == 1)) {
      *(undefined1 *)(param_1 + 0x54d8) = 1;
      sVar13 = *psVar25;
    }
    if ((sVar13 == 2) && (0 < psVar25[5])) {
      *(int *)(param_1 + 0x5170) = (int)psVar25[5];
      sVar13 = *psVar25;
    }
    lStack_720 = lVar38;
    psStack_708 = psVar32;
    if (sVar13 == 7) goto LAB_141b87800;
    uVar26 = (int)plVar34 + 1;
    plVar34 = (longlong *)(ulonglong)uVar26;
    psVar25 = psVar25 + 1;
  } while ((int)uVar26 < 5);
  cVar12 = FUN_141b83830(param_1,lVar22);
  if ((cVar12 != '\0') || (bVar40 = false, *(char *)(param_1 + 0x54b8) != '\0')) {
LAB_141b84e23:
    *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
    FUN_141b83b10(param_1);
    goto LAB_141b87808;
  }
  iVar17 = FUN_1417c1290();
  if (iVar17 != 0) goto LAB_141b87808;
  psStack_748 = *(short **)(param_1 + 0x140);
  if (*(char *)((longlong)psStack_748 + 0x4a8) == '\0') {
    uVar20 = *(undefined8 *)((longlong)psStack_748 + 0x498);
    uVar19 = FUN_14000f410();
    iVar17 = FUN_141ec1f90(uVar19,uVar20);
    if (iVar17 != 0) {
      (**(code **)(**(longlong **)((longlong)psStack_748 + 0x498) + 0x50))();
    }
  }
  uStack_770 = 0;
  if (*(short *)(lVar38 + 0x162) != -1) {
    FUN_141b82b70(param_1,lVar22);
    uStack_770 = FUN_141b83040(param_1,(int)*(short *)(lVar38 + 0x162));
  }
  lVar33 = _DAT_142ea65b8;
  cStack_788 = '\0';
  uStack_778 = 0;
  bVar7 = false;
  psVar25 = (short *)(lVar38 + 0x170);
  psVar27 = psVar25;
  plVar34 = plVar28;
  plVar21 = plVar28;
  do {
    psStack_748 = psVar25;
    switch(psVar27[-5]) {
    case 7:
      goto LAB_141b87800;
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
      break;
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x24:
    case 0x25:
      goto code_r0x000141b84e00;
    case 0x18:
      lVar22 = (longlong)(int)plVar21;
      *(undefined1 *)((longlong)*(short *)(lVar38 + 0x170 + lVar22 * 2) + 0x5328 + param_1) = 0;
      *(undefined1 *)((longlong)*(short *)(lVar38 + 0x170 + lVar22 * 2) + 0x533c + param_1) = 0;
      *(undefined1 *)((longlong)*(short *)(lVar38 + 0x170 + lVar22 * 2) + 0x5350 + param_1) = 0;
      *(undefined1 *)((longlong)*(short *)(lVar38 + 0x170 + lVar22 * 2) + 0x5364 + param_1) = 0;
      *(undefined1 *)((longlong)*(short *)(lVar38 + 0x170 + lVar22 * 2) + 0x5378 + param_1) = 0;
      *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
      goto LAB_141b87808;
    case 0x19:
    case 0x1a:
    case 0x1b:
      if ((lVar33 != 0) && (lVar33 != -0x110)) {
        if ((*(uint *)(lVar33 + 300) & 8) == 0) {
          *(uint *)(lVar33 + 300) = *(uint *)(lVar33 + 300) & 0xfffffffd;
        }
        if (lVar33 != -0x110) {
          *(uint *)(lVar33 + 300) = *(uint *)(lVar33 + 300) & 0xfffffffb;
        }
      }
      break;
    case 0x23:
      plVar35 = plVar28;
      if (-1 < *psVar27) {
        plVar35 = (longlong *)(ulonglong)(uint)(int)*psVar27;
      }
      uVar26 = (uint)plVar35;
      if ((uVar26 < 0x14) && (*(char *)((longlong)plVar35 + _DAT_142e98bc8 + 0x1ede7e) != '\0')) {
        *(undefined1 *)((longlong)(int)uVar26 + 0x5364 + param_1) = 1;
        *(undefined1 *)(param_1 + 0x54b8) = 1;
        *(char *)(param_1 + 0x54b9) = (char)plVar35;
        *(undefined4 *)(lVar33 + 0x130 + (longlong)plVar35 * 4) = 1;
      }
      else {
        uVar18 = 0;
        if (-1 < (int)uVar26) {
          uVar18 = uVar26;
        }
        *(undefined1 *)((longlong)(int)uVar18 + 0x5378 + param_1) = 1;
        *(undefined1 *)(param_1 + 0x54b8) = 1;
        *(char *)(param_1 + 0x54b9) = (char)uVar18;
        *(undefined4 *)(lVar33 + 0x130 + (ulonglong)uVar18 * 4) = 2;
      }
code_r0x000141b84e00:
      bVar7 = true;
      break;
    case 0x26:
      cStack_788 = '\x01';
      uStack_778 = (int)*psVar27 - 1;
      if (*psVar27 < 1) {
        uStack_778 = 0;
      }
      break;
    default:
      goto LAB_141b84e0a;
    }
LAB_141b84e0a:
    uVar41 = _DAT_142756574;
    plVar21 = (longlong *)(ulonglong)((int)plVar21 + 1);
    plVar34 = (longlong *)((longlong)plVar34 + 1);
    psVar27 = psVar27 + 1;
  } while ((longlong)plVar34 < 5);
  if (bVar7) goto LAB_141b84e23;
  if (((lVar33 != 0) && (lVar33 != -0x110)) && ((*(uint *)(lVar33 + 300) >> 2 & 1) != 0)) {
    lVar33 = 5;
    do {
      sVar13 = psVar25[-5];
      if ((sVar13 == 0x10) && (*psVar25 < 1)) {
        FUN_1417c2e80(*(undefined8 *)(param_1 + 0x140));
        sVar13 = psVar25[-5];
      }
      if (((sVar13 == 0x11) && (*psVar25 < 1)) &&
         (lVar3 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488),
         *(int *)(lVar3 + 0x2c8) != 0)) {
        FUN_1417c58e0(lVar3,0x38);
        FUN_1417d8c50(*(undefined8 *)(lVar3 + 0x1d0));
        *(undefined4 *)(lVar3 + 0x2c8) = 0;
        sVar13 = psVar25[-5];
      }
      if (((sVar13 == 0x12) && (*psVar25 < 1)) &&
         (lVar3 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488),
         *(int *)(lVar3 + 0x2c4) != 0)) {
        FUN_1417c58e0(lVar3,0x35);
        lStack_730 = *(longlong *)(lVar3 + 0x1d8);
        psStack_748 = (short *)(lStack_730 + 0xa8);
        iVar17 = FUN_141ed1040(psStack_748,_DAT_142115ed0);
        if (iVar17 == 0) {
          FUN_141ede800(lStack_730);
          FUN_141ed4880(psStack_748,_DAT_142115ed0,0,uVar41);
        }
        *(undefined4 *)(lVar3 + 0x2c4) = 0;
      }
      psVar25 = psVar25 + 1;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
    FUN_141b833e0(param_1,lVar22);
    lVar22 = _DAT_142e99738;
    if (*(short *)(lVar38 + 0x162) != -1) {
      if (*(uint *)(lVar38 + 0x19c) == 0) {
        plVar36 = plVar28;
        if (0 < *(short *)(lVar38 + 0x164)) {
          uVar14 = FUN_141b45c10((int)*(short *)(lVar38 + 0x17c),uStack_798);
          uVar15 = FUN_141b45c10((int)*(short *)(lVar38 + 0x17a),uStack_798);
          if (cStack_788 == '\0') {
            uStack_7b8 = CONCAT44(uStack_7b8._4_4_,0xffffffff);
          }
          else {
            uStack_7b8 = CONCAT44(uStack_7b8._4_4_,uStack_778);
          }
          uVar26 = FUN_141567d60(lVar22,*(undefined2 *)(lVar38 + 0x164),uVar15,uVar14);
          lVar22 = _DAT_142e99738;
          plVar36 = (longlong *)(ulonglong)uVar26;
          plVar34 = (longlong *)(_DAT_142e99738 + 0xa00);
          FUN_141544c80(plVar34);
          if (*plVar34 != 0) {
            puVar4 = *(undefined8 **)(*plVar34 + 0x38);
            if (puVar4 != (undefined8 *)0x0) {
              iVar17 = (**(code **)*puVar4)();
              bVar40 = iVar17 == 0;
            }
            if ((bVar40) && (plVar34 = *(longlong **)(*plVar34 + 0x38), plVar34 != (longlong *)0x0))
            {
              (**(code **)(*plVar34 + 0x6d0))(plVar34,*(undefined4 *)(lVar22 + 0xa28),0,uVar41);
            }
          }
        }
      }
      else {
        plVar36 = (longlong *)(ulonglong)*(uint *)(lVar38 + 0x19c);
      }
      lVar22 = _DAT_142e98bc8;
      sVar13 = *(short *)(lVar38 + 0x160);
      sVar1 = *(short *)(lVar38 + 0x15e);
      if (sVar1 != -1) {
        if (sVar1 == 0) {
          sVar13 = *(short *)(lVar38 + 0x152);
        }
        else if (sVar1 == 1) {
          sVar13 = *(short *)(lVar38 + 0x156);
        }
        else {
          sVar13 = *(short *)(lVar38 + 0x15a);
        }
      }
      uVar16 = FUN_141b45c10((int)sVar13,uStack_798);
      plVar34 = plVar28;
      if ((ushort)(uVar16 - 1) < 0x1450) {
        plVar34 = *(longlong **)(lVar22 + 0x21bdf0 + (ulonglong)uVar16 * 8);
      }
      uVar20 = FUN_1417f4470();
      plVar21 = (longlong *)FUN_140014490(uVar20);
      plStack_758 = plVar21;
      uVar20 = FUN_14171cec0(&DAT_142c64650,uStack_770);
      uVar19 = FUN_140014c70();
      uVar41 = FUN_140014c50(uVar19,plVar21,0x2000,uVar20);
      cVar12 = FUN_141b83370(uVar41,(int)*(short *)(lVar38 + 0x160));
      plVar21 = plVar28;
      if (cVar12 != '\0') {
        plVar21 = (longlong *)FUN_141b83290();
      }
      lVar22 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
      plVar35 = plStack_758;
      if ((lVar22 != 0) &&
         (lVar38 = FUN_14000f740(), plVar35 = plStack_758, *(int *)(lVar38 + 8) == 4)) {
        FUN_1417c4c70(lVar22,plVar34,plStack_758,plVar36);
        if (plVar21 == (longlong *)0x0) {
          FUN_1417204c0(lVar22 + 0x220,_DAT_142c0a268,0x32);
        }
        else {
          FUN_1417204c0(lVar22 + 0x220,plVar21,0x32);
        }
      }
      if ((plVar34 != (longlong *)0x0) &&
         (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), cVar12 != '\0')) {
        plVar28 = (longlong *)(ulonglong)*(ushort *)(plVar34 + 1);
      }
      FUN_1417d8820(plVar28,plVar35,plVar21,plVar36);
    }
    *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
    goto LAB_141b87808;
  }
  FUN_141b833e0(param_1,lVar22);
  lVar22 = _DAT_142e98bc8;
  cVar12 = *(char *)(param_1 + 0x14c);
  if (*psVar32 == 7) {
    cVar12 = *psVar25 == 0;
  }
  if (*(short *)(lVar38 + 0x168) == 7) {
    cVar12 = *(short *)(lVar38 + 0x172) == 0;
  }
  if (*(short *)(lVar38 + 0x16a) == 7) {
    cVar12 = *(short *)(lVar38 + 0x174) == 0;
  }
  if (*(short *)(lVar38 + 0x16c) == 7) {
    cVar12 = *(short *)(lVar38 + 0x176) == 0;
  }
  if (*(short *)(lVar38 + 0x16e) == 7) {
    cVar12 = *(short *)(lVar38 + 0x178) == 0;
  }
  if (cVar12 == '\0') {
    if ((DAT_142e99c87 == '\0') || (*(int *)(param_1 + 0x5150) != 0)) {
      uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x152),uVar14);
      plVar34 = plVar28;
      if ((ushort)(uVar16 - 1) < 0x1450) {
        plVar34 = *(longlong **)(lVar22 + 0x21bdf0 + (ulonglong)uVar16 * 8);
      }
      plStack_758 = (longlong *)_DAT_142e98bc8;
      uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x156),uVar14);
      if ((ushort)(uVar16 - 1) < 0x1450) {
        plStack_758 = *(longlong **)((longlong)plStack_758 + 0x21bdf0 + (ulonglong)uVar16 * 8);
      }
      else {
        plStack_758 = (longlong *)0x0;
      }
      plStack_750 = (longlong *)_DAT_142e98bc8;
      uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x15a),uVar14);
      plVar21 = plVar28;
      if ((ushort)(uVar16 - 1) < 0x1450) {
        plVar21 = *(longlong **)((longlong)plStack_750 + 0x21bdf0 + (ulonglong)uVar16 * 8);
      }
      plStack_750 = (longlong *)_DAT_142e98bc8;
      uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x160),uStack_798);
      if ((ushort)(uVar16 - 1) < 0x1450) {
        plStack_750 = *(longlong **)((longlong)plStack_750 + 0x21bdf0 + (ulonglong)uVar16 * 8);
      }
      else {
        plStack_750 = (longlong *)0x0;
      }
      uStack_790 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
      FUN_1406697f0(&plStack_6f8,uStack_790 + 0x2d0);
      cVar12 = *(char *)(plStack_6f8[1] + 0x19);
      plVar35 = (longlong *)plStack_6f8[1];
      plStack_768 = plStack_6f8;
      plVar39 = plStack_758;
      while (plStack_758 = plVar39, cVar12 == '\0') {
        FUN_1400adf90(&plStack_6f8,plVar35[2]);
        plVar39 = (longlong *)*plVar35;
        lVar22 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar22 + 0x28) + 0x58))(*(longlong **)(lVar22 + 0x28),plVar35);
        cVar12 = *(char *)((longlong)plVar39 + 0x19);
        plVar35 = plVar39;
        plVar39 = plStack_758;
      }
      plStack_6f8[1] = (longlong)plStack_768;
      *plStack_6f8 = (longlong)plStack_768;
      plStack_6f8[2] = (longlong)plStack_768;
      plStack_6f0 = (longlong *)0x0;
      if ((plVar39 == (longlong *)0x0) && (*(int *)(param_1 + 0x54c8) != 3)) {
        uStack_780 = *(longlong **)(param_1 + 0x140);
        FUN_1417c54d0(uStack_780[0x91],0,0);
        FUN_1417c54d0(uStack_780[0x91],1,0);
        FUN_1417c54d0(uStack_780[0x91],2,0);
        if ((plVar34 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), cVar12 != '\0')) {
          FUN_1417c54d0(uStack_780[0x91],3,(short)plVar34[1]);
        }
        if ((plVar21 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 != '\0')) {
          FUN_1417c54d0(uStack_780[0x91],4,(short)plVar21[1]);
        }
        cVar12 = FUN_1416e7940(plVar34);
        if (cVar12 != '\0') {
          FUN_1417c6940(uStack_790,3,*(undefined2 *)((longlong)plVar34 + 0x2e));
          cVar12 = FUN_1417c5460(uStack_790,3,plVar34);
          if (cVar12 != '\0') {
            plVar35 = *(longlong **)(*(longlong *)(uStack_790 + 0x1b8) + 0x1a0);
            (**(code **)(*plVar35 + 0x108))(plVar35,0);
          }
        }
        cVar12 = FUN_1416e7940(plVar21);
        if (cVar12 != '\0') {
          FUN_1417c6940(uStack_790,4,*(undefined2 *)((longlong)plVar21 + 0x2e));
          cVar12 = FUN_1417c5460(uStack_790,4,plVar21);
          if (cVar12 != '\0') {
            plVar35 = *(longlong **)(*(longlong *)(uStack_790 + 0x1c0) + 0x1a0);
            (**(code **)(*plVar35 + 0x108))(plVar35,0);
          }
        }
        cVar12 = FUN_1416e7940(plVar34);
        uVar41 = extraout_XMM0_Da;
        if (cVar12 == '\0') {
          cVar12 = FUN_1416e7940(plVar21);
          uVar41 = extraout_XMM0_Da_00;
          if (cVar12 != '\0') goto LAB_141b855b5;
        }
        else {
LAB_141b855b5:
          lStack_740 = 0;
          lStack_738 = 0;
          lStack_740 = FUN_140010f60(uVar41,0,0);
          uStack_780 = (longlong *)0x0;
          plStack_768 = (longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1a0);
          plStack_728 = plStack_768;
          do {
            lVar22 = lStack_740;
            plStack_718 = *(longlong **)(*plStack_768 + 0x1a0);
            plStack_710 = *(longlong **)(lStack_740 + 8);
            lVar33 = FUN_140013450(*plStack_768,lStack_740,plStack_710);
            if (lStack_738 == 0xaaaaaaaaaaaaaa9) {
LAB_141b8784a:
              FUN_141227b78(&UNK_142575aa0);
              pcVar6 = (code *)swi(3);
              (*pcVar6)();
              return;
            }
            lStack_738 = lStack_738 + 1;
            *(longlong *)(lVar22 + 8) = lVar33;
            *plStack_710 = lVar33;
            uStack_780 = (longlong *)((longlong)uStack_780 + 1);
            plStack_768 = plStack_768 + 1;
          } while ((longlong)uStack_780 < 5);
          FUN_1416602f0(&lStack_740);
          lVar22 = 5;
          plVar35 = plStack_728;
          do {
            (**(code **)(**(longlong **)(*plVar35 + 0x1a0) + 0x218))();
            plVar35 = plVar35 + 1;
            lVar22 = lVar22 + -1;
          } while (lVar22 != 0);
          FUN_140010c50(&lStack_740);
          lVar22 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar22 + 0x28) + 0x58))
                    (*(longlong **)(lVar22 + 0x28),lStack_740);
          plVar39 = plStack_758;
        }
        uStack_7b8._0_4_ = 0;
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),0,0);
        uStack_7b8._0_4_ = 0;
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),1);
        uStack_7b8._0_4_ = 0;
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),2);
        uStack_7b8._0_4_ = (uint)*(byte *)(param_1 + 0x14a);
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),3,plVar34);
        uStack_7b8 = CONCAT44(uStack_7b8._4_4_,(uint)*(byte *)(param_1 + 0x14a));
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),4);
        if ((plStack_750 == (longlong *)0x0) ||
           (cVar12 = (**(code **)(*plStack_750 + 0x48))(), cVar12 == '\0')) {
          if (uStack_790 != 0) {
            FUN_1417204c0(uStack_790 + 0x220,_DAT_142c0a268);
          }
        }
        else if (plStack_750 == plVar34) {
          lVar22 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8);
          if (lVar22 != 0) {
            uVar20 = 3;
LAB_141b85e01:
            FUN_1417d6830(lVar22,uVar20);
          }
        }
        else if ((plStack_750 == plVar21) &&
                (lVar22 = *(longlong *)
                           (*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8),
                lVar22 != 0)) {
          uVar20 = 4;
          goto LAB_141b85e01;
        }
      }
      else {
        uStack_780 = *(longlong **)(param_1 + 0x140);
        FUN_1417c54d0(uStack_780[0x91],3);
        FUN_1417c54d0(uStack_780[0x91],4);
        if ((plVar34 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), cVar12 != '\0')) {
          FUN_1417c54d0(uStack_780[0x91],0,(short)plVar34[1]);
        }
        if ((plVar39 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar39 + 0x48))(plVar39), cVar12 != '\0')) {
          FUN_1417c54d0(uStack_780[0x91],1,(short)plVar39[1]);
        }
        if ((plVar21 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 != '\0')) {
          FUN_1417c54d0(uStack_780[0x91],2,(short)plVar21[1]);
        }
        if ((plVar34 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), cVar12 != '\0')) {
          FUN_1417c6940(uStack_790,0,*(undefined2 *)((longlong)plVar34 + 0x2e));
          cVar12 = FUN_1417c5460(uStack_790,0,plVar34);
          if (cVar12 != '\0') {
            plVar35 = *(longlong **)(*(longlong *)(uStack_790 + 0x1a0) + 0x1a0);
            (**(code **)(*plVar35 + 0x108))(plVar35,0);
          }
        }
        if ((plVar39 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar39 + 0x48))(plVar39), cVar12 != '\0')) {
          FUN_1417c6940(uStack_790,1,*(undefined2 *)((longlong)plVar39 + 0x2e));
          cVar12 = FUN_1417c5460(uStack_790,1,plVar39);
          if (cVar12 != '\0') {
            plVar35 = *(longlong **)(*(longlong *)(uStack_790 + 0x1a8) + 0x1a0);
            (**(code **)(*plVar35 + 0x108))(plVar35,0);
          }
        }
        if ((plVar21 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 != '\0')) {
          FUN_1417c6940(uStack_790,2,*(undefined2 *)((longlong)plVar21 + 0x2e));
          cVar12 = FUN_1417c5460(uStack_790,2,plVar21);
          if (cVar12 != '\0') {
            plVar35 = *(longlong **)(*(longlong *)(uStack_790 + 0x1b0) + 0x1a0);
            (**(code **)(*plVar35 + 0x108))(plVar35,0);
          }
        }
        if (((plVar34 == (longlong *)0x0) ||
            (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), uVar41 = extraout_XMM0_Da_01,
            cVar12 == '\0')) &&
           ((plVar39 == (longlong *)0x0 ||
            (cVar12 = (**(code **)(*plVar39 + 0x48))(plVar39), uVar41 = extraout_XMM0_Da_02,
            cVar12 == '\0')))) {
          if (plVar21 != (longlong *)0x0) {
            cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21);
            uVar41 = extraout_XMM0_Da_03;
            if (cVar12 != '\0') goto LAB_141b859fe;
          }
        }
        else {
LAB_141b859fe:
          plStack_768 = (longlong *)0x0;
          lStack_760 = 0;
          plStack_768 = (longlong *)FUN_140010f60(uVar41,0,0);
          uStack_790 = 0;
          uStack_780 = (longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1a0);
          plStack_718 = uStack_780;
          do {
            plVar35 = plStack_768;
            plStack_728 = *(longlong **)(*uStack_780 + 0x1a0);
            plStack_710 = (longlong *)plStack_768[1];
            lVar22 = FUN_140013450(*uStack_780,plStack_768,plStack_710);
            if (lStack_760 == 0xaaaaaaaaaaaaaa9) {
              FUN_141227b78(&UNK_142575aa0);
              goto LAB_141b8784a;
            }
            lStack_760 = lStack_760 + 1;
            plVar35[1] = lVar22;
            *plStack_710 = lVar22;
            uStack_790 = uStack_790 + 1;
            uStack_780 = uStack_780 + 1;
          } while (uStack_790 < 5);
          FUN_1416602f0(&plStack_768);
          lVar22 = 5;
          plVar35 = plStack_718;
          do {
            (**(code **)(**(longlong **)(*plVar35 + 0x1a0) + 0x218))();
            plVar39 = plStack_768;
            plVar35 = plVar35 + 1;
            lVar22 = lVar22 + -1;
          } while (lVar22 != 0);
          plVar35 = (longlong *)*plStack_768;
          *plStack_768 = (longlong)plStack_768;
          plStack_768[1] = (longlong)plStack_768;
          while (plVar35 != plVar39) {
            plVar5 = (longlong *)*plVar35;
            lVar22 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar22 + 0x28) + 0x58))
                      (*(longlong **)(lVar22 + 0x28),plVar35);
            plVar35 = plVar5;
            param_1 = lStack_740;
          }
          lVar22 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar22 + 0x28) + 0x58))
                    (*(longlong **)(lVar22 + 0x28),plStack_768);
        }
        uStack_790 = *(longlong *)(param_1 + 0x140);
        uVar20 = *(undefined8 *)(uStack_790 + 0x488);
        uVar19 = FUN_14000f410();
        iVar17 = FUN_141ec1f90(uVar19,uVar20);
        lVar22 = uStack_790;
        if (iVar17 == 0) {
          (**(code **)(**(longlong **)(uStack_790 + 0x488) + 0x48))();
        }
        lVar22 = *(longlong *)(lVar22 + 0x488);
        if (*(longlong **)(lVar22 + 0x2f8) == (longlong *)0x0) {
LAB_141b85bac:
          plStack_768 = (longlong *)((ulonglong)plStack_768 & 0xffffffff00000000);
        }
        else {
          cVar12 = (**(code **)(**(longlong **)(lVar22 + 0x2f8) + 0x48))();
          plStack_768 = (longlong *)CONCAT44(plStack_768._4_4_,1);
          if (cVar12 == '\0') goto LAB_141b85bac;
        }
        if (*(longlong **)(lVar22 + 0x2f8) == (longlong *)0x0) {
LAB_141b85bcf:
          uStack_780 = (longlong *)((ulonglong)uStack_780 & 0xffffffff00000000);
        }
        else {
          cVar12 = (**(code **)(**(longlong **)(lVar22 + 0x2f8) + 0x48))();
          uStack_780 = (longlong *)CONCAT44(uStack_780._4_4_,1);
          if (cVar12 == '\0') goto LAB_141b85bcf;
        }
        lVar33 = FUN_14000f740();
        plVar35 = *(longlong **)(*(longlong *)(lVar22 + 0x1b8) + 0x1a0);
        if (*(int *)(lVar33 + 8) == 4) {
          (**(code **)(*plVar35 + 0x108))(plVar35,0);
        }
        else {
          (**(code **)(*plVar35 + 0x108))(plVar35,(ulonglong)plStack_768 & 0xffffffff);
          if ((int)uStack_780 != 0) {
            FUN_1417c5f30(lVar22,3);
          }
          lVar33 = FUN_14000f740();
          if (*(int *)(lVar33 + 8) == 4) {
            FUN_141ede800(lVar22);
          }
        }
        *(undefined8 *)(lVar22 + 0x2f8) = 0;
        uStack_790 = *(longlong *)(param_1 + 0x140);
        uVar20 = *(undefined8 *)(uStack_790 + 0x488);
        uVar19 = FUN_14000f410();
        iVar17 = FUN_141ec1f90(uVar19,uVar20);
        lVar22 = uStack_790;
        if (iVar17 == 0) {
          (**(code **)(**(longlong **)(uStack_790 + 0x488) + 0x48))();
        }
        lVar22 = *(longlong *)(lVar22 + 0x488);
        if (*(longlong **)(lVar22 + 0x300) == (longlong *)0x0) {
LAB_141b85c90:
          uStack_780 = (longlong *)((ulonglong)uStack_780 & 0xffffffff00000000);
        }
        else {
          cVar12 = (**(code **)(**(longlong **)(lVar22 + 0x300) + 0x48))();
          uStack_780 = (longlong *)CONCAT44(uStack_780._4_4_,1);
          if (cVar12 == '\0') goto LAB_141b85c90;
        }
        if (*(longlong **)(lVar22 + 0x300) == (longlong *)0x0) {
LAB_141b85cb3:
          plStack_768 = (longlong *)((ulonglong)plStack_768 & 0xffffffff00000000);
        }
        else {
          cVar12 = (**(code **)(**(longlong **)(lVar22 + 0x300) + 0x48))();
          plStack_768 = (longlong *)CONCAT44(plStack_768._4_4_,1);
          if (cVar12 == '\0') goto LAB_141b85cb3;
        }
        lVar33 = FUN_14000f740();
        plVar35 = *(longlong **)(*(longlong *)(lVar22 + 0x1c0) + 0x1a0);
        if (*(int *)(lVar33 + 8) == 4) {
          (**(code **)(*plVar35 + 0x108))(plVar35,0);
        }
        else {
          (**(code **)(*plVar35 + 0x108))(plVar35,(ulonglong)uStack_780 & 0xffffffff);
          if ((int)plStack_768 != 0) {
            FUN_1417c5f30(lVar22,4);
          }
          lVar33 = FUN_14000f740();
          if (*(int *)(lVar33 + 8) == 4) {
            FUN_141ede800(lVar22);
          }
        }
        *(undefined8 *)(lVar22 + 0x300) = 0;
        uStack_7b8._0_4_ = (uint)*(byte *)(param_1 + 0x14a);
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),0,plVar34);
        plVar39 = plStack_758;
        uStack_7b8._0_4_ = (uint)*(byte *)(param_1 + 0x14a);
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),1,plStack_758);
        uStack_7b8 = CONCAT44(uStack_7b8._4_4_,(uint)*(byte *)(param_1 + 0x14a));
        FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),2);
        if ((plStack_750 != (longlong *)0x0) &&
           (cVar12 = (**(code **)(*plStack_750 + 0x48))(), cVar12 != '\0')) {
          if (plStack_750 != plVar34) {
            if (plStack_750 != plVar39) {
              if ((plStack_750 == plVar21) &&
                 (lVar22 = *(longlong *)
                            (*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8),
                 lVar22 != 0)) {
                uVar20 = 2;
                goto LAB_141b85e01;
              }
              goto LAB_141b85e06;
            }
            lVar22 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8);
            if (lVar22 == 0) goto LAB_141b85e06;
            uVar20 = 1;
            goto LAB_141b85e01;
          }
          lVar22 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8);
          if (lVar22 != 0) {
            uVar20 = 0;
            goto LAB_141b85e01;
          }
        }
      }
LAB_141b85e06:
      if ((((plVar34 == (longlong *)0x0) ||
           (cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34), cVar12 == '\0')) &&
          ((plVar39 == (longlong *)0x0 ||
           (cVar12 = (**(code **)(*plVar39 + 0x48))(plVar39), cVar12 == '\0')))) &&
         ((plVar21 == (longlong *)0x0 ||
          (cVar12 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar12 == '\0')))) {
        bVar40 = false;
      }
      else {
        bVar40 = true;
      }
      plVar34 = plStack_6f8;
      if (((*(char *)(param_1 + 0x14a) != '\0') && (bVar40)) &&
         (*(undefined1 *)(param_1 + 0x14a) = 0, *(char *)(param_1 + 0x148) != '\0')) {
        *(undefined1 *)(param_1 + 0x14b) = 1;
      }
      FUN_1400adf90(&plStack_6f8,plStack_6f8[1]);
      plVar21 = plStack_6f8;
      plStack_6f8[1] = (longlong)plVar34;
      *plStack_6f8 = (longlong)plVar34;
      plStack_6f8[2] = (longlong)plVar34;
      plStack_6f0 = (longlong *)0x0;
      lVar22 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar22 + 0x28) + 0x58))(*(longlong **)(lVar22 + 0x28),plVar21);
      psVar25 = psStack_748;
    }
    else {
      DAT_142e99c87 = '\0';
    }
  }
  psVar32 = (short *)(lVar38 + 0x166);
  if (((*(char *)(param_1 + 0x149) != '\0') && (*(char *)(param_1 + 0x14b) != '\0')) &&
     (*(char *)(param_1 + 0x14c) == '\0')) {
    *(undefined2 *)(param_1 + 0x14b) = 0x100;
    *(undefined1 *)(param_1 + 0x149) = 0;
    goto LAB_141b87808;
  }
  if ((*(char *)(param_1 + 0x148) != '\0') && (*(char *)(param_1 + 0x14c) != '\0')) {
    *(undefined1 *)(param_1 + 0x148) = 0;
    *(undefined1 *)(param_1 + 0x14c) = 0;
  }
  plVar34 = plVar28;
  if ((lStack_730 != 0) && (plVar21 = plVar28, *(short *)(lStack_730 + 0x12) != -1)) {
    do {
      if (*(char *)(param_1 + 0x538c + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x538c + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a0 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b4 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b4 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a0 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x538d + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x538d + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a1 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b5 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b5 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a1 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x538e + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x538e + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a2 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b6 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b6 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a2 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x538f + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x538f + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a3 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b7 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b7 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a3 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5390 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5390 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a4 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b8 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b8 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a4 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5391 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5391 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a5 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53b9 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53b9 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a5 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5392 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5392 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a6 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53ba + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53ba + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a6 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5393 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5393 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a7 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53bb + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53bb + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a7 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5394 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5394 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a8 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53bc + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53bc + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a8 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5395 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5395 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53a9 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53bd + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53bd + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53a9 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5396 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5396 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53aa + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53be + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53be + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53aa + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5397 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5397 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53ab + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53bf + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53bf + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53ab + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5398 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5398 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53ac + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c0 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c0 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53ac + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x5399 + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x5399 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53ad + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c1 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c1 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53ad + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x539a + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x539a + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53ae + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c2 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c2 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53ae + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x539b + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x539b + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53af + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c3 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c3 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53af + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x539c + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x539c + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53b0 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c4 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c4 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53b0 + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x539d + (longlong)plVar21) != '\0') {
        *(undefined1 *)(param_1 + 0x539d + (longlong)plVar21) = 0;
      }
      if (*(char *)(param_1 + 0x53b1 + (longlong)plVar21) == '\0') {
        if (*(char *)(param_1 + 0x53c5 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c5 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x53b1 + (longlong)plVar21) = 0;
      }
      if (*(char *)((longlong)plVar21 + param_1 + 0x539e) != '\0') {
        *(undefined1 *)((longlong)plVar21 + param_1 + 0x539e) = 0;
      }
      if (*(char *)((longlong)plVar21 + param_1 + 0x53b2) == '\0') {
        if (*(char *)(param_1 + 0x53c6 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c6 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)((longlong)plVar21 + param_1 + 0x53b2) = 0;
      }
      if (*(char *)((longlong)plVar21 + param_1 + 0x539f) != '\0') {
        *(undefined1 *)((longlong)plVar21 + param_1 + 0x539f) = 0;
      }
      if (*(char *)((longlong)plVar21 + param_1 + 0x53b3) == '\0') {
        if (*(char *)(param_1 + 0x53c7 + (longlong)plVar21) != '\0') {
          *(undefined1 *)(param_1 + 0x53c7 + (longlong)plVar21) = 0;
        }
      }
      else {
        *(undefined1 *)((longlong)plVar21 + param_1 + 0x53b3) = 0;
      }
      plVar21 = (longlong *)((longlong)plVar21 + 0x14);
    } while ((longlong)plVar21 < 0x14);
  }
  do {
    cVar12 = func_0x0001405b1de0();
    if (cVar12 != '\0') break;
    FUN_141b840d0(param_1,psVar25[-5]);
    if (psVar25[-5] == 0x26) {
      cStack_788 = '\x01';
      if (*psVar25 < 1) {
        uStack_778 = 0;
      }
      else {
        uStack_778 = (int)*psVar25 - 1;
      }
    }
    plVar34 = (longlong *)((longlong)plVar34 + 1);
    psVar25 = psVar25 + 1;
  } while ((longlong)plVar34 < 5);
  lVar22 = lStack_730;
  if (*(char *)(param_1 + 0x5154) != '\0') goto LAB_141b87808;
  if (((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
     ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) goto LAB_141b87800;
  if (*(short *)(lVar38 + 0x162) == -1) {
    lVar33 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
    if (((lStack_730 != 0) && (iVar17 = FUN_1417c1290(), lVar3 = _DAT_142e98bc8, iVar17 == 0)) &&
       (sVar13 = *(short *)(lVar22 + 0x10), sVar13 != 0)) {
      sVar1 = *(short *)(lVar38 + 0x15e);
      if (sVar1 != -1) {
        if (sVar1 == 0) {
          sVar13 = *(short *)(lVar38 + 0x152);
        }
        else if (sVar1 == 1) {
          sVar13 = *(short *)(lVar38 + 0x156);
        }
        else {
          sVar13 = *(short *)(lVar38 + 0x15a);
        }
      }
      uVar26 = FUN_141b45c10((int)sVar13,uStack_798);
      if ((ushort)(uVar26 - 1) < 0x1450) {
        plVar28 = *(longlong **)(lVar3 + 0x21bdf0 + (ulonglong)(uVar26 & 0xffff) * 8);
      }
      if (lVar33 != 0) {
        cVar12 = FUN_141b83370(uVar26 - 1,(int)*(short *)(lVar38 + 0x160));
        if (cVar12 == '\0') {
          if ((plVar28 == (longlong *)0x0) ||
             (cVar12 = (**(code **)(*plVar28 + 0x48))(plVar28), cVar12 == '\0')) goto LAB_141b87780;
          uVar20 = FUN_141713db0(plVar28);
        }
        else {
          uVar20 = FUN_141b83290();
        }
        FUN_1417204c0(lVar33 + 0x220,uVar20,0x32);
      }
    }
  }
  else {
    if (*(int *)(param_1 + 0x5170) != -1) {
      plStack_7a8 = (longlong *)((ulonglong)plStack_7a8 & 0xffffffffffffff00);
      uStack_7b0 = 1;
      uStack_7b8 = CONCAT44(uStack_7b8._4_4_,_DAT_1427aade4);
      FUN_1415678c0(_DAT_142e99738 + 0x50);
    }
    lVar22 = FUN_14000f740();
    uVar41 = extraout_XMM0_Da_04;
    if ((*(int *)(lVar22 + 8) == 4) ||
       (lVar22 = FUN_14000f740(), uVar41 = extraout_XMM0_Da_05, *(uint *)(lVar22 + 8) < 2)) {
      if (0 < *(short *)(lVar38 + 0x150)) {
        FUN_141d11920(uVar41,(int)*(short *)(lVar38 + 0x150));
      }
      FUN_140596290(200);
      *(undefined4 *)(param_1 + 0x148) = 0;
      *(undefined1 *)(param_1 + 0x14c) = 0;
    }
    lVar22 = _DAT_142e99738;
    uVar11 = (ulonglong)plStack_768 >> 0x20;
    plStack_768 = (longlong *)((ulonglong)plStack_768 & 0xffffffff00000000);
    if (*(int *)(lVar38 + 0x19c) == 0) {
      if (0 < *(short *)(lVar38 + 0x164)) {
        FUN_141b45c10((int)*(short *)(lVar38 + 0x17c),uStack_798);
        FUN_141b45c10((int)*(short *)(lVar38 + 0x17a),uStack_798);
        if (cStack_788 == '\0') {
          uStack_7b8 = CONCAT44(uStack_7b8._4_4_,0xffffffff);
        }
        else {
          uStack_7b8 = CONCAT44(uStack_7b8._4_4_,uStack_778);
        }
        uVar41 = FUN_141567d60(lVar22,*(undefined2 *)(lVar38 + 0x164));
        plStack_768 = (longlong *)CONCAT44(plStack_768._4_4_,uVar41);
      }
    }
    else {
      plStack_768 = (longlong *)CONCAT44((int)uVar11,*(int *)(lVar38 + 0x19c));
      FUN_141545450(_DAT_142e99738 + 0xa00);
    }
    lVar22 = *(longlong *)(param_1 + 0x140);
    if (*(longlong *)(lVar22 + 0x488) != 0) {
      *(undefined4 *)(*(longlong *)(lVar22 + 0x488) + 0x210) = 1;
      FUN_1417c5810();
      lVar22 = *(longlong *)(param_1 + 0x140);
    }
    lVar22 = *(longlong *)(lVar22 + 0x488);
    (**(code **)(**(longlong **)(lVar22 + 0x1e0) + 0x108))(*(longlong **)(lVar22 + 0x1e0),1);
    plVar36 = *(longlong **)(*(longlong *)(lVar22 + 0x1e0) + 0x1a0);
    (**(code **)(*plVar36 + 0x108))(plVar36,1);
    FUN_1417c5810(lVar22);
    psVar32 = psStack_708;
    lVar38 = lStack_720;
    lVar33 = _DAT_142e98bc8;
    lVar22 = _DAT_142c643a0;
    plVar34 = _DAT_142c0a268;
    bVar40 = false;
    bVar9 = false;
    bVar7 = false;
    plVar21 = plVar28;
    plVar36 = plVar28;
    plVar35 = plVar28;
    plVar39 = plVar28;
    do {
      uVar18 = (uint)plVar21;
      uVar26 = (uint)plVar28;
      uVar37 = (uint)plVar35;
      if (*(char *)(param_1 + 0x538c + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37;
      }
      if (*(char *)(param_1 + 0x53a0 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar18 = uVar37;
      }
      if (*(char *)(param_1 + 0x53b4 + (longlong)plVar36) == '\0') {
        uVar29 = (uint)plVar39;
      }
      else {
        bVar7 = true;
        uVar29 = uVar37;
      }
      if (*(char *)(param_1 + 0x538d + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 1;
      }
      bVar8 = true;
      uVar30 = uVar37 + 1;
      if (*(char *)(param_1 + 0x53a1 + (longlong)plVar36) == '\0') {
        uVar30 = uVar18;
        bVar8 = bVar9;
      }
      if (*(char *)(param_1 + 0x53b5 + (longlong)plVar36) != '\0') {
        bVar7 = true;
        uVar29 = uVar37 + 1;
      }
      if (*(char *)(param_1 + 0x538e + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 2;
      }
      if (*(char *)(param_1 + 0x53a2 + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar30 = uVar37 + 2;
      }
      if (*(char *)(param_1 + 0x53b6 + (longlong)plVar36) != '\0') {
        bVar7 = true;
        uVar29 = uVar37 + 2;
      }
      if (*(char *)(param_1 + 0x538f + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 3;
      }
      uVar31 = uVar37 + 3;
      bVar9 = true;
      bVar10 = true;
      uVar18 = uVar31;
      if (*(char *)(param_1 + 0x53a3 + (longlong)plVar36) == '\0') {
        uVar18 = uVar30;
        bVar10 = bVar8;
      }
      if (*(char *)(param_1 + 0x53b7 + (longlong)plVar36) == '\0') {
        uVar31 = uVar29;
        bVar9 = bVar7;
      }
      bVar8 = true;
      bVar7 = true;
      if (*(char *)(param_1 + 0x5390 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 4;
      }
      if (*(char *)(param_1 + 0x53a4 + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 4;
      }
      if (*(char *)(param_1 + 0x53b8 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar31 = uVar37 + 4;
      }
      uVar29 = uVar37 + 5;
      if (*(char *)(param_1 + 0x5391 + (longlong)plVar36) == '\0') {
        uVar29 = uVar26;
        bVar8 = bVar40;
      }
      if (*(char *)(param_1 + 0x53a5 + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 5;
      }
      if (*(char *)(param_1 + 0x53b9 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar31 = uVar37 + 5;
      }
      if (*(char *)(param_1 + 0x5392 + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 6;
      }
      if (*(char *)(param_1 + 0x53a6 + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 6;
      }
      if (*(char *)(param_1 + 0x53ba + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar31 = uVar37 + 6;
      }
      if (*(char *)(param_1 + 0x5393 + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 7;
      }
      uVar26 = uVar37 + 7;
      bVar40 = bVar7;
      if (*(char *)(param_1 + 0x53a7 + (longlong)plVar36) == '\0') {
        uVar26 = uVar18;
        bVar40 = bVar10;
      }
      if (*(char *)(param_1 + 0x53bb + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar31 = uVar37 + 7;
      }
      if (*(char *)(param_1 + 0x5394 + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 8;
      }
      uVar18 = uVar37 + 8;
      if (*(char *)(param_1 + 0x53a8 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar18;
      }
      bVar10 = bVar7;
      if (*(char *)(param_1 + 0x53bc + (longlong)plVar36) == '\0') {
        uVar18 = uVar31;
        bVar10 = bVar9;
      }
      if (*(char *)(param_1 + 0x5395 + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 9;
      }
      if (*(char *)(param_1 + 0x53a9 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 9;
      }
      if (*(char *)(param_1 + 0x53bd + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 9;
      }
      uVar30 = uVar37 + 10;
      bVar9 = bVar7;
      if (*(char *)(param_1 + 0x5396 + (longlong)plVar36) == '\0') {
        uVar30 = uVar29;
        bVar9 = bVar8;
      }
      if (*(char *)(param_1 + 0x53aa + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 10;
      }
      if (*(char *)(param_1 + 0x53be + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 10;
      }
      if (*(char *)(param_1 + 0x5397 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0xb;
      }
      uVar29 = uVar37 + 0xb;
      bVar8 = bVar7;
      if (*(char *)(param_1 + 0x53ab + (longlong)plVar36) == '\0') {
        uVar29 = uVar26;
        bVar8 = bVar40;
      }
      if (*(char *)(param_1 + 0x53bf + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 0xb;
      }
      if (*(char *)(param_1 + 0x5398 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0xc;
      }
      uVar26 = uVar37 + 0xc;
      if (*(char *)(param_1 + 0x53ac + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar26;
      }
      bVar40 = bVar7;
      if (*(char *)(param_1 + 0x53c0 + (longlong)plVar36) == '\0') {
        uVar26 = uVar18;
        bVar40 = bVar10;
      }
      if (*(char *)(param_1 + 0x5399 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0xd;
      }
      if (*(char *)(param_1 + 0x53ad + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 0xd;
      }
      if (*(char *)(param_1 + 0x53c1 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 0xd;
      }
      uVar18 = uVar37 + 0xe;
      bVar10 = bVar7;
      if (*(char *)(param_1 + 0x539a + (longlong)plVar36) == '\0') {
        uVar18 = uVar30;
        bVar10 = bVar9;
      }
      if (*(char *)(param_1 + 0x53ae + (longlong)plVar36) != '\0') {
        bVar8 = true;
        uVar29 = uVar37 + 0xe;
      }
      if (*(char *)(param_1 + 0x53c2 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 0xe;
      }
      if (*(char *)(param_1 + 0x539b + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 0xf;
      }
      uVar30 = uVar37 + 0xf;
      bVar9 = bVar7;
      if (*(char *)(param_1 + 0x53af + (longlong)plVar36) == '\0') {
        uVar30 = uVar29;
        bVar9 = bVar8;
      }
      if (*(char *)(param_1 + 0x53c3 + (longlong)plVar36) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 0xf;
      }
      if (*(char *)(param_1 + 0x539c + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 0x10;
      }
      uVar29 = uVar37 + 0x10;
      if (*(char *)(param_1 + 0x53b0 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar30 = uVar29;
      }
      if (*(char *)(param_1 + 0x53c4 + (longlong)plVar36) == '\0') {
        uVar29 = uVar26;
        bVar7 = bVar40;
      }
      if (*(char *)(param_1 + 0x539d + (longlong)plVar36) != '\0') {
        bVar10 = true;
        uVar18 = uVar37 + 0x11;
      }
      if (*(char *)(param_1 + 0x53b1 + (longlong)plVar36) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0x11;
      }
      if (*(char *)(param_1 + 0x53c5 + (longlong)plVar36) != '\0') {
        bVar7 = true;
        uVar29 = uVar37 + 0x11;
      }
      uVar26 = uVar37 + 0x12;
      bVar40 = true;
      if (*(char *)((longlong)plVar36 + param_1 + 0x539e) == '\0') {
        uVar26 = uVar18;
        bVar40 = bVar10;
      }
      if (*(char *)((longlong)plVar36 + param_1 + 0x53b2) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0x12;
      }
      if (*(char *)((longlong)plVar36 + param_1 + 0x53c6) != '\0') {
        bVar7 = true;
        uVar29 = uVar37 + 0x12;
      }
      if (*(char *)((longlong)plVar36 + param_1 + 0x539f) != '\0') {
        bVar40 = true;
        uVar26 = uVar37 + 0x13;
      }
      plVar28 = (longlong *)(ulonglong)uVar26;
      if (*(char *)((longlong)plVar36 + param_1 + 0x53b3) != '\0') {
        bVar9 = true;
        uVar30 = uVar37 + 0x13;
      }
      plVar21 = (longlong *)(ulonglong)uVar30;
      if (*(char *)((longlong)plVar36 + param_1 + 0x53c7) != '\0') {
        bVar7 = true;
        uVar29 = uVar37 + 0x13;
      }
      plVar39 = (longlong *)(ulonglong)uVar29;
      plVar35 = (longlong *)(ulonglong)(uVar37 + 0x14);
      plVar36 = (longlong *)((longlong)plVar36 + 0x14);
    } while ((int)(uVar37 + 0x14) < 0x14);
    uStack_790 = CONCAT44(uStack_790._4_4_,uVar30);
    uStack_780 = (longlong *)CONCAT44(uStack_780._4_4_,uVar26);
    lVar3 = lStack_720 + 0x150;
    uStack_778 = (uint)(*(short *)(lStack_720 + 0x16a) == 0x27 ||
                       (*(short *)(lStack_720 + 0x168) == 0x27 || *psStack_708 == 0x27));
    if (*(short *)(lStack_720 + 0x16c) == 0x27) {
      uStack_778 = 1;
    }
    if (*(short *)(lStack_720 + 0x16e) == 0x27) {
      uStack_778 = 1;
    }
    plVar28 = (longlong *)0x0;
    plVar36 = (longlong *)0x0;
    if (bVar40) {
      plStack_6f8 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        puVar23 = (uint *)FUN_1417d9cd0(0x142c64398,0x133,0);
        plStack_6f8 = (longlong *)
                      ((ulonglong)*puVar23 + lVar22 + (ulonglong)*(uint *)(lVar22 + 0x10));
      }
      if (((*(char *)(lVar22 + 0xc) == '\x01') && (lVar22 != 0)) &&
         (*(char *)(lVar22 + 0x14) == '\0')) {
        puVar23 = (uint *)FUN_1417d9cd0(0x142c64398,0x134,0);
        plVar34 = (longlong *)((ulonglong)*puVar23 + lVar22 + (ulonglong)*(uint *)(lVar22 + 0x10));
      }
      plStack_6f0 = plVar34;
      uVar20 = FUN_14171cec0(&DAT_142c64650,uStack_770);
      uVar19 = FUN_140014c70();
      uStack_7b8 = uVar20;
      FUN_140014c50(uVar19,alStack_6d8,0x2000,&UNK_14209de84);
      lVar22 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
      fVar42 = 0.0;
      uStack_790 = 0;
      if ((lVar22 != 0) &&
         (lVar33 = *(longlong *)(*(longlong *)(lVar22 + 0x1e0) + 0x1a8), lVar33 != 0)) {
        fVar43 = 0.0;
        uStack_790 = 0;
        plVar36 = plVar28;
        do {
          if (0x1d < (int)plVar36) break;
          fVar42 = fVar42 + *(float *)(lVar33 + 0x20);
          fVar43 = fVar43 + *(float *)(lVar33 + 0x24);
          uStack_790 = CONCAT44(fVar43,fVar42);
          lVar33 = *(longlong *)(lVar33 + 8);
          plVar36 = (longlong *)(ulonglong)((int)plVar36 + 1);
        } while (lVar33 != 0);
      }
      FUN_141b82b70(param_1,lVar3);
      plStack_7a8 = &uStack_790;
      if (lVar22 == 0) {
        plStack_7a8 = plVar28;
      }
      uStack_7b8 = 0;
      iVar17 = FUN_1417d8a00(&plStack_6f8,2,alStack_6d8,*(undefined8 *)(param_1 + 0x140));
      if (iVar17 == 0) {
        *(undefined1 *)((longlong)(int)uStack_780 + 0x5364 + param_1) = 1;
        *(undefined1 *)(param_1 + 0x54b8) = 1;
        *(char *)(param_1 + 0x54b9) = (char)uStack_780;
        *(undefined4 *)(_DAT_142ea65b8 + 0x130 + ((ulonglong)uStack_780 & 0xffffffff) * 4) = 1;
        plVar36 = plVar28;
        if ((char)uStack_778 != '\0') {
          lVar22 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
          uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x17c),uStack_798);
          if (uVar16 == 0) {
            uVar16 = *(ushort *)(lVar22 + 8);
            if ((ushort)(uVar16 - 1) < 0x1450) {
              uVar20 = 0x59;
              plVar34 = (longlong *)0x0;
              plVar36 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
            }
            else {
              uVar20 = 0x59;
              plVar34 = (longlong *)0x0;
            }
          }
          else {
            uVar2 = *(ushort *)(lVar22 + 8);
            if ((ushort)(uVar2 - 1) < 0x1450) {
              plVar36 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
            }
            plVar34 = plVar28;
            if ((ushort)(uVar16 - 1) < 0x1450) {
              plVar34 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
            }
            uVar20 = 0x97;
          }
          uStack_7b0 = uStack_7b0 & 0xffffff00;
          uStack_7b8 = CONCAT44(uStack_7b8._4_4_,0xffffffff);
          FUN_1415689c0(_DAT_142e99738,uVar20,plVar36,plVar34);
          FUN_1417c3410(*(undefined8 *)(param_1 + 0x140),300);
          plVar36 = plVar28;
        }
      }
      else {
        *(undefined1 *)((longlong)(int)uStack_780 + 0x5378 + param_1) = 1;
        *(undefined1 *)(param_1 + 0x54b8) = 1;
        *(char *)(param_1 + 0x54b9) = (char)uStack_780;
        *(undefined4 *)(_DAT_142ea65b8 + 0x130 + ((ulonglong)uStack_780 & 0xffffffff) * 4) = 2;
        plVar36 = plVar28;
        if ((char)uStack_778 != '\0') {
          lVar22 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
          uVar16 = FUN_141b45c10((int)*(short *)(lVar38 + 0x17c),uStack_798);
          if (uVar16 == 0) {
            uVar16 = *(ushort *)(lVar22 + 8);
            if ((ushort)(uVar16 - 1) < 0x1450) {
              uVar20 = 0x5c;
              plVar34 = (longlong *)0x0;
              plVar36 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
            }
            else {
              uVar20 = 0x5c;
              plVar34 = (longlong *)0x0;
            }
          }
          else {
            uVar2 = *(ushort *)(lVar22 + 8);
            if ((ushort)(uVar2 - 1) < 0x1450) {
              plVar36 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar2 * 8);
            }
            plVar34 = plVar28;
            if ((ushort)(uVar16 - 1) < 0x1450) {
              plVar34 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar16 * 8);
            }
            uVar20 = 0x98;
          }
          uStack_7b0 = uStack_7b0 & 0xffffff00;
          uStack_7b8 = CONCAT44(uStack_7b8._4_4_,0xffffffff);
          FUN_1415689c0(_DAT_142e99738,uVar20,plVar36,plVar34);
          FUN_1417c3410(*(undefined8 *)(param_1 + 0x140),300);
          plVar36 = plVar28;
        }
      }
    }
    else {
      plVar34 = plVar28;
      if (bVar9) {
        iVar17 = *(int *)(param_1 + 0x5150) + 1;
        if (iVar17 < 0x100) {
          FUN_141b82b70(param_1,(longlong)iVar17 * 0x50 + 0x150 + param_1);
        }
        lVar22 = (longlong)(int)uStack_790;
        uVar41 = FUN_141b83040(param_1,*(undefined4 *)(param_1 + 0x53c8 + lVar22 * 4));
        uVar20 = FUN_14171cec0(&DAT_142c64650,uVar41);
        FUN_141720190(alStack_6d8,uVar20);
        iVar17 = *(int *)(param_1 + 0x5150) + 2;
        if (iVar17 < 0x100) {
          FUN_141b82b70(param_1,(longlong)iVar17 * 0x50 + 0x150 + param_1);
        }
        uVar41 = FUN_141b83040(param_1,*(undefined4 *)(param_1 + 0x5418 + lVar22 * 4));
        uVar20 = FUN_14171cec0(&DAT_142c64650,uVar41);
        FUN_141720190(alStack_4a8,uVar20);
        plStack_6f0 = alStack_4a8;
        if ((*psVar32 == 0x19) && (-1 < *psStack_748)) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*psStack_748;
        }
        if ((*(short *)(lVar38 + 0x168) == 0x19) && (-1 < *(short *)(lVar38 + 0x172))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x172);
        }
        if ((*(short *)(lVar38 + 0x16a) == 0x19) && (-1 < *(short *)(lVar38 + 0x174))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x174);
        }
        if ((*(short *)(lVar38 + 0x16c) == 0x19) && (-1 < *(short *)(lVar38 + 0x176))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x176);
        }
        if ((*(short *)(lVar38 + 0x16e) == 0x19) && (-1 < *(short *)(lVar38 + 0x178))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x178);
        }
        lStack_720 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
        fVar42 = 0.0;
        uStack_780 = (longlong *)0x0;
        if ((lStack_720 != 0) &&
           (lVar33 = *(longlong *)(*(longlong *)(lStack_720 + 0x1e0) + 0x1a8), lVar33 != 0)) {
          fVar43 = 0.0;
          uStack_780 = (longlong *)0x0;
          plVar21 = plVar28;
          do {
            if (0x1d < (int)plVar21) break;
            fVar42 = fVar42 + *(float *)(lVar33 + 0x20);
            fVar43 = fVar43 + *(float *)(lVar33 + 0x24);
            uStack_780 = (longlong *)CONCAT44(fVar43,fVar42);
            lVar33 = *(longlong *)(lVar33 + 8);
            plVar21 = (longlong *)(ulonglong)((int)plVar21 + 1);
          } while (lVar33 != 0);
        }
        plStack_6f8 = alStack_6d8;
        FUN_141b82b70(param_1,lVar3);
        uVar20 = FUN_14171cec0(&DAT_142c64650,uStack_770);
        plStack_7a8 = &uStack_780;
        if (lStack_720 == 0) {
          plStack_7a8 = plVar28;
        }
        uStack_7b8 = 0;
        iVar17 = FUN_1417d8a00(&plStack_6f8,2,uVar20,*(undefined8 *)(param_1 + 0x140));
        lVar33 = _DAT_142ea65b8;
        if (iVar17 == 0) {
          *(undefined1 *)(lVar22 + 0x5328 + param_1) = 1;
          *(undefined2 *)(param_1 + 0x54b8) = 0xff01;
          *(undefined4 *)(lVar33 + 0x130 + (longlong)plVar34 * 4) = 1;
          plVar36 = plVar28;
        }
        else {
          *(undefined1 *)(lVar22 + 0x533c + param_1) = 1;
LAB_141b87519:
          *(undefined2 *)(param_1 + 0x54b8) = 0xff01;
          *(undefined4 *)(lVar33 + 0x130 + (longlong)plVar34 * 4) = 2;
        }
      }
      else if (bVar7) {
        iVar17 = *(int *)(param_1 + 0x5150) + 1;
        if (iVar17 < 0x100) {
          FUN_141b82b70(param_1,(longlong)iVar17 * 0x50 + 0x150 + param_1);
        }
        lVar22 = (longlong)(int)uVar29;
        uVar41 = FUN_141b83040(param_1,*(undefined4 *)(param_1 + 0x53c8 + lVar22 * 4));
        uVar20 = FUN_14171cec0(&DAT_142c64650,uVar41);
        FUN_141720190(alStack_4a8,uVar20);
        iVar17 = *(int *)(param_1 + 0x5150) + 2;
        if (iVar17 < 0x100) {
          FUN_141b82b70(param_1,(longlong)iVar17 * 0x50 + 0x150 + param_1);
        }
        uVar41 = FUN_141b83040(param_1,*(undefined4 *)(param_1 + 0x5418 + lVar22 * 4));
        uVar20 = FUN_14171cec0(&DAT_142c64650,uVar41);
        FUN_141720190(alStack_6d8,uVar20);
        iVar17 = *(int *)(param_1 + 0x5150) + 3;
        if (iVar17 < 0x100) {
          FUN_141b82b70(param_1,(longlong)iVar17 * 0x50 + 0x150 + param_1);
        }
        uVar41 = FUN_141b83040(param_1,*(undefined4 *)(param_1 + 0x5468 + lVar22 * 4));
        uVar20 = FUN_14171cec0(&DAT_142c64650,uVar41);
        FUN_141720190(auStack_278,uVar20);
        plStack_6f8 = alStack_4a8;
        puStack_6e8 = auStack_278;
        if ((*psVar32 == 0x1a) && (-1 < *psStack_748)) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*psStack_748;
        }
        if ((*(short *)(lVar38 + 0x168) == 0x1a) && (-1 < *(short *)(lVar38 + 0x172))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x172);
        }
        if ((*(short *)(lVar38 + 0x16a) == 0x1a) && (-1 < *(short *)(lVar38 + 0x174))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x174);
        }
        if ((*(short *)(lVar38 + 0x16c) == 0x1a) && (-1 < *(short *)(lVar38 + 0x176))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x176);
        }
        if ((*(short *)(lVar38 + 0x16e) == 0x1a) && (-1 < *(short *)(lVar38 + 0x178))) {
          plVar34 = (longlong *)(ulonglong)(uint)(int)*(short *)(lVar38 + 0x178);
        }
        lStack_720 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
        fVar42 = 0.0;
        uStack_790 = 0;
        if ((lStack_720 != 0) &&
           (lVar33 = *(longlong *)(*(longlong *)(lStack_720 + 0x1e0) + 0x1a8), lVar33 != 0)) {
          fVar43 = 0.0;
          uStack_790 = 0;
          plVar21 = plVar28;
          do {
            if (0x1d < (int)plVar21) break;
            fVar42 = fVar42 + *(float *)(lVar33 + 0x20);
            fVar43 = fVar43 + *(float *)(lVar33 + 0x24);
            uStack_790 = CONCAT44(fVar43,fVar42);
            lVar33 = *(longlong *)(lVar33 + 8);
            plVar21 = (longlong *)(ulonglong)((int)plVar21 + 1);
          } while (lVar33 != 0);
        }
        plStack_6f0 = alStack_6d8;
        FUN_141b82b70(param_1,lVar3);
        uVar20 = FUN_14171cec0(&DAT_142c64650,uStack_770);
        plStack_7a8 = &uStack_790;
        if (lStack_720 == 0) {
          plStack_7a8 = plVar28;
        }
        uStack_7b8 = 0;
        iVar17 = FUN_1417d8a00(&plStack_6f8,3,uVar20,*(undefined8 *)(param_1 + 0x140));
        lVar33 = _DAT_142ea65b8;
        if (iVar17 == 0) {
          *(undefined1 *)(param_1 + 0x5328 + lVar22) = 1;
          *(undefined2 *)(param_1 + 0x54b8) = 0xff01;
          *(undefined4 *)(_DAT_142ea65b8 + 0x130 + (longlong)plVar34 * 4) = 1;
        }
        else {
          if (iVar17 == 1) {
            *(undefined1 *)(param_1 + 0x533c + lVar22) = 1;
            goto LAB_141b87519;
          }
          *(undefined1 *)(param_1 + 0x5350 + lVar22) = 1;
          *(undefined2 *)(param_1 + 0x54b8) = 0xff01;
          *(undefined4 *)(lVar33 + 0x130 + (longlong)plVar34 * 4) = 3;
        }
      }
      else {
        sVar13 = *(short *)(lStack_720 + 0x160);
        sVar1 = *(short *)(lStack_720 + 0x15e);
        if (sVar1 != -1) {
          if (sVar1 == 0) {
            sVar13 = *(short *)(lStack_720 + 0x152);
          }
          else if (sVar1 == 1) {
            sVar13 = *(short *)(lStack_720 + 0x156);
          }
          else {
            sVar13 = *(short *)(lStack_720 + 0x15a);
          }
        }
        uVar16 = FUN_141b45c10((int)sVar13,uStack_798);
        if ((ushort)(uVar16 - 1) < 0x1450) {
          plVar34 = *(longlong **)(lVar33 + 0x21bdf0 + (ulonglong)uVar16 * 8);
        }
        uVar20 = FUN_1417f4470();
        uVar20 = FUN_140014490(uVar20);
        uVar19 = FUN_14171cec0(&DAT_142c64650,uStack_770);
        uVar24 = FUN_140014c70();
        uVar41 = FUN_140014c50(uVar24,uVar20,0x2000,uVar19);
        cVar12 = FUN_141b83370(uVar41,(int)*(short *)(lVar38 + 0x160));
        if (cVar12 != '\0') {
          plVar28 = (longlong *)FUN_141b83290();
        }
        if (plVar34 == (longlong *)0x0) {
          if (plVar28 == (longlong *)0x0) {
            FUN_1417d8820(0,uVar20,0,(ulonglong)plStack_768 & 0xffffffff);
            FUN_1417c2540(*(undefined8 *)(param_1 + 0x140));
            goto LAB_141b87780;
          }
LAB_141b8765f:
          uVar14 = 0;
        }
        else {
          cVar12 = (**(code **)(*plVar34 + 0x48))(plVar34);
          if (cVar12 == '\0') goto LAB_141b8765f;
          uVar14 = (undefined2)plVar34[1];
        }
        FUN_1417d8820(uVar14,uVar20,plVar28,(ulonglong)plStack_768 & 0xffffffff);
        FUN_1417c1c70(*(undefined8 *)(param_1 + 0x140),plVar34,uVar20,plVar28);
      }
    }
  }
LAB_141b87780:
  do {
    cVar12 = func_0x0001405b1de0();
    if (cVar12 != '\0') break;
    FUN_141b83e30(param_1,*psVar32,psVar32[5]);
    plVar36 = (longlong *)((longlong)plVar36 + 1);
    psVar32 = psVar32 + 1;
  } while ((longlong)plVar36 < 5);
  iVar17 = *(int *)(param_1 + 0x5150);
  *(int *)(param_1 + 0x54c0) = iVar17;
  if (*(int *)(param_1 + 0x54bc) < 0) {
    if (*(short *)(lVar38 + 0x162) != -1) {
      lVar22 = FUN_14000f740();
      if (*(int *)(lVar22 + 8) - 2U < 2) goto LAB_141b87808;
      iVar17 = *(int *)(param_1 + 0x5150);
    }
    *(int *)(param_1 + 0x5150) = iVar17 + 1;
  }
  else {
    *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x54bc);
    *(undefined4 *)(param_1 + 0x54bc) = 0xffffffff;
  }
LAB_141b87808:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_7d8);
  return;
}

