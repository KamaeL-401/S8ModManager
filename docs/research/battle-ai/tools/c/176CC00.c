
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14176cc00(longlong param_1,longlong *param_2)

{
  short sVar1;
  undefined2 uVar2;
  code *pcVar3;
  longlong *****ppppplVar4;
  longlong *plVar5;
  longlong ****pppplVar6;
  short *psVar7;
  char cVar8;
  byte bVar9;
  undefined1 uVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  short *psVar14;
  undefined **ppuVar15;
  longlong *******ppppppplVar16;
  longlong lVar17;
  longlong *******ppppppplVar18;
  longlong ******pppppplVar19;
  longlong ******pppppplVar20;
  undefined8 uVar21;
  undefined **ppuVar22;
  undefined8 unaff_RBX;
  undefined **ppuVar23;
  uint uVar24;
  undefined2 *puVar25;
  undefined1 *puVar26;
  undefined8 uVar27;
  undefined8 *puVar28;
  undefined4 uVar29;
  undefined1 auStackX_8 [8];
  undefined8 uStackX_10;
  undefined1 auStackX_18 [8];
  undefined1 auStackX_20 [8];
  undefined **ppuStack_65a8;
  longlong ******pppppplStack_65a0;
  longlong ******pppppplStack_6598;
  longlong *****ppppplStack_6590;
  longlong ******pppppplStack_6588;
  uint uStack_6580;
  uint uStack_657c;
  undefined8 uStack_6578;
  undefined8 uStack_6570;
  undefined8 *puStack_6568;
  longlong ******pppppplStack_6560;
  undefined8 uStack_6558;
  longlong ******pppppplStack_6550;
  undefined1 uStack_6548;
  undefined1 uStack_6547;
  int iStack_6540;
  int iStack_653c;
  undefined8 uStack_6538;
  undefined4 uStack_6530;
  undefined4 uStack_652c;
  undefined2 auStack_6528 [4];
  undefined8 uStack_6520;
  undefined8 uStack_6518;
  undefined **ppuStack_6508;
  undefined1 *puStack_6500;
  undefined **ppuStack_64f8;
  longlong ******pppppplStack_64f0;
  longlong ******pppppplStack_64e8;
  longlong ******pppppplStack_64e0;
  undefined1 *puStack_64d8;
  undefined1 *puStack_64d0;
  undefined ***pppuStack_64c8;
  undefined2 *puStack_64c0;
  undefined **ppuStack_64b8;
  undefined1 *puStack_64b0;
  longlong ******pppppplStack_64a8;
  longlong ******pppppplStack_64a0;
  longlong ******pppppplStack_6498;
  longlong *****ppppplStack_6490;
  undefined1 *puStack_6488;
  undefined1 *puStack_6480;
  undefined1 *puStack_6478;
  uint *puStack_6470;
  undefined8 uStack_6468;
  undefined1 *puStack_6458;
  undefined8 uStack_6450;
  undefined8 uStack_6448;
  longlong *plStack_6440;
  undefined1 auStack_6438 [56];
  undefined8 uStack_6400;
  undefined8 uStack_63f8;
  undefined4 *puStack_63f0;
  undefined4 *puStack_63e8;
  undefined1 auStack_63e0 [56];
  undefined8 uStack_63a8;
  longlong lStack_6398;
  undefined4 uStack_6390;
  undefined2 auStack_6380 [4108];
  undefined1 auStack_4368 [24];
  undefined *apuStack_4350 [7];
  undefined **ppuStack_4318;
  undefined8 uStack_4310;
  undefined8 uStack_42f8;
  undefined8 uStack_42f0;
  undefined ***pppuStack_42e8;
  undefined ***pppuStack_42e0;
  longlong *plStack_42c0;
  undefined *puStack_42b8;
  undefined8 uStack_42b0;
  undefined8 uStack_42a8;
  undefined8 uStack_42a0;
  undefined8 uStack_4298;
  longlong ******pppppplStack_4290;
  undefined ***pppuStack_4288;
  undefined **ppuStack_4280;
  undefined *puStack_4278;
  undefined **ppuStack_4270;
  undefined1 **ppuStack_4268;
  int *piStack_4260;
  longlong ******pppppplStack_4258;
  int *piStack_4250;
  longlong ******pppppplStack_4248;
  undefined **ppuStack_4240;
  undefined *puStack_4238;
  longlong ******pppppplStack_4230;
  undefined8 uStack_4228;
  undefined8 uStack_4220;
  uint uStack_4218;
  undefined4 uStack_4214;
  undefined **ppuStack_4200;
  undefined *puStack_41f8;
  undefined8 uStack_41f0;
  undefined8 uStack_41e8;
  undefined ***pppuStack_41e0;
  undefined **ppuStack_41c0;
  longlong alStack_41b8 [7];
  longlong *plStack_4180;
  undefined1 auStack_4178 [8232];
  longlong ******pppppplStack_2150;
  undefined *puStack_2140;
  longlong ******pppppplStack_2138;
  undefined4 uStack_2130;
  undefined4 uStack_212c;
  undefined4 uStack_2128;
  undefined4 uStack_2124;
  undefined8 uStack_2120;
  undefined1 *puStack_2118;
  undefined8 uStack_2110;
  undefined8 uStack_2108;
  longlong *plStack_2100;
  undefined1 auStack_20f8 [64];
  undefined1 auStack_20b8 [24];
  undefined1 auStack_20a0 [88];
  undefined1 auStack_2048 [8192];
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x14176cc1e;
  lVar12 = FUN_141229490();
  lVar12 = -lVar12;
  uStack_6468 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00006608 + lVar12) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12);
  *(longlong *)(&stack0x00000028 + lVar12) = param_1;
  pppppplStack_65a0 = *(longlong *******)(param_1 + 0xc0);
  if (param_2 == (longlong *)0x0) {
LAB_14176cc94:
    lVar13 = 0;
    if (((*(char *)(param_1 + 0x1e0) != '\0') || ((*(byte *)(param_1 + 0x288) & 4) != 0)) &&
       (plVar5 = *(longlong **)(param_1 + 0xc0), plVar5 != (longlong *)0x0)) {
      pcVar3 = *(code **)(*plVar5 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176ccbc;
      cVar8 = (*pcVar3)(plVar5);
      if (cVar8 != '\0') {
        lVar13 = plVar5[4];
      }
    }
    if (*(longlong **)(lVar13 + 0x90) != (longlong *)0x0) {
      pcVar3 = *(code **)(**(longlong **)(lVar13 + 0x90) + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176ccdb;
      cVar8 = (*pcVar3)();
      if (cVar8 != '\0') {
        lVar13 = *(longlong *)(*(longlong *)(lVar13 + 0x90) + 0x10);
        goto LAB_14176ccef;
      }
    }
LAB_14176ccec:
    lVar13 = 0;
  }
  else {
    pcVar3 = *(code **)(*param_2 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cc66;
    cVar8 = (*pcVar3)(param_2);
    if (cVar8 == '\0') {
      param_1 = *(longlong *)(&stack0x00000028 + lVar12);
      goto LAB_14176cc94;
    }
    if ((longlong *)param_2[0x12] == (longlong *)0x0) goto LAB_14176ccec;
    pcVar3 = *(code **)(*(longlong *)param_2[0x12] + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cc7e;
    cVar8 = (*pcVar3)();
    if (cVar8 == '\0') goto LAB_14176ccec;
    lVar13 = *(longlong *)(param_2[0x12] + 0x10);
  }
LAB_14176ccef:
  ppuVar23 = (undefined **)0x0;
  pppppplStack_6598 = *(longlong *******)(lVar13 + 0xc0);
  ppppplStack_6590 = pppppplStack_6598[3];
  ppuStack_65a8 = (undefined **)0x0;
  auStack_6528[0] = 0x1900;
  uStack_6520 = 0;
  uStack_6518 = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cd19;
  lVar13 = FUN_140685840();
  auStackX_20[lVar12] = 1;
  auStackX_18[lVar12] = 0;
  *(undefined8 *)((longlong)&uStackX_10 + lVar12) = 0;
  *(undefined4 *)(auStackX_20 + lVar12 + -0x20) = 0;
  *(undefined2 **)(&stack0xfffffffffffffff8 + lVar12) = auStack_6528;
  *(undefined8 *)(&stack0xfffffffffffffff0 + lVar12) = 0;
  *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = *(undefined4 *)(lVar13 + 0x39b4);
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cd58;
  bVar9 = FUN_141940860(*(undefined8 *)(&stack0x00000028 + lVar12),pppppplStack_6598,
                        pppppplStack_6598,1);
  pppppplVar19 = pppppplStack_6598;
  uVar24 = (uint)bVar9;
  uStack_6580 = (uint)bVar9;
  *(uint *)(&stack0x00000040 + lVar12) = uStack_6580;
  uStack_657c = 0;
  if ((longlong *******)pppppplStack_6598 != (longlong *******)0x0) {
    ppppplVar4 = (longlong *****)(*pppppplStack_6598)[9];
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cd7e;
    cVar8 = (*(code *)ppppplVar4)(pppppplStack_6598);
    if ((cVar8 != '\0') && (pppppplVar19 == _DAT_142e98bc8[0x1c])) {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cda6;
      FUN_141720240(&DAT_142c64650);
      if (param_2 == (longlong *)0x0) {
LAB_14176cdf5:
        ppppppplVar18 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          ppppppplVar18 =
               (longlong *******)
               ((ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd01 + lVar13) +
               lVar13);
        }
      }
      else {
        pcVar3 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cdb4;
        cVar8 = (*pcVar3)(param_2);
        if (cVar8 == '\0') goto LAB_14176cdf5;
        ppppppplVar18 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          ppppppplVar18 =
               (longlong *******)
               ((ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd04 + lVar13) +
               lVar13);
        }
      }
      if (param_2 == (longlong *)0x0) {
LAB_14176ce89:
        ppppppplVar16 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar17 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar13 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd03;
LAB_14176ceaf:
          ppppppplVar16 = (longlong *******)((ulonglong)*(uint *)(lVar13 + lVar17) + lVar17);
        }
      }
      else {
        pcVar3 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176ce43;
        cVar8 = (*pcVar3)(param_2);
        if (cVar8 == '\0') goto LAB_14176ce89;
        ppppppplVar16 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar17 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar13 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd02;
          goto LAB_14176ceaf;
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cec1;
      FUN_141720240(&DAT_142c64650);
      lVar13 = *(longlong *)(&stack0x00000028 + lVar12);
      DAT_142c671ac = *(undefined1 *)(lVar13 + 8);
      _DAT_142c671ad = 0;
      ppuVar15 = ppuVar23;
      if (((*(char *)(lVar13 + 0x1e0) != '\0') || ((*(byte *)(lVar13 + 0x288) & 4) != 0)) &&
         (plVar5 = *(longlong **)(lVar13 + 0xc0), plVar5 != (longlong *)0x0)) {
        pcVar3 = *(code **)(*plVar5 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cf04;
        cVar8 = (*pcVar3)(plVar5);
        lVar13 = *(longlong *)(&stack0x00000028 + lVar12);
        if (cVar8 != '\0') {
          ppuVar15 = (undefined **)plVar5[4];
        }
      }
      DAT_142c671c0 = *(undefined1 *)(ppuVar15 + 1);
      _DAT_142c671c1 = 0;
      _DAT_142c65d70 = *(undefined4 *)(lVar13 + 0x1fc);
      _DAT_142c65d74 = 0;
      _DAT_142c65d7c = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cf67;
      uStack_42f8 = ppppppplVar16;
      uStack_42f0 = ppppppplVar18;
      FUN_140583360(&lStack_6398);
      if (param_2 == (longlong *)0x0) {
        iVar11 = 0x3a9b4;
      }
      else {
        pcVar3 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cf7d;
        cVar8 = (*pcVar3)(param_2);
        iVar11 = 0x3a9b4 - (uint)(cVar8 != '\0');
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cf94;
      psVar14 = (short *)FUN_14171cec0(&DAT_142c64650,iVar11);
      puVar25 = auStack_6380;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176cfa3;
      FUN_140014c70();
      ppppppplVar18 = _DAT_142e98bc8;
      ppuVar15 = ppuVar23;
      if (psVar14 != (short *)0x0) {
        sVar1 = *psVar14;
        psVar7 = psVar14;
        while (sVar1 != 0) {
          psVar7 = psVar7 + 1;
          ppuVar15 = (undefined **)(ulonglong)((int)ppuVar15 + 1);
          sVar1 = *psVar7;
        }
      }
      ppuVar15 = (undefined **)((longlong)ppuVar15 + 1);
      ppuVar22 = (undefined **)0x100;
      if (((undefined **)0x100 < ppuVar15) || (ppuVar22 = ppuVar15, ppuVar15 != (undefined **)0x0))
      {
        ppuVar15 = ppuVar23;
        do {
          *puVar25 = *(undefined2 *)
                      (((longlong)psVar14 - (longlong)auStack_6380) + (longlong)puVar25);
          puVar25 = puVar25 + 1;
          ppuVar15 = (undefined **)(ulonglong)((int)ppuVar15 + 1);
        } while (ppuVar15 < ppuVar22);
      }
      uStack_6390 = 2;
      uStack_6578 = 0;
      uStack_6570 = (undefined8 *)0x0;
      puStack_6568 = (undefined8 *)0x0;
      pppppplStack_6560 = (longlong ******)_DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        pppppplStack_6560 =
             (longlong ******)
             ((ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x4a + lVar13) +
             lVar13);
      }
      uStack_6558 = (longlong *******)((ulonglong)uStack_6558._4_4_ << 0x20);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d06d;
      FUN_140033dd0(&uStack_6578,0,&pppppplStack_6560);
      ppppppplVar16 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        ppppppplVar16 =
             (longlong *******)
             ((ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x52 + lVar13) +
             lVar13);
      }
      *(longlong ********)(&stack0x00000030 + lVar12) = ppppppplVar16;
      *(undefined4 *)(&stack0x00000038 + lVar12) = 0;
      if (puStack_6568 == uStack_6570) {
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176d0d5;
        FUN_140033dd0(&uStack_6578,uStack_6570,&stack0x00000030 + lVar12);
      }
      else {
        uVar27 = *(undefined8 *)(&stack0x00000038 + lVar12);
        *uStack_6570 = *(undefined8 *)(&stack0x00000030 + lVar12);
        uStack_6570[1] = uVar27;
        uStack_6570 = uStack_6570 + 2;
      }
      pppppplStack_6560 = (longlong ******)ppppppplVar18;
      uStack_6558 = (longlong *******)(&stack0x00000028 + lVar12);
      puStack_4238 = &UNK_14268b8f0;
      pppppplStack_4230 = (longlong ******)ppppppplVar18;
      ppuStack_4200 = &puStack_4238;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d119;
      uStack_4228 = uStack_6558;
      FUN_1400e7200(auStack_4368,&uStack_6578);
      puStack_4278 = &UNK_14268a4a0;
      ppuStack_4270 = &puStack_4238;
      ppuStack_4240 = &puStack_4278;
      ppuStack_4280 = (undefined **)0x0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d15e;
      ppuStack_4280 = (undefined **)(*_DAT_14268a4a8)(&puStack_4278,&puStack_42b8);
      if (ppuStack_4240 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_4240 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d18a;
        (*pcVar3)(ppuStack_4240,ppuStack_4240 != &puStack_4278);
        ppuStack_4240 = (undefined **)0x0;
      }
      if (ppuStack_4318 != (undefined **)0x0) {
        if (ppuStack_4318 == apuStack_4350) {
          pcVar3 = *(code **)(*ppuStack_4318 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d1c3;
          ppuStack_4240 = (undefined **)(*pcVar3)(ppuStack_4318,&puStack_4278);
          if (ppuStack_4318 != (undefined **)0x0) {
            pcVar3 = *(code **)(*ppuStack_4318 + 0x20);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d1ec;
            (*pcVar3)(ppuStack_4318,
                      CONCAT71((int7)((ulonglong)apuStack_4350 >> 8),ppuStack_4318 != apuStack_4350)
                     );
            ppuStack_4318 = (undefined **)0x0;
          }
        }
        else {
          ppuStack_4240 = ppuStack_4318;
          ppuStack_4318 = (undefined **)0x0;
        }
      }
      ppuVar15 = ppuStack_4280;
      if (ppuStack_4280 != (undefined **)0x0) {
        if (ppuStack_4280 == &puStack_42b8) {
          pcVar3 = *(code **)(*ppuStack_4280 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d232;
          ppuStack_4318 = (undefined **)(*pcVar3)(ppuStack_4280,apuStack_4350);
          if (ppuStack_4280 != (undefined **)0x0) {
            pcVar3 = *(code **)(*ppuStack_4280 + 0x20);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d258;
            (*pcVar3)(ppuStack_4280,
                      CONCAT71((int7)((ulonglong)&puStack_42b8 >> 8),ppuStack_4280 != &puStack_42b8)
                     );
            ppuStack_4280 = (undefined **)0x0;
          }
        }
        else {
          ppuStack_4280 = (undefined **)0x0;
          ppuStack_4318 = ppuVar15;
        }
      }
      if (ppuStack_4280 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_4280 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d294;
        (*pcVar3)(ppuStack_4280,
                  CONCAT71((int7)((ulonglong)&puStack_42b8 >> 8),ppuStack_4280 != &puStack_42b8));
      }
      if (ppuStack_4240 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_4240 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d2b6;
        (*pcVar3)(ppuStack_4240,ppuStack_4240 != &puStack_4278);
      }
      uStack_4310 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d2d1;
      iVar11 = FUN_140596db0(&uStack_42f8,&lStack_6398);
      uVar24 = (uint)(iVar11 == 0);
      uStack_6580 = (uint)(iVar11 == 0);
      if (ppuStack_4200 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_4200 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d2fd;
        (*pcVar3)(ppuStack_4200,
                  CONCAT71((int7)((ulonglong)&puStack_4238 >> 8),ppuStack_4200 != &puStack_4238));
        ppuStack_4200 = (undefined **)0x0;
      }
      lVar13 = uStack_6578;
      if (uStack_6578 != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d312;
        lVar17 = FUN_140014ed0();
        plVar5 = *(longlong **)(lVar17 + 0x28);
        pcVar3 = *(code **)(*plVar5 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d31f;
        (*pcVar3)(plVar5,lVar13);
      }
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176d32c;
      FUN_140583420(auStack_4368);
    }
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d338;
  cVar8 = FUN_1417b0580(pppppplStack_6598);
  if (cVar8 == '\0') {
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d346;
    cVar8 = FUN_1417b95b0(*(undefined8 *)(&stack0x00000028 + lVar12));
    if (cVar8 != '\0') goto LAB_14176d368;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d352;
    cVar8 = FUN_1416e7940(param_2);
    uStack_42b0 = (longlong *******)CONCAT44(uStack_42b0._4_4_,(undefined4)uStack_42b0);
    uStack_42a8 = (longlong *******)CONCAT44(uStack_42a8._4_4_,(undefined4)uStack_42a8);
    uStack_42a0 = (undefined ***)CONCAT44(uStack_42a0._4_4_,(undefined4)uStack_42a0);
    uStack_4298 = (undefined ***)CONCAT44(uStack_4298._4_4_,(undefined4)uStack_4298);
    uStack_41f0 = (longlong *******)CONCAT44(uStack_41f0._4_4_,(undefined4)uStack_41f0);
    uStack_41e8 = (longlong *******)CONCAT44(uStack_41e8._4_4_,(undefined4)uStack_41e8);
    if (cVar8 != '\0') {
      uStack_657c = uVar24 ^ 1;
      uStack_42b0 = (longlong *******)CONCAT44(uStack_42b0._4_4_,(undefined4)uStack_42b0);
      uStack_42a8 = (longlong *******)CONCAT44(uStack_42a8._4_4_,(undefined4)uStack_42a8);
      uStack_42a0 = (undefined ***)CONCAT44(uStack_42a0._4_4_,(undefined4)uStack_42a0);
      uStack_4298 = (undefined ***)CONCAT44(uStack_4298._4_4_,(undefined4)uStack_4298);
      uStack_41f0 = (longlong *******)CONCAT44(uStack_41f0._4_4_,(undefined4)uStack_41f0);
      uStack_41e8 = (longlong *******)CONCAT44(uStack_41e8._4_4_,(undefined4)uStack_41e8);
    }
  }
  else {
LAB_14176d368:
    *(undefined8 *)(&stack0x00000030 + lVar12) = 0;
    *(undefined8 *)(&stack0x00000038 + lVar12) = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d37b;
    uVar27 = FUN_1400b4a00(0,0,0);
    *(undefined8 *)(&stack0x00000030 + lVar12) = uVar27;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d38c;
    FUN_1400b3cd0(auStack_4178);
    puStack_4238 = (undefined *)((ulonglong)puStack_4238 & 0xffffffffffff0000);
    pppppplStack_4230 = (longlong ******)0x0;
    uStack_4228 = (longlong *******)0x0;
    uStack_4220 = 0;
    uStack_4218 = uStack_4218 & 0xffffff00;
    uStack_4214 = 0xffffffff;
    uStack_6400 = 0;
    uStack_63f8 = 0;
    puStack_63f0 = (undefined4 *)0x0;
    puStack_63e8 = (undefined4 *)0x0;
    uStack_63a8 = 0;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d3e0;
    FUN_1400b3c30(&puStack_6458);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d3ea;
    cVar8 = FUN_1417b0580();
    iStack_6540 = 4 - (uint)(cVar8 != '\0');
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d3fd;
    cVar8 = FUN_1417b0580(pppppplStack_6598);
    iStack_653c = (cVar8 != '\0') + 3;
    pppppplStack_6588 = _DAT_142e98bc8[0x44b56];
    pppppplStack_6560 = (longlong ******)(&stack0x00000028 + lVar12);
    uStack_6558 = (longlong *******)&ppppplStack_6590;
    puStack_4278 = auStack_4178;
    ppuStack_4270 = &puStack_4238;
    ppuStack_4268 = &puStack_6458;
    piStack_4260 = &iStack_6540;
    pppppplStack_4258 = (longlong ******)&pppppplStack_6588;
    piStack_4250 = &iStack_653c;
    pppppplStack_4248 = (longlong ******)&pppppplStack_65a0;
    ppuStack_6508 = &puStack_4278;
    puStack_6500 = &stack0x00000040 + lVar12;
    ppuStack_64f8 = &puStack_4238;
    pppppplStack_64f0 = (longlong ******)&pppppplStack_65a0;
    pppppplStack_64e8 = (longlong ******)&pppppplStack_6588;
    pppppplStack_64e0 = (longlong ******)&pppppplStack_6598;
    puStack_64d8 = auStack_4178;
    puStack_64d0 = &stack0x00000030 + lVar12;
    pppuStack_64c8 = &ppuStack_65a8;
    uStack_42f8 = (longlong *******)(&stack0x00000030 + lVar12);
    uStack_42f0 = (longlong *******)(&stack0x00000040 + lVar12);
    pppuStack_42e8 = &ppuStack_65a8;
    pppuStack_42e0 = &ppuStack_6508;
    puStack_42b8 = &UNK_14268b8b8;
    ppuStack_4280 = &puStack_42b8;
    puStack_64c0 = auStack_6528;
    uStack_42b0 = uStack_42f8;
    uStack_42a8 = uStack_42f0;
    uStack_42a0 = pppuStack_42e8;
    uStack_4298 = pppuStack_42e0;
    if (uVar24 == 0) {
      if (param_2 != (longlong *)0x0) {
        pcVar3 = *(code **)(*param_2 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176df13;
        cVar8 = (*pcVar3)(param_2);
        if (cVar8 != '\0') {
          ppuStack_64b8 = &puStack_4278;
          puStack_64b0 = &stack0x00000040 + lVar12;
          pppppplStack_64a8 = (longlong ******)&pppppplStack_65a0;
          pppppplStack_64a0 = (longlong ******)&pppppplStack_6588;
          pppppplStack_6498 = (longlong ******)&pppppplStack_6598;
          ppppplStack_6490 = (longlong *****)&ppppplStack_6590;
          puStack_6488 = auStack_4178;
          puStack_6480 = &stack0x00000030 + lVar12;
          puStack_6478 = &stack0x00000028 + lVar12;
          puStack_6470 = &uStack_657c;
          uStack_42f8 = (longlong *******)(&stack0x00000030 + lVar12);
          uStack_42f0 = (longlong *******)(&stack0x00000040 + lVar12);
          pppuStack_42e8 = &ppuStack_64b8;
          puStack_41f8 = &UNK_14268b880;
          ppuStack_41c0 = &puStack_41f8;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dff5;
          pppuStack_41e0 = pppuStack_42e8;
          uStack_41f0 = uStack_42f8;
          uStack_41e8 = uStack_42f0;
          FUN_140598eb0(&puStack_4278);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e001;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = *(undefined2 *)(pppppplStack_6588 + 1);
          _DAT_142c6719a =
               CONCAT22(*(undefined2 *)(pppppplStack_6598 + 1),
                        *(undefined2 *)(pppppplStack_65a0 + 1));
          _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
          DAT_142c671ac = *(undefined1 *)(*(longlong *)(&stack0x00000028 + lVar12) + 8);
          _DAT_142c671ad = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e062;
          uVar27 = FUN_14171cec0(&DAT_142c64650,0x4e34b);
          puVar26 = auStack_4178;
          for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
            *puVar26 = 0;
            puVar26 = puVar26 + 1;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e087;
          uVar29 = FUN_1417204c0(auStack_4178,uVar27,0xfff);
          pppppplStack_2150 = pppppplStack_6588;
          lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
          puVar28 = *(undefined8 **)(lVar13 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e0ad;
          uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
          if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) goto LAB_14176e878;
          *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
          *(undefined8 *)(lVar13 + 8) = uVar27;
          *puVar28 = uVar27;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e0e4;
          cVar8 = FUN_1417b0580(pppppplStack_65a0);
          if (cVar8 == '\0') {
            *(undefined4 *)(&stack0x00000040 + lVar12) = 0;
            *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e2d1;
            FUN_140599330(&ppuStack_64b8);
          }
          else {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e0fd;
            uStack_6578 = FUN_1417daf60(0x142c64398,0x52);
            uStack_6570 = (undefined8 *)((ulonglong)uStack_6570 & 0xffffffff00000000);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e115;
            uStack_42f8 = (longlong *******)FUN_1417daf60(0x142c64398,0x4a);
            uStack_42f0 = (longlong *******)((ulonglong)uStack_42f0 & 0xffffffff00000000);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e12e;
            FUN_140598eb0(&puStack_4278);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e13f;
            puStack_6458 = (undefined1 *)FUN_1417daf60(0x142c64398,0xd00);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e159;
            FUN_140010830(auStack_6438,&puStack_41f8);
            if (puStack_63e8 == puStack_63f0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e19a;
              FUN_140033dd0(&uStack_63f8,puStack_63f0,&uStack_42f8);
            }
            else {
              *puStack_63f0 = (undefined4)uStack_42f8;
              puStack_63f0[1] = uStack_42f8._4_4_;
              puStack_63f0[2] = (undefined4)uStack_42f0;
              puStack_63f0[3] = uStack_42f0._4_4_;
              puStack_63f0 = puStack_63f0 + 4;
            }
            if (puStack_63e8 == puStack_63f0) {
              *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e1cb;
              FUN_140033dd0(&uStack_63f8,puStack_63f0,&uStack_6578);
            }
            else {
              *puStack_63f0 = (undefined4)uStack_6578;
              puStack_63f0[1] = uStack_6578._4_4_;
              puStack_63f0[2] = (undefined4)uStack_6570;
              puStack_63f0[3] = uStack_6570._4_4_;
              puStack_63f0 = puStack_63f0 + 4;
            }
            uStack_42f8 = (longlong *******)&UNK_14268a430;
            uStack_42f0 = &pppppplStack_6560;
            plStack_42c0 = &uStack_42f8;
            plStack_4180 = (longlong *)0x0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e20c;
            FUN_140010fd0(alStack_41b8,&uStack_42f8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e21f;
            FUN_140010fd0(&uStack_42f8,auStack_63e0);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e232;
            FUN_140010fd0(auStack_63e0,alStack_41b8);
            if (plStack_4180 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_4180 + 0x20);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e252;
              (*pcVar3)(plStack_4180,
                        CONCAT71((int7)((ulonglong)alStack_41b8 >> 8),plStack_4180 != alStack_41b8))
              ;
            }
            if (plStack_42c0 != (longlong *)0x0) {
              pcVar3 = *(code **)(*plStack_42c0 + 0x20);
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e272;
              (*pcVar3)(plStack_42c0,
                        CONCAT71((int7)((ulonglong)&uStack_42f8 >> 8),plStack_42c0 != &uStack_42f8))
              ;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e286;
            uVar29 = FUN_1413f9290(auStack_4178,&puStack_6458);
            lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
            puVar28 = *(undefined8 **)(lVar13 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e2a1;
            uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
            if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e836;
              FUN_141227b78(&UNK_142575aa0);
              goto LAB_14176e837;
            }
            *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
            *(undefined8 *)(lVar13 + 8) = uVar27;
            *puVar28 = uVar27;
          }
          (&stack0xffffffffffffffe8)[lVar12] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e2e6;
          FUN_1400b3e80(&stack0x00000030 + lVar12,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e2f0;
          FUN_1400b4980(&stack0x00000030 + lVar12);
          if (ppuStack_41c0 != (undefined **)0x0) {
            pcVar3 = *(code **)(*ppuStack_41c0 + 0x20);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e310;
            (*pcVar3)(ppuStack_41c0,
                      CONCAT71((int7)((ulonglong)&puStack_41f8 >> 8),ppuStack_41c0 != &puStack_41f8)
                     );
          }
          goto LAB_14176e5c0;
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e31f;
      cVar8 = FUN_1417b0580(pppppplStack_65a0);
      if (cVar8 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e331;
        lVar13 = FUN_14170ff80(*(undefined8 *)(&stack0x00000028 + lVar12));
        uStack_6578 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e348;
        uVar27 = func_0x000140015ff0(_DAT_142e98bc8,&uStack_6538);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e35b;
        func_0x00014002fda0(&uStack_42f8,uVar27,&uStack_6578);
        ppppppplVar18 = uStack_42f8;
        if (uStack_42f8 != uStack_42f0) {
          do {
            pppppplVar19 = *ppppppplVar18;
            ppuVar15 = ppuStack_65a8;
            if (pppppplVar19 != (longlong ******)0x0) {
              pppplVar6 = (*pppppplVar19)[9];
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e382;
              cVar8 = (*(code *)pppplVar6)(pppppplVar19);
              ppuVar15 = ppuStack_65a8;
              if (((cVar8 != '\0') && (*(char *)(pppppplVar19 + 0x3c) == '\0')) &&
                 ((((ulonglong)pppppplVar19[0x51] & 4) == 0 &&
                  ((pppppplVar19 != (longlong ******)ppppplStack_6590 &&
                   (pppppplVar19 != *(longlong *******)(&stack0x00000028 + lVar12))))))) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e3b4;
                cVar8 = FUN_1417b9d70(*(longlong *******)(&stack0x00000028 + lVar12),pppppplVar19);
                ppuVar15 = ppuStack_65a8;
                if (cVar8 != '\0') {
                  puVar28 = (undefined8 *)(lVar13 + 0x20);
                  ppuVar22 = ppuVar23;
                  do {
                    ppuVar15 = ppuVar23;
                    if ((uint)ppuVar22 < 6) {
                      ppuVar15 = (undefined **)*puVar28;
                    }
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e3d3;
                    cVar8 = FUN_1416e7940(ppuVar15);
                    if (cVar8 != '\0') {
                      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e3df;
                      pppppplVar20 = (longlong ******)FUN_1417121d0(ppuVar15);
                      if (pppppplVar20 == pppppplVar19) break;
                    }
                    uVar24 = (uint)ppuVar22 + 1;
                    ppuVar22 = (undefined **)(ulonglong)uVar24;
                    puVar28 = puVar28 + 1;
                    ppuVar15 = ppuStack_65a8;
                  } while (uVar24 < 6);
                }
              }
            }
            ppuStack_65a8 = ppuVar15;
            ppppppplVar18 = (longlong *******)ppppppplVar18[1];
            uVar24 = uStack_6580;
          } while (ppppppplVar18 != uStack_42f0);
        }
        if (ppuStack_65a8 != (undefined **)0x0) {
          pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e41d;
          cVar8 = (*pcVar3)();
          if (cVar8 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e431;
            FUN_141720240(&DAT_142c64650);
            DAT_142c671c0 = *(undefined1 *)(lVar13 + 8);
            _DAT_142c671c1 = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e44f;
            lVar17 = FUN_1417121d0(ppuStack_65a8);
            DAT_142c671ac = *(undefined1 *)(ppppplStack_6590 + 1);
            _DAT_142c671ad = (uint)*(byte *)(lVar17 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e488;
            uVar27 = FUN_14171cec0(&DAT_142c64650,0x3aaf0);
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            *(undefined4 *)(&stack0xffffffffffffffe8 + lVar12) = 0x7fffffff;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e4a9;
            iVar11 = FUN_140016710(uVar27,0x4d0,0x4ac,0);
            if (iVar11 == 0) {
              ppuStack_65a8 = (undefined **)0x0;
              goto LAB_14176e4d1;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e4b6;
            uVar27 = FUN_1417121d0(ppuStack_65a8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e4c1;
            ppuStack_65a8 = (undefined **)FUN_14176e890(lVar13,uVar27);
          }
          if (ppuStack_65a8 != (undefined **)0x0) {
            pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e5b8;
            cVar8 = (*pcVar3)();
            if (cVar8 != '\0') goto LAB_14176e5c0;
          }
        }
LAB_14176e4d1:
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e4dd;
        FUN_141720240(&DAT_142c64650);
        DAT_142c671c0 = *(undefined1 *)(lVar13 + 8);
        _DAT_142c671c1 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e503;
        uVar27 = FUN_14171cec0(&DAT_142c64650,0xbe704);
        uVar2 = *(undefined2 *)(pppppplStack_65a0 + 1);
        (&stack0xfffffffffffffff8)[lVar12] = 0;
        *(longlong *******)(&stack0xffffffffffffffe8 + lVar12) = pppppplStack_65a0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e524;
        FUN_1400af4f0(uVar2,uVar27,0x43);
      }
      if (ppuStack_4280 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_4280 + 0x20);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e544;
        (*pcVar3)(ppuStack_4280,
                  CONCAT71((int7)((ulonglong)&puStack_42b8 >> 8),ppuStack_4280 != &puStack_42b8));
        ppuStack_4280 = (undefined **)0x0;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e557;
      FUN_1400b3de0(&puStack_6458);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e564;
      FUN_1400b3de0(&puStack_2118);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e56f;
      uVar29 = FUN_1400b4980(&stack0x00000030 + lVar12);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e579;
      FUN_1400129d0(uVar29,*(undefined8 *)(&stack0x00000030 + lVar12));
      goto LAB_14176e57b;
    }
    if (param_2 == (longlong *)0x0) {
LAB_14176d94f:
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d95b;
      FUN_140598eb0(&puStack_4278);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d967;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(pppppplStack_6588 + 1);
      _DAT_142c6719a =
           CONCAT22(*(undefined2 *)(pppppplStack_6598 + 1),*(undefined2 *)(pppppplStack_65a0 + 1));
      _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
      DAT_142c671ac = *(undefined1 *)(*(longlong *)(&stack0x00000028 + lVar12) + 8);
      _DAT_142c671ad = 0;
      DAT_142c671c0 = *(undefined1 *)(pppppplStack_65a0[4] + 1);
      _DAT_142c671c1 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d9e1;
      uVar27 = FUN_14171cec0(&DAT_142c64650,0xbe702);
      puVar26 = auStack_4178;
      for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
        *puVar26 = 0;
        puVar26 = puVar26 + 1;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176da06;
      uVar29 = FUN_1417204c0(auStack_4178,uVar27,0xfff);
      pppppplStack_2150 = pppppplStack_6588;
      lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
      puVar28 = *(undefined8 **)(lVar13 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176da2c;
      uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
      if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e85d;
        FUN_141227b78(&UNK_142575aa0);
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
      *(undefined8 *)(lVar13 + 8) = uVar27;
      *puVar28 = uVar27;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176da63;
      cVar8 = FUN_1417b0580(pppppplStack_65a0);
      if (cVar8 == '\0') {
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176dd27;
        FUN_140598f40(&ppuStack_6508);
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176da77;
        FUN_141720240(&DAT_142c64650);
        DAT_142c671ac = *(undefined1 *)(ppppplStack_6590 + 1);
        _DAT_142c671ad = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176daa0;
        uVar27 = FUN_14171cec0(&DAT_142c64650,0x3aaed);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dab5;
        FUN_1417204c0(auStack_2048,uVar27,0xfff);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dac1;
        FUN_140598eb0(&puStack_4278);
        puStack_6458 = auStack_2048;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dae2;
        FUN_140010830(auStack_6438,&puStack_42b8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176daf3;
        uStack_6450 = FUN_1417daf60(0x142c64398,0xd03);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176db0b;
        uStack_6448 = FUN_1417daf60(0x142c64398,0xd13);
        uStack_6538 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176db2a;
        func_0x000140010ab0(_DAT_142e98bc8 + 5,&uStack_6578);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176db3e;
        func_0x00014002fda0(&uStack_42f8,&uStack_6578,&uStack_6538);
        ppppppplVar18 = uStack_42f8;
        if (uStack_42f8 != uStack_42f0) {
          do {
            pppppplVar19 = *ppppppplVar18;
            ppuVar15 = ppuStack_65a8;
            if (pppppplVar19 != (longlong ******)0x0) {
              pppplVar6 = (*pppppplVar19)[9];
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176db68;
              cVar8 = (*(code *)pppplVar6)(pppppplVar19);
              ppuVar15 = ppuStack_65a8;
              if ((((cVar8 != '\0') && (*(char *)(pppppplVar19 + 0x3c) == '\0')) &&
                  (((ulonglong)pppppplVar19[0x51] & 4) == 0)) &&
                 ((pppppplVar19 != (longlong ******)ppppplStack_6590 &&
                  (pppppplVar19 != *(longlong *******)(&stack0x00000028 + lVar12))))) {
                *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176db9a;
                cVar8 = FUN_1417b9d70(*(longlong *******)(&stack0x00000028 + lVar12),pppppplVar19);
                ppuVar15 = ppuStack_65a8;
                if (cVar8 != '\0') {
                  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dba8;
                  lVar13 = FUN_14170ff80(*(undefined8 *)(&stack0x00000028 + lVar12));
                  puVar28 = (undefined8 *)(lVar13 + 0x20);
                  ppuVar22 = ppuVar23;
                  do {
                    ppuVar15 = ppuVar23;
                    if ((uint)ppuVar22 < 6) {
                      ppuVar15 = (undefined **)*puVar28;
                    }
                    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dbc3;
                    cVar8 = FUN_1416e7940(ppuVar15);
                    if (cVar8 != '\0') {
                      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dbcf;
                      pppppplVar20 = (longlong ******)FUN_1417121d0(ppuVar15);
                      if (pppppplVar20 == pppppplVar19) break;
                    }
                    uVar24 = (uint)ppuVar22 + 1;
                    ppuVar22 = (undefined **)(ulonglong)uVar24;
                    puVar28 = puVar28 + 1;
                    ppuVar15 = ppuStack_65a8;
                  } while (uVar24 < 6);
                }
              }
            }
            ppuStack_65a8 = ppuVar15;
            ppppppplVar18 = (longlong *******)ppppppplVar18[1];
            uVar24 = uStack_6580;
          } while (ppppppplVar18 != uStack_42f0);
        }
        if (ppuStack_65a8 != (undefined **)0x0) {
          pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dc09;
          cVar8 = (*pcVar3)();
          if (cVar8 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dc19;
            FUN_141720240(&DAT_142c64650);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dc22;
            lVar13 = FUN_1417121d0(ppuStack_65a8);
            DAT_142c671ac = *(undefined1 *)(lVar13 + 8);
            _DAT_142c671ad = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dc47;
            uVar27 = FUN_14171cec0(&DAT_142c64650,0x3aaee);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dc5c;
            FUN_1417204c0(&lStack_6398,uVar27,0xfff);
            plStack_6440 = &lStack_6398;
          }
        }
        puStack_2118 = puStack_6458;
        uStack_2110 = uStack_6450;
        uStack_2108 = uStack_6448;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dcb7;
        plStack_2100 = plStack_6440;
        FUN_140010830(auStack_20f8,auStack_6438);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dcca;
        FUN_1400e7200(auStack_20b8,&uStack_63f8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dcdd;
        uVar29 = FUN_140010830(auStack_20a0,auStack_63e0);
        lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
        puVar28 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dcf8;
        uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
        if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e86a;
          FUN_141227b78(&UNK_142575aa0);
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
        *(undefined8 *)(lVar13 + 8) = uVar27;
        *puVar28 = uVar27;
      }
      (&stack0xffffffffffffffe8)[lVar12] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd3c;
      FUN_1400b3e80(&stack0x00000030 + lVar12,0,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd46;
      FUN_1400b4980(&stack0x00000030 + lVar12);
      if (ppuStack_65a8 != (undefined **)0x0) {
        pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd59;
        cVar8 = (*pcVar3)();
        if (cVar8 != '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd6a;
          uVar27 = FUN_1417121d0(ppuStack_65a8);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd77;
          uVar21 = FUN_14170ff80(*(undefined8 *)(&stack0x00000028 + lVar12));
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd82;
          ppuStack_65a8 = (undefined **)FUN_14176e890(uVar21,uVar27);
          if (ppuStack_65a8 == (undefined **)0x0) {
LAB_14176def6:
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176deff;
            FUN_140598f40(&ppuStack_6508);
          }
          else {
            pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dd98;
            cVar8 = (*pcVar3)(ppuStack_65a8);
            if (cVar8 == '\0') goto LAB_14176def6;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176ddac;
            FUN_140598eb0(&puStack_4278);
            puStack_4238 = (undefined *)CONCAT62(puStack_4238._2_6_,0x45);
            pppppplStack_4230 = pppppplStack_65a0;
            uStack_4228 = (longlong *******)pppppplStack_6588;
            ppppppplVar18 = uStack_4228;
            puStack_2140 = puStack_4238;
            pppppplStack_2138 = pppppplStack_65a0;
            uStack_4228._0_4_ = SUB84(pppppplStack_6588,0);
            uStack_4228._4_4_ = (undefined4)((ulonglong)pppppplStack_6588 >> 0x20);
            uStack_2130 = (undefined4)uStack_4228;
            uStack_212c = uStack_4228._4_4_;
            uStack_2128 = (undefined4)uStack_4220;
            uStack_2124 = uStack_4220._4_4_;
            uStack_2120 = CONCAT44(uStack_4214,uStack_4218);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176de06;
            uStack_4228 = ppppppplVar18;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = *(undefined2 *)(pppppplStack_65a0 + 1);
            _DAT_142c6719a =
                 CONCAT22(*(undefined2 *)(pppppplStack_6598 + 1),
                          *(undefined2 *)(pppppplStack_6588 + 1));
            _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
            DAT_142c671ac = *(undefined1 *)(ppppplStack_6590 + 1);
            _DAT_142c671ad = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176de66;
            uVar27 = FUN_14171cec0(&DAT_142c64650,0xbe705);
            puVar26 = auStack_4178;
            for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
              *puVar26 = 0;
              puVar26 = puVar26 + 1;
            }
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176de8b;
            uVar29 = FUN_1417204c0(auStack_4178,uVar27,0xfff);
            pppppplStack_2150 = pppppplStack_65a0;
            lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
            puVar28 = *(undefined8 **)(lVar13 + 8);
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176deb1;
            uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
            if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e877;
              FUN_141227b78(&UNK_142575aa0);
LAB_14176e878:
              *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e884;
              FUN_141227b78(&UNK_142575aa0);
              pcVar3 = (code *)swi(3);
              (*pcVar3)();
              return;
            }
            *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
            *(undefined8 *)(lVar13 + 8) = uVar27;
            *puVar28 = uVar27;
          }
          (&stack0xffffffffffffffe8)[lVar12] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176dee7;
          FUN_1400b3e80(&stack0x00000030 + lVar12,0,1);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176def1;
          FUN_1400b4980(&stack0x00000030 + lVar12);
        }
      }
    }
    else {
      pcVar3 = *(code **)(*param_2 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d55f;
      cVar8 = (*pcVar3)(param_2);
      if (cVar8 == '\0') goto LAB_14176d94f;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d573;
      FUN_140598eb0(&puStack_4278);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d57f;
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(pppppplStack_6588 + 1);
      _DAT_142c6719a =
           CONCAT22(*(undefined2 *)(pppppplStack_6598 + 1),*(undefined2 *)(pppppplStack_65a0 + 1));
      _DAT_142c6719a = (ulonglong)_DAT_142c6719a;
      DAT_142c671ac = *(undefined1 *)(*(longlong *)(&stack0x00000028 + lVar12) + 8);
      _DAT_142c671ad = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d5e0;
      uVar27 = FUN_14171cec0(&DAT_142c64650,0x4e34c);
      puVar26 = auStack_4178;
      for (lVar13 = 0x2000; lVar13 != 0; lVar13 = lVar13 + -1) {
        *puVar26 = 0;
        puVar26 = puVar26 + 1;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d605;
      uVar29 = FUN_1417204c0(auStack_4178,uVar27,0xfff);
      pppppplStack_2150 = pppppplStack_6588;
      lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
      puVar28 = *(undefined8 **)(lVar13 + 8);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d62b;
      uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
      if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
LAB_14176e837:
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e843;
        FUN_141227b78(&UNK_142575aa0);
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
      *(undefined8 *)(lVar13 + 8) = uVar27;
      *puVar28 = uVar27;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d662;
      cVar8 = FUN_1417b0580(pppppplStack_65a0);
      if (cVar8 == '\0') {
        *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176d89d;
        FUN_140598f40(&ppuStack_6508);
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d67b;
        uStack_6538 = FUN_1417daf60(0x142c64398,0x52);
        uStack_6530 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d693;
        uStack_6578 = FUN_1417daf60(0x142c64398,0x4a);
        uStack_6570 = (undefined8 *)((ulonglong)uStack_6570 & 0xffffffff00000000);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d6a6;
        FUN_140598eb0(&puStack_4278);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d6b7;
        puStack_6458 = (undefined1 *)FUN_1417daf60(0x142c64398,0xcff);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d6d1;
        FUN_140010830(auStack_6438,&puStack_42b8);
        if (puStack_63e8 == puStack_63f0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d70c;
          FUN_140033dd0(&uStack_63f8,puStack_63f0,&uStack_6578);
        }
        else {
          *puStack_63f0 = (undefined4)uStack_6578;
          puStack_63f0[1] = uStack_6578._4_4_;
          puStack_63f0[2] = (undefined4)uStack_6570;
          puStack_63f0[3] = uStack_6570._4_4_;
          puStack_63f0 = puStack_63f0 + 4;
        }
        if (puStack_63e8 == puStack_63f0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176d73d;
          FUN_140033dd0(&uStack_63f8,puStack_63f0,&uStack_6538);
        }
        else {
          *puStack_63f0 = (undefined4)uStack_6538;
          puStack_63f0[1] = uStack_6538._4_4_;
          puStack_63f0[2] = uStack_6530;
          puStack_63f0[3] = uStack_652c;
          puStack_63f0 = puStack_63f0 + 4;
        }
        uStack_42f8 = (longlong *******)&UNK_14268a468;
        uStack_42f0 = &pppppplStack_6560;
        plStack_42c0 = &uStack_42f8;
        ppuStack_41c0 = (undefined **)0x0;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d77e;
        FUN_140010fd0(&puStack_41f8,&uStack_42f8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d791;
        FUN_140010fd0(&uStack_42f8,auStack_63e0);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d7a4;
        FUN_140010fd0(auStack_63e0,&puStack_41f8);
        if (ppuStack_41c0 != (undefined **)0x0) {
          pcVar3 = *(code **)(*ppuStack_41c0 + 0x20);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d7c4;
          (*pcVar3)(ppuStack_41c0,
                    CONCAT71((int7)((ulonglong)&puStack_41f8 >> 8),ppuStack_41c0 != &puStack_41f8));
        }
        if (plStack_42c0 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plStack_42c0 + 0x20);
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d7e4;
          (*pcVar3)(plStack_42c0,
                    CONCAT71((int7)((ulonglong)&uStack_42f8 >> 8),plStack_42c0 != &uStack_42f8));
        }
        puStack_2118 = puStack_6458;
        uStack_2110 = uStack_6450;
        uStack_2108 = uStack_6448;
        plStack_2100 = plStack_6440;
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d830;
        FUN_140010830(auStack_20f8,auStack_6438);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d843;
        FUN_1400e7200(auStack_20b8,&uStack_63f8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d856;
        uVar29 = FUN_140010830(auStack_20a0,auStack_63e0);
        lVar13 = *(longlong *)(&stack0x00000030 + lVar12);
        puVar28 = *(undefined8 **)(lVar13 + 8);
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d871;
        uVar27 = FUN_1400d41e0(uVar29,lVar13,puVar28,auStack_4178);
        if (*(longlong *)(&stack0x00000038 + lVar12) == 0x7b4dc992aa063) {
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e850;
          FUN_141227b78(&UNK_142575aa0);
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        *(longlong *)(&stack0x00000038 + lVar12) = *(longlong *)(&stack0x00000038 + lVar12) + 1;
        *(undefined8 *)(lVar13 + 8) = uVar27;
        *puVar28 = uVar27;
      }
      (&stack0xffffffffffffffe8)[lVar12] = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d8b2;
      FUN_1400b3e80(&stack0x00000030 + lVar12,0,1);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d8bc;
      FUN_1400b4980(&stack0x00000030 + lVar12);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d8c8;
      FUN_141720240(&DAT_142c64650);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d8d2;
      cVar8 = FUN_1417b95b0(*(undefined8 *)(&stack0x00000028 + lVar12));
      ppppppplVar18 = (longlong *******)pppppplStack_6598;
      if (cVar8 == '\0') {
        ppppppplVar18 = (longlong *******)pppppplStack_65a0;
      }
      _DAT_142c67198 = *(undefined2 *)(ppppppplVar18 + 1);
      _DAT_142c6719a = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d8fe;
      cVar8 = FUN_1417b95b0(*(undefined8 *)(&stack0x00000028 + lVar12));
      if ((cVar8 == '\0') ||
         (pppppplVar19 = (longlong ******)ppppplStack_6590, *(int *)(&stack0x00000040 + lVar12) == 0
         )) {
        pppppplVar19 = *(longlong *******)(&stack0x00000028 + lVar12);
      }
      DAT_142c671ac = *(undefined1 *)(pppppplVar19 + 1);
      _DAT_142c671ad = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d93d;
      uVar27 = FUN_14171cec0(&DAT_142c64650,
                             0xec03 - (uint)(*(int *)(&stack0x00000040 + lVar12) != 0));
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176d94a;
      FUN_14000fd60(uVar27,0,0);
    }
LAB_14176e5c0:
    if (ppuStack_4280 != (undefined **)0x0) {
      pcVar3 = *(code **)(*ppuStack_4280 + 0x20);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e5df;
      (*pcVar3)(ppuStack_4280,
                CONCAT71((int7)((ulonglong)&puStack_42b8 >> 8),ppuStack_4280 != &puStack_42b8));
      ppuStack_4280 = (undefined **)0x0;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e5f2;
    FUN_1400b3de0(&puStack_6458);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e5ff;
    FUN_1400b3de0(&puStack_2118);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e60a;
    uVar29 = FUN_1400b4980(&stack0x00000030 + lVar12);
    *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e614;
    FUN_1400129d0(uVar29,*(undefined8 *)(&stack0x00000030 + lVar12));
  }
  if (ppuStack_65a8 != (undefined **)0x0) {
    pcVar3 = *(code **)(*ppuStack_65a8 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e627;
    cVar8 = (*pcVar3)();
    if (cVar8 != '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e639;
      lVar13 = FUN_14170ff80(*(undefined8 *)(&stack0x00000028 + lVar12));
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e646;
      cVar8 = FUN_1417b9540(*(undefined8 *)(&stack0x00000028 + lVar12));
      ppppppplVar18 = _DAT_142e98bc8;
      if (cVar8 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e656;
        lVar17 = FUN_140685840();
        if (*(byte *)(lVar13 + 8) < 0x34) {
          *(char *)((ulonglong)*(byte *)(lVar13 + 8) + 0xfa + (longlong)ppppppplVar18) =
               (char)*(undefined4 *)(lVar17 + 0xa70);
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e67f;
      FUN_14170ffd0(*(undefined8 *)(&stack0x00000028 + lVar12),&puStack_42b8);
      pppppplStack_6560 = (longlong ******)&UNK_1425955f8;
      uStack_42f8 = (longlong *******)&UNK_1425955f8;
      pppuStack_42e0._0_2_ = SUB82(ppuStack_4280,0);
      uStack_6548 = (undefined1)uStack_42a0;
      uStack_6547 = uStack_42a0._1_1_;
      uStack_42f0 = (longlong *******)pppppplStack_4290;
      pppuStack_42e8 = pppuStack_4288;
      pppppplStack_6550 = (longlong ******)uStack_42a8;
      uStack_6558 = uStack_42b0;
joined_r0x00014176e6f5:
      if (uStack_6558 != (longlong *******)pppppplStack_4290) {
        pppppplVar19 = *uStack_6558;
        if (pppppplVar19 != (longlong ******)0x0) {
          pppplVar6 = (*pppppplVar19)[9];
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e715;
          cVar8 = (*(code *)pppplVar6)(pppppplVar19);
          if (cVar8 != '\0') {
            auStackX_8[lVar12] = 0;
            auStackX_20[lVar12 + -0x20] = 0;
            (&stack0xfffffffffffffff8)[lVar12] = 1;
            (&stack0xfffffffffffffff0)[lVar12] = 0;
            (&stack0xffffffffffffffe8)[lVar12] = 0;
            *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e746;
            FUN_1417b0ba0(pppppplVar19,ppuStack_65a8,*(undefined8 *)(&stack0x00000028 + lVar12),0);
          }
        }
        do {
          uStack_6558 = (longlong *******)uStack_6558[1];
          if (uStack_6558 == (longlong *******)pppppplStack_6550) break;
          pppppplVar19 = (longlong ******)pppppplStack_6560[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e76d;
          cVar8 = (*(code *)pppppplVar19)(&pppppplStack_6560);
        } while (cVar8 == '\0');
        goto joined_r0x00014176e6f5;
      }
      goto LAB_14176e57b;
    }
  }
  if (uVar24 == 0) {
    if (*(int *)(&stack0x00000040 + lVar12) == 0) goto LAB_14176e57b;
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e7f4;
    cVar8 = FUN_1417b0580(pppppplStack_6598);
    if (cVar8 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e801;
      cVar8 = FUN_1417b0580(pppppplStack_65a0);
      uVar10 = 0;
      if (cVar8 != '\0') goto LAB_14176e805;
    }
    else {
LAB_14176e805:
      uVar10 = 1;
    }
    uVar27 = 0xffffffe2;
  }
  else {
    if (*(int *)(&stack0x00000040 + lVar12) != 0) {
      uVar10 = *(undefined1 *)(ppppplStack_6590 + 1);
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e79d;
      func_0x000141712460(*(undefined8 *)(&stack0x00000028 + lVar12),0xc,uVar10);
      uVar10 = *(undefined1 *)(*(longlong *)(&stack0x00000028 + lVar12) + 8);
      *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e7b2;
      func_0x000141712460(ppppplStack_6590,0xc,uVar10);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e7bb;
    cVar8 = FUN_1417b0580(pppppplStack_6598);
    if (cVar8 == '\0') {
      *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e7c8;
      cVar8 = FUN_1417b0580(pppppplStack_65a0);
      uVar10 = 0;
      if (cVar8 != '\0') goto LAB_14176e7cc;
    }
    else {
LAB_14176e7cc:
      uVar10 = 1;
    }
    uVar27 = 0xc;
    if (*(int *)(&stack0x00000040 + lVar12) == 0) {
      uVar27 = 0xfffffff4;
    }
  }
  (&stack0xfffffffffffffff0)[lVar12] = uVar10;
  *(undefined1 **)((longlong)&uStack_40 + lVar12) = &LAB_14176e822;
  FUN_141773630(*(undefined8 *)(&stack0x00000028 + lVar12),ppppplStack_6590,uVar27,0);
LAB_14176e57b:
  *(undefined8 *)((longlong)&uStack_40 + lVar12) = 0x14176e58a;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar12));
  return;
}

