
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_141c08ad0(longlong param_1)

{
  word *pwVar1;
  longlong *plVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined4 uVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  char *pcVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  longlong *plVar13;
  char *pcVar14;
  undefined4 *puVar15;
  int *piVar16;
  ulonglong uVar17;
  longlong lVar18;
  undefined *puVar19;
  undefined **ppuVar20;
  longlong lVar21;
  longlong *plVar22;
  longlong *plVar23;
  bool bVar24;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  float fVar25;
  undefined8 uStackX_8;
  undefined4 uStack_388;
  undefined4 uStack_384;
  undefined4 uStack_380;
  undefined4 uStack_37c;
  undefined4 auStack_378 [2];
  undefined8 uStack_370;
  longlong *plStack_368;
  int aiStack_360 [4];
  longlong *plStack_350;
  longlong *plStack_348;
  longlong *plStack_340;
  undefined *puStack_338;
  longlong lStack_330;
  undefined **ppuStack_300;
  undefined8 uStack_2f8;
  undefined *puStack_2f0;
  undefined8 uStack_2e8;
  undefined **ppuStack_2b8;
  undefined *puStack_2b0;
  undefined8 uStack_2a8;
  undefined **ppuStack_278;
  undefined *puStack_270;
  undefined8 uStack_268;
  undefined **ppuStack_238;
  undefined *puStack_230;
  undefined8 uStack_228;
  undefined **ppuStack_1f8;
  undefined *puStack_1f0;
  longlong lStack_1e8;
  undefined **ppuStack_1b8;
  undefined *puStack_1b0;
  longlong lStack_1a8;
  undefined **ppuStack_178;
  undefined *puStack_170;
  longlong lStack_168;
  undefined **ppuStack_138;
  undefined *puStack_130;
  longlong lStack_128;
  undefined **ppuStack_f8;
  undefined *puStack_f0;
  longlong lStack_e8;
  undefined **ppuStack_b8;
  longlong alStack_b0 [7];
  undefined8 uStack_78;
  undefined1 auStack_70 [56];
  undefined8 uStack_38;
  
  uStack_2f8 = 0xfffffffffffffffe;
  pcVar10 = (char *)FUN_14000f0b0();
  lVar21 = _DAT_142ea6840;
  lVar18 = _DAT_142e98bc8;
  pwVar1 = (word *)(pcVar10 + 0x10);
  plVar22 = (longlong *)0x0;
  bVar24 = false;
  if (*(longlong *)pwVar1 != 0) {
    pcVar10 = *(char **)(pcVar10 + 0x20);
    bVar24 = *(longlong *)(pcVar10 + *(longlong *)pwVar1 * 8 + -8) == param_1;
  }
  uVar9 = *(uint *)(param_1 + 0x47c);
  if (0x18 < uVar9) {
    return pcVar10;
  }
  pcVar10 = IMAGE_DOS_HEADER_140000000.e_magic +
            *(uint *)(&UNK_141c09ee0 + (longlong)(int)uVar9 * 4);
  switch(uVar9) {
  case 0:
    pcVar10 = (char *)FUN_141ef5420(param_1 + 0x550);
    if ((char)pcVar10 != '\0') {
      if (_DAT_143503b2c == 0) {
        *(undefined4 *)(param_1 + 0x47c) = 1;
        pcVar10 = (char *)FUN_141c0a810(param_1);
      }
      else {
        *(int *)(param_1 + 0x480) = _DAT_143503b2c;
        *(undefined4 *)(param_1 + 0x47c) = 7;
        _DAT_143503b2c = 0;
        uRam0000000142ea67a0 = 1;
        pcVar10 = (char *)FUN_141c0a810(param_1);
      }
    }
    break;
  case 1:
    if ((((*(byte *)(_DAT_142e99c98 + 0x188) & 0xfc) == 0) &&
        (*(byte *)(_DAT_142e99c98 + 0x188) != 1)) &&
       (uVar9 = 1, *(int *)(_DAT_142e99c98 + 0x1a0) == 0)) {
      uStack_384 = 0;
      lVar18 = FUN_14000f0b0();
      uVar12 = *(undefined8 *)(lVar18 + 0x48);
      uStackX_8 = &puStack_2f0;
      puStack_2f0 = &UNK_1426d0a08;
      ppuStack_2b8 = &puStack_2f0;
      uStack_2e8 = uVar12;
      uVar11 = FUN_14000f0b0();
      FUN_14068a710(uVar11,&UNK_1420a0ad8,&uStack_384,&puStack_2f0);
      FUN_141be4fd0(uVar12);
      uVar9 = *(uint *)(param_1 + 0x47c);
    }
    pcVar10 = (char *)(ulonglong)(uVar9 + 1);
    *(uint *)(param_1 + 0x47c) = uVar9 + 1;
    uRam0000000142ea67a0 = 1;
    break;
  case 2:
    uVar12 = FUN_14000f740();
    FUN_141d16d20(uVar12);
    uStack_380 = 1;
    lVar18 = FUN_14000f0b0();
    uVar12 = *(undefined8 *)(lVar18 + 0x48);
    uStackX_8 = &puStack_2b0;
    puStack_2b0 = &UNK_1426d0ab0;
    ppuStack_278 = &puStack_2b0;
    uStack_2a8 = uVar12;
    uVar11 = FUN_14000f0b0();
    ppuVar20 = &puStack_2b0;
    puVar15 = &uStack_380;
    puVar19 = &UNK_1420a0b20;
    goto code_r0x000141c08c9e;
  case 3:
    uVar12 = FUN_14000f740();
    FUN_141d16d20(uVar12);
    uStack_37c = 2;
    lVar18 = FUN_14000f0b0();
    uVar12 = *(undefined8 *)(lVar18 + 0x48);
    uStackX_8 = &puStack_270;
    puStack_270 = &UNK_1426d0a78;
    ppuStack_238 = &puStack_270;
    uStack_268 = uVar12;
    uVar11 = FUN_14000f0b0();
    ppuVar20 = &puStack_270;
    puVar15 = &uStack_37c;
    puVar19 = &UNK_1420a0b10;
code_r0x000141c08c9e:
    FUN_14068a710(uVar11,puVar19,puVar15,ppuVar20);
    pcVar10 = (char *)FUN_141be4fd0(uVar12);
code_r0x000141c08cab:
    *(int *)(param_1 + 0x47c) = *(int *)(param_1 + 0x47c) + 1;
    break;
  case 4:
    uVar12 = FUN_14000f740();
    FUN_141d16d20(uVar12);
    aiStack_360[1] = 1;
    aiStack_360[2] = 0;
    aiStack_360[0] = *(byte *)(_DAT_142e99c98 + 0x188) + 7;
    aiStack_360[3] = 1;
    if (*(byte *)(_DAT_142e99c98 + 0x188) < 5) {
      lVar18 = FUN_14000f0b0();
      uVar12 = *(undefined8 *)(lVar18 + 0x48);
      uStackX_8 = &puStack_230;
      puStack_230 = &UNK_1426d0960;
      ppuStack_1f8 = &puStack_230;
      uStack_228 = uVar12;
      uVar11 = FUN_14000f0b0();
      FUN_1400d5b00(uVar11,&UNK_1420a0b00,aiStack_360,&puStack_230);
      FUN_141be4fd0(uVar12);
    }
    pcVar10 = (char *)FUN_14000f740();
    if ((1 < *(uint *)(pcVar10 + 8)) &&
       (pcVar10 = (char *)FUN_14000f740(), *(int *)(pcVar10 + 8) != 4)) {
      uVar12 = FUN_14000f740();
      pcVar10 = (char *)FUN_141d14e50(uVar12);
      *(int *)(param_1 + 0x47c) = *(int *)(param_1 + 0x47c) + 1;
      return pcVar10;
    }
    goto code_r0x000141c08cab;
  case 5:
    pcVar10 = (char *)FUN_14000f740();
    if ((1 < *(uint *)(pcVar10 + 8)) &&
       (pcVar10 = (char *)FUN_14000f740(), *(int *)(pcVar10 + 8) == 4)) {
      uVar12 = FUN_14000f740();
      FUN_141d16d20(uVar12);
      FUN_141ed4880(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209dda8,0,_DAT_142756574);
      (**(code **)(**(longlong **)(param_1 + 0x488) + 0x108))(*(longlong **)(param_1 + 0x488),1);
      pcVar10 = (char *)FUN_141b3e210(*(undefined8 *)(param_1 + 0x488),1);
      *(undefined4 *)(param_1 + 0x47c) = 6;
    }
    break;
  case 6:
    pcVar10 = (char *)FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_1420a0af0);
    if ((int)pcVar10 == 0) {
      *(undefined4 *)(param_1 + 0x540) = 0;
      *(undefined4 *)(param_1 + 0x47c) = 7;
    }
    break;
  case 7:
    lVar18 = *(longlong *)(param_1 + 0x520);
    if (lVar18 == 0) {
      plVar13 = plVar22;
      if (_DAT_142ea6858 != 0) {
        if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
          iVar7 = FUN_14125eb40();
          plVar13 = (longlong *)(longlong)iVar7;
        }
        else {
          QueryPerformanceCounter(&plStack_348);
          plVar13 = plStack_348;
        }
      }
      *(ulonglong *)(param_1 + 0x520) =
           (ulonglong)((longlong)plVar13 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18);
      pcVar10 = (char *)FUN_141ed4880(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209ddd0,1,
                                      _DAT_142756574);
      *(undefined4 *)(param_1 + 0x544) = 0;
      lVar18 = _DAT_142e99738;
      *(undefined4 *)(_DAT_142e99738 + 0x60) = 1;
      if ((*(int *)(lVar18 + 100) != 1) || (*(char *)(lVar18 + 0x68) != '\0')) {
        pcVar10 = (char *)FUN_141568660(lVar18 + 0x50);
        if (((int)pcVar10 != 0) && (*(int *)(lVar18 + 0x100) == 0)) {
          if ((*(int *)(lVar18 + 0x5c) == 1) && (*(char *)(lVar18 + 0x68) == '\0'))
          goto code_r0x000141c09108;
          pcVar10 = (char *)FUN_1415684e0(lVar18 + 0x50,_DAT_1427aade4);
        }
        *(undefined4 *)(lVar18 + 0x6c) = 0;
        *(undefined4 *)(lVar18 + 100) = 1;
        *(undefined1 *)(lVar18 + 0x68) = 0;
        *(undefined4 *)(lVar18 + 0x11c) = 0x447a0000;
      }
    }
    else {
      if (*(int *)(param_1 + 0x544) == 0) {
        plVar13 = plVar22;
        if (_DAT_142ea6858 != 0) {
          if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
            iVar7 = FUN_14125eb40();
            lVar18 = *(longlong *)(param_1 + 0x520);
            plVar13 = (longlong *)(longlong)iVar7;
          }
          else {
            QueryPerformanceCounter(&plStack_340);
            lVar18 = *(longlong *)(param_1 + 0x520);
            plVar13 = plStack_340;
          }
        }
        pcVar10 = (char *)((ulonglong)((longlong)plVar13 * 1000) /
                           *(ulonglong *)(_DAT_142ea6858 + 0x18) - lVar18);
        fVar25 = (float)(longlong)pcVar10;
        if ((longlong)pcVar10 < 0) {
          fVar25 = fVar25 + _UNK_1427ab0e0;
        }
        if (*(float *)(param_1 + 0x478) * _DAT_1427aade4 < fVar25) {
          *(undefined4 *)(param_1 + 0x544) = 1;
          goto code_r0x000141c09108;
        }
      }
      plVar13 = plVar22;
      if (_DAT_142ea6858 != 0) {
        if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
          iVar7 = FUN_14125eb40();
          plVar13 = (longlong *)(longlong)iVar7;
        }
        else {
          QueryPerformanceCounter(&plStack_368);
          plVar13 = plStack_368;
        }
      }
      uVar17 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
      lVar18 = FUN_140685840();
      pcVar10 = (char *)((ulonglong)((longlong)plVar13 * 1000) / uVar17 -
                        *(longlong *)(param_1 + 0x520));
      if ((undefined1 *)(longlong)(*(int *)(lVar18 + 0x32f8) * 1000) < pcVar10) {
        *(undefined8 *)(param_1 + 0x520) = 0;
        *(undefined4 *)(param_1 + 0x47c) = 0x18;
        *(undefined4 *)(param_1 + 0x540) = 1;
        lVar18 = *(longlong *)(param_1 + 0x488);
        FUN_141edc790(*(undefined8 *)(lVar18 + 0x248));
        lVar21 = *(longlong *)(lVar18 + 0x220);
        if (((lVar21 != 0) && (*(longlong *)(lVar21 + 0x10) != 0)) &&
           (*(uint *)(lVar21 + 0x1c) < 0x10e)) {
          FUN_141635fc0();
        }
        lVar21 = *(longlong *)(lVar18 + 0x230);
        if (((lVar21 != 0) && (*(longlong *)(lVar21 + 0x10) != 0)) &&
           (*(uint *)(lVar21 + 0x1c) < 0x10e)) {
          FUN_141635fc0();
        }
        lVar18 = *(longlong *)(lVar18 + 0x228);
        if (((lVar18 != 0) && (*(longlong *)(lVar18 + 0x10) != 0)) &&
           (*(uint *)(lVar18 + 0x1c) < 0x10e)) {
          FUN_141635fc0();
        }
        FUN_140127430(0xffffffff);
        FUN_1415684e0(_DAT_142e99738 + 0x50,_DAT_142756574);
        EnterCriticalSection(0x142c7c4a0);
        _DAT_142c7c488 = _DAT_142c7c488 + -1;
        _DAT_142c7c4c8 = 0;
        if (-1 < _DAT_142c7c488) {
          _DAT_142c7c4c8 = 10;
        }
        pcVar10 = (char *)LeaveCriticalSection(0x142c7c4a0);
        return pcVar10;
      }
    }
code_r0x000141c09108:
    if (!bVar24) {
      return pcVar10;
    }
    iVar7 = FUN_1417edad0();
    if (iVar7 == 0) {
      uVar8 = FUN_14000f410();
      while( true ) {
        pcVar10 = (char *)FUN_141ed9c40(uVar8,plVar22);
        if ((int)pcVar10 != 0) break;
        uVar9 = (int)plVar22 + 1;
        plVar22 = (longlong *)(ulonglong)uVar9;
        uVar8 = extraout_XMM0_Da;
        if (0xf < uVar9) {
          return pcVar10;
        }
      }
    }
    lVar18 = *(longlong *)(param_1 + 0x488);
    FUN_141ede800(lVar18);
    FUN_141ed4880(lVar18 + 0xa8,&UNK_14209dde0,0,_DAT_142756574);
    if (*(int *)(param_1 + 0x544) == 0) {
      lVar18 = FUN_1417ea330();
      cVar6 = func_0x0001417ea420(lVar18 + 8,0x24);
      lVar18 = _DAT_142e99738;
      if ((cVar6 != '\x01') &&
         ((*(undefined4 *)(_DAT_142e99738 + 0x60) = 2, *(int *)(lVar18 + 100) != 2 ||
          (*(char *)(lVar18 + 0x68) != '\0')))) {
        iVar7 = FUN_141568660(lVar18 + 0x50);
        if ((iVar7 != 0) && (*(int *)(lVar18 + 0x100) == 0)) {
          if ((*(int *)(lVar18 + 0x5c) == 2) && (*(char *)(lVar18 + 0x68) == '\0'))
          goto code_r0x000141c093f1;
          FUN_1415684e0(lVar18 + 0x50,_DAT_1427aade4);
        }
        *(undefined4 *)(lVar18 + 0x6c) = 0;
        *(undefined4 *)(lVar18 + 100) = 2;
        *(undefined1 *)(lVar18 + 0x68) = 0;
        *(undefined4 *)(lVar18 + 0x11c) = 0x447a0000;
      }
    }
    else {
      *(undefined4 *)(param_1 + 0x544) = 0;
    }
code_r0x000141c093f1:
    FUN_141565f40(_DAT_142e99738 + 0x140,0x59,0,0,1);
    *(undefined4 *)(param_1 + 0x47c) = 8;
    pcVar10 = (char *)FUN_141b3e100(*(undefined8 *)(param_1 + 0x488),1);
    break;
  case 8:
    pcVar10 = (char *)FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209de68);
    if ((int)pcVar10 == 0) {
      if (*(longlong *)(param_1 + 0x4a8) != 0) {
        LOCK();
        uVar9 = *(uint *)(param_1 + 0x4f0);
        if (uVar9 == 0) {
          *(uint *)(param_1 + 0x4f0) = 0;
        }
        else {
          pcVar10 = (char *)(ulonglong)uVar9;
        }
        UNLOCK();
        if (uVar9 == 0) {
          return pcVar10;
        }
        FUN_141efd9e0();
      }
      lVar18 = FUN_14000f740();
      if ((*(uint *)(lVar18 + 8) < 2) || (lVar18 = FUN_14000f740(), *(int *)(lVar18 + 8) == 4)) {
        uVar12 = FUN_14000f740();
        FUN_141d16d20(uVar12);
      }
      pcVar10 = (char *)FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209de48);
      if (((int)pcVar10 == 0) &&
         (pcVar10 = (char *)FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209de38),
         (int)pcVar10 == 0)) {
        pcVar10 = (char *)FUN_141c07570(param_1,*(int *)(param_1 + 0x480) == 0);
        *(undefined4 *)(param_1 + 0x47c) = 9;
      }
    }
    break;
  case 9:
    if (bVar24) {
      *(undefined4 *)(param_1 + 0x47c) = 0xb;
    }
    break;
  case 10:
    goto code_r0x000141c095ac;
  case 0xb:
    if (!bVar24) {
      return pcVar10;
    }
    if (*(int *)(param_1 + 0x534) == 0) {
      uVar12 = FUN_140185ed0();
      pcVar10 = (char *)FUN_141eedbd0(uVar12);
      if ((int)pcVar10 == 0) goto code_r0x000141c095ac;
      *(undefined4 *)(param_1 + 0x534) = 1;
    }
    uVar12 = FUN_140185ed0();
    FUN_141eedaf0(uVar12);
    pcVar14 = (char *)FUN_140185ed0();
    pcVar10 = pcVar14;
    if (pcVar14[0x3dcc] == '\0') {
      piVar16 = (int *)(pcVar14 + 0x350);
      do {
        if (*piVar16 == 0) {
          pcVar10 = (char *)(longlong)(int)plVar22;
          if (*(longlong *)(pcVar14 + (longlong)pcVar10 * 0x90 + 0x348) == 0)
          goto code_r0x000141c095ac;
          break;
        }
        uVar9 = (int)plVar22 + 1;
        plVar22 = (longlong *)(ulonglong)uVar9;
        piVar16 = piVar16 + 0x24;
      } while (uVar9 < 0x68);
      pcVar10 = (char *)0xa;
      *(undefined4 *)(param_1 + 0x47c) = 10;
    }
    goto code_r0x000141c095ac;
  case 0xc:
    pcVar10 = (char *)FUN_14173e620();
    if ((int)pcVar10 == 0) {
      pcVar10 = (char *)FUN_141c08020(param_1);
    }
    break;
  case 0xe:
    if (!bVar24) {
      return pcVar10;
    }
    uVar12 = FUN_14000f0b0();
    puVar19 = &UNK_1420a0b30;
    goto code_r0x000141c09eb6;
  case 0x11:
    *(undefined1 *)(_DAT_142ea6840 + 0x46d1) = 0;
    plVar13 = (longlong *)(lVar21 + 8);
    lVar18 = lVar21;
    plVar23 = plVar22;
    if (plVar13 <= (longlong *)(lVar21 + 0x968U)) {
      do {
        plVar2 = (longlong *)*plVar13;
        if ((plVar2 != (longlong *)0x0) &&
           (iVar7 = (**(code **)(*plVar2 + 0x10))(plVar2), iVar7 != 0)) {
          FUN_141f02b40(plVar2);
        }
        plVar13 = plVar13 + 1;
        plVar23 = (longlong *)((longlong)plVar23 + 1);
        lVar18 = _DAT_142ea6840;
      } while (plVar23 != (longlong *)0x12c);
    }
    plVar13 = (longlong *)(lVar21 + 0x1918);
    if (plVar13 <= (longlong *)(lVar21 + 0x3858U)) {
      do {
        plVar23 = (longlong *)*plVar13;
        if ((plVar23 != (longlong *)0x0) &&
           (iVar7 = (**(code **)(*plVar23 + 0x10))(plVar23), iVar7 != 0)) {
          FUN_141f02b40(plVar23);
        }
        plVar13 = plVar13 + 1;
        plVar22 = (longlong *)((longlong)plVar22 + 1);
        lVar18 = _DAT_142ea6840;
      } while (plVar22 != (longlong *)0x3e8);
    }
    if (*(char *)(lVar18 + 0x46d1) != '\0') {
      FUN_141720240(&DAT_142c64650);
      uVar12 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aaad);
      FUN_14000fd60(uVar12,0,0);
      lVar18 = _DAT_142ea6840;
    }
    *(undefined1 *)(lVar18 + 0x46d1) = 0;
    pcVar10 = (char *)FUN_141b3e100(*(undefined8 *)(param_1 + 0x488),0);
  case 0x15:
    *(undefined4 *)(param_1 + 0x47c) = 0x13;
    break;
  case 0x12:
    pcVar10 = (char *)FUN_141b3e780(*(undefined8 *)(param_1 + 0x488));
    if ((char)pcVar10 == '\0') {
      FUN_141b3e870(*(undefined8 *)(param_1 + 0x488));
      pcVar10 = (char *)FUN_14000f410();
      if ((*(int *)(pcVar10 + 0x550) != 1) || (bVar24)) {
        *(undefined4 *)(param_1 + 0x47c) = 0x11;
      }
    }
    break;
  case 0x13:
    iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209de78);
    if ((iVar7 == 0) &&
       (iVar7 = FUN_141ed1040(*(longlong *)(param_1 + 0x488) + 0xa8,&UNK_14209de58), iVar7 == 0)) {
      lVar18 = *(longlong *)(param_1 + 0x488);
      FUN_141ede800(lVar18);
      FUN_141ed4880(lVar18 + 0xa8,&UNK_14209de00,1,_DAT_142756574);
    }
    if ((*(int *)(param_1 + 0x538) != 0) && (iVar7 = FUN_14173e620(), iVar7 == 0)) {
      FUN_141c08220(param_1);
      *(undefined4 *)(param_1 + 0x538) = 0;
    }
    if (*(int *)(param_1 + 0x530) != 0) {
      lVar18 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar18 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar18 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x979 + lVar18)
                 + lVar18;
      }
      FUN_14000fd60(lVar18,0,0);
      *(undefined4 *)(param_1 + 0x530) = 0;
    }
    lVar18 = _DAT_142ea6840;
    uVar9 = *(uint *)(param_1 + 0x53c);
    pcVar10 = (char *)(longlong)(int)uVar9;
    if (uVar9 == 0xffffffff) {
      return (char *)0xffffffffffffffff;
    }
    if (9 < uVar9) goto code_r0x000141c09e11;
    switch(uVar9) {
    case 0:
      uStack_388 = 0xffffffff;
      uStackX_8 = (undefined **)((ulonglong)uStackX_8._4_4_ << 0x20);
      pcVar10 = (char *)FUN_141c0a620(IMAGE_DOS_HEADER_140000000.e_magic +
                                      *(uint *)(&UNK_141c09f44 + (longlong)pcVar10 * 4),&uStack_388,
                                      &uStackX_8);
      uVar8 = uStack_388;
      if ((int)pcVar10 != 0) {
        uVar5 = (undefined4)uStackX_8;
        pcVar10 = (char *)FUN_141c0a370(extraout_XMM0_Da_00,uStack_388,
                                        (ulonglong)uStackX_8 & 0xffffffff);
        if ((int)pcVar10 != 0) {
          if (*(longlong *)(param_1 + 0x488) != 0) {
            FUN_141b3e910();
            (**(code **)(**(longlong **)(param_1 + 0x488) + 0x240))();
          }
          plVar22 = (longlong *)FUN_14000f740();
          FUN_141d0f360(plVar22);
          FUN_141d0f2d0(plVar22);
          piVar16 = (int *)(*plVar22 + 0x1c0);
          FUN_141629440(*plVar22,0xffffffff,piVar16);
          *(uint *)(plVar22 + 1) = (uint)(*piVar16 == 0);
          uVar12 = FUN_141ebe480();
          pcVar10 = (char *)FUN_141ebe1b0(uVar12);
          lVar18 = lRam0000000142ea6698;
          *(undefined4 *)(lRam0000000142ea6698 + 0x34c) = uVar8;
          *(undefined4 *)(lVar18 + 0x350) = uVar5;
          *(undefined4 *)(param_1 + 0x538) = 1;
          *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
          return pcVar10;
        }
      }
      goto code_r0x000141c09e11;
    case 1:
      if (*(longlong *)(param_1 + 0x488) != 0) {
        FUN_141b3e910();
        (**(code **)(**(longlong **)(param_1 + 0x488) + 0x240))();
      }
      pcVar10 = (char *)FUN_14173eab0();
      *(undefined4 *)(param_1 + 0x538) = 1;
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 2:
      *(undefined1 *)(lRam0000000142ea6698 + 0x381) = 0;
      if (*(longlong *)(param_1 + 0x488) != 0) {
        FUN_141b3e910();
        (**(code **)(**(longlong **)(param_1 + 0x488) + 0x240))();
      }
      puStack_338 = &UNK_1426d0998;
      ppuStack_300 = &puStack_338;
      uStackX_8 = &puStack_338;
      plStack_368 = alStack_b0;
      uStack_78 = 0;
      lStack_330 = param_1;
      if (ppuStack_300 != (undefined **)0x0) {
        uStack_78 = (*_UNK_1426d0998)(ppuStack_300,alStack_b0);
      }
      uVar12 = FUN_14000f0b0();
      FUN_140691b10(uVar12,&UNK_1425a8fc0);
      if (ppuStack_300 != (undefined **)0x0) {
        (**(code **)(*ppuStack_300 + 0x20))
                  (ppuStack_300,
                   CONCAT71((int7)((ulonglong)&puStack_338 >> 8),ppuStack_300 != &puStack_338));
        ppuStack_300 = (undefined **)0x0;
      }
      *(undefined4 *)(param_1 + 0x47c) = 0x15;
      pcVar10 = (char *)FUN_141b3e100(*(undefined8 *)(param_1 + 0x488),1);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 3:
      FUN_1416c6b70(_DAT_142e98bc8,1);
      FUN_141f0fc80(lVar18);
      if ((*(uint **)(lVar18 + 0x4710) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar9 = **(uint **)(lVar18 + 0x4710);
        if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
          plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
        }
      }
      for (; plVar22 != (longlong *)0x0; plVar22 = (longlong *)plVar22[1]) {
        FUN_141f24610(lVar18,*(undefined2 *)(*plVar22 + 8));
      }
      FUN_140010a20(lVar18 + 0x4708);
      FUN_141b3e910(*(undefined8 *)(param_1 + 0x488));
      auStack_378[0] = 0;
      uStackX_8 = &puStack_1f0;
      puStack_1f0 = &UNK_1426d0848;
      ppuStack_1b8 = &puStack_1f0;
      lStack_1e8 = param_1;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_14068a9b0(uVar12,&UNK_1420a0ba0,auStack_378,&puStack_1f0);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 4:
      uStackX_8 = (undefined **)auStack_70;
      uStack_38 = 0;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_14068ab20(uVar12);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 5:
      FUN_141b3e910(*(undefined8 *)(param_1 + 0x488));
      uStackX_8 = &puStack_1b0;
      puStack_1b0 = &UNK_1426d08f0;
      ppuStack_178 = &puStack_1b0;
      lStack_1a8 = param_1;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_14068acc0(uVar12);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 6:
      FUN_141b3e910(*(undefined8 *)(param_1 + 0x488));
      uStackX_8 = &puStack_170;
      puStack_170 = &UNK_1426d08b8;
      ppuStack_138 = &puStack_170;
      lStack_168 = param_1;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_14068ae90(uVar12,&UNK_1420a0b68);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 7:
      FUN_141b3e910(*(undefined8 *)(param_1 + 0x488));
      uStack_370 = 2;
      uStackX_8 = &puStack_130;
      puStack_130 = &UNK_1426d0bc8;
      ppuStack_f8 = &puStack_130;
      lStack_128 = param_1;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_140689b80(uVar12,&UNK_1420a0be8,&uStack_370,&puStack_130);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 8:
      FUN_141b3e910(*(undefined8 *)(param_1 + 0x488));
      uStackX_8 = &puStack_f0;
      puStack_f0 = &UNK_1426d0c00;
      ppuStack_b8 = &puStack_f0;
      lStack_e8 = param_1;
      uVar12 = FUN_14000f0b0();
      pcVar10 = (char *)FUN_14068b020(uVar12);
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
      break;
    case 9:
      pcVar10 = (char *)FUN_141c07c50(param_1);
code_r0x000141c09e11:
      *(undefined4 *)(param_1 + 0x53c) = 0xffffffff;
    }
    break;
  case 0x14:
    pcVar10 = (char *)FUN_141b3e780(*(undefined8 *)(param_1 + 0x488));
    if ((char)pcVar10 == '\0') {
      FUN_141b3e870(*(undefined8 *)(param_1 + 0x488));
      FUN_141b3e100(*(undefined8 *)(param_1 + 0x488),0);
      *(undefined4 *)(param_1 + 0x47c) = 0x13;
      pcVar10 = (char *)FUN_14000f410();
    }
    break;
  case 0x16:
    iVar7 = *(int *)(_DAT_142e98bc8 + 0xd0);
    if (iVar7 != 9) {
      iVar7 = 3;
      *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 3;
    }
    if ((((1 < (byte)(*(char *)(lVar18 + 0x72f0) - 2U)) && (*(char *)(lVar18 + 0x1ebdd1) == '\0'))
        && (*(char *)(lVar18 + 0x1ebdd2) == '\0')) && (iVar7 != 9)) {
      *(undefined4 *)(lVar18 + 0xd0) = 1;
    }
    uVar12 = FUN_14000f0b0();
    puVar19 = &UNK_1425c0040;
code_r0x000141c09eb6:
    pcVar10 = (char *)FUN_14068a8c0(uVar12,puVar19);
    break;
  case 0x17:
    *(undefined4 *)(param_1 + 0x47c) = 0x18;
    break;
  case 0x18:
    if (*(int *)(param_1 + 0x540) != 0) {
      FUN_141b3e210(*(undefined8 *)(param_1 + 0x488),0);
      lVar18 = _DAT_142ea6858;
      lVar21 = _DAT_142ea65b8;
      do {
        plVar13 = plVar22;
        if (lVar18 != 0) {
          if (*(char *)(lVar18 + 0x12) == '\0') {
            iVar7 = FUN_14125eb40();
            plVar13 = (longlong *)(longlong)iVar7;
            lVar18 = _DAT_142ea6858;
            lVar21 = _DAT_142ea65b8;
          }
          else {
            QueryPerformanceCounter(&plStack_350);
            plVar13 = plStack_350;
            lVar18 = _DAT_142ea6858;
            lVar21 = _DAT_142ea65b8;
          }
        }
        auVar3._8_8_ = 0;
        auVar3._0_8_ = *(ulonglong *)(lVar18 + 0x18);
        auVar4._8_8_ = 0;
        auVar4._0_8_ = (longlong)plVar13 * 1000;
        uVar17 = SUB168(auVar4 / auVar3,0) / 0xffff;
        uVar8 = func_0x000141b95410(lVar21,uVar17,SUB162(auVar4 / auVar3,0) + (short)uVar17);
        uVar9 = func_0x0001417f04f0(uVar8);
      } while (uVar9 == *(uint *)(param_1 + 0x514));
      iVar7 = *(int *)(lVar21 + 0x162c);
      if ((uint)(*(int *)(lVar21 + 0x1630) + iVar7) <= uVar9) {
        iVar7 = -iVar7;
      }
      FUN_141b95110(lVar21,uVar9 + iVar7);
      *(uint *)(param_1 + 0x514) = uVar9;
      FUN_1415684e0(_DAT_142e99738 + 0x50,_DAT_142756574);
    }
    *(undefined4 *)(param_1 + 0x47c) = 5;
    *(undefined4 *)(param_1 + 0x540) = 0;
    pcVar10 = (char *)FUN_14000f740();
    if ((1 < *(uint *)(pcVar10 + 8)) &&
       (pcVar10 = (char *)FUN_14000f740(), *(int *)(pcVar10 + 8) != 4)) {
      uVar12 = FUN_14000f740();
      pcVar10 = (char *)FUN_141d14e50(uVar12);
    }
  }
  return pcVar10;
code_r0x000141c095ac:
  if (!bVar24) {
    return pcVar10;
  }
  *(undefined4 *)(param_1 + 0x47c) = 0x12;
  lVar18 = _DAT_142ea6840;
  puVar15 = *(undefined4 **)(_DAT_142ea6840 + 0x3860);
  if ((puVar15 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar15 = *(undefined4 **)(lVar18 + 0x3860);
    }
    if ((puVar15 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      FUN_140015010(0x1434c8620,*puVar15);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  lVar21 = _DAT_142ea6840;
  for (plVar22 = (longlong *)(lVar18 + 0x1918); _DAT_142ea6840 = lVar21,
      plVar22 != (longlong *)(lVar18 + 0x3858); plVar22 = plVar22 + 1) {
    plVar13 = (longlong *)*plVar22;
    if ((plVar13 != (longlong *)0x0) &&
       (iVar7 = (**(code **)(*plVar13 + 0x10))(plVar13), iVar7 != 0)) {
      FUN_141f0ba20(lVar18,plVar13);
    }
    lVar21 = _DAT_142ea6840;
  }
  pcVar10 = (char *)FUN_140010a20((longlong *)(lVar21 + 0x1908));
  for (plVar22 = (longlong *)(lVar21 + 0x15e8); plVar22 != (longlong *)(lVar21 + 0x1908);
      plVar22 = plVar22 + 1) {
    plVar13 = (longlong *)*plVar22;
    if ((plVar13 != (longlong *)0x0) &&
       (pcVar10 = (char *)(**(code **)(*plVar13 + 0x10))(plVar13), (int)pcVar10 != 0)) {
      pcVar10 = (char *)FUN_141f0bb20(lVar21,plVar13);
    }
  }
  return pcVar10;
}

