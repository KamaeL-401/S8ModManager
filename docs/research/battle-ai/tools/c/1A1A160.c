
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141a1a160(longlong param_1)

{
  code *pcVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined8 uVar14;
  longlong lVar15;
  undefined8 uVar16;
  longlong *plVar17;
  undefined8 *puVar18;
  longlong *plVar19;
  ulonglong uVar20;
  longlong lVar21;
  uint *puVar22;
  uint uVar23;
  undefined1 uVar24;
  longlong lVar25;
  ulonglong uVar26;
  byte bVar27;
  int iVar28;
  int *piVar29;
  int *piVar30;
  longlong lVar31;
  longlong *plVar32;
  longlong **pplVar33;
  undefined1 *puVar34;
  longlong *plVar35;
  byte bVar36;
  uint uVar37;
  ulonglong uVar38;
  longlong unaff_GS_OFFSET;
  undefined1 auStack_3a8 [32];
  uint uStack_388;
  undefined1 uStack_380;
  undefined1 uStack_378;
  undefined1 uStack_368;
  uint uStack_364;
  longlong *plStack_360;
  undefined8 *puStack_358;
  uint uStack_350;
  longlong *plStack_348;
  longlong *plStack_340;
  longlong *plStack_338;
  longlong *plStack_330;
  longlong lStack_328;
  longlong *plStack_320;
  longlong *aplStack_318 [2];
  longlong lStack_308;
  undefined8 uStack_300;
  undefined4 uStack_2f8;
  int aiStack_2f4 [7];
  undefined8 uStack_2d8;
  undefined8 uStack_2d0;
  undefined1 auStack_2c8 [8];
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  undefined8 uStack_2a0;
  undefined8 uStack_298;
  undefined8 uStack_290;
  undefined8 uStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined4 uStack_268;
  undefined4 uStack_264;
  undefined1 auStack_258 [512];
  ulonglong uStack_58;
  
  uStack_300 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_3a8;
  lVar31 = param_1 + 600;
  if (*(uint *)(param_1 + 0x250) < 10) {
    lVar31 = lVar31 + (ulonglong)*(uint *)(param_1 + 0x250) * 0x48;
  }
  plStack_340 = (longlong *)(lVar31 + 0x30);
  plVar17 = (longlong *)*plStack_340;
  plStack_338 = *(longlong **)(lVar31 + 0x38);
  aplStack_318[1] = *(longlong **)(lVar31 + 0x40);
  plStack_320 = plVar17;
  aplStack_318[0] = plStack_338;
  lStack_308 = param_1;
  if ((((((plVar17 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 == '\0')) ||
        (*(longlong **)(lVar31 + 0x48) == (longlong *)0x0)) ||
       ((cVar5 = (**(code **)(**(longlong **)(lVar31 + 0x48) + 0x48))(), cVar5 == '\0' ||
        (*(int *)(lVar31 + 0x58) < 1)))) || (*(longlong **)(lVar31 + 0x60) == (longlong *)0x0)) ||
     (cVar5 = (**(code **)(**(longlong **)(lVar31 + 0x60) + 0x48))(), cVar5 == '\0')) {
    uVar24 = 0;
  }
  else {
    uVar24 = 1;
  }
  *(undefined1 *)(param_1 + 0x8e0) = uVar24;
  FUN_141693670(*(undefined8 *)(param_1 + 0x8e8),uVar24,*(undefined1 *)(param_1 + 0x8e1));
  fVar3 = _DAT_1427aace8;
  fVar2 = _DAT_1427aa48c;
  uStack_2d8 = _DAT_1427b66f0;
  uStack_2d0 = _UNK_1427b66f8;
  auStack_2c8 = (undefined1  [8])_DAT_1427b6700;
  uStack_2c0 = _UNK_1427b6708;
  uStack_2b8 = _DAT_1427b65b0;
  uStack_2b0 = _UNK_1427b65b8;
  uStack_2a8 = _DAT_1427b66a0;
  uStack_2a0 = _UNK_1427b66a8;
  uStack_298 = _DAT_1427b66c0;
  uStack_290 = _UNK_1427b66c8;
  uStack_288 = _DAT_1427b6550;
  uStack_280 = _UNK_1427b6558;
  uStack_278 = _DAT_1427b6580;
  uStack_270 = _UNK_1427b6588;
  uStack_268 = 0x8f;
  uStack_264 = 0x90;
  uVar23 = 0;
  lVar31 = (longlong)aiStack_2f4;
  do {
    *(undefined8 *)(lVar31 + 0xfffffffffffffffc) = 0;
    *(undefined4 *)(lVar31 + 4) = 0;
    uVar23 = uVar23 + 1;
    lVar31 = lVar31 + 0xc;
  } while (uVar23 < 2);
  uStack_364 = 0;
  lVar31 = param_1 + 0x140;
  puStack_358 = (undefined8 *)(auStack_2c8 + 4);
  plVar19 = (longlong *)(param_1 + 0x578);
  do {
    puVar18 = puStack_358;
    uVar23 = uStack_364;
    plStack_360 = (longlong *)0x0;
    plVar32 = plVar17;
    if ((uStack_364 != 0) && (plVar32 = plStack_360, uStack_364 - 1 < 2)) {
      plVar32 = aplStack_318[uStack_364 - 1];
    }
    plStack_360 = plVar32;
    plVar32 = plStack_360;
    uStack_350 = 0;
    plStack_348 = plVar19;
    if ((plStack_360 == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*plStack_360 + 0x48))(plStack_360), cVar5 == '\0')) {
      (**(code **)(*(longlong *)*plVar19 + 600))((longlong *)*plVar19,0x896);
    }
    else {
      uStack_350 = 1;
      uVar14 = FUN_141713db0(plVar32);
      FUN_141d17190(lVar31,*(undefined4 *)(puVar18 + -1),uVar14,1);
      (**(code **)(*(longlong *)*plVar19 + 600))
                ((longlong *)*plVar19,*(undefined2 *)((longlong)plVar32 + 0x2e));
      if (uVar23 == 0) {
        bVar6 = *(byte *)((longlong)plVar32 + 0x119);
        lVar15 = FUN_140685840();
        iVar28 = *(int *)(lVar15 + 0x2d90);
        bVar27 = *(byte *)((longlong)plVar32 + 0xaa);
        iVar8 = FUN_141795f20(plVar32,1,0,0);
        iVar9 = FUN_14175c360(plVar32,1,0);
        iVar10 = FUN_14175c6a0(plStack_360,1);
        iVar11 = FUN_14175c1b0(plStack_360);
        iVar28 = iVar9 + iVar11 + iVar10 + iVar8 +
                 (int)((float)bVar27 * (fVar3 - (float)iVar28 * (float)bVar6) * fVar2);
        if (iVar28 < 2) {
          iVar28 = 1;
        }
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = iVar28;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,*(undefined4 *)puStack_358,uVar14,1);
        plVar17 = plStack_360;
        bVar6 = *(byte *)((longlong)plStack_360 + 0x119);
        lVar15 = FUN_140685840();
        iVar28 = *(int *)(lVar15 + 0x2d90);
        bVar27 = *(byte *)((longlong)plVar17 + 0xab);
        iVar8 = FUN_141795f20(plVar17,2,0,0);
        iVar9 = FUN_14175c360(plVar17,2,0);
        iVar10 = FUN_14175c6a0(plVar17,2);
        iVar28 = iVar8 + iVar10 + iVar9 +
                 (int)((float)bVar27 * (fVar3 - (float)iVar28 * (float)bVar6) * fVar2);
        if (iVar28 < 2) {
          iVar28 = 1;
        }
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = iVar28;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,*(undefined4 *)(puStack_358 + 1),uVar14,1);
        bVar6 = *(byte *)((longlong)plVar17 + 0x119);
        lVar15 = FUN_140685840();
        iVar28 = *(int *)(lVar15 + 0x2d90);
        bVar27 = *(byte *)((longlong)plVar17 + 0xac);
        iVar8 = FUN_141795f20(plVar17,3,0,0);
        iVar9 = FUN_14175c360(plVar17,3,0);
        iVar10 = FUN_14175c6a0(plVar17,3);
        iVar9 = iVar8 + (int)((float)bVar27 * (fVar3 - (float)iVar28 * (float)bVar6) * fVar2) +
                        iVar10 + iVar9;
        if (iVar9 < 2) {
          iVar9 = 1;
        }
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = iVar9;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,*(undefined4 *)(puStack_358 + 2),uVar14,1);
      }
      else {
        uStack_380 = uVar23 == 1;
        plStack_330 = aplStack_318[uVar23 & 1];
        uStack_388 = CONCAT31(uStack_388._1_3_,1);
        uStack_368 = uStack_380;
        uVar13 = FUN_1419ec0f0(uStack_380,plVar32,plVar17,plStack_330);
        lStack_328 = (ulonglong)(uVar23 - 1) * 3;
        aiStack_2f4[(ulonglong)(uVar23 - 1) * 3 + -1] = uVar13;
        puVar34 = auStack_258;
        for (lVar15 = 0x100; lVar15 != 0; lVar15 = lVar15 + -1) {
          *puVar34 = 0;
          puVar34 = puVar34 + 1;
        }
        lVar15 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar15 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar15 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 300 + lVar15)
                   + lVar15;
        }
        lVar25 = **(longlong **)(unaff_GS_OFFSET + 0x58);
        plStack_360._0_4_ = uVar13;
        if ((*(int *)(lVar25 + 4) < _DAT_142e99204) &&
           (FUN_141228924(&DAT_142e99204), _DAT_142e99204 == -1)) {
          FUN_141228cf0(&UNK_141fa7bf0);
          FUN_1412288c4(&DAT_142e99204);
        }
        uStack_388 = (uint)plStack_360;
        FUN_140014c50(0x142e99208,auStack_258,0x2000,lVar15);
        uVar14 = FUN_141d17190(lVar31,*(undefined4 *)puStack_358,auStack_258,1);
        uStack_380 = uStack_368;
        uStack_388 = CONCAT31(uStack_388._1_3_,2);
        uVar13 = FUN_1419ec0f0(uVar14,plVar32,plVar17,plStack_330);
        plStack_360 = (longlong *)CONCAT44(plStack_360._4_4_,uVar13);
        aiStack_2f4[lStack_328] = uVar13;
        puVar34 = auStack_258;
        for (lVar15 = 0x100; lVar15 != 0; lVar15 = lVar15 + -1) {
          *puVar34 = 0;
          puVar34 = puVar34 + 1;
        }
        lVar15 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar15 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar15 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 300 + lVar15)
                   + lVar15;
        }
        if ((*(int *)(lVar25 + 4) < _DAT_142e99204) &&
           (FUN_141228924(&DAT_142e99204), _DAT_142e99204 == -1)) {
          FUN_141228cf0(&UNK_141fa7bf0);
          FUN_1412288c4(&DAT_142e99204);
        }
        uStack_388 = (uint)plStack_360;
        FUN_140014c50(0x142e99208,auStack_258,0x2000,lVar15);
        uVar14 = FUN_141d17190(lVar31,*(undefined4 *)(puStack_358 + 1),auStack_258,1);
        uStack_380 = uStack_368;
        uStack_388 = CONCAT31(uStack_388._1_3_,3);
        iVar28 = FUN_1419ec0f0(uVar14,plVar32,plVar17,plStack_330);
        aiStack_2f4[lStack_328 + 1] = iVar28;
        puVar34 = auStack_258;
        for (lVar15 = 0x100; lVar15 != 0; lVar15 = lVar15 + -1) {
          *puVar34 = 0;
          puVar34 = puVar34 + 1;
        }
        lVar15 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar15 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          lVar15 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 300 + lVar15)
                   + lVar15;
        }
        if ((*(int *)(lVar25 + 4) < _DAT_142e99204) &&
           (FUN_141228924(&DAT_142e99204), _DAT_142e99204 == -1)) {
          FUN_141228cf0(&UNK_141fa7bf0);
          FUN_1412288c4(&DAT_142e99204);
        }
        uStack_388 = iVar28;
        FUN_140014c50(0x142e99208,auStack_258,0x2000,lVar15);
        FUN_141d17190(lVar31,*(undefined4 *)(puStack_358 + 2),auStack_258,1);
      }
    }
    uVar23 = uStack_350;
    piVar30 = (int *)((longlong)puStack_358 + -0x14);
    lVar15 = 10;
    do {
      iVar28 = *piVar30;
      lVar25 = (longlong)iVar28;
      if ((-1 < iVar28) && (iVar28 < *(int *)(param_1 + 0x150))) {
        plVar17 = (longlong *)FUN_141d15440(lVar31);
        if (plVar17 == (longlong *)0x0) {
          if (*(longlong *)(param_1 + 0x180) != 0) {
            puVar22 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
            if ((puVar22 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141a1a8de:
              puVar18 = (undefined8 *)0x0;
            }
            else {
              uVar37 = *puVar22;
              if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar37)) goto LAB_141a1a8de;
              puVar18 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar37 * 8);
            }
            for (; puVar18 != (undefined8 *)0x0; puVar18 = (undefined8 *)puVar18[1]) {
              piVar29 = (int *)*puVar18;
              if ((piVar29 != (int *)0x0) && (*piVar29 == (int)lVar25)) {
                plVar17 = *(longlong **)(piVar29 + 2);
                goto LAB_141a1a901;
              }
            }
          }
          plVar17 = (longlong *)0x0;
        }
LAB_141a1a901:
        plVar19 = *(longlong **)(*(longlong *)(param_1 + 0x148) + lVar25 * 8);
        if ((plVar19 != (longlong *)0x0) &&
           ((puVar18 = (undefined8 *)(**(code **)(*plVar19 + 0x88))(plVar19,0,0),
            *(char *)((longlong)plVar19 + 0x112) != '\x01' ||
            (lVar25 = (**(code **)*puVar18)(puVar18), lVar25 != 0)))) {
          if ((char)uVar23 == '\0') {
            *(uint *)((longlong)plVar19 + 0x104) = *(uint *)((longlong)plVar19 + 0x104) | 0x40;
          }
          else {
            *(uint *)((longlong)plVar19 + 0x104) = *(uint *)((longlong)plVar19 + 0x104) & 0xffffffbf
            ;
          }
        }
        if (plVar17 != (longlong *)0x0) {
          (**(code **)(*plVar17 + 0x108))(plVar17);
        }
      }
      lVar25 = lStack_308;
      plVar17 = plStack_320;
      plVar32 = plStack_338;
      piVar30 = piVar30 + 1;
      lVar15 = lVar15 + -1;
    } while (lVar15 != 0);
    uStack_364 = uStack_364 + 1;
    plVar19 = plStack_348 + 1;
    puStack_358 = puStack_358 + 5;
  } while (uStack_364 < 3);
  plStack_348 = plVar19;
  if (((((plStack_338 == (longlong *)0x0) ||
        (cVar5 = (**(code **)(*plStack_338 + 0x48))(plStack_338), cVar5 == '\0')) ||
       (plVar17 == (longlong *)0x0)) ||
      ((cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 == '\0' ||
       (plVar19 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar32,plVar17),
       plVar19 == (longlong *)0x0)))) ||
     ((cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar5 == '\0' ||
      (((char)plVar19[3] != '\x02' || (uVar14 = 1, (*(byte *)((longlong)plVar19 + 0x19) & 1) != 0)))
      ))) {
    uVar14 = 0;
  }
  FUN_141d174b0(lVar31,0xad,uVar14);
  plVar19 = aplStack_318[1];
  if ((((aplStack_318[1] == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*aplStack_318[1] + 0x48))(aplStack_318[1]), cVar5 == '\0')) ||
      (plVar17 == (longlong *)0x0)) ||
     (((cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 == '\0' ||
       (plVar17 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar19,plVar17),
       plVar17 == (longlong *)0x0)) ||
      ((cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 == '\0' ||
       (((char)plVar17[3] != '\x02' || (uVar14 = 1, (*(byte *)((longlong)plVar17 + 0x19) & 1) != 0))
       )))))) {
    uVar14 = 0;
  }
  FUN_141d174b0(lVar31,0xac,uVar14);
  uVar26 = 0;
  lStack_328 = 7;
  uVar38 = uVar26;
  do {
    if (uVar38 == 0) {
      uVar20 = 5;
    }
    else if (uVar38 == 1) {
      uVar20 = 7;
    }
    else {
      uVar20 = uVar26;
      if (uVar38 == 2) {
        uVar20 = 9;
      }
    }
    piVar30 = (int *)((longlong)&uStack_2b0 + uVar20 * 4);
    piVar29 = aiStack_2f4 + (uVar38 - 1);
    uVar20 = uVar26;
    do {
      iVar28 = piVar30[-1];
      iVar8 = 0;
      if (*piVar29 == 0) {
        if (((-1 < iVar28) && (iVar28 < *(int *)(lVar25 + 0x150))) &&
           (lVar31 = *(longlong *)(*(longlong *)(lVar25 + 0x148) + (longlong)iVar28 * 8),
           lVar31 != 0)) {
          FUN_141d10480(lVar31,0x142c0a9d0);
        }
        iVar28 = *piVar30;
        if (((-1 < iVar28) && (iVar28 < *(int *)(lVar25 + 0x150))) &&
           (lVar31 = *(longlong *)(*(longlong *)(lVar25 + 0x148) + (longlong)iVar28 * 8),
           lVar31 != 0)) {
          uVar14 = 0x142c0a9d0;
LAB_141a1ab92:
          FUN_141d10480(lVar31,uVar14);
        }
      }
      else {
        if (((-1 < iVar28) && (iVar28 < *(int *)(lVar25 + 0x150))) &&
           (lVar31 = *(longlong *)(*(longlong *)(lVar25 + 0x148) + (longlong)iVar28 * 8),
           lVar31 != 0)) {
          FUN_141d10480(lVar31,0x142c0aa00);
        }
        iVar28 = *piVar30;
        if (((-1 < iVar28) && (iVar28 < *(int *)(lVar25 + 0x150))) &&
           (lVar31 = *(longlong *)(*(longlong *)(lVar25 + 0x148) + (longlong)iVar28 * 8),
           lVar31 != 0)) {
          uVar14 = 0x142c0a9c0;
          goto LAB_141a1ab92;
        }
      }
      plVar17 = plStack_320;
      uVar23 = (int)uVar20 + 1;
      uVar20 = (ulonglong)uVar23;
      piVar29 = piVar29 + 3;
      piVar30 = piVar30 + 10;
    } while (uVar23 < 2);
    uVar38 = uVar38 + 1;
    if (2 < (longlong)uVar38) {
      lVar15 = plStack_340[5];
      lVar31 = lVar25 + 0x140;
      if ((int *)(lVar25 + 0x288) != (int *)(lVar25 + 0x558)) {
        piVar30 = (int *)(lVar25 + 0x2b0);
        do {
          if (((*(longlong **)(piVar30 + -10) != (longlong *)0x0) &&
              (cVar5 = (**(code **)(**(longlong **)(piVar30 + -10) + 0x48))(), cVar5 != '\0')) &&
             ((*(longlong **)(piVar30 + -4) != (longlong *)0x0 &&
              ((cVar5 = (**(code **)(**(longlong **)(piVar30 + -4) + 0x48))(), cVar5 != '\0' &&
               (0 < *piVar30)))))) {
            uVar26 = (ulonglong)(uint)((int)uVar26 + *piVar30);
          }
          iVar8 = (int)uVar26;
          piVar29 = piVar30 + 8;
          piVar30 = piVar30 + 0x12;
        } while (piVar29 != (int *)(lVar25 + 0x558));
      }
      lVar21 = FUN_140685840();
      iVar28 = *(int *)(lVar21 + 0x468);
      iVar9 = FUN_14189dfc0(plStack_340);
      iVar10 = FUN_14189df10(*(undefined8 *)(lVar25 + 0x248));
      iVar10 = ((int)lVar15 - iVar8) + iVar10;
      iVar8 = iVar28;
      if ((iVar28 <= iVar10) && (iVar8 = iVar10, iVar9 < iVar10)) {
        iVar8 = iVar9;
      }
      plVar19 = *(longlong **)(lVar25 + 0x590);
      iVar9 = 0x7fffffff;
      if (iVar8 < 0x7fffffff) {
        iVar9 = iVar8;
      }
      *(int *)((longlong)plVar19 + 0x1a4) = iVar9;
      if (iVar28 < 1) {
        iVar28 = 0;
      }
      *(int *)(plVar19 + 0x35) = iVar28;
      (**(code **)(*plVar19 + 0x248))();
      FUN_141695660(*(undefined8 *)(lVar25 + 0x590),(int)lVar15);
      FUN_1419ee2f0(lVar25);
      plVar32 = plStack_340;
      plVar19 = (longlong *)plStack_340[3];
      if ((plVar19 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar5 == '\0')) {
        lVar15 = _DAT_142c0a268;
        if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
           ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
          lVar15 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 +
                             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                   (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        }
        FUN_141d17190(lVar31,0x79,lVar15,1);
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = 0;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,0x7b,uVar14,1);
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = 0;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,0x7d,uVar14,1);
        uVar14 = 0;
      }
      else {
        cVar5 = (char)plVar19[2];
        if (cVar5 == '\x01') {
          uVar14 = 0x245;
        }
        else if (cVar5 == '\x02') {
          uVar14 = 0x246;
        }
        else if (cVar5 == '\x03') {
          uVar14 = 0x247;
        }
        else if (cVar5 == '\x04') {
          uVar14 = 0x251;
        }
        else {
          uVar14 = 0;
        }
        uStack_378 = 1;
        uStack_388 = 0;
        FUN_141d17640(lVar31,0x78,uVar14,lVar25);
        uVar7 = *(short *)((longlong)plVar19 + 0xc) + 0x4b4c;
        lVar15 = _DAT_142c0a268;
        if ((((uVar7 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
            (_DAT_142c64390 != 0)) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          lVar15 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar7 +
                             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
                   (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
        }
        FUN_141d17190(lVar31,0x79,lVar15,1);
        bVar6 = *(byte *)((longlong)plVar19 + 0x15);
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = (uint)bVar6;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,0x7b,uVar14);
        bVar6 = *(byte *)((longlong)plVar19 + 0x16);
        uVar14 = FUN_1417f4470();
        uVar14 = FUN_140014490(uVar14);
        uVar16 = FUN_140014c70();
        uStack_388 = (uint)bVar6;
        FUN_140014c50(uVar16,uVar14,0x2000,&UNK_1420a6e3c);
        FUN_141d17190(lVar31,0x7d,uVar14,1);
        uVar14 = 1;
      }
      uVar13 = 0;
      FUN_141d174b0(lVar31,0x78,uVar14);
      plVar19 = (longlong *)plVar32[4];
      if ((plVar19 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar5 == '\0')) {
        lVar15 = _DAT_142c0a268;
        if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
           ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
          lVar15 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x105 + _DAT_142c643a0 +
                            (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                   (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
        }
        FUN_141d17190(lVar31,0x75,lVar15,1);
        uVar12 = uVar13;
      }
      else {
        uVar12 = FUN_141e0dd60((char)plVar19[1]);
        uStack_378 = 1;
        uStack_388 = 0;
        FUN_141d17640(lVar31,0x74,uVar12,lVar25);
        uVar7 = *(short *)((longlong)plVar19 + 10) + 0x4b8b;
        lVar15 = _DAT_142c0a268;
        if ((((uVar7 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
            (_DAT_142c64390 != 0)) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          lVar15 = (ulonglong)
                   *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar7 +
                             _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10)) +
                   _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10);
        }
        FUN_141d17190(lVar31,0x75,lVar15,1);
        uVar12 = 1;
      }
      FUN_141d174b0(lVar31,0x74,uVar12);
      FUN_141d174b0(lVar31,0x75,1);
      plVar19 = (longlong *)plVar32[6];
      if ((plVar19 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar5 == '\0')) {
        lVar15 = _DAT_142c643a0;
        lVar21 = _DAT_142c0a268;
        if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
           ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
          puVar22 = (uint *)FUN_1417d9cd0(0x142c64398,0xd7,0);
          lVar21 = (ulonglong)*puVar22 + lVar15 + (ulonglong)*(uint *)(lVar15 + 0x10);
        }
        FUN_141d17190(lVar31,0x71,lVar21,1);
      }
      else {
        uVar13 = FUN_141e0ddd0((char)plVar19[1]);
        uStack_378 = 1;
        uStack_388 = 0;
        FUN_141d17640(lVar31,0x70,uVar13,lVar25);
        lVar15 = _DAT_142c64390;
        lVar21 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c64390 + 0xc) == '\x01') && (_DAT_142c64390 != 0)) &&
           (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
          puVar22 = (uint *)FUN_1417d9cd0(0x142c64388,*(byte *)((longlong)plVar19 + 9) + 0x4b9d,0);
          lVar21 = (ulonglong)*puVar22 + lVar15 + (ulonglong)*(uint *)(lVar15 + 0x10);
        }
        FUN_141d17190(lVar31,0x71,lVar21,1);
        uVar13 = 1;
      }
      FUN_141d174b0(lVar31,0x70,uVar13);
      FUN_1419ee3a0(lVar25);
      uStack_388 = uStack_388 & 0xffffff00;
      FUN_141decb40(*(undefined8 *)(lVar25 + 0x598),plVar32,*(undefined8 *)(lVar25 + 0x558));
      *(undefined8 *)(lVar25 + 0x998) = *(undefined8 *)(lVar25 + 0x990);
      plStack_360 = (longlong *)((ulonglong)plStack_360 & 0xffffffff00000000);
      uVar23 = 2;
      uStack_364 = 2;
      uStack_350 = 0;
      plStack_330 = (longlong *)0xb6;
      puVar18 = (undefined8 *)(lVar25 + 0x5b0);
      do {
        uVar37 = uStack_350;
        lVar31 = 2;
        do {
          (**(code **)(*(longlong *)*puVar18 + 0x108))((longlong *)*puVar18,0);
          plVar19 = plStack_338;
          puVar18 = puVar18 + 1;
          lVar31 = lVar31 + -1;
        } while (lVar31 != 0);
        uVar4 = uStack_364;
        puStack_358 = puVar18;
        if (uVar37 == 0) {
          if ((plVar17 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), plVar32 = plStack_330,
             plVar19 = plStack_338, uVar4 = uStack_364, cVar5 != '\0')) {
            uVar37 = 0;
            plStack_348 = plVar17 + 0x11;
            uVar23 = (uint)plStack_360;
            do {
              if (((uVar37 < 3) && (plVar17 = (longlong *)*plStack_348, plVar17 != (longlong *)0x0))
                 && (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 != '\0')) {
                plStack_360 = (longlong *)CONCAT44(plStack_360._4_4_,1);
                lVar31 = (ulonglong)uVar23 + (longlong)plVar32;
                FUN_14162eda0(*(undefined8 *)(lVar25 + lVar31 * 8),plVar17,0);
                if ((_DAT_142e99c98 == 0) || (*(char *)(_DAT_142e99c98 + 0x188) == -1)) {
                  FUN_1416ac280();
                }
                FUN_14162eec0(*(undefined8 *)(lVar25 + lVar31 * 8),plVar17);
                uVar23 = uVar23 + 1;
              }
              (**(code **)(**(longlong **)(lVar25 + ((ulonglong)uVar23 + (longlong)plVar32) * 8) +
                          0x108))();
              uVar37 = uVar37 + 1;
              plStack_348 = plStack_348 + 1;
            } while (uVar37 < 2);
            plStack_360 = (longlong *)CONCAT44(plStack_360._4_4_,uVar23);
            puVar18 = puStack_358;
            plVar17 = plStack_320;
            plVar19 = plStack_338;
            uVar23 = uStack_364;
            uVar4 = uStack_364;
          }
        }
        else if (uVar37 == 1) {
          if ((plStack_338 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plStack_338 + 0x48))(plStack_338), uVar4 = uStack_364,
             cVar5 != '\0')) {
            uVar37 = 0;
            plVar32 = plStack_338 + 0x11;
            do {
              if (((uVar37 < 3) &&
                  (plVar19 = (longlong *)*plVar32, plStack_348 = plVar19, plVar19 != (longlong *)0x0
                  )) && (plStack_340 = plVar32, cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19),
                        cVar5 != '\0')) {
                lVar31 = (ulonglong)(uVar23 & 1) + (ulonglong)(uVar23 >> 1) * 2;
                FUN_14162eda0(*(undefined8 *)(lVar25 + 0x5b0 + lVar31 * 8),plVar19,0);
                if ((_DAT_142e99c98 == 0) || (*(char *)(_DAT_142e99c98 + 0x188) == -1)) {
                  FUN_1416ac280();
                }
                FUN_14162eec0(*(undefined8 *)(lVar25 + 0x5b0 + lVar31 * 8),plVar19);
                plVar32 = *(longlong **)(lVar25 + 0x5b0 + lVar31 * 8);
                (**(code **)(*plVar32 + 0x108))(plVar32,1);
                uVar23 = uVar23 + 1;
                if (*(undefined8 **)(lVar25 + 0x9a0) == *(undefined8 **)(lVar25 + 0x998)) {
                  FUN_1400978b0(lVar25 + 0x990);
                  plVar32 = plStack_340;
                }
                else {
                  **(undefined8 **)(lVar25 + 0x998) = plVar19;
                  *(longlong *)(lVar25 + 0x998) = *(longlong *)(lVar25 + 0x998) + 8;
                  plVar32 = plStack_340;
                }
              }
              uVar37 = uVar37 + 1;
              plVar32 = plVar32 + 1;
              puVar18 = puStack_358;
              plVar19 = plStack_338;
              uVar4 = uVar23;
              plStack_340 = plVar32;
            } while (uVar37 < 2);
          }
        }
        else if (((uVar37 == 2) && (plStack_338 != (longlong *)0x0)) &&
                ((cVar5 = (**(code **)(*plStack_338 + 0x48))(plStack_338), plVar32 = aplStack_318[1]
                 , uVar4 = uStack_364, cVar5 != '\0' &&
                 ((aplStack_318[1] != (longlong *)0x0 &&
                  (cVar5 = (**(code **)(*aplStack_318[1] + 0x48))(aplStack_318[1]),
                  uVar4 = uStack_364, cVar5 != '\0')))))) {
          uVar37 = 0;
          plVar32 = plVar32 + 0x11;
          do {
            if (((uVar37 < 3) &&
                (plVar19 = (longlong *)*plVar32, plStack_348 = plVar19, plVar19 != (longlong *)0x0))
               && (plStack_340 = plVar32, cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19),
                  cVar5 != '\0')) {
              lVar31 = (ulonglong)(uVar23 & 1) + (ulonglong)(uVar23 >> 1) * 2;
              FUN_14162eda0(*(undefined8 *)(lVar25 + 0x5b0 + lVar31 * 8),plVar19,0);
              if ((_DAT_142e99c98 == 0) || (*(char *)(_DAT_142e99c98 + 0x188) == -1)) {
                FUN_1416ac280();
              }
              FUN_14162eec0(*(undefined8 *)(lVar25 + 0x5b0 + lVar31 * 8),plVar19);
              plVar32 = *(longlong **)(lVar25 + 0x5b0 + lVar31 * 8);
              (**(code **)(*plVar32 + 0x108))(plVar32,1);
              uVar23 = uVar23 + 1;
              if (*(undefined8 **)(lVar25 + 0x9a0) == *(undefined8 **)(lVar25 + 0x998)) {
                FUN_1400978b0(lVar25 + 0x990);
                plVar32 = plStack_340;
              }
              else {
                **(undefined8 **)(lVar25 + 0x998) = plVar19;
                *(longlong *)(lVar25 + 0x998) = *(longlong *)(lVar25 + 0x998) + 8;
                plVar32 = plStack_340;
              }
            }
            uVar37 = uVar37 + 1;
            plVar32 = plVar32 + 1;
            puVar18 = puStack_358;
            plVar19 = plStack_338;
            uVar4 = uVar23;
            plStack_340 = plVar32;
          } while (uVar37 < 2);
        }
        uStack_364 = uVar4;
        plVar32 = aplStack_318[1];
        uStack_350 = uStack_350 + 1;
        plStack_330 = (longlong *)((longlong)plStack_330 + 2);
      } while (uStack_350 < 3);
      plVar35 = (longlong *)(lVar25 + 0x760);
      do {
        plStack_348 = (longlong *)0x5;
        do {
          if ((plVar17 == (longlong *)0x0) ||
             (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 == '\0')) {
            bVar6 = 0;
          }
          else if (*(byte *)(*plVar35 + 8) < 0x97) {
            bVar6 = *(byte *)((ulonglong)*(byte *)(*plVar35 + 8) + 0x138 + (longlong)plVar17);
          }
          else {
            bVar6 = 0;
          }
          if ((plVar19 == (longlong *)0x0) ||
             (cVar5 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar5 == '\0')) {
            bVar27 = 0;
          }
          else if (*(byte *)(*plVar35 + 8) < 0x97) {
            bVar27 = *(byte *)((ulonglong)*(byte *)(*plVar35 + 8) + 0x138 + (longlong)plVar19);
          }
          else {
            bVar27 = 0;
          }
          if ((plVar32 == (longlong *)0x0) ||
             (cVar5 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar5 == '\0')) {
            bVar36 = 0;
          }
          else if (*(byte *)(*plVar35 + 8) < 0x97) {
            bVar36 = *(byte *)((ulonglong)*(byte *)(*plVar35 + 8) + 0x138 + (longlong)plVar32);
          }
          else {
            bVar36 = 0;
          }
          if (bVar36 <= bVar27) {
            bVar36 = bVar27;
          }
          if (bVar36 <= bVar6) {
            bVar36 = bVar6;
          }
          FUN_14162bc20(plVar35[-0x30],*plVar35,bVar36,1);
          plVar35 = plVar35 + 1;
          plStack_348 = (longlong *)((longlong)plStack_348 + -1);
        } while (plStack_348 != (longlong *)0x0);
        lStack_328 = lStack_328 + -1;
      } while (lStack_328 != 0);
      uVar23 = 0;
      plVar19 = (longlong *)(lStack_308 + 0x878);
      plStack_348 = (longlong *)0x0;
      lStack_328 = 0;
      do {
        uVar38 = 0;
        if (((longlong *)*plVar19 == (longlong *)0x0) ||
           (cVar5 = (**(code **)(*(longlong *)*plVar19 + 0x48))(), cVar5 == '\0')) {
          (**(code **)(*(longlong *)plVar19[-0x30] + 0x108))((longlong *)plVar19[-0x30],0);
        }
        else {
          uVar26 = uVar38;
          if ((plVar17 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), uVar26 = 0, cVar5 != '\0')) {
            bVar6 = *(byte *)(*plVar19 + 8);
            uVar26 = uVar38;
            if ((byte)(bVar6 - 1) < 0x96) {
              if (0x96 < (ulonglong)bVar6) {
                FUN_140584f70();
                pcVar1 = (code *)swi(3);
                (*pcVar1)();
                return;
              }
              uVar26 = *(ulonglong *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar6 * 8);
            }
            bVar6 = FUN_141790db0(plVar17,uVar26,0,0);
            uVar26 = (ulonglong)bVar6;
            if (bVar6 == 0) {
              uVar26 = 0;
            }
          }
          pplVar33 = aplStack_318;
          do {
            plVar32 = *pplVar33;
            if ((plVar32 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar32 + 0x48))(plVar32), cVar5 != '\0')) {
              bVar6 = *(byte *)(*plVar19 + 8);
              if ((byte)(bVar6 - 1) < 0x96) {
                if (0x96 < (ulonglong)bVar6) {
                  FUN_140584f70();
                  pcVar1 = (code *)swi(3);
                  (*pcVar1)();
                  return;
                }
                uVar14 = *(undefined8 *)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)bVar6 * 8);
              }
              else {
                uVar14 = 0;
              }
              bVar6 = FUN_141790db0(plVar32,uVar14,0,0);
              uVar37 = (uint)bVar6;
              if ((uint)bVar6 <= (uint)uVar26) {
                uVar37 = (uint)uVar26;
              }
              uVar26 = (ulonglong)uVar37;
            }
            uVar37 = (int)uVar38 + 1;
            uVar38 = (ulonglong)uVar37;
            pplVar33 = pplVar33 + 1;
          } while (uVar37 < 2);
          FUN_14162f870(plVar19[-0x30]);
        }
        uVar23 = uVar23 + 1;
        plVar19 = plVar19 + 1;
      } while (uVar23 < 0xd);
      FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_3a8);
      return;
    }
  } while( true );
}

