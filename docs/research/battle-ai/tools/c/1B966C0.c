
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b966c0(undefined8 *param_1)

{
  ushort uVar1;
  int *piVar2;
  undefined8 *puVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  uint uVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  char cVar11;
  char cVar12;
  int iVar13;
  undefined4 uVar14;
  longlong lVar15;
  int *piVar16;
  longlong lVar17;
  longlong lVar18;
  longlong *plVar19;
  longlong *plVar20;
  undefined8 uVar21;
  short *psVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  longlong lVar25;
  undefined8 *puVar26;
  longlong *plVar27;
  undefined1 auStack_3f8 [32];
  char acStack_3d8 [4];
  int iStack_3d4;
  longlong *plStack_3d0;
  undefined4 auStack_3c8 [2];
  undefined8 uStack_3c0;
  uint uStack_3b8;
  undefined4 uStack_3b4;
  longlong lStack_3b0;
  longlong lStack_3a8;
  longlong lStack_3a0;
  undefined8 *puStack_398;
  undefined8 *puStack_390;
  undefined8 *puStack_388;
  undefined8 *puStack_380;
  longlong lStack_378;
  undefined *puStack_370;
  longlong lStack_368;
  undefined **ppuStack_338;
  undefined8 uStack_330;
  undefined2 uStack_328;
  undefined8 *apuStack_320 [3];
  ulonglong uStack_308;
  undefined8 uStack_300;
  undefined8 uStack_2f8;
  undefined8 uStack_2f0;
  undefined4 uStack_2e8;
  undefined4 uStack_2e4;
  undefined4 uStack_2e0;
  undefined4 uStack_2dc;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  undefined4 uStack_2d0;
  undefined4 uStack_2cc;
  undefined8 uStack_2c8;
  undefined4 uStack_2c0;
  undefined4 uStack_2bc;
  undefined4 uStack_2b8;
  undefined4 uStack_2b4;
  undefined1 uStack_2b0;
  undefined1 uStack_2af;
  undefined1 uStack_2ae;
  undefined1 uStack_2ad;
  undefined1 uStack_2ac;
  undefined1 uStack_2ab;
  undefined1 uStack_2aa;
  undefined1 uStack_2a9;
  undefined1 uStack_2a8;
  undefined1 uStack_2a7;
  undefined1 uStack_2a6;
  undefined1 uStack_2a5;
  undefined4 uStack_2a4;
  undefined4 uStack_2a0;
  undefined8 uStack_29c;
  undefined1 uStack_294;
  undefined1 uStack_293;
  undefined1 uStack_292;
  undefined1 uStack_291;
  undefined1 uStack_290;
  undefined1 uStack_28f;
  undefined1 uStack_28e;
  undefined1 uStack_28d;
  undefined1 uStack_28c;
  undefined1 uStack_28b;
  undefined1 uStack_28a;
  undefined1 uStack_289;
  undefined1 uStack_288;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined4 uStack_210;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  undefined1 uStack_204;
  undefined1 uStack_203;
  undefined1 uStack_202;
  undefined1 uStack_201;
  undefined1 uStack_200;
  undefined1 uStack_1ff;
  undefined1 uStack_1fe;
  undefined1 uStack_1fd;
  undefined1 uStack_1fc;
  undefined1 uStack_1fb;
  undefined1 uStack_1fa;
  undefined1 uStack_1f9;
  undefined1 uStack_1f8;
  undefined *puStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  char cStack_1d8;
  undefined1 uStack_1d0;
  undefined1 uStack_48;
  ulonglong uStack_38;
  
  uStack_330 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_3f8;
  lStack_3b0 = _DAT_142e98bc8;
  cVar12 = *(char *)(_DAT_142e98bc8 + 0x1ed59f);
  acStack_3d8[0] = cVar12;
  lVar15 = FUN_14000f0b0();
  plVar19 = *(longlong **)(lVar15 + 0x20);
  plVar20 = plVar19 + *(longlong *)(lVar15 + 0x10);
  for (; plVar19 != plVar20; plVar19 = plVar19 + 1) {
    lVar15 = *plVar19;
    iVar13 = FUN_141f3ae00(lVar15 + 0x71,&UNK_14209f3f0);
    if (iVar13 == 0) goto LAB_141b96756;
  }
  lVar15 = 0;
LAB_141b96756:
  puVar3 = _DAT_1435100b8;
  lVar25 = _DAT_142ea65b8;
  lVar18 = 0;
  uStack_3b8 = *(uint *)(_DAT_142e99738 + 0x60);
  uStack_3b4 = *(undefined4 *)(_DAT_142e99738 + 0xe70);
  puStack_380 = _DAT_1435100b8;
  plVar20 = (longlong *)*_DAT_1435100b8;
  piVar2 = (int *)_DAT_1435100b8[0x11];
  piVar16 = (int *)_DAT_1435100b8[0x10];
  if (piVar16 == piVar2) {
LAB_141b967bf:
    iStack_3d4 = 0;
  }
  else {
    do {
      if (piVar16[1] == *(int *)(_DAT_1435100b8 + 0x13)) break;
      piVar16 = piVar16 + 2;
    } while (piVar16 != piVar2);
    if (piVar16 == piVar2) goto LAB_141b967bf;
    iStack_3d4 = *piVar16;
  }
  lStack_3a8 = _DAT_142ea65b8;
  *(undefined1 *)(_DAT_142ea65b8 + 0x204d) = 0;
  *(undefined4 *)((longlong)puVar3 + 0x9c) = 0;
  plStack_3d0 = plVar20;
  if (*(int *)(param_1 + 4) == 2) {
    uStack_278 = 0;
    uStack_240 = 0;
    uStack_238 = 0;
    uStack_230 = 0;
    uStack_228 = 0;
    uStack_220 = 0;
    uStack_218 = 0;
    uStack_208 = 0;
    puStack_1f0 = &UNK_14271e4b8;
    uStack_1e8 = 0;
    uStack_1e0 = 0;
    uStack_1e8 = FUN_140010f60(piVar2,0,0);
    cStack_1d8 = '\0';
    uStack_1d0 = 0;
    _DAT_142e99708 = &uStack_278;
    uStack_270 = 0;
    uStack_268 = 0;
    uStack_260 = 0;
    uStack_258 = 0;
    uStack_250 = 0;
    uStack_248 = 0;
    uStack_210 = 0;
    uStack_20c = 0;
    lVar15 = FUN_14000f740();
    if ((*(int *)(lVar15 + 8) != 4) && (lVar15 = FUN_14000f740(), 1 < *(uint *)(lVar15 + 8))) {
      FUN_140127430(200,0);
    }
    FUN_141b97640(param_1);
    lVar15 = FUN_14000f740();
    if ((*(int *)(lVar15 + 8) != 4) && (lVar15 = FUN_14000f740(), 1 < *(uint *)(lVar15 + 8))) {
      FUN_140127430(200,0);
    }
    _DAT_142e99708 = (undefined8 *)0x0;
    puStack_1f0 = &UNK_14271e4b8;
    if (cStack_1d8 == '\0') {
      FUN_141ef56f0(&puStack_1f0);
    }
    FUN_140010c50(&uStack_1e8);
    uVar21 = uStack_1e8;
    lVar15 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar15 + 0x28) + 0x58))(*(longlong **)(lVar15 + 0x28),uVar21);
    goto LAB_141b97478;
  }
  lVar17 = FUN_1417ea330();
  func_0x0001417e4f00(&uStack_308,lVar17 + 8);
  if (_DAT_142ea65b8 != 0) {
    lVar18 = _DAT_142ea65b8 + 0x110;
  }
  lStack_378 = lVar18 + 0x14d8;
  FUN_140010a20(lStack_378);
  lVar18 = FUN_14000f740();
  if (((*(int *)(lVar18 + 8) != 4) && (lVar18 = FUN_14000f740(), 1 < *(uint *)(lVar18 + 8))) &&
     (cVar12 == '\0')) {
    FUN_140127430(200,0);
  }
  lVar18 = _DAT_142ea65b8;
  _DAT_142ea65c0 = 0;
  if (_DAT_142e9a920 != 0) {
    if (((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
       (*(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffff5,
       lVar18 != -0x110)) {
      *(uint *)(lVar18 + 300) = *(uint *)(lVar18 + 300) & 0xfffffffb;
    }
    cVar11 = func_0x0001417ea420(&uStack_308,0x29);
    if ((cVar11 == '\0') &&
       (uVar1 = *(ushort *)((longlong)param_1 + 0x24), (ushort)(uVar1 - 1) < 0x4b0)) {
      if (0x4b0 < (ulonglong)uVar1) {
        FUN_140584f70();
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      plVar19 = *(longlong **)(_DAT_142e98bc8 + ((ulonglong)uVar1 + 0xaa9c1) * 8);
      if (((plVar19 != (longlong *)0x0) &&
          (cVar11 = (**(code **)(*plVar19 + 0x48))(plVar19), lVar18 = _DAT_142ea65b8, cVar11 != '\0'
          )) && (*(char *)((longlong)plVar19 + 0xfc) != '\0')) {
        uStack_278 = uStack_308;
        uStack_270 = uStack_300;
        uStack_268 = uStack_2f8;
        uStack_260 = uStack_2f0;
        uStack_258 = CONCAT44(uStack_2e4,uStack_2e8);
        uStack_250 = CONCAT44(uStack_2dc,uStack_2e0);
        uStack_248 = CONCAT44(uStack_2d4,uStack_2d8);
        uStack_240 = CONCAT44(uStack_2cc,uStack_2d0);
        uStack_230 = CONCAT44(uStack_2bc,uStack_2c0);
        uStack_228 = CONCAT44(uStack_2b4,uStack_2b8);
        uStack_220 = CONCAT17(uStack_2a9,
                              CONCAT16(uStack_2aa,
                                       CONCAT15(uStack_2ab,
                                                CONCAT14(uStack_2ac,
                                                         CONCAT13(uStack_2ad,
                                                                  CONCAT12(uStack_2ae,
                                                                           CONCAT11(uStack_2af,
                                                                                    uStack_2b0))))))
                             );
        uStack_200 = uStack_290;
        uStack_218._0_2_ = CONCAT11(uStack_2a7,uStack_2a8);
        uStack_1ff = uStack_28f;
        uStack_1fe = uStack_28e;
        uStack_1fd = uStack_28d;
        uStack_1fc = uStack_28c;
        uStack_1fb = uStack_28b;
        uStack_1fa = uStack_28a;
        uStack_1f9 = uStack_289;
        uStack_1f8 = uStack_288;
        uStack_218 = CONCAT44(uStack_2a4,
                              CONCAT13(uStack_2a5,CONCAT12(uStack_2a6,(undefined2)uStack_218)));
        uStack_210 = uStack_2a0;
        uStack_20c = (undefined4)uStack_29c;
        uStack_208 = (undefined4)((ulonglong)uStack_29c >> 0x20);
        uStack_204 = uStack_294;
        uStack_203 = uStack_293;
        uStack_202 = uStack_292;
        uStack_201 = uStack_291;
        uStack_238 = uStack_2c8;
        FUN_1417e7660(&uStack_278,3,0);
        lVar18 = FUN_1417ea330();
        func_0x0001417e4f00(lVar18 + 8,&uStack_278);
        lVar18 = _DAT_142ea65b8;
      }
    }
    if (((DAT_142e9a58a != '\0') && (lVar18 != 0)) && (lVar18 != -0x110)) {
      *(uint *)(lVar18 + 300) = *(uint *)(lVar18 + 300) | 4;
    }
  }
  plVar19 = (longlong *)0x0;
  if ((param_1[5] == 0) && (cVar12 == '\0')) {
    lVar18 = FUN_140014ed0();
    auStack_3c8[0] = 0x35;
    uStack_3c0 = 0;
    lStack_3a0 = (**(code **)(**(longlong **)(lVar18 + 0x118) + 0x28))
                           (*(longlong **)(lVar18 + 0x118),0x1b0,auStack_3c8);
    if (lStack_3a0 != 0) {
      plVar19 = (longlong *)FUN_14162a680(lStack_3a0);
    }
    param_1[5] = plVar19;
    (**(code **)(*plVar19 + 0x30))(plVar19,0);
    (**(code **)(*(longlong *)param_1[5] + 0x48))();
  }
  lVar18 = FUN_14000f0b0();
  plVar27 = *(longlong **)(lVar18 + 0x20);
  plVar19 = plVar27 + *(longlong *)(lVar18 + 0x10);
  for (; plVar27 != plVar19; plVar27 = plVar27 + 1) {
    lVar18 = *plVar27;
    iVar13 = FUN_141f3ae00(lVar18 + 0x71,&UNK_14209f448);
    plVar20 = plStack_3d0;
    if (iVar13 == 0) {
      if (lVar18 != 0) {
        FUN_141575310(*(undefined8 *)
                       (*(longlong *)(*(longlong *)(*(longlong *)(lVar18 + 0x478) + 0x138) + 0x60) +
                       0x10));
        plVar20 = plStack_3d0;
      }
      break;
    }
  }
  lVar18 = lStack_3b0;
  if (((*(char *)(lStack_3b0 + 0x1ed59f) == '\0') && (plVar20 != (longlong *)0x0)) &&
     (FUN_141808e40(plVar20,0), plVar20 = _DAT_142e9a748, iStack_3d4 != 0)) {
    uVar21 = *(undefined8 *)(_DAT_142e99c98 + 400);
    if (((*_DAT_142e9a748 != 0) &&
        (plVar19 = *(longlong **)(*_DAT_142e9a748 + 0x20), plVar19 != (longlong *)0x0)) &&
       (_DAT_142e9a748[1] != 0)) {
      (**(code **)(*plVar19 + 0x38))(plVar19);
      FUN_140b80570(plVar19,0,uVar21,plVar20[1]);
      (**(code **)(*plVar19 + 0x38))(plVar19);
    }
    lVar18 = _DAT_142e99c98;
    *(undefined4 *)(puVar3 + 0x13) = 0;
    *(undefined4 *)(*(longlong *)(lVar18 + 400) + 0x2f8) = 0;
    lVar18 = lStack_3b0;
  }
  iVar13 = 0;
  if (_DAT_14350fe70 != (undefined8 *)0x0) {
    (**(code **)(*(longlong *)*_DAT_14350fe70 + 0x108))((longlong *)*_DAT_14350fe70,0);
  }
  param_1[3] = 1;
  *(undefined1 *)((longlong)param_1 + 0x26) = 1;
  plVar20 = (longlong *)FUN_141b97640(param_1);
  FUN_141b8f520(lVar25);
  FUN_141b8fa10(lVar25);
  lVar17 = FUN_14000f0b0();
  lVar17 = *(longlong *)(lVar17 + 0x48);
  if ((*(char *)(lVar18 + 0x1ed581) == '\0') && (*(char *)(lVar18 + 0x1ed580) == '\0')) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  lStack_3a0 = lVar17;
  cVar11 = FUN_141c67f90();
  cVar12 = acStack_3d8[0];
  if ((cVar11 == '\0') && (!bVar7)) {
    FUN_141b940c0(lVar25);
    FUN_1405b3500(&puStack_398,lVar25 + 0x2050);
    puVar3 = puStack_390;
    lVar18 = SUB168(SEXT816(-0x16c69ae01d272ca3) *
                    SEXT816((longlong)puStack_390 - (longlong)puStack_398),8) +
             ((longlong)puStack_390 - (longlong)puStack_398);
    if (lVar18 >> 9 == lVar18 >> 0x3f) {
      uStack_278 = uStack_278 & 0xffffffffffff0000;
      uStack_48 = 0;
      FUN_141720240(&DAT_142c64650);
      uVar21 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35b61);
      FUN_141ebb440(&uStack_278,uVar21,0x800);
      FUN_140014c70();
      psVar22 = (short *)&uStack_278;
      if ((short)uStack_278 != 0) {
        do {
          psVar22 = psVar22 + 1;
          iVar13 = iVar13 + 1;
        } while (*psVar22 != 0);
        if (iVar13 != 0) {
          if (puStack_388 == puVar3) {
            FUN_1406816e0(&puStack_398,puVar3,&uStack_278);
          }
          else {
            lVar18 = 4;
            puVar9 = &uStack_278;
            puVar10 = puVar3;
            do {
              puVar26 = puVar10;
              puVar23 = puVar9;
              uVar21 = puVar23[1];
              *puVar26 = *puVar23;
              puVar26[1] = uVar21;
              uVar21 = puVar23[3];
              puVar26[2] = puVar23[2];
              puVar26[3] = uVar21;
              uVar21 = puVar23[5];
              puVar26[4] = puVar23[4];
              puVar26[5] = uVar21;
              uVar21 = puVar23[7];
              puVar26[6] = puVar23[6];
              puVar26[7] = uVar21;
              uVar21 = puVar23[9];
              puVar26[8] = puVar23[8];
              puVar26[9] = uVar21;
              uVar21 = puVar23[0xb];
              puVar26[10] = puVar23[10];
              puVar26[0xb] = uVar21;
              uVar21 = puVar23[0xd];
              puVar26[0xc] = puVar23[0xc];
              puVar26[0xd] = uVar21;
              uVar21 = puVar23[0xf];
              puVar26[0xe] = puVar23[0xe];
              puVar26[0xf] = uVar21;
              lVar18 = lVar18 + -1;
              puVar9 = puVar23 + 0x10;
              puVar10 = puVar26 + 0x10;
            } while (lVar18 != 0);
            uVar21 = puVar23[0x11];
            puVar26[0x10] = puVar23[0x10];
            puVar26[0x11] = uVar21;
            uVar21 = puVar23[0x13];
            puVar26[0x12] = puVar23[0x12];
            puVar26[0x13] = uVar21;
            uVar14 = *(undefined4 *)((longlong)puVar23 + 0xa4);
            uVar5 = *(undefined4 *)(puVar23 + 0x15);
            uVar6 = *(undefined4 *)((longlong)puVar23 + 0xac);
            *(undefined4 *)(puVar26 + 0x14) = *(undefined4 *)(puVar23 + 0x14);
            *(undefined4 *)((longlong)puVar26 + 0xa4) = uVar14;
            *(undefined4 *)(puVar26 + 0x15) = uVar5;
            *(undefined4 *)((longlong)puVar26 + 0xac) = uVar6;
            *(undefined2 *)(puVar26 + 0x16) = *(undefined2 *)(puVar23 + 0x16);
            puStack_390 = (undefined8 *)((longlong)puVar3 + 0x232);
          }
        }
      }
    }
    if (((((lVar17 != 0) && (plVar20 != (longlong *)0x0)) &&
         (cVar12 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar12 != '\0')) &&
        ((*(char *)((longlong)plVar20 + 0xc) == '\x01' &&
         ((longlong *)plVar20[2] != (longlong *)0x0)))) &&
       (cVar12 = (**(code **)(*(longlong *)plVar20[2] + 0x48))(), cVar12 != '\0')) {
      uStack_328 = *(undefined2 *)((longlong)param_1 + 0x24);
      FUN_1405b3500(apuStack_320,&puStack_398);
      puStack_370 = &UNK_1426ce690;
      ppuStack_338 = &puStack_370;
      lStack_368 = lVar17;
      uVar21 = FUN_14000f0b0();
      FUN_140681510(uVar21);
      FUN_141be4fd0(lVar17);
      if (apuStack_320[0] != (undefined8 *)0x0) {
        lVar18 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar18 + 0x28) + 0x58))
                  (*(longlong **)(lVar18 + 0x28),apuStack_320[0]);
      }
    }
    lVar18 = FUN_14000f740();
    cVar12 = acStack_3d8[0];
    if (((*(int *)(lVar18 + 8) != 4) &&
        (lVar18 = FUN_14000f740(), cVar12 = acStack_3d8[0], 1 < *(uint *)(lVar18 + 8))) &&
       (acStack_3d8[0] == '\0')) {
      FUN_140127430(200,0);
    }
    if (puStack_398 != (undefined8 *)0x0) {
      lVar18 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar18 + 0x28) + 0x58))
                (*(longlong **)(lVar18 + 0x28),puStack_398);
    }
  }
  *(undefined1 *)((longlong)param_1 + 0x26) = 0;
  if (_DAT_142e9a920 != 0) {
    if (_DAT_142ea65c0 == 0) {
      lVar18 = FUN_1417ea330();
      func_0x0001417e4f00(lVar18 + 8,&uStack_308);
    }
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffb;
    }
  }
  _DAT_142ea65c0 = 0;
  FUN_141565cc0(_DAT_142e99738 + 0x140,0);
  plVar19 = (longlong *)param_1[5];
  if ((plVar19 != (longlong *)0x0) && (cVar12 == '\0')) {
    (**(code **)(*plVar19 + 0x108))(plVar19,0);
    uVar21 = param_1[5];
    uVar24 = FUN_14000f410();
    iVar13 = FUN_141ec1f90(uVar24,uVar21);
    if (iVar13 != 0) {
      (**(code **)(*(longlong *)param_1[5] + 0x50))();
    }
    (**(code **)(*(longlong *)param_1[5] + 0x38))
              ((longlong *)param_1[5],*(undefined8 *)(_DAT_142e99c98 + 400));
    puVar3 = (undefined8 *)param_1[5];
    if (puVar3 != (undefined8 *)0x0) {
      (**(code **)*puVar3)(puVar3,1);
      param_1[5] = 0;
    }
  }
  acStack_3d8[0] = *(char *)(lVar25 + 0x204c);
  lVar25 = FUN_14000f0b0();
  plVar27 = *(longlong **)(lVar25 + 0x20);
  plVar19 = plVar27 + *(longlong *)(lVar25 + 0x10);
  for (; plVar27 != plVar19; plVar27 = plVar27 + 1) {
    lVar25 = *plVar27;
    iVar13 = FUN_141f3ae00(lVar25 + 0x71,&UNK_14209f410);
    if (iVar13 == 0) {
      if (lVar25 == 0) goto LAB_141b97032;
      goto LAB_141b97045;
    }
  }
  lVar25 = 0;
LAB_141b97032:
  cVar12 = FUN_141727770();
  if (cVar12 == '\0') {
    cVar12 = '\0';
  }
  else {
LAB_141b97045:
    cVar12 = '\x01';
  }
  lVar18 = FUN_14000f0b0();
  if (*(char *)(lVar18 + 0x50) != '\0') {
    plVar27 = *(longlong **)(lVar18 + 0x20);
    plVar19 = plVar27 + *(longlong *)(lVar18 + 0x10);
    for (; plVar27 != plVar19; plVar27 = plVar27 + 1) {
      iVar13 = FUN_141f3ae00(*plVar27 + 0x71,&UNK_14209f430);
      if (iVar13 == 0) {
        bVar7 = true;
        goto LAB_141b97097;
      }
    }
  }
  bVar7 = false;
LAB_141b97097:
  if ((((cVar12 != '\0') || (bVar7)) && (cVar11 = FUN_141c67f90(), cVar11 == '\0')) &&
     (acStack_3d8[0] == '\0')) {
    cVar11 = FUN_141be3560(lVar15);
    lVar18 = lStack_3a0;
    plVar19 = plStack_3d0;
    if (cVar11 == '\0') {
      if ((*(char *)(lStack_3b0 + 0x1ed59f) == '\0') && (plStack_3d0 != (longlong *)0x0)) {
        (**(code **)(*plStack_3d0 + 0x20))(plStack_3d0);
        FUN_141808e40(plVar19,1);
        if (iStack_3d4 != 0) {
          FUN_141808900(puStack_380,1,iStack_3d4);
        }
        if (*(int *)((longlong)_DAT_1435100b8 + 0x9c) != 0) {
          FUN_1400e9d10();
          *(float *)(_DAT_142e99c98 + 0x1c8) =
               (_DAT_1427aade4 / (float)*(uint *)(_DAT_142e99c98 + 0x1b8)) * _DAT_1427aacb0;
          *(undefined4 *)((longlong)_DAT_1435100b8 + 0x9c) = 0;
        }
      }
    }
    else {
      puStack_370 = &UNK_1426ce6c8;
      lStack_368 = lStack_3a0;
      ppuStack_338 = &puStack_370;
      acStack_3d8[0] = cVar12;
      uVar21 = FUN_14000f0b0();
      FUN_140669370(uVar21,&UNK_14209f4b0,acStack_3d8,&puStack_370);
      FUN_141be4fd0(lVar18);
      plVar19 = (longlong *)FUN_14179b430();
      if ((plVar19 != (longlong *)0x0) &&
         (cVar11 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar11 != '\0')) {
        *(char *)(_DAT_142e98bc8 + 0x1ed317) = (char)plVar19[1];
      }
      *(undefined1 *)(lStack_3a8 + 0x204d) = 1;
    }
    if (cVar12 == '\0') {
      if ((bVar7) && (lVar15 != -0x750)) {
        FUN_141897030();
      }
    }
    else if (lVar15 + 0x9a0 != 0) {
      uVar14 = FUN_14184ea80();
      FUN_1416af9d0(lVar15 + 0x9a0,uVar14);
    }
    if ((((lVar25 != 0) && (plVar20 != (longlong *)0x0)) &&
        (cVar12 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar12 != '\0')) &&
       (((longlong *)plVar20[2] == (longlong *)0x0 ||
        (cVar12 = (**(code **)(*(longlong *)plVar20[2] + 0x48))(), cVar12 == '\0')))) {
      FUN_1415751d0(*(undefined8 *)
                     (*(longlong *)(*(longlong *)(*(longlong *)(lVar25 + 0x478) + 0x138) + 0x60) +
                     0x10));
    }
    uVar8 = uStack_3b8;
    lVar25 = (longlong)(int)uStack_3b8;
    lVar15 = _DAT_142e99738;
    if ((uStack_3b8 < 0x23) && (*(uint *)(_DAT_142e99738 + 0x5c) != uStack_3b8)) {
      FUN_1415684e0(_DAT_142e99738 + 0x50,0);
      lVar17 = _DAT_142e99738;
      lVar18 = _DAT_142e99738 + 0x50;
      *(uint *)(_DAT_142e99738 + 0x60) = uVar8;
      if ((*(uint *)(lVar17 + 100) != uVar8) || (lVar15 = lVar17, *(char *)(lVar17 + 0x68) != '\0'))
      {
        iVar13 = FUN_141568660(lVar18);
        if ((iVar13 != 0) && (*(int *)(lVar17 + 0x100) == 0)) {
          if ((*(uint *)(lVar17 + 0x5c) == uVar8) &&
             (lVar15 = _DAT_142e99738, *(char *)(lVar17 + 0x68) == '\0')) goto LAB_141b972ff;
          FUN_1415684e0(lVar18,_DAT_1427aade4);
        }
        *(undefined4 *)(lVar17 + 0x6c) = *(undefined4 *)(lVar17 + 0x74 + lVar25 * 4);
        *(uint *)(lVar17 + 100) = uVar8;
        *(undefined1 *)(lVar17 + 0x68) = 0;
        *(undefined4 *)(lVar17 + 0x11c) = 0x447a0000;
        lVar15 = _DAT_142e99738;
      }
    }
LAB_141b972ff:
    FUN_141563a90(lVar15,uStack_3b4);
  }
  if (_DAT_14350fe70 != (undefined8 *)0x0) {
    (**(code **)(*(longlong *)*_DAT_14350fe70 + 0x108))((longlong *)*_DAT_14350fe70,1);
  }
  FUN_140010a20(lStack_378);
  lVar25 = lStack_3a8;
LAB_141b97478:
  *param_1 = 0;
  param_1[3] = 0;
  *(undefined8 *)(lVar25 + 0x2058) = *(undefined8 *)(lVar25 + 0x2050);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_3f8);
  return;
}

