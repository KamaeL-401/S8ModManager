
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418e6a90(longlong *param_1,char param_2)

{
  uint uVar1;
  undefined4 uVar2;
  undefined **ppuVar3;
  longlong *plVar4;
  bool bVar5;
  bool bVar6;
  undefined1 uVar7;
  char cVar8;
  char cVar9;
  byte bVar10;
  longlong *plVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong *plVar16;
  char cVar17;
  byte bVar18;
  longlong *plVar19;
  undefined8 *puVar20;
  undefined **ppuVar21;
  longlong *plVar22;
  undefined *puVar23;
  undefined1 uVar24;
  undefined **ppuVar25;
  undefined **ppuVar26;
  longlong *plVar27;
  undefined1 auStack_448 [32];
  undefined8 uStack_428;
  ulonglong uStack_420;
  ulonglong uStack_418;
  undefined8 uStack_410;
  undefined8 uStack_408;
  undefined1 uStack_400;
  undefined1 uStack_3e8;
  undefined1 uStack_3e7;
  undefined1 uStack_3e6;
  undefined1 uStack_3e5;
  undefined1 uStack_3e4;
  undefined1 uStack_3e3;
  undefined1 uStack_3e2;
  char cStack_3e1;
  longlong *plStack_3e0;
  undefined **ppuStack_3d8;
  undefined *puStack_3d0;
  longlong *plStack_3c8;
  undefined8 uStack_3c0;
  undefined1 uStack_3b8;
  longlong *plStack_3b0;
  longlong *plStack_3a8;
  undefined *puStack_3a0;
  longlong *plStack_398;
  longlong *plStack_390;
  undefined1 uStack_388;
  longlong *plStack_380;
  longlong *plStack_378;
  longlong *plStack_370;
  undefined *puStack_368;
  longlong *plStack_360;
  longlong *plStack_358;
  undefined1 uStack_350;
  undefined *puStack_348;
  longlong *plStack_340;
  undefined8 uStack_338;
  undefined1 uStack_330;
  undefined8 uStack_328;
  undefined *puStack_318;
  longlong *plStack_310;
  undefined8 uStack_308;
  undefined1 uStack_300;
  undefined1 auStack_2f8 [32];
  undefined4 uStack_2d8;
  undefined2 uStack_2d4;
  undefined1 auStack_2d2 [130];
  undefined4 uStack_250;
  undefined1 auStack_24c [520];
  undefined4 uStack_44;
  ulonglong uStack_38;
  
  uStack_328 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_448;
  cStack_3e1 = param_2;
  plStack_3b0 = param_1;
  cVar8 = FUN_1405dfe10();
  if (cVar8 == '\0') goto LAB_1418e7814;
  plVar19 = (longlong *)*param_1;
  plVar27 = (longlong *)param_1[1];
  ppuVar25 = (undefined **)plVar27[3];
  ppuVar3 = (undefined **)param_1[2];
  plStack_380 = (longlong *)ppuVar25[0x18];
  plVar22 = (longlong *)plStack_380[4];
  plVar16 = (longlong *)0x0;
  plStack_3e0 = plVar27;
  ppuStack_3d8 = ppuVar25;
  plStack_3a8 = plVar19;
  if ((plVar22 == (longlong *)0x0) ||
     (cVar8 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar8 == '\0')) {
    plStack_378 = (longlong *)0x0;
  }
  else {
    plStack_378 = (longlong *)FUN_14177e490(plVar22);
  }
  plVar22 = (longlong *)ppuVar3[0x18];
  plVar4 = (longlong *)plVar22[4];
  plVar11 = plVar16;
  if ((plVar4 != (longlong *)0x0) && (cVar8 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar8 != '\0'))
  {
    plVar11 = (longlong *)FUN_14177e490(plVar4);
  }
  if (((plVar19 == (longlong *)0x0) ||
      (cVar8 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar8 == '\0')) ||
     (plVar19 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    uStack_3e8 = 0;
    uStack_3e7 = 0;
    uStack_3e4 = 0;
    uStack_3e3 = 0;
  }
  else {
    uStack_3e3 = 1;
    uStack_3e4 = 1;
    uStack_3e7 = 1;
    uStack_3e8 = 1;
  }
  cVar8 = (**(code **)(*plVar27 + 0x48))(plVar27);
  if ((cVar8 != '\0') && (plVar27 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    plVar16 = (longlong *)0x1;
  }
  uVar24 = SUB81(plVar16,0);
  uVar2 = (undefined4)plStack_3b0[0xc];
  bVar6 = false;
  plStack_370 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uStack_3e6 = uVar24;
  uStack_3e5 = uVar24;
  uStack_3e2 = uVar24;
  bVar5 = false;
  if (((((plStack_370 != (longlong *)0x0) &&
        (cVar8 = (**(code **)(*plStack_370 + 0x48))(), bVar5 = false, cVar8 != '\0')) &&
       ((bVar5 = bVar6, plStack_378 == (longlong *)0x0 ||
        (((cVar8 = (**(code **)(*plStack_378 + 0x48))(), cVar8 == '\0' ||
          (plStack_378 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
         (*(char *)((longlong)plStack_3b0 + 0x67) == '\0')))))) &&
      (((plStack_3a8 == (longlong *)0x0 ||
        (cVar8 = (**(code **)(*plStack_3a8 + 0x48))(), cVar8 == '\0')) ||
       (plStack_3a8 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) &&
     (((((cVar8 = (**(code **)(*plStack_3e0 + 0x48))(), cVar8 == '\0' ||
         (plStack_3e0 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
        ((cVar8 = (**(code **)(*plStack_380 + 0x48))(), cVar8 == '\0' ||
         (plStack_380 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) &&
       ((cVar8 = (**(code **)(*plVar22 + 0x48))(plVar22), cVar8 == '\0' ||
        (plVar22 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) &&
      ((plVar11 == (longlong *)0x0 ||
       ((cVar8 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar8 == '\0' ||
        (plVar11 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))))))) {
    bVar5 = true;
  }
  cVar8 = (**(code **)(*ppuVar25 + 0x48))(ppuVar25);
  if (((((cVar8 == '\0') ||
        (plVar19 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar19 == (longlong *)0x0)) ||
       (cVar8 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar8 == '\0')) ||
      (ppuStack_3d8 != (undefined **)plVar19[3])) &&
     (((cVar8 = (**(code **)(*ppuVar3 + 0x48))(ppuVar3), cVar8 == '\0' ||
       (plVar19 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar19 == (longlong *)0x0)) ||
      ((cVar8 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar8 == '\0' ||
       (ppuVar3 != (undefined **)plVar19[3])))))) {
    cVar8 = '\0';
  }
  else {
    cVar8 = '\x01';
  }
  FUN_1417b5eb0(plStack_3e0,plVar22);
  plVar19 = plStack_3e0;
  if ((plVar11 != (longlong *)0x0) &&
     (cVar9 = (**(code **)(*plVar11 + 0x48))(plVar11), plVar19 = plStack_3e0, cVar9 != '\0')) {
    FUN_1417b5eb0(plStack_3e0,plVar11);
  }
  if ((*(char *)((longlong)plStack_3b0 + 0x69) == '\0') &&
     (*(char *)((longlong)plStack_3b0 + 0xc9) == '\0')) {
    uVar12 = 0;
  }
  else {
    uVar12 = 1;
  }
  FUN_14192a140(plStack_3a8,plVar19,uVar12,0);
  ppuVar25 = ppuStack_3d8;
  if (*(char *)((longlong)plStack_3b0 + 0x65) == '\x01') {
    if (bVar5) {
      if (cVar8 == '\0') {
        FUN_14124e4c0(auStack_2d2,0,0x80);
        uStack_250 = 0;
        FUN_14124e4c0(auStack_24c,0,0x208);
        uStack_44 = 0xffffffff;
        uStack_2d8 = 1;
        uStack_2d4 = 0;
        FUN_141720240(&DAT_142c64650);
        ppuVar25 = ppuStack_3d8;
        DAT_142c671ac = *(undefined1 *)(ppuStack_3d8 + 1);
        _DAT_142c671ad = (uint)*(byte *)(ppuVar3 + 1);
        uVar13 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa0a);
        uVar12 = FUN_140014c70();
        uStack_428 = uVar13;
        FUN_140014c50(uVar12,auStack_24c,0x208,&UNK_14208fdd4);
        FUN_141389590(0x142edbb60,&uStack_2d8,1);
      }
      else {
        FUN_141720240(&DAT_142c64650);
        ppuVar25 = ppuStack_3d8;
        DAT_142c671ac = *(undefined1 *)(ppuStack_3d8 + 1);
        _DAT_142c671ad = (uint)*(byte *)(ppuVar3 + 1);
        _DAT_142c65d70 = uVar2;
        uVar12 = FUN_14171cec0(&DAT_142c64650,0xea76);
        FUN_14000fd60(uVar12,0,0);
      }
    }
    bVar18 = *(byte *)(ppuVar3 + 1);
    bVar10 = *(byte *)(ppuVar25 + 1);
    cVar9 = (char)uVar2;
    if ((bVar10 != bVar18) && (bVar18 < 0x79)) {
      if (cVar9 < '\0') {
        cVar17 = '\0';
      }
      else {
        cVar17 = cVar9;
        if ('<' < cVar9) {
          cVar17 = '<';
        }
      }
      *(char *)((ulonglong)bVar18 + 0x149 + (longlong)ppuVar25) = cVar17;
      bVar10 = *(byte *)(ppuVar25 + 1);
      bVar18 = *(byte *)(ppuVar3 + 1);
    }
    if ((bVar18 != bVar10) && (bVar10 < 0x79)) {
      if (cVar9 < '\0') {
        cVar9 = '\0';
      }
      else if ('<' < cVar9) {
        cVar9 = '<';
      }
      *(char *)((ulonglong)bVar10 + 0x149 + (longlong)ppuVar3) = cVar9;
    }
    uStack_420 = CONCAT71(uStack_420._1_7_,cVar8);
    FUN_141773630(ppuVar25,ppuVar3,uVar2,0);
    plVar27 = plStack_3b0;
    uVar1 = *(uint *)((longlong)plStack_3b0 + 0x4c);
    cVar8 = (char)plStack_3b0[9];
    if (cVar8 == '\x01') {
      puStack_3d0 = (undefined *)(ulonglong)uVar1;
      plStack_3c8 = (longlong *)((ulonglong)plStack_3c8._1_7_ << 8);
      uStack_3c0 = 0;
      uStack_3b8 = 0;
      FUN_141772f70(ppuVar3,&puStack_3d0);
      puStack_3d0 = (undefined *)(ulonglong)-uVar1;
      plStack_3c8 = (longlong *)((ulonglong)plStack_3c8 & 0xffffffffffffff00);
      uStack_3c0 = 0;
      uStack_3b8 = 0;
      FUN_141772f70(ppuVar25,&puStack_3d0);
    }
    else if (cVar8 == '\x02') {
      puStack_3d0 = (undefined *)(ulonglong)uVar1;
      plStack_3c8 = (longlong *)((ulonglong)plStack_3c8._1_7_ << 8);
      uStack_3c0 = 0;
      uStack_3b8 = 0;
      FUN_141772b70(ppuVar3,&puStack_3d0);
      puStack_3d0 = (undefined *)(ulonglong)-uVar1;
      plStack_3c8 = (longlong *)((ulonglong)plStack_3c8 & 0xffffffffffffff00);
      uStack_3c0 = 0;
      uStack_3b8 = 0;
      FUN_141772b70(ppuVar25,&puStack_3d0);
    }
    else if (cVar8 == '\x04') {
      uStack_420 = uStack_420 & 0xffffffffffffff00;
      uStack_428 = uStack_428 & 0xffffffffffffff00;
      FUN_1417b8fa0(plVar22,plStack_3b0[0xb],0);
    }
    puVar20 = (undefined8 *)0x0;
    plVar19 = plStack_370;
    if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar1 = **(uint **)(_DAT_142e98bc8 + 0x30);
      if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
        puVar20 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      }
    }
    for (; plStack_370 = plVar19, puVar20 != (undefined8 *)0x0; puVar20 = (undefined8 *)puVar20[1])
    {
      ppuVar21 = (undefined **)*puVar20;
      ppuStack_3d8 = ppuVar21;
      if ((ppuVar21 == ppuVar25) || (ppuVar21 == ppuVar3)) {
        FUN_14170f940(ppuVar21,&puStack_368);
        plVar19 = plStack_340;
        plStack_398 = plStack_360;
        plStack_390 = plStack_358;
        puStack_3a0 = &UNK_1425955c8;
        uStack_388 = uStack_350;
        plStack_3c8 = plStack_340;
        uStack_3c0 = uStack_338;
        puStack_3d0 = &UNK_1425955c8;
        uStack_3b8 = uStack_330;
        if (plStack_360 != plStack_340) {
          ppuVar26 = (undefined **)0x0;
          do {
            lVar15 = *plStack_398;
            plVar27 = *(longlong **)(lVar15 + 0xa8);
            ppuVar21 = ppuVar26;
            if ((((plVar27 != (longlong *)0x0) &&
                 (cVar8 = (**(code **)(*plVar27 + 0x48))(plVar27), cVar8 != '\0')) &&
                ((longlong *)plVar27[0x12] != (longlong *)0x0)) &&
               (cVar8 = (**(code **)(*(longlong *)plVar27[0x12] + 0x48))(), cVar8 != '\0')) {
              ppuVar21 = *(undefined ***)(plVar27[0x12] + 0x10);
            }
            if (((ppuVar21 != (undefined **)0x0) &&
                (cVar8 = (**(code **)(*ppuVar21 + 0x48))(ppuVar21), cVar8 != '\0')) &&
               ((ppuVar21 == ppuVar25 || (ppuVar21 == ppuVar3)))) {
              FUN_14193cc40(lVar15);
            }
            do {
              plStack_398 = (longlong *)plStack_398[1];
              if (plStack_398 == plStack_390) break;
              cVar8 = (**(code **)(puStack_3a0 + 8))(&puStack_3a0);
            } while (cVar8 == '\0');
            ppuVar21 = ppuStack_3d8;
          } while (plStack_398 != plVar19);
        }
        ppuStack_3d8 = &puStack_3d0;
        uStack_3b8 = *(undefined1 *)(ppuVar21 + 1);
        plStack_3c8 = (longlong *)0x0;
        uStack_3c0 = 0;
        puStack_3d0 = &UNK_1425c0088;
        puVar14 = (undefined8 *)FUN_14170ca80(ppuVar21,auStack_2f8);
        plVar19 = plStack_3c8;
        puStack_368 = &UNK_1425c0088;
        puStack_348 = &UNK_1425c0088;
        plStack_398 = (longlong *)puVar14[1];
        plStack_390 = (longlong *)puVar14[2];
        uStack_388 = *(undefined1 *)(puVar14 + 3);
        *puVar14 = &UNK_1425c00a0;
        puStack_3a0 = &UNK_1425c0088;
        puStack_318 = &UNK_1425c0088;
        plStack_360 = plStack_398;
        plStack_358 = plStack_390;
        uStack_350 = uStack_388;
        plStack_340 = plStack_3c8;
        uStack_338 = uStack_3c0;
        uStack_330 = uStack_3b8;
        plStack_310 = plStack_3c8;
        uStack_308 = uStack_3c0;
        uStack_300 = uStack_3b8;
joined_r0x0001418e7289:
        if (plStack_398 != plVar19) {
          if ((byte)(*(char *)(*plStack_398 + 0x28) - 1U) < 2) {
            FUN_141931df0(*plStack_398,0,0,0);
          }
          do {
            plStack_398 = (longlong *)plStack_398[1];
            if (plStack_398 == plStack_390) break;
            cVar8 = (**(code **)(puStack_3a0 + 8))(&puStack_3a0);
          } while (cVar8 == '\0');
          goto joined_r0x0001418e7289;
        }
      }
      plVar27 = plStack_3b0;
      plVar19 = plStack_370;
    }
    if (((cStack_3e1 != '\0') && (plVar19 != (longlong *)0x0)) &&
       (cVar8 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar8 != '\0')) {
      uStack_410 = uStack_410 & 0xffffffff00000000;
      uStack_418 = CONCAT71(uStack_418._1_7_,1);
      uStack_420 = 0;
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_141759ca0(plVar19,0x5a,0,1);
    }
    plVar16 = plStack_380;
    plVar22 = plStack_3a8;
    plVar19 = plStack_3e0;
    uVar7 = uStack_3e5;
    uVar24 = uStack_3e7;
    if (plStack_3e0 == plStack_3a8) {
      if (plStack_380 == plStack_3a8) {
        uVar12 = 0x20;
        plVar16 = plStack_3a8;
        uStack_400 = uStack_3e8;
      }
      else {
        uStack_410 = (ulonglong)uStack_410._4_4_ << 0x20;
        uStack_418 = CONCAT71(uStack_418._1_7_,uStack_3e7);
        uStack_420 = 0;
        uStack_428 = (ulonglong)uStack_428._4_4_ << 0x20;
        FUN_141759ca0(plStack_3a8,0x1a,0);
        uStack_400 = uVar24;
        uStack_408 = 0;
        uStack_410 = 0;
        uStack_418 = uStack_418 & 0xffffffff00000000;
        uStack_420 = CONCAT44(uStack_420._4_4_,1);
        uStack_428 = uStack_428 & 0xffffffff00000000;
        FUN_1417b2f20(plVar22,2,0x1d);
LAB_1418e74c8:
        cVar8 = (**(code **)(*plVar16 + 0x48))(plVar16);
        uStack_400 = false;
        if (cVar8 != '\0') {
          uStack_400 = plVar16 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
        }
        uVar12 = 0x21;
      }
      uStack_408 = 0;
      uStack_410 = 0;
      uStack_418 = uStack_418 & 0xffffffff00000000;
      uStack_420 = CONCAT44(uStack_420._4_4_,1);
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_1417b2f20(plVar16,2,uVar12,0);
    }
    else {
      if (plStack_380 == plStack_3e0) {
        uStack_400 = uStack_3e6;
        uVar12 = 0x1f;
      }
      else {
        uStack_410 = (ulonglong)uStack_410._4_4_ << 0x20;
        uStack_418 = CONCAT71(uStack_418._1_7_,uStack_3e5);
        uStack_420 = 0;
        uStack_428 = (ulonglong)uStack_428._4_4_ << 0x20;
        FUN_141759ca0(plStack_3e0,0x19,0);
        uStack_400 = uVar7;
        uVar12 = 0x1c;
      }
      uStack_408 = 0;
      uStack_410 = 0;
      uStack_418 = uStack_418 & 0xffffffff00000000;
      uStack_420 = CONCAT44(uStack_420._4_4_,1);
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_1417b2f20(plVar19,2,uVar12,0);
      uVar24 = uStack_3e3;
      if (plVar16 == plVar22) {
        uStack_400 = uStack_3e4;
        uVar12 = 0x1e;
      }
      else {
        uStack_410 = uStack_410 & 0xffffffff00000000;
        uStack_418 = CONCAT71(uStack_418._1_7_,uStack_3e3);
        uStack_420 = 0;
        uStack_428 = uStack_428 & 0xffffffff00000000;
        FUN_141759ca0(plVar22,0x18,0);
        uStack_400 = uVar24;
        uVar12 = 0x1b;
      }
      uStack_408 = 0;
      uStack_410 = 0;
      uStack_418 = uStack_418 & 0xffffffff00000000;
      uStack_420 = CONCAT44(uStack_420._4_4_,1);
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_1417b2f20(plVar22,2,uVar12,0);
      if ((plVar16 != plVar19) && (plVar16 != plVar22)) goto LAB_1418e74c8;
    }
    if ((char)plVar27[0x19] == '\x01') {
      uStack_410 = uStack_410 & 0xffffffff00000000;
      uStack_418 = CONCAT71(uStack_418._1_7_,1);
      uStack_420 = 0;
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_141759ca0(plStack_378,0x12,0);
      uStack_400 = 1;
      uStack_408 = 0;
      uStack_410 = 0;
      uStack_418 = uStack_418 & 0xffffffff00000000;
      uStack_420 = CONCAT44(uStack_420._4_4_,1);
      uStack_428 = uStack_428 & 0xffffffff00000000;
      FUN_1417b2f20(plStack_378,2,0x14);
    }
    if (*(char *)((longlong)plVar27 + 0x65) == '\x01') {
      lVar15 = FUN_140685840();
      uVar2 = *(undefined4 *)(lVar15 + 0x634);
    }
    else {
      lVar15 = FUN_140685840();
      uVar2 = *(undefined4 *)(lVar15 + 0x638);
    }
    uStack_420 = CONCAT71(uStack_420._1_7_,uStack_3e2);
  }
  else {
    if (bVar5) {
      cVar9 = FUN_1417b95b0(ppuStack_3d8);
      if (cVar9 == '\0') {
        cVar9 = FUN_1417b95b0(ppuVar3);
        if (cVar9 == '\0') goto LAB_1418e7739;
        FUN_14124e4c0(auStack_2d2,0,0x80);
        uStack_250 = 0;
        FUN_14124e4c0(auStack_24c,0,0x208);
        uStack_44 = 0xffffffff;
        uStack_2d8 = 1;
        uStack_2d4 = (undefined2)plVar22[1];
        FUN_141720240(&DAT_142c64650);
        DAT_142c671ac = *(undefined1 *)(ppuVar25 + 1);
        _DAT_142c671ad = 0;
        uVar13 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa0c);
        uVar12 = FUN_140014c70();
        puVar23 = &UNK_14208fe78;
      }
      else {
        FUN_14124e4c0(auStack_2d2,0,0x80);
        uStack_250 = 0;
        FUN_14124e4c0(auStack_24c,0,0x208);
        uStack_44 = 0xffffffff;
        uStack_2d8 = 1;
        uStack_2d4 = (undefined2)plVar19[1];
        FUN_141720240(&DAT_142c64650);
        DAT_142c671ac = *(undefined1 *)(ppuVar3 + 1);
        _DAT_142c671ad = 0;
        uVar13 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa0b);
        uVar12 = FUN_140014c70();
        puVar23 = &UNK_14208fe28;
      }
      uStack_428 = uVar13;
      FUN_140014c50(uVar12,auStack_24c,0x208,puVar23);
      FUN_141389590(0x142edbb60,&uStack_2d8,1);
      plVar19 = plStack_3e0;
    }
LAB_1418e7739:
    lVar15 = FUN_140685840();
    uStack_420 = CONCAT71(uStack_420._1_7_,cVar8);
    FUN_141773630(ppuVar25,ppuVar3,*(undefined4 *)(lVar15 + 0x630),0);
    plVar22 = plStack_3a8;
    FUN_1417506d0(plStack_3a8,7);
    plVar27 = plStack_3b0;
    if (*(char *)((longlong)plStack_3b0 + 0x65) == '\x01') {
      lVar15 = FUN_140685840();
      uVar2 = *(undefined4 *)(lVar15 + 0x634);
    }
    else {
      lVar15 = FUN_140685840();
      uVar2 = *(undefined4 *)(lVar15 + 0x638);
    }
    uStack_420 = CONCAT71(uStack_420._1_7_,uVar24);
  }
  uStack_410 = uStack_410 & 0xffffffffffffff00;
  uStack_418 = uStack_418 & 0xffffffffffffff00;
  uStack_428 = 0;
  FUN_14179e1b0(plVar19,5,uVar2,0);
  if (((*(char *)((longlong)plVar27 + 0x65) == '\x01') &&
      (cVar8 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar8 != '\0')) &&
     (plVar19 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    lVar15 = FUN_140685840();
    uStack_418 = 0;
    uStack_420 = 0;
    uStack_428 = CONCAT71(uStack_428._1_7_,1);
    FUN_14179e360(plVar19,9,*(undefined4 *)(lVar15 + 0x63c),0);
  }
  uStack_428 = uStack_428 & 0xffffffffffffff00;
  FUN_141902dc0(plVar22,plVar19,0,0);
LAB_1418e7814:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_448);
  return;
}

