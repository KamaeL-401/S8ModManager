
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8ba10(longlong *param_1,undefined1 param_2,int param_3)

{
  undefined4 *puVar1;
  ushort uVar2;
  longlong lVar3;
  undefined *puVar4;
  bool bVar5;
  longlong lVar6;
  uint *puVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  longlong *plVar13;
  undefined8 uVar14;
  longlong *plVar15;
  byte bVar16;
  char cVar17;
  uint uVar18;
  longlong lVar19;
  char *pcVar20;
  undefined2 uVar21;
  uint uVar22;
  longlong lVar23;
  undefined1 uVar24;
  longlong *plVar25;
  uint uVar26;
  undefined1 *puVar27;
  ulonglong uVar28;
  undefined **ppuVar29;
  longlong *plVar30;
  byte bVar31;
  int *piVar32;
  longlong unaff_GS_OFFSET;
  undefined4 uVar33;
  undefined4 extraout_XMM0_Da;
  undefined1 auStack_428 [32];
  uint uStack_408;
  undefined1 uStack_400;
  undefined1 uStack_3f8;
  undefined1 uStack_3f0;
  undefined1 uStack_3e8;
  longlong *plStack_3d8;
  uint auStack_3d0 [2];
  undefined **ppuStack_3c8;
  undefined **ppuStack_3c0;
  undefined *puStack_3b8;
  longlong *plStack_3b0;
  longlong *plStack_3a8;
  undefined1 uStack_3a0;
  undefined1 uStack_39f;
  int iStack_398;
  undefined *puStack_390;
  uint *puStack_388;
  undefined8 *puStack_380;
  undefined *puStack_378;
  longlong *plStack_370;
  longlong *plStack_368;
  undefined4 uStack_358;
  undefined8 uStack_350;
  undefined4 uStack_348;
  undefined8 uStack_340;
  undefined *puStack_338;
  undefined8 uStack_330;
  undefined8 uStack_328;
  undefined1 uStack_320;
  undefined *puStack_318;
  undefined8 uStack_310;
  undefined8 uStack_308;
  undefined1 uStack_300;
  undefined *puStack_2f8;
  undefined8 uStack_2f0;
  undefined8 uStack_2e8;
  undefined1 uStack_2e0;
  undefined4 uStack_2d8;
  undefined4 uStack_2d4;
  undefined8 uStack_2d0;
  undefined *puStack_2c8;
  longlong *plStack_2c0;
  undefined8 uStack_2b8;
  undefined1 uStack_2b0;
  undefined1 uStack_2af;
  undefined4 auStack_2a8 [2];
  uint *puStack_2a0;
  undefined4 uStack_298;
  undefined *puStack_290;
  undefined **ppuStack_288;
  undefined **ppuStack_258;
  undefined *puStack_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined1 uStack_238;
  undefined *puStack_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined1 uStack_218;
  undefined *puStack_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined1 uStack_1f8;
  undefined *puStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined1 uStack_1d8;
  undefined8 uStack_1d0;
  undefined *puStack_1c8;
  undefined *puStack_1a8;
  undefined8 *puStack_1a0;
  undefined8 uStack_198;
  undefined1 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined1 uStack_170;
  undefined1 auStack_168 [8];
  longlong *plStack_160;
  longlong *plStack_158;
  longlong *plStack_140;
  undefined *puStack_128;
  undefined **ppuStack_120;
  undefined **ppuStack_f0;
  undefined1 auStack_e8 [56];
  undefined8 uStack_b0;
  undefined1 auStack_a8 [32];
  undefined1 auStack_88 [32];
  undefined1 auStack_68 [32];
  ulonglong uStack_48;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_1d0 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_428;
  auStack_3d0[0] = 0;
  iStack_398 = param_3;
  cVar8 = (**(code **)(*param_1 + 0x48))();
  lVar19 = _DAT_142e98bc8;
  if (cVar8 == '\0') goto LAB_141b8d2a9;
  lVar23 = _DAT_142e98bc8 + 0x1ed4e0;
  if (*(char *)(_DAT_142e98bc8 + 0x1ed580) == '\0') {
    *(undefined2 *)((longlong)param_1 + 0xfc) = 0x101;
  }
  else {
    FUN_141b41e00(param_1,param_3 != 0);
    if ((((*(char *)((longlong)param_1 + 0xc) == '\x01') &&
         (plVar15 = (longlong *)param_1[2], plVar15 != (longlong *)0x0)) &&
        (cVar8 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar8 != '\0')) &&
       (iVar9 = 0, (char)plVar15[0xb] != '\0')) {
      do {
        uVar14 = FUN_14170d750(plVar15,iVar9);
        FUN_141b41e00(uVar14,param_3 != 0);
        iVar9 = iVar9 + 1;
      } while (iVar9 < (int)(uint)*(byte *)(plVar15 + 0xb));
    }
  }
  *(undefined1 *)((longlong)param_1 + 0xf9) = 1;
  uVar33 = *(undefined4 *)(_DAT_142e98bc8 + 0x72d0);
  *(short *)(param_1 + 0x20) = (short)uVar33;
  *(char *)((longlong)param_1 + 0x102) = (char)((uint)uVar33 >> 0x10);
  if (*(char *)((longlong)param_1 + 0xfa) == '\0') {
    if (*(char *)(lVar19 + 0x1ed580) == '\0') {
      *(undefined1 *)((longlong)param_1 + 0xfa) = 1;
      goto LAB_141b8bb32;
    }
  }
  else {
LAB_141b8bb32:
    if (*(char *)(lVar19 + 0x1ed580) == '\0') {
      cVar8 = (**(code **)(*param_1 + 0x48))(param_1);
      uVar21 = 0;
      if (cVar8 != '\0') {
        uVar21 = (undefined2)param_1[1];
      }
      FUN_1417dca10(0x142c67260,uVar21);
    }
  }
  *(undefined1 *)(param_1 + 0x1f) = 1;
  *(undefined1 *)((longlong)param_1 + 0xfb) = 1;
  if (*(char *)((longlong)param_1 + 0xc) == '\x01') {
    plVar15 = (longlong *)param_1[2];
    if ((plVar15 != (longlong *)0x0) &&
       (cVar8 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar8 != '\0')) {
      *(undefined1 *)((longlong)plVar15 + 99) = 1;
    }
    cVar8 = (**(code **)(*param_1 + 0x48))(param_1);
    if (cVar8 != '\0') {
      *(undefined4 *)(param_1 + 0x13) = 0;
      *(undefined4 *)((longlong)param_1 + 0x9c) = 1;
    }
    if (*(char *)((longlong)param_1 + 0xc) != '\x01') goto LAB_141b8bc6c;
    if ((((longlong *)param_1[2] != (longlong *)0x0) &&
        (cVar8 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar8 != '\0')) &&
       (cVar8 = FUN_141b8a960(param_1), cVar8 != '\0')) {
      lVar3 = param_1[2];
      if (*(char *)(lVar19 + 0x1ed580) == '\0') {
        *(undefined2 *)(lVar3 + 0x60) = 0x100;
        lVar6 = _DAT_142e98bc8;
        *(undefined2 *)(lVar3 + 0x6e) = *(undefined2 *)(_DAT_142e98bc8 + 0x72d0);
        *(undefined1 *)(lVar3 + 0x70) = *(undefined1 *)(lVar6 + 0x72d2);
        *(undefined2 *)(lVar3 + 100) = 0x101;
      }
      else {
        iVar9 = 0;
        if (*(char *)(lVar3 + 0x58) != '\0') {
          do {
            uVar14 = FUN_14170d750(lVar3,iVar9);
            cVar8 = FUN_141b41bb0(uVar14);
            if (cVar8 == '\0') {
              *(undefined2 *)(lVar3 + 0x60) = 0x100;
              lVar6 = _DAT_142e98bc8;
              *(undefined2 *)(lVar3 + 0x6e) = *(undefined2 *)(_DAT_142e98bc8 + 0x72d0);
              *(undefined1 *)(lVar3 + 0x70) = *(undefined1 *)(lVar6 + 0x72d2);
            }
            iVar9 = iVar9 + 1;
          } while (iVar9 < (int)(uint)*(byte *)(lVar3 + 0x58));
        }
      }
    }
    if (*(char *)((longlong)param_1 + 0xc) != '\x01') goto LAB_141b8bc6c;
  }
  else {
LAB_141b8bc6c:
    FUN_1416ffc60(lVar23,param_1,param_2);
  }
  if (param_1 == *(longlong **)(_DAT_142e98bc8 + 0x556688)) {
    ppuStack_3c8 = *(undefined ***)(_DAT_142e98bc8 + 0x21dcd0);
    lVar3 = *(longlong *)(_DAT_142e98bc8 + 0x21cad0);
    plStack_3d8 = (longlong *)0x600000001;
    uVar26 = 1;
    ppuStack_3c0 = (undefined **)0x6;
    uVar28 = 1;
    do {
      iVar9 = FUN_141791740(ppuStack_3c8,param_1,uVar28 & 0xff);
      bVar31 = (char)uVar28 - 1;
      if (bVar31 < 5) {
        bVar16 = *(byte *)((uVar28 & 0xff) + 0xa9 + (longlong)ppuStack_3c8);
      }
      else {
        bVar16 = 0;
      }
      uVar22 = iVar9 + (uint)bVar16;
      uVar18 = 99;
      if (99 < bVar16) {
        uVar18 = (uint)bVar16;
      }
      if ((int)uVar18 <= (int)uVar22) {
        uVar22 = uVar18;
      }
      if (bVar31 < 5) {
        *(char *)((uVar28 & 0xff) + 0xa9 + (longlong)ppuStack_3c8) = (char)uVar22;
      }
      if ((*(char *)(lVar19 + 0x1ede7e) != '\0') && (*(char *)(lVar19 + 0x1ed5a7) != '\0')) {
        iVar9 = FUN_141791740(lVar3,param_1,uVar28 & 0xff);
        if (bVar31 < 5) {
          bVar16 = *(byte *)((uVar28 & 0xff) + 0xa9 + lVar3);
        }
        else {
          bVar16 = 0;
        }
        uVar22 = iVar9 + (uint)bVar16;
        uVar18 = 99;
        if (99 < bVar16) {
          uVar18 = (uint)bVar16;
        }
        if ((int)uVar18 <= (int)uVar22) {
          uVar22 = uVar18;
        }
        if (bVar31 < 5) {
          *(char *)((uVar28 & 0xff) + 0xa9 + lVar3) = (char)uVar22;
        }
      }
      uVar26 = uVar26 + 1;
      uVar28 = (ulonglong)uVar26;
    } while (uVar26 != (uint)ppuStack_3c0);
  }
  if ((param_1 == *(longlong **)(_DAT_142e98bc8 + 0x556770)) ||
     (param_1 == *(longlong **)(_DAT_142e98bc8 + 0x556778))) {
    lVar3 = *(longlong *)(_DAT_142e98bc8 + 0x21d270);
    ppuStack_3c8 = (undefined **)0x600000001;
    uVar26 = 1;
    uVar28 = 1;
    do {
      cVar8 = FUN_141791740(lVar3,param_1,uVar28 & 0xff);
      if ((byte)((char)uVar28 - 1U) < 5) {
        cVar17 = *(char *)((uVar28 & 0xff) + 0xa9 + lVar3);
      }
      else {
        cVar17 = '\0';
      }
      if ((byte)((char)uVar28 - 1U) < 5) {
        *(char *)((uVar28 & 0xff) + 0xa9 + lVar3) = cVar8 + cVar17;
      }
      uVar26 = uVar26 + 1;
      uVar28 = (ulonglong)uVar26;
    } while (uVar26 != 6);
  }
  *(undefined8 *)(lVar19 + 0x1ed580) = 0;
  *(undefined2 *)(lVar19 + 0x1ed588) = 0;
  uVar28 = 0;
  do {
    iVar9 = (int)uVar28;
    *(undefined1 *)(uVar28 + 0x99e + lVar23) = 0;
    if (iVar9 + 1U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 1U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 2U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 2U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 3U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 3U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 4U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 4U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 5U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 5U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 6U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 6U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 7U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 7U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 8U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 8U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 9U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 9U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 10U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 10U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0xbU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0xbU) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0xcU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0xcU) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0xdU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0xdU) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0xeU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0xeU) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0xfU < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0xfU) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0x10U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0x10U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0x11U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0x11U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0x12U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0x12U) + 0x99e + lVar23) = 0;
    }
    if (iVar9 + 0x13U < 0x14) {
      *(undefined1 *)((ulonglong)(iVar9 + 0x13U) + 0x99e + lVar23) = 0;
    }
    uVar28 = (ulonglong)(iVar9 + 0x14U);
  } while (iVar9 + 0x14U < 0x14);
  *(undefined2 *)(_DAT_142e9c960 + 0x3b2) = 0;
  FUN_141b413c0(param_1);
  lVar19 = _DAT_142e9c960;
  uVar2 = *(ushort *)(_DAT_142e9c960 + 0x3b2);
  if ((uVar2 != 0) && ((ushort)(uVar2 - 0x191) < 0x32)) {
    if (uVar2 - 0x15f < 100) {
      *(undefined1 *)((ulonglong)(uVar2 - 0x15f) + 0xa0 + lVar23) = 0;
    }
    *(undefined2 *)(lVar19 + 0x3b2) = 0;
  }
  if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
    FUN_141bcc0a0();
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x557390);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
    do {
      plVar30 = (longlong *)*plVar15;
      if ((plVar30 != (longlong *)0x0) &&
         (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), uVar26 = auStack_3d0[0], cVar8 != '\0'))
      {
        if (((char)plVar30[0x3c] == '\0') && ((*(byte *)(plVar30 + 0x51) & 4) == 0)) {
          bVar5 = false;
        }
        else {
          bVar5 = true;
        }
        if (!bVar5) {
          ppuStack_3c0 = &puStack_338;
          uStack_320 = (undefined1)plVar30[1];
          uStack_330 = 0;
          uStack_328 = 0;
          puStack_338 = &UNK_1425955c8;
          puVar11 = (undefined8 *)FUN_1417110d0(plVar30,auStack_a8);
          puStack_250 = &UNK_1425955c8;
          puStack_230 = &UNK_1425955c8;
          uStack_248 = puVar11[1];
          uStack_240 = puVar11[2];
          uStack_238 = *(undefined1 *)(puVar11 + 3);
          uStack_228 = uStack_330;
          uStack_220 = uStack_328;
          uStack_218 = uStack_320;
          *puVar11 = &UNK_1425955e0;
          puStack_338 = &UNK_1425955e0;
          auStack_3d0[0] = uVar26 | 3;
          iVar9 = FUN_140123910(&puStack_250);
          if ((iVar9 == 0) && ((*(byte *)(plVar30 + 0x51) & 2) == 0)) {
            FUN_14176c690(plVar30[0x18],0);
          }
        }
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758));
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x557390);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
    do {
      plVar30 = (longlong *)*plVar15;
      if ((((((plVar30 != (longlong *)0x0) &&
             (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar8 != '\0')) &&
            ((*(byte *)(plVar30 + 0x51) & 2) == 0)) && (lVar19 = plVar30[0x18], lVar19 != 0)) &&
          ((((plVar13 = *(longlong **)(lVar19 + 0x10), plVar13 == (longlong *)0x0 ||
             (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) ||
            ((char)plVar13[1] != '\x01')) &&
           (((plVar13 = *(longlong **)(lVar19 + 0x10), plVar13 == (longlong *)0x0 ||
             (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) ||
            ((char)plVar13[1] != '\b')))))) &&
         ((*(longlong **)(lVar19 + 0x18) == plVar30 &&
          (((plVar13 = *(longlong **)(lVar19 + 0x10), plVar13 == (longlong *)0x0 ||
            (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) ||
           ((char)plVar13[1] != '\r')))))) {
        if (((char)plVar30[0x3c] == '\0') && ((*(byte *)(plVar30 + 0x51) & 4) == 0)) {
          uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x5855e8);
        }
        else {
          uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x585620);
        }
        FUN_141711320(lVar19,uVar14);
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758));
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x557390);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
    do {
      plVar13 = (longlong *)0x0;
      plVar30 = (longlong *)*plVar15;
      if (((plVar30 != (longlong *)0x0) &&
          (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar8 != '\0')) &&
         (plVar25 = (longlong *)plVar30[0x18], plVar25 != (longlong *)0x0)) {
        uStack_3a0 = (undefined1)plVar30[1];
        if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar26 = **(uint **)(_DAT_142e98bc8 + 0x40);
          if ((_DAT_1434c8630 != 0) && (uVar26 < _DAT_1434c8660)) {
            plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar26 * 8);
          }
        }
        plStack_3a8 = (longlong *)0x0;
        puStack_3b8 = &UNK_1425955f8;
        uStack_39f = 0;
        plStack_3b0 = plVar13;
        if (plVar13 != (longlong *)0x0) {
          do {
            cVar8 = (**(code **)(puStack_3b8 + 8))(&puStack_3b8,plStack_3b0);
            if (cVar8 != '\0') break;
            plStack_3b0 = (longlong *)plStack_3b0[1];
          } while (plStack_3b0 != plStack_3a8);
        }
        uStack_2b0 = (undefined1)plVar30[1];
        plStack_2c0 = (longlong *)0x0;
        uStack_2b8 = 0;
        puStack_2c8 = &UNK_1425955f8;
        uStack_2af = 0;
        auStack_3d0[0] = auStack_3d0[0] | 0xc;
        if (plStack_3b0 != (longlong *)0x0) {
          do {
            plVar13 = (longlong *)*plStack_3b0;
            if (((plVar13 != (longlong *)0x0) &&
                (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')) &&
               ((((plVar12 = (longlong *)plVar13[2], plVar12 != (longlong *)0x0 &&
                  ((cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar8 != '\0' &&
                   ((char)plVar12[1] == '\x01')))) ||
                 ((plVar12 = (longlong *)plVar13[2], plVar12 != (longlong *)0x0 &&
                  ((cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar8 != '\0' &&
                   ((char)plVar12[1] == '\b')))))) && (plVar13 != plVar25)))) {
              cVar8 = func_0x000141713ee0(plVar30);
              if (cVar8 == '\0') {
                plVar12 = (longlong *)FUN_1417100c0(plVar13);
                lVar19 = plVar13[4];
                if (plVar12 == (longlong *)0x0) {
LAB_141b8c478:
                  uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x585618);
                }
                else {
                  cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12);
                  if ((cVar8 == '\0') || ((longlong *)plVar12[4] != plVar13)) {
                    cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12);
                    if ((cVar8 == '\0') || (*(longlong **)(lVar19 + 0x98) != plVar13))
                    goto LAB_141b8c478;
                    uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x5855f8);
                  }
                  else {
                    uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x5855f0);
                  }
                }
              }
              else {
                uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x585628);
              }
              FUN_141711320(plVar13,uVar14);
            }
            do {
              plStack_3b0 = (longlong *)plStack_3b0[1];
              if (plStack_3b0 == plStack_3a8) break;
              cVar8 = (**(code **)(puStack_3b8 + 8))(&puStack_3b8);
            } while (cVar8 == '\0');
          } while (plStack_3b0 != plStack_2c0);
        }
        puStack_2c8 = &UNK_142595628;
        puStack_3b8 = &UNK_142595628;
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758));
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x576c88);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x57a4d0)) {
    do {
      plVar13 = (longlong *)0x0;
      plVar30 = (longlong *)*plVar15;
      if (((plVar30 != (longlong *)0x0) &&
          (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar8 != '\0')) &&
         (((longlong *)plVar30[2] == (longlong *)0x0 ||
          ((cVar8 = (**(code **)(*(longlong *)plVar30[2] + 0x48))(), cVar8 == '\0' ||
           (*(char *)(plVar30[2] + 8) != '\r')))))) {
        plVar25 = (longlong *)plVar30[3];
        plVar12 = (longlong *)plVar30[4];
        plStack_3d8 = plVar12;
        if ((plVar25 != (longlong *)0x0) &&
           (((cVar8 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar8 != '\0' &&
             (plVar12 != (longlong *)0x0)) &&
            (cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar8 != '\0')))) {
          if (((char)plVar25[0x3c] == '\0') && ((*(byte *)(plVar25 + 0x51) & 4) == 0)) {
            ppuStack_3c0 = &puStack_318;
            uStack_300 = (undefined1)plVar25[1];
            uStack_310 = 0;
            uStack_308 = 0;
            puStack_318 = &UNK_1425955c8;
            puVar11 = (undefined8 *)FUN_1417110d0(plVar25,auStack_88);
            puStack_210 = &UNK_1425955c8;
            puStack_1f0 = &UNK_1425955c8;
            uStack_208 = puVar11[1];
            uStack_200 = puVar11[2];
            uStack_1f8 = *(undefined1 *)(puVar11 + 3);
            uStack_1e8 = uStack_310;
            uStack_1e0 = uStack_308;
            uStack_1d8 = uStack_300;
            *puVar11 = &UNK_1425955e0;
            puStack_318 = &UNK_1425955e0;
            iVar9 = FUN_140123910(&puStack_210);
            if (0 < iVar9) {
              if (((longlong *)plVar12[0x12] != (longlong *)0x0) &&
                 (cVar8 = (**(code **)(*(longlong *)plVar12[0x12] + 0x48))(), cVar8 != '\0')) {
                plVar13 = *(longlong **)(plVar12[0x12] + 0x10);
              }
              if (plVar25 != plVar13) {
                plVar13 = (longlong *)plVar25[0x18];
                if ((plVar13 == (longlong *)0x0) ||
                   (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0'))
                goto LAB_141b8cde3;
                lVar19 = plVar13[4];
                plVar12 = *(longlong **)(lVar19 + 0x90);
                if ((plVar12 == (longlong *)0x0) ||
                   (cVar8 = (**(code **)(*plVar12 + 0x48))(), cVar8 == '\0')) {
                  plVar12 = (longlong *)0x0;
                }
                else {
                  plVar12 = *(longlong **)(*(longlong *)(lVar19 + 0x90) + 0x10);
                }
                if (plVar12 != plVar25) {
                  ppuStack_3c0 = &puStack_2f8;
                  uStack_2e0 = (undefined1)plVar25[1];
                  uStack_2f0 = 0;
                  uStack_2e8 = 0;
                  puStack_2f8 = &UNK_1425955c8;
                  puVar11 = (undefined8 *)FUN_1417110d0(plVar25,auStack_68);
                  puStack_1a8 = &UNK_1425955c8;
                  puStack_188 = &UNK_1425955c8;
                  puStack_1a0 = (undefined8 *)puVar11[1];
                  uStack_198 = puVar11[2];
                  uStack_190 = *(undefined1 *)(puVar11 + 3);
                  uStack_180 = uStack_2f0;
                  uStack_178 = uStack_2e8;
                  uStack_170 = uStack_2e0;
                  *puVar11 = &UNK_1425955e0;
                  puStack_2f8 = &UNK_1425955e0;
                  uStack_3e8 = 0;
                  uStack_3f0 = 0;
                  uStack_3f8 = 1;
                  uStack_400 = 1;
                  uStack_408 = uStack_408 & 0xffffff00;
                  FUN_1417b0ba0(plVar13,*puStack_1a0,plVar25,0);
                }
                uStack_3e8 = 0;
                uStack_3f0 = 0;
                uStack_3f8 = 1;
                uStack_400 = 1;
                uStack_408 = uStack_408 & 0xffffff00;
                FUN_1417b0ba0(plVar30,*(undefined8 *)(plVar25[0x18] + 0x20),plVar25,0);
                cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30);
                plVar12 = plStack_3d8;
                if (((cVar8 != '\0') && (plVar30 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
                   (*(char *)(_DAT_142ea65b8 + 0x204d) == '\0')) {
                  piVar32 = (int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 4);
                  if ((*piVar32 < _DAT_142e99268) &&
                     (FUN_141228924(&DAT_142e99268), _DAT_142e99268 == -1)) {
                    _DAT_142e99210 = (longlong *)0x0;
                    uRam0000000142e99218 = 0;
                    _DAT_142e99220 = 0;
                    _DAT_142e99228 = 0;
                    _DAT_142e99230 = (longlong *)0x0;
                    _DAT_142e99238 = (longlong *)0x0;
                    _DAT_142e99240 = 0;
                    _DAT_142e99248 = 0;
                    _DAT_142e99250 = 0;
                    _DAT_142e99260 = 0;
                    FUN_141228cf0(FUN_141fa7a00);
                    FUN_1412288c4(&DAT_142e99268);
                  }
                  iVar9 = _DAT_142e99268;
                  plVar13 = _DAT_142e99230 + _DAT_142e99220;
                  for (plVar25 = _DAT_142e99230; plVar25 != plVar13; plVar25 = plVar25 + 1) {
                    lVar19 = *plVar25;
                    iVar10 = FUN_141f3ae00(lVar19 + 0x71,&UNK_14209df50);
                    if (iVar10 == 0) goto LAB_141b8c878;
                  }
                  lVar19 = 0;
LAB_141b8c878:
                  if ((*piVar32 < iVar9) && (FUN_141228924(&DAT_142e99268), _DAT_142e99268 == -1)) {
                    _DAT_142e99210 = (longlong *)0x0;
                    uRam0000000142e99218 = 0;
                    _DAT_142e99220 = 0;
                    _DAT_142e99228 = 0;
                    _DAT_142e99230 = (longlong *)0x0;
                    _DAT_142e99238 = (longlong *)0x0;
                    _DAT_142e99240 = 0;
                    _DAT_142e99248 = 0;
                    _DAT_142e99250 = 0;
                    _DAT_142e99260 = 0;
                    FUN_141228cf0(FUN_141fa7a00);
                    FUN_1412288c4(&DAT_142e99268);
                  }
                  ppuVar29 = _DAT_142e99258;
                  ppuStack_3c0 = _DAT_142e99258;
                  cVar8 = FUN_141be3560(lVar19);
                  if (cVar8 == '\0') {
                    if ((*piVar32 < _DAT_142e98be8) &&
                       (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
                      _DAT_142e98bd8 = 0;
                      _DAT_142e98be0 = 6;
                      FUN_141228cf0(FUN_141fa7b80);
                      FUN_1412288c4(&DAT_142e98be8);
                    }
                    if (1 < _DAT_142e98be0) {
                      if ((*piVar32 < _DAT_142e98be8) &&
                         (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
                        _DAT_142e98bd8 = 0;
                        _DAT_142e98be0 = 6;
                        FUN_141228cf0(FUN_141fa7b80);
                        FUN_1412288c4(&DAT_142e98be8);
                      }
                      plVar12 = plStack_3d8;
                      if (_DAT_142e98be0 != 4) goto LAB_141b8cbba;
                    }
                    plVar13 = (longlong *)FUN_14000f740();
                    FUN_141d0f360(plVar13);
                    lVar19 = *plVar13;
                    if ((1 < *(int *)(lVar19 + 0x150)) &&
                       (plVar25 = *(longlong **)(*(longlong *)(lVar19 + 0x148) + 8),
                       plVar25 != (longlong *)0x0)) {
                      iVar9 = 0;
                      do {
                        (**(code **)(*plVar25 + 0x20))(plVar25,iVar9,0xff000000);
                        iVar9 = iVar9 + 1;
                      } while (iVar9 < 4);
                      lVar19 = *plVar13;
                    }
                    FUN_1416291f0(lVar19,200,(int *)(lVar19 + 0x1c0));
                    *(uint *)(plVar13 + 1) = 3 - (uint)(*(int *)(lVar19 + 0x1c0) != 0);
                    auStack_3d0[0] = 0;
                    cVar8 = FUN_141c67f90();
                    plVar12 = plStack_3d8;
                    if (cVar8 == '\0') {
                      lVar19 = FUN_14000f0b0();
                      ppuVar29 = *(undefined ***)(lVar19 + 0x48);
                      plVar12 = plStack_3d8;
                      if (ppuVar29 != (undefined **)0x0) {
                        auStack_2a8[0] = 200;
                        puStack_2a0 = auStack_3d0;
                        uStack_298 = 0;
                        puStack_128 = &UNK_1425c3930;
                        ppuStack_f0 = &puStack_128;
                        ppuStack_120 = ppuVar29;
                        uVar14 = FUN_14000f0b0();
                        FUN_140127690(uVar14,&UNK_1425c3ad0,auStack_2a8);
                        goto LAB_141b8cb7e;
                      }
                    }
                  }
                  else {
                    plVar12 = plStack_3d8;
                    if (*(char *)(_DAT_142e99c98 + 0x1ec) == '\0') {
                      if ((*piVar32 < _DAT_142e99268) &&
                         (FUN_141228924(&DAT_142e99268), _DAT_142e99268 == -1)) {
                        _DAT_142e99210 = (longlong *)0x0;
                        uRam0000000142e99218 = 0;
                        _DAT_142e99220 = 0;
                        _DAT_142e99228 = 0;
                        _DAT_142e99230 = (longlong *)0x0;
                        _DAT_142e99238 = (longlong *)0x0;
                        _DAT_142e99240 = 0;
                        _DAT_142e99248 = 0;
                        _DAT_142e99250 = 0;
                        _DAT_142e99260 = 0;
                        FUN_141228cf0(FUN_141fa7a00);
                        FUN_1412288c4(&DAT_142e99268);
                      }
                      plVar13 = _DAT_142e99230 + _DAT_142e99220;
                      for (plVar25 = _DAT_142e99230; plVar25 != plVar13; plVar25 = plVar25 + 1) {
                        lVar19 = *plVar25;
                        iVar9 = FUN_141f3ae00(lVar19 + 0x71,&UNK_14209def8);
                        if (iVar9 == 0) {
                          if (lVar19 != 0) goto LAB_141b8c94b;
                          break;
                        }
                      }
                      plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
                      if ((((plVar13 == (longlong *)0x0) ||
                           (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) ||
                          ((longlong *)plVar13[2] == (longlong *)0x0)) ||
                         ((cVar8 = (**(code **)(*(longlong *)plVar13[2] + 0x48))(), cVar8 == '\0' ||
                          (*(char *)(plVar13[2] + 8) != '\n')))) {
                        uVar24 = 0;
                      }
                      else {
LAB_141b8c94b:
                        uVar24 = 1;
                      }
                      puStack_290 = &UNK_1426ce390;
                      ppuStack_288 = ppuVar29;
                      ppuStack_258 = &puStack_290;
                      ppuStack_3c8 = &puStack_290;
                      if ((*piVar32 < _DAT_142e99268) &&
                         (FUN_141228924(&DAT_142e99268), _DAT_142e99268 == -1)) {
                        _DAT_142e99210 = (longlong *)0x0;
                        uRam0000000142e99218 = 0;
                        _DAT_142e99220 = 0;
                        _DAT_142e99228 = 0;
                        _DAT_142e99230 = (longlong *)0x0;
                        _DAT_142e99238 = (longlong *)0x0;
                        _DAT_142e99240 = 0;
                        _DAT_142e99248 = 0;
                        _DAT_142e99250 = 0;
                        _DAT_142e99260 = 0;
                        FUN_141228cf0(FUN_141fa7a00);
                        FUN_1412288c4(&DAT_142e99268);
                      }
                      uStack_2d8 = 0;
                      uStack_358 = 0x79;
                      uStack_350 = 0;
                      puVar11 = (undefined8 *)
                                (**(code **)(*_DAT_142e99210 + 0x40))(_DAT_142e99210,0x480,0x10);
                      *(undefined4 *)(puVar11 + 1) = 0xffffffff;
                      puVar11[9] = 0;
                      puVar11[10] = 0;
                      *(undefined4 *)(puVar11 + 0xb) = 0;
                      puVar11[0xc] = 0;
                      puVar11[0xd] = 0;
                      *(undefined1 *)(puVar11 + 0xe) = 0;
                      puVar27 = (undefined1 *)((longlong)puVar11 + 0x71);
                      for (lVar19 = 0x20; lVar19 != 0; lVar19 = lVar19 + -1) {
                        *puVar27 = 0;
                        puVar27 = puVar27 + 1;
                      }
                      *puVar11 = &UNK_1426ce930;
                      *(undefined1 *)(puVar11 + 0x8f) = uVar24;
                      puStack_380 = puVar11;
                      lVar19 = FUN_14000f0b0();
                      plVar25 = *(longlong **)(lVar19 + 0x20);
                      plVar13 = plVar25 + *(longlong *)(lVar19 + 0x10);
                      for (; lVar19 = 0, plVar25 != plVar13; plVar25 = plVar25 + 1) {
                        lVar19 = *plVar25;
                        iVar9 = FUN_141f3ae00(lVar19 + 0x71,&UNK_14209f400);
                        if (iVar9 == 0) break;
                      }
                      if (*(char *)(puVar11 + 0x8f) == '\0') {
                        uVar33 = FUN_141be3470(lVar19,1);
                      }
                      else {
                        uVar33 = FUN_141be3d20();
                      }
                      pcVar20 = "san8r::LoadStageWaitState";
                      do {
                        cVar8 = *pcVar20;
                        pcVar20[(longlong)puVar11 + -0x14209dea7] = cVar8;
                        pcVar20 = pcVar20 + 1;
                      } while (cVar8 != '\0');
                      puStack_380 = (undefined8 *)auStack_e8;
                      uStack_b0 = 0;
                      uStack_2d0 = puVar11;
                      if (ppuStack_258 != (undefined **)0x0) {
                        uStack_b0 = (**(code **)*ppuStack_258)(ppuStack_258,auStack_e8);
                        uVar33 = extraout_XMM0_Da;
                      }
                      FUN_141be50f0(uVar33,puVar11,auStack_e8);
                      iVar9 = ((int)_DAT_142e99240 + 1) - _DAT_142e99248;
                      if (0 < iVar9) {
                        uVar28 = (longlong)iVar9 + 0x3fU & 0xffffffffffffffc0;
                        uStack_348 = 0x35;
                        uStack_340 = 0;
                        _DAT_142e99250 =
                             (**(code **)(*_DAT_142e99238 + 0x48))
                                       (_DAT_142e99238,_DAT_142e99250,
                                        (_DAT_142e99248 + uVar28) * 0x10);
                        _DAT_142e99248 = _DAT_142e99248 + uVar28;
                      }
                      puVar1 = (undefined4 *)(_DAT_142e99250 + _DAT_142e99240 * 0x10);
                      *puVar1 = uStack_2d8;
                      puVar1[1] = uStack_2d4;
                      puVar1[2] = (undefined4)uStack_2d0;
                      puVar1[3] = uStack_2d0._4_4_;
                      _DAT_142e99240 = _DAT_142e99240 + 1;
                      ppuVar29 = ppuStack_3c0;
                      if (ppuStack_258 != (undefined **)0x0) {
                        (**(code **)(*ppuStack_258 + 0x20))
                                  (ppuStack_258,
                                   CONCAT71((int7)((ulonglong)&puStack_290 >> 8),
                                            ppuStack_258 != &puStack_290));
                        ppuStack_258 = (undefined **)0x0;
                        ppuVar29 = ppuStack_3c0;
                      }
LAB_141b8cb7e:
                      puVar4 = ppuVar29[10];
                      plVar12 = plStack_3d8;
                      if (puVar4 != (undefined *)0x0) {
                        LOCK();
                        *(undefined4 *)(puVar4 + 0x70) = 1;
                        UNLOCK();
                        SetEvent(*(undefined8 *)(puVar4 + 0x60));
                        WaitForSingleObject(*(undefined8 *)(*(longlong *)(puVar4 + 8) + 0x20),
                                            0xffffffff);
                        plVar12 = plStack_3d8;
                      }
                    }
                  }
                }
              }
LAB_141b8cbba:
              if (((((longlong *)plVar30[2] != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*(longlong *)plVar30[2] + 0x48))(), cVar8 != '\0')) &&
                  (*(char *)(plVar30[2] + 8) == '\x01')) &&
                 (((longlong *)plVar30[4] == plVar12 &&
                  (plVar13 = (longlong *)plVar12[0x13], plVar13 != plVar30)))) {
                if ((plVar13 != (longlong *)0x0) &&
                   (cVar8 = (**(code **)(*plVar13 + 0x48))(), cVar8 != '\0')) {
                  uStack_408 = 1;
                  FUN_141758b30(plVar12[0x13],*(undefined8 *)(_DAT_142e98bc8 + 0x585618),0);
                }
                uStack_400 = 0;
                uStack_408 = CONCAT31(uStack_408._1_3_,1);
                FUN_1417b1eb0(plVar12,plVar30);
              }
            }
          }
          else {
            plVar13 = (longlong *)plVar25[0x18];
            if ((plVar13 != (longlong *)0x0) &&
               ((cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0' &&
                (plVar30[4] != plVar13[4])))) {
              uStack_3e8 = 0;
              uStack_3f0 = 0;
              uStack_3f8 = 1;
              uStack_400 = 1;
              uStack_408 = uStack_408 & 0xffffff00;
              FUN_1417b0ba0(plVar30,plVar13[4],plVar25,0);
            }
          }
        }
      }
LAB_141b8cde3:
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x57a4d0));
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x557390);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
    do {
      plVar30 = (longlong *)*plVar15;
      if ((((plVar30 != (longlong *)0x0) &&
           (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar8 != '\0')) &&
          (((char)plVar30[0x3c] != '\0' || ((*(byte *)(plVar30 + 0x51) & 4) != 0)))) &&
         (iVar9 = FUN_141712da0(plVar30), iVar9 < 2)) {
        uStack_408 = uStack_408 & 0xffffff00;
        FUN_141775840(plVar30,4,0);
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758));
  }
  FUN_141b8d720(0,iStack_398);
  lVar19 = _DAT_142e9a920;
  if (((*(longlong *)(_DAT_142e9a920 + 0x10) != 0) &&
      (plVar15 = *(longlong **)(_DAT_142e9a920 + 0x10), plVar15 != (longlong *)0x0)) &&
     (plVar30 = (longlong *)*plVar15, plVar30 != (longlong *)plVar15[1])) {
    do {
      puVar11 = (undefined8 *)*plVar30;
      plVar15 = (longlong *)0x0;
      if (puVar11 != (undefined8 *)0x0) {
        plVar15 = (longlong *)*puVar11;
      }
      if (((plVar15 != (longlong *)0x0) && (cVar8 = (**(code **)(*plVar15 + 0x48))(), cVar8 != '\0')
          ) && (plVar15 = (longlong *)puVar11[1], plVar15 != (longlong *)puVar11[2])) {
        do {
          lVar23 = *plVar15;
          if ((*(char *)(*(longlong *)(lVar23 + 8) + 0xfd) != '\0') &&
             (*(int *)(lVar23 + 0x54) != 3)) {
            *(undefined4 *)(lVar23 + 0x54) = 3;
          }
          plVar15 = plVar15 + 1;
        } while (plVar15 != (longlong *)puVar11[2]);
      }
      plVar30 = plVar30 + 1;
    } while (plVar30 != *(longlong **)(*(longlong *)(lVar19 + 0x10) + 8));
  }
  cVar8 = FUN_141c67f90();
  if ((cVar8 == '\0') &&
     (plVar15 = (longlong *)(_DAT_142e98bc8 + 0x557390),
     plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758))) {
    do {
      plVar30 = (longlong *)*plVar15;
      if ((plVar30 != (longlong *)0x0) &&
         (cVar8 = (**(code **)(*plVar30 + 0x48))(plVar30), cVar8 != '\0')) {
        FUN_14170f940(plVar30,auStack_168);
        plVar13 = plStack_140;
        puStack_378 = &UNK_1425955c8;
        puStack_1c8 = &UNK_1425955c8;
        plStack_368 = plStack_158;
        plStack_370 = plStack_160;
joined_r0x000141b8cfdc:
        if (plStack_370 != plVar13) {
          plVar25 = (longlong *)0x0;
          lVar19 = *plStack_370;
          puStack_390 = &UNK_142578a30;
          puStack_388 = (uint *)0x0;
          FUN_140010d10(&puStack_390);
          FUN_14170da70(lVar19,&puStack_390);
          puVar7 = puStack_388;
          if ((puStack_388 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if ((_DAT_1434c8630 != 0) && (*puStack_388 < _DAT_1434c8660)) {
              plVar25 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_388 * 8);
            }
          }
          for (; plVar25 != (longlong *)0x0; plVar25 = (longlong *)plVar25[1]) {
            plVar12 = (longlong *)*plVar25;
            if (((((plVar12 != (longlong *)0x0) &&
                  (cVar8 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar8 != '\0')) &&
                 ((longlong *)plVar12[2] != (longlong *)0x0)) &&
                ((cVar8 = (**(code **)(*(longlong *)plVar12[2] + 0x48))(), cVar8 != '\0' &&
                 (*(char *)(plVar12[2] + 8) == '\x03')))) &&
               (plVar12 != *(longlong **)(lVar19 + 0x98))) {
              uStack_408 = 1;
              FUN_141758b30(plVar12,*(undefined8 *)(_DAT_142e98bc8 + 0x585618),0,0);
            }
          }
          lVar23 = *(longlong *)(lVar19 + 0x98);
          if (lVar23 == 0) {
            if (puVar7 == (uint *)0x0) {
              uVar26 = 0x14000;
            }
            else {
              uVar26 = *puVar7;
            }
            if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar26 * 8) != 0) {
              lVar23 = plVar30[0x18];
              uStack_408._1_3_ = (undefined3)(uStack_408 >> 8);
              lVar3 = *(longlong *)(lVar23 + 0x20);
joined_r0x000141b8d1c3:
              uStack_408 = CONCAT31(uStack_408._1_3_,1);
              if (lVar3 != lVar19) {
                lVar23 = 0;
              }
              uStack_400 = 0;
              FUN_1417b1eb0(lVar19,lVar23);
            }
          }
          else if (((((*(longlong **)(lVar23 + 0x10) != (longlong *)0x0) &&
                     (cVar8 = (**(code **)(**(longlong **)(lVar23 + 0x10) + 0x48))(), cVar8 != '\0')
                     ) && (*(char *)(*(longlong *)(lVar23 + 0x10) + 8) == '\r')) ||
                   (*(longlong *)(*(longlong *)(lVar19 + 0x98) + 0x20) != lVar19)) ||
                  (((((plVar25 = *(longlong **)(*(longlong *)(lVar19 + 0x98) + 0x10),
                      plVar25 == (longlong *)0x0 ||
                      (cVar8 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar8 == '\0')) ||
                     ((char)plVar25[1] != '\x01')) &&
                    (((plVar25 = *(longlong **)(*(longlong *)(lVar19 + 0x98) + 0x10),
                      plVar25 == (longlong *)0x0 ||
                      (cVar8 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar8 == '\0')) ||
                     ((char)plVar25[1] != '\x02')))) &&
                   (((plVar25 = *(longlong **)(*(longlong *)(lVar19 + 0x98) + 0x10),
                     plVar25 == (longlong *)0x0 ||
                     (cVar8 = (**(code **)(*plVar25 + 0x48))(plVar25), cVar8 == '\0')) ||
                    ((char)plVar25[1] != '\x03')))))) {
            *(undefined8 *)(lVar19 + 0x98) = 0;
            lVar23 = plVar30[0x18];
            lVar3 = *(longlong *)(lVar23 + 0x20);
            goto joined_r0x000141b8d1c3;
          }
          puStack_390 = &UNK_142578a30;
          if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            FUN_140015010(0x1434c8620,*puVar7);
            FUN_140015180(0x1434c8668,puVar7);
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
          puStack_388 = (uint *)0x0;
          do {
            plStack_370 = (longlong *)plStack_370[1];
            if (plStack_370 == plStack_368) break;
            cVar8 = (**(code **)(puStack_378 + 8))(&puStack_378,plStack_370);
          } while (cVar8 == '\0');
          goto joined_r0x000141b8cfdc;
        }
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557758));
  }
  *(undefined1 *)(_DAT_142ea65b8 + 0x204d) = 0;
LAB_141b8d2a9:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_428);
  return;
}

