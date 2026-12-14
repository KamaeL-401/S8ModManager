
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417883a0(longlong param_1,byte param_2,undefined8 param_3,ulonglong param_4)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  longlong *plVar5;
  longlong *plVar6;
  code *pcVar7;
  bool bVar8;
  bool bVar9;
  char cVar10;
  byte bVar11;
  ushort uVar12;
  undefined2 uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  undefined4 uVar20;
  undefined8 *puVar21;
  ulonglong uVar22;
  uint *puVar23;
  longlong lVar24;
  longlong *plVar25;
  uint *puVar26;
  uint *puVar27;
  uint uVar28;
  uint uVar29;
  uint *puVar30;
  short *psVar31;
  uint *puVar32;
  bool bVar33;
  undefined8 uVar34;
  undefined1 auStack_4a8 [32];
  uint *puStack_488;
  uint *puStack_480;
  ulonglong uStack_478;
  undefined1 uStack_470;
  longlong *plStack_468;
  undefined8 uStack_460;
  undefined1 uStack_458;
  byte bStack_448;
  byte bStack_447;
  int iStack_444;
  short *psStack_438;
  undefined8 uStack_430;
  uint *puStack_428;
  short *psStack_418;
  uint *puStack_410;
  uint *puStack_408;
  char cStack_400;
  undefined1 uStack_3ff;
  longlong lStack_3f8;
  uint *puStack_3f0;
  undefined1 auStack_3e8 [8];
  uint *puStack_3e0;
  uint *puStack_3d8;
  undefined8 uStack_3d0;
  undefined4 *puStack_3c8;
  uint *puStack_3c0;
  uint *puStack_3b8;
  char cStack_3b0;
  undefined1 uStack_3af;
  int iStack_3ac;
  int iStack_3a8;
  undefined *puStack_3a0;
  uint *puStack_398;
  undefined *puStack_390;
  uint *puStack_388;
  uint *puStack_380;
  undefined1 uStack_378;
  undefined1 uStack_377;
  ulonglong uStack_370;
  undefined *puStack_368;
  uint *puStack_360;
  uint *puStack_358;
  char cStack_350;
  undefined1 uStack_34f;
  longlong *plStack_348;
  uint auStack_338 [2];
  uint *puStack_330;
  uint *puStack_328;
  char cStack_320;
  undefined1 uStack_31f;
  uint *puStack_310;
  uint *puStack_308;
  undefined8 uStack_300;
  undefined8 uStack_2f8;
  undefined4 uStack_2e8;
  undefined2 uStack_2e4;
  undefined1 auStack_2e2 [130];
  undefined4 uStack_260;
  undefined1 auStack_25c [520];
  undefined4 uStack_54;
  ulonglong uStack_48;
  
  uStack_2f8 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_4a8;
  bStack_448 = param_2;
  lStack_3f8 = param_1;
  uStack_370 = param_4;
  if (99 < (byte)(param_2 - 1)) goto LAB_141789b7e;
  if ((ulonglong)param_2 < 0x65) {
    plStack_348 = *(longlong **)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)param_2 * 8);
    if ((((plStack_348 == (longlong *)0x0) ||
         (cVar10 = (**(code **)(*plStack_348 + 0x48))(), cVar10 == '\0')) ||
        (puVar26 = *(uint **)(_DAT_142e98bc8 + 0xe0), puStack_3f0 = puVar26, puVar26 == (uint *)0x0)
        ) || (cVar10 = (**(code **)(*(longlong *)puVar26 + 0x48))(puVar26), cVar10 == '\0'))
    goto LAB_141789b7e;
    puStack_480 = (uint *)((ulonglong)puStack_480 & 0xffffffffffffff00);
    puStack_488 = (uint *)CONCAT44(puStack_488._4_4_,(uint)param_2);
    cVar10 = FUN_141760c40(2,0,0,param_1);
    if (cVar10 != '\0') {
      FUN_1417854a0(param_2,puVar26,0);
      uVar34 = FUN_1400b1bc0();
      FUN_14150fd70(uVar34,0x20,param_2);
      goto LAB_141789b7e;
    }
    bVar33 = false;
    if (((param_2 == 2) || (param_2 == 0xc)) || (bVar9 = bVar33, param_2 == 0x2a)) {
      bVar9 = true;
    }
    if (((param_2 == 0x16) || (param_2 == 0x20)) || (param_2 == 0x2a)) {
      bVar33 = true;
    }
    puStack_3a0 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_398 = (uint *)0x0;
    }
    else {
      puStack_398 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar23 = puStack_398;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_140010a20(&puStack_3a0);
    FUN_14170fb20(param_1,auStack_3e8,3);
    puVar32 = puStack_3c0;
    puStack_390 = &UNK_142595610;
    psStack_418 = (short *)&UNK_142595610;
    puStack_380 = puStack_3d8;
    uStack_378 = (char)uStack_3d0;
    uStack_377 = uStack_3d0._1_1_;
    puStack_410 = puStack_3c0;
    puStack_408 = puStack_3b8;
    cStack_400 = cStack_3b0;
    uStack_3ff = uStack_3af;
    puStack_388 = puStack_3e0;
joined_r0x00014178859e:
    if (puStack_388 != puVar32) {
      uVar34 = *(undefined8 *)puStack_388;
      cVar10 = FUN_1417a4010(uVar34);
      if (cVar10 == '\0') {
        iVar14 = FUN_140125cd0(uVar34);
        iVar15 = FUN_1405b10b0(uVar34);
        iVar16 = FUN_1405b0fe0(uVar34);
        iVar17 = FUN_1400e2640(uVar34);
        bVar8 = bVar33;
        if ((uint)(iVar16 + iVar17) < (uint)(iVar14 + iVar15)) {
          bVar8 = bVar9;
        }
        puVar23 = puStack_398;
        if (bVar8) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          puVar23 = puStack_398;
          if (puStack_398 == (uint *)0x0) {
            uVar29 = 0x14000;
          }
          else {
            uVar29 = *puStack_398;
          }
          puVar21 = (undefined8 *)FUN_140011050(0x1434c8620,uVar29,1);
          if (puVar21 != (undefined8 *)0x0) {
            *puVar21 = uVar34;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      do {
        puStack_388 = *(uint **)(puStack_388 + 2);
        puVar26 = puStack_3f0;
        if (puStack_388 == puStack_380) break;
        cVar10 = (**(code **)(puStack_390 + 8))(&puStack_390,puStack_388);
        puVar26 = puStack_3f0;
      } while (cVar10 == '\0');
      goto joined_r0x00014178859e;
    }
    puVar32 = (uint *)0x0;
    puStack_390 = &UNK_142595628;
    uVar29 = 0x14000;
    if (puVar23 == (uint *)0x0) {
      uVar22 = 0x14000;
    }
    else {
      uVar22 = (ulonglong)*puVar23;
    }
    uVar19 = 0;
    puVar30 = puVar32;
    if (*(longlong *)(_DAT_1434c8630 + uVar22 * 8) != 0) {
      uVar28 = uVar29;
      if (puVar23 != (uint *)0x0) {
        uVar28 = *puVar23;
      }
      iVar14 = (int)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar28 * 8);
      puVar27 = puVar32;
      if (1 < iVar14) {
        bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
        sVar4 = *(short *)(_DAT_142e98bc8 + 0x72d0);
        uVar12 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
        bVar11 = *(byte *)((longlong)puVar26 + 0xee);
        plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        uVar28 = uVar19;
        if ((plVar5 != (longlong *)0x0) &&
           (cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 != '\0')) {
          uVar28 = (uint)*(ushort *)(plVar5 + 1);
        }
        uVar28 = (uint)(ushort)((bVar1 - 1) + sVar4 * 0xc) + (uint)uVar12 + (uint)bVar11 + uVar28;
        uVar18 = (uVar28 & 0xf) + 1;
        uVar22 = (ulonglong)uVar18;
        if (uVar18 != 0) {
          do {
            uVar28 = uVar28 * 0x693d4b5 + 0xd6faaf49;
            uVar28 = uVar28 * 0x10000 | uVar28 >> 0x10;
            uVar22 = uVar22 - 1;
          } while (uVar22 != 0);
        }
        uVar28 = uVar28 * 0x41c64e6d + 0x3039;
        puVar27 = (uint *)((longlong)(int)(uVar28 * 0x10000 & 0x7fffffff | uVar28 >> 0x10) %
                           (longlong)iVar14 & 0xffffffff);
        puVar23 = puStack_398;
      }
      puVar26 = puVar32;
      if ((puVar23 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar23 < _DAT_1434c8660)) {
          puVar26 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar23 * 8);
        }
      }
      for (; puVar30 = (uint *)0x0, puVar26 != (uint *)0x0; puVar26 = *(uint **)(puVar26 + 2)) {
        puVar30 = *(uint **)puVar26;
        if ((int)puVar27 == 0) break;
        puVar27 = (uint *)(ulonglong)((int)puVar27 - 1);
      }
    }
    puVar26 = puStack_3f0;
    lVar24 = lStack_3f8;
    bVar1 = bStack_448;
    cVar10 = FUN_141789bd0(lStack_3f8,bStack_448,puVar30,puStack_3f0);
    if (cVar10 == '\0') {
      iStack_444 = 0;
      iStack_3a8 = 0;
      bVar11 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
      sVar4 = *(short *)(_DAT_142e98bc8 + 0x72d0);
      uVar12 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
      uVar28 = puVar26[2];
      bVar2 = *(byte *)((longlong)puVar26 + 0xee);
      plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if (plVar5 == (longlong *)0x0) {
LAB_1417888b2:
        uVar18 = uVar19;
      }
      else {
        cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5);
        if (cVar10 == '\0') goto LAB_1417888b2;
        uVar18 = (uint)*(ushort *)(plVar5 + 1);
      }
      uVar18 = uVar18 + 1000 +
               (uint)bVar2 +
               (uint)(ushort)uVar28 + (uint)bVar1 +
               (uint)(ushort)((bVar11 - 1) + sVar4 * 0xc) + (uint)uVar12;
      uVar28 = (uVar18 & 0xf) + 1;
      uVar22 = (ulonglong)uVar28;
      if (uVar28 != 0) {
        do {
          uVar28 = uVar18 * 0x693d4b5 + 0xd6faaf49;
          uVar18 = uVar28 * 0x10000 | uVar28 >> 0x10;
          uVar22 = uVar22 - 1;
        } while (uVar22 != 0);
      }
      uVar28 = uVar18 * 0x41c64e6d + 0x3039;
      uVar28 = (uVar28 * 0x10000 & 0x7fffffff | uVar28 >> 0x10) % 100;
      psStack_438 = (short *)CONCAT44(psStack_438._4_4_,uVar28);
      bStack_447 = func_0x0001418217e0(bVar1);
      puStack_390 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_388 = (uint *)0x0;
      }
      else {
        puStack_388 = (uint *)FUN_140011170(0x1434c8668);
      }
      puVar23 = puStack_388;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      FUN_14170fb20(lStack_3f8,auStack_3e8,0);
      puVar30 = puStack_3c0;
      bVar1 = bStack_447;
      puStack_410 = puStack_3e0;
      puStack_408 = puStack_3d8;
      psStack_418 = (short *)&UNK_142595610;
      cStack_400 = (char)uStack_3d0;
      uStack_3ff = uStack_3d0._1_1_;
      puStack_360 = puStack_3c0;
      puStack_358 = puStack_3b8;
      puStack_368 = &UNK_142595610;
      cStack_350 = cStack_3b0;
      uStack_34f = uStack_3af;
      if (puStack_3e0 != puStack_3c0) {
        do {
          puVar27 = *(uint **)puStack_410;
          if (puVar27 != puVar26) {
            puVar23 = puVar32;
            if ((puVar27 != (uint *)0x0) &&
               (cVar10 = (**(code **)(*(longlong *)puVar27 + 0x48))(puVar27), cVar10 != '\0')) {
              puVar23 = *(uint **)(puVar27 + 0xca);
            }
            if ((puVar23 == (uint *)0x0) ||
               (cVar10 = (**(code **)(*(longlong *)puVar23 + 0x48))(puVar23), cVar10 == '\0')) {
              bVar11 = 0;
            }
            else {
              bVar11 = (byte)puVar23[2];
            }
            puVar23 = puStack_388;
            if (bVar11 == bVar1) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              puVar23 = puStack_388;
              if (puStack_388 == (uint *)0x0) {
                uVar28 = 0x14000;
              }
              else {
                uVar28 = *puStack_388;
              }
              puVar21 = (undefined8 *)FUN_140011050(0x1434c8620,uVar28,1);
              if (puVar21 != (undefined8 *)0x0) {
                *puVar21 = puVar27;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
          do {
            puStack_410 = *(uint **)(puStack_410 + 2);
            if (puStack_410 == puStack_408) break;
            cVar10 = (**(code **)(psStack_418 + 4))(&psStack_418);
          } while (cVar10 == '\0');
        } while (puStack_410 != puVar30);
        uVar28 = (uint)psStack_438;
      }
      if (puVar23 != (uint *)0x0) {
        uVar29 = *puVar23;
      }
      lVar24 = *(longlong *)(_DAT_1434c8648 + (ulonglong)uVar29 * 8);
      if (lVar24 == 1) {
        lVar24 = FUN_140685840();
        uVar19 = *(uint *)(lVar24 + 0xbc0);
      }
      else if (lVar24 == 2) {
        lVar24 = FUN_140685840();
        uVar19 = *(uint *)(lVar24 + 0xbc4);
      }
      else if (lVar24 == 3) {
        lVar24 = FUN_140685840();
        uVar19 = *(uint *)(lVar24 + 0xbc8);
      }
      else if (lVar24 == 4) {
        lVar24 = FUN_140685840();
        uVar19 = *(uint *)(lVar24 + 0xbcc);
      }
      else if (lVar24 == 5) {
        lVar24 = FUN_140685840();
        uVar19 = *(uint *)(lVar24 + 0xbd0);
      }
      if ((int)uVar28 < (int)uVar19) {
        psStack_418 = (short *)&UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_410 = (uint *)0x0;
        }
        else {
          puStack_410 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar30 = puStack_410;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        puVar27 = puVar32;
        if ((puVar23 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar23 < _DAT_1434c8660)) {
            puVar27 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar23 * 8);
          }
        }
        for (; puVar27 != (uint *)0x0; puVar27 = *(uint **)(puVar27 + 2)) {
          puVar23 = *(uint **)puVar27;
          if ((puVar23 != puVar26) && ((puVar23[200] & 0x8000) == 0)) {
            psStack_438 = (short *)((ulonglong)(*(byte *)((longlong)puVar26 + 0xee) + 2000) << 0x20)
            ;
            uStack_430 = (uint *)((ulonglong)uStack_430 & 0xffffffffff000000);
            iVar14 = FUN_14177b0f0(puVar26,puVar23,2,&psStack_438);
            if (iVar14 != 0) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar30 == (uint *)0x0) {
                uVar29 = 0x14000;
              }
              else {
                uVar29 = *puVar30;
              }
              puVar21 = (undefined8 *)FUN_140011050(0x1434c8620,uVar29,1);
              if (puVar21 != (undefined8 *)0x0) {
                *puVar21 = puVar23;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
        }
        if (puVar30 == (uint *)0x0) {
          uVar22 = 0x14000;
        }
        else {
          uVar22 = (ulonglong)*puVar30;
        }
        if (((*(longlong *)(_DAT_1434c8630 + uVar22 * 8) == 0) ||
            (puVar23 = (uint *)FUN_141779b50(&psStack_418), puVar30 = puStack_410,
            puVar23 == (uint *)0x0)) ||
           (cVar10 = (**(code **)(*(longlong *)puVar23 + 0x48))(puVar23), puVar30 = puStack_410,
           cVar10 == '\0')) {
LAB_141788ea5:
          bVar33 = false;
        }
        else {
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = (undefined2)puVar26[2];
          _DAT_142c6719a = (ulonglong)(ushort)puVar23[2];
          uVar34 = FUN_14171cec0(&DAT_142c64650,0x53083);
          uStack_470 = 0;
          puStack_488 = puVar26;
          puStack_480 = puVar23;
          FUN_1400af530(0,(short)puVar26[2],uVar34,0x3e);
          psStack_438 = (short *)((ulonglong)(*(byte *)((longlong)puVar26 + 0xee) + 2000) << 0x20);
          uStack_430 = (uint *)((ulonglong)uStack_430 & 0xffffffffff000000);
          iVar14 = FUN_14177b0f0(puVar26,puVar23,2,&psStack_438);
          cVar10 = FUN_14177a860(puVar26,puVar23,iVar14,0);
          puVar30 = puStack_410;
          if (cVar10 == '\0') goto LAB_141788ea5;
          puVar23[200] = puVar23[200] | 0x8000;
          if (iVar14 == 2) {
            FUN_141720240(&DAT_142c64650);
            _DAT_142c67198 = (undefined2)puVar23[2];
            _DAT_142c6719a = (ulonglong)(ushort)puVar26[2];
            uVar34 = FUN_14171cec0(&DAT_142c64650,0x5305a);
            uStack_470 = 0;
            puStack_480 = puVar26;
            puStack_488 = puVar23;
            FUN_1400af530(0,(short)puVar23[2],uVar34,0x3c);
            uVar34 = FUN_1400b1bc0();
            FUN_141528670(uVar34,0x22);
            bVar33 = true;
            puVar30 = puStack_410;
          }
          else {
            if (iVar14 == 1) {
              FUN_141720240(&DAT_142c64650);
              _DAT_142c67198 = (undefined2)puVar23[2];
              _DAT_142c6719a = (ulonglong)(ushort)puVar26[2];
              uVar34 = FUN_14171cec0(&DAT_142c64650,0x5305b);
              uStack_470 = 0;
              puStack_480 = puVar26;
              puStack_488 = puVar23;
              FUN_1400af530(0,(short)puVar23[2],uVar34,0x3d);
            }
            bVar33 = true;
            puVar30 = puStack_410;
          }
        }
        if ((puVar30 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar30);
          FUN_140015180(0x1434c8668,puVar30);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      else {
        bVar33 = false;
      }
      bVar1 = bStack_448;
      bVar11 = f_17859D0(bStack_448);
      uVar29 = 0;
      if (!bVar33) {
        bVar2 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
        sVar4 = *(short *)(_DAT_142e98bc8 + 0x72d0);
        uVar19 = puVar26[2];
        bVar3 = *(byte *)((longlong)puVar26 + 0xee);
        uVar12 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
        plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        uVar28 = uVar29;
        if ((plVar5 != (longlong *)0x0) &&
           (cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 != '\0')) {
          uVar28 = (uint)*(ushort *)(plVar5 + 1);
        }
        uVar28 = (uint)uVar12 +
                 (uint)bVar3 + (uint)bVar1 +
                 (uint)(ushort)((bVar2 - 1) + sVar4 * 0xc) + (uint)(ushort)uVar19 + uVar28;
        uVar19 = (uVar28 & 0xf) + 1;
        if (uVar19 != 0) {
          uVar22 = (ulonglong)uVar19;
          do {
            uVar19 = uVar28 * 0x693d4b5 + 0xd6faaf49;
            uVar28 = uVar19 * 0x10000 | uVar19 >> 0x10;
            uVar22 = uVar22 - 1;
          } while (uVar22 != 0);
        }
        uVar19 = uVar28 * 0x41c64e6d + 0x3039;
        lVar24 = FUN_140685840();
        if ((int)((uVar19 * 0x10000 & 0x7fffffff | uVar19 >> 0x10) % 100) < *(int *)(lVar24 + 0xbd4)
           ) {
          psStack_418 = (short *)CONCAT62(psStack_418._2_6_,0x44);
          puStack_410 = puVar26;
          puStack_408 = puVar26;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = (undefined2)puVar26[2];
          _DAT_142c6719a = 0;
          psStack_438 = psStack_418;
          uStack_430 = puStack_410;
          puStack_428 = puStack_408;
          uVar34 = FUN_14171cec0(&DAT_142c64650,0x53058);
          FUN_1405960a0((short)puVar26[2],uVar34,&psStack_438);
          lVar24 = FUN_140685840();
          uStack_478 = 0;
          puStack_480 = (uint *)0x0;
          puStack_488 = (uint *)((ulonglong)puStack_488 & 0xffffffffffffff00);
          FUN_14179e360(puVar26,8,*(undefined4 *)(lVar24 + 0xbd8),1);
        }
        else {
          auStack_3e8[0] = 0;
          puStack_3e0 = (uint *)0x0;
          puStack_3d8 = (uint *)0x0;
          uStack_3d0 = &UNK_142578a30;
          puStack_3c8 = (undefined4 *)0x0;
          FUN_140010d10(&uStack_3d0);
          puStack_3c0 = (uint *)0x0;
          puStack_3b8 = (uint *)0x0;
          cStack_3b0 = '\0';
          iStack_3ac = 0;
          plVar5 = *(longlong **)(puVar26 + 6);
          auStack_3e8[0] = func_0x00014181fd40(bVar1);
          puStack_3e0 = puVar26;
          FUN_14170fb20(lStack_3f8,auStack_338,1);
          psStack_418 = (short *)&UNK_142595610;
          puStack_368 = &UNK_142595610;
          puStack_408 = puStack_328;
          cStack_400 = cStack_320;
          uStack_3ff = uStack_31f;
          puStack_360 = puStack_310;
          puStack_358 = puStack_308;
          cStack_350 = (char)uStack_300;
          uStack_34f = uStack_300._1_1_;
          puStack_410 = puStack_330;
joined_r0x000141789140:
          if (puStack_410 != puStack_310) {
            plVar6 = *(longlong **)puStack_410;
            if ((((plVar6 != (longlong *)0x0) &&
                 (cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 != '\0')) &&
                ((plVar5 == (longlong *)0x0 ||
                 ((cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 == '\0' ||
                  ((longlong *)plVar6[3] == plVar5)))))) &&
               (((longlong *)plVar6[2] == (longlong *)0x0 ||
                ((cVar10 = (**(code **)(*(longlong *)plVar6[2] + 0x48))(), cVar10 == '\0' ||
                 (*(char *)(plVar6[2] + 8) != '\v')))))) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puStack_3c8 == (undefined4 *)0x0) {
                uVar20 = 0x14000;
              }
              else {
                uVar20 = *puStack_3c8;
              }
              plVar25 = (longlong *)FUN_140011050(0x1434c8620,uVar20,1);
              if (plVar25 != (longlong *)0x0) {
                *plVar25 = (longlong)plVar6;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
            do {
              puStack_410 = *(uint **)(puStack_410 + 2);
              puVar26 = puStack_3f0;
              if (puStack_410 == puStack_408) break;
              cVar10 = (**(code **)(psStack_418 + 4))(&psStack_418);
              puVar26 = puStack_3f0;
            } while (cVar10 == '\0');
            goto joined_r0x000141789140;
          }
          puStack_3c0 = (uint *)((ulonglong)puStack_3c0 & 0xffffffff00000000);
          iVar14 = FUN_14173ecc0(auStack_3e8);
          bVar33 = iVar14 != 0;
          if (((iVar14 != 0) && ((*(byte *)(_DAT_142e98bc8 + 0x71e4) & 8) != 0)) &&
             (cStack_3b0 == '\b')) {
            bVar33 = false;
          }
          uStack_300 = 0;
          uStack_458 = 1;
          uStack_460 = 0;
          plStack_468 = plStack_348;
          uStack_478 = uStack_370;
          puStack_480 = auStack_338;
          puStack_488 = (uint *)CONCAT44(puStack_488._4_4_,200);
          FUN_14179b660(&psStack_438,0,6,0xc9);
          if ((psStack_438 != (short *)0x0) && (*psStack_438 != 0)) {
            psVar31 = psStack_438;
            FUN_141720240(&DAT_142c64650);
            if ((ushort)(uStack_430._2_2_ - 1U) < 0x14c) {
              psStack_418 = (short *)CONCAT62(psStack_418._2_6_,uStack_430._2_2_);
              uVar22 = (ulonglong)uStack_430 & 0xffff;
              uVar12 = (short)uStack_430 - 1;
              uStack_430 = puVar32;
              if (uVar12 < 0x1450) {
                uStack_430 = *(uint **)(_DAT_142e98bc8 + 0x21bdf0 + uVar22 * 8);
              }
              psStack_438 = psStack_418;
              puStack_428 = puVar26;
              puStack_410 = uStack_430;
              puStack_408 = puVar26;
              FUN_1405960a0(uVar22,psVar31,&psStack_438);
            }
            else {
              FUN_140595f60((ulonglong)uStack_430 & 0xffff,psVar31);
            }
          }
          if (bVar33) {
            if (cStack_3b0 == '\x01') {
              uVar19 = *(byte *)(lStack_3f8 + 8) - 1;
              if (((0x33 < uVar19) || (10 < bVar11 - 1)) ||
                 (*(byte *)((ulonglong)(bVar11 - 1) + 0x148 +
                           (ulonglong)uVar19 * 0xb + _DAT_142e98bc8) < 0x5a)) {
                FUN_141720240(&DAT_142c64650);
                _DAT_142c67198 = (undefined2)puStack_3b8[2];
                _DAT_142c6719a = (ulonglong)(ushort)puStack_3e0[2];
                uVar34 = FUN_14171cec0(&DAT_142c64650,0x5306d);
                FUN_14173f7d0(auStack_3e8,uVar34,0x3c);
                puVar26 = puVar32;
                if ((byte)((byte)iStack_3ac - 1) < 0x96) {
                  if (0x96 < (ulonglong)(byte)iStack_3ac) goto LAB_141789bb4;
                  puVar26 = *(uint **)(_DAT_142e98bc8 + 0x583d00 + (ulonglong)(byte)iStack_3ac * 8);
                }
                cVar10 = FUN_141790db0(puStack_3b8,puVar26,0,0);
                if (cVar10 == '\x01') {
                  lVar24 = FUN_140685840();
                  iStack_444 = *(int *)(lVar24 + 0xbdc);
                }
                else if (cVar10 == '\x02') {
                  lVar24 = FUN_140685840();
                  iStack_444 = *(int *)(lVar24 + 0xbe0);
                }
                else if (cVar10 == '\x03') {
                  lVar24 = FUN_140685840();
                  iStack_444 = *(int *)(lVar24 + 0xbe4);
                }
              }
            }
            else if (cStack_3b0 == '\b') {
              iVar14 = FUN_1401233c0(puStack_3b8);
              lVar24 = FUN_140685840();
              if (*(int *)(lVar24 + 0xbe8) < iVar14) {
                lVar24 = FUN_140685840();
                uVar22 = (ulonglong)((*(int *)(lVar24 + 0xbec) < iVar14) + 0x5306f);
              }
              else {
                uVar22 = 0x5306e;
              }
              FUN_141720240(&DAT_142c64650);
              _DAT_142c67198 = (undefined2)puStack_3b8[2];
              _DAT_142c6719a = (ulonglong)(ushort)puStack_3e0[2];
              uVar34 = FUN_14171cec0(&DAT_142c64650,uVar22 & 0xffffffff);
              FUN_14173f7d0(auStack_3e8,uVar34,0x94);
              lVar24 = FUN_140685840();
              iVar15 = *(int *)(lVar24 + 0xbf0);
              if (iVar15 == 0) {
                iVar15 = 1;
              }
              iVar15 = (iVar14 * iStack_3ac) / iVar15;
              iStack_3a8 = 1;
              if (1 < iVar15) {
                iStack_3a8 = iVar15;
              }
              *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) | 8;
            }
          }
          uStack_3d0 = &UNK_142578a30;
          if ((puStack_3c8 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puStack_3c8 == (undefined4 *)0x0) {
              uVar20 = 0x14000;
            }
            else {
              uVar20 = *puStack_3c8;
            }
            FUN_140015010(0x1434c8620,uVar20);
            FUN_140015180(0x1434c8668,puStack_3c8);
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
      }
      iVar14 = FUN_1417872a0(bVar1);
      lVar24 = FUN_140685840();
      iStack_444 = iStack_444 -
                   (int)(((float)*(int *)(lVar24 + 0x324c) / _DAT_1427ab300) * (float)iVar14);
      uVar19 = 1;
      psStack_438 = (short *)0x1f500000001;
      uVar22 = 1;
      puVar26 = puVar32;
      do {
        iVar14 = FUN_1417abbf0(uVar22 & 0xffff);
        if (iVar14 != 0) {
          puVar23 = puVar32;
          if ((ushort)((short)uVar22 - 1U) < 500) {
            if (500 < (uVar22 & 0xffff)) goto LAB_141789bba;
            puVar23 = *(uint **)(_DAT_142e98bc8 + 0x588ef0 + (uVar22 & 0xffff) * 8);
          }
          cVar10 = (**(code **)(*(longlong *)puVar23 + 0x48))(puVar23);
          if (cVar10 != '\0') {
            if (*(char *)((longlong)puVar23 + 0xe) == '5') {
              puVar26 = (uint *)(ulonglong)
                                ((int)puVar26 + (uint)*(ushort *)((longlong)puVar23 + 0x12));
            }
            if ((char)puVar23[5] == '5') {
              puVar26 = (uint *)(ulonglong)((int)puVar26 + (uint)(ushort)puVar23[6]);
            }
            if (*(char *)((longlong)puVar23 + 0x1a) == '5') {
              puVar26 = (uint *)(ulonglong)
                                ((int)puVar26 + (uint)*(ushort *)((longlong)puVar23 + 0x1e));
            }
          }
        }
        uVar19 = uVar19 + 1;
        uVar22 = (ulonglong)uVar19;
      } while (uVar19 != 0x1f5);
      uVar19 = uVar29;
      iVar14 = iStack_444;
      if (0 < (int)puVar26) {
        lVar24 = FUN_140685840();
        uVar19 = (int)puVar26 * *(int *)(lVar24 + 0xbf4);
        iVar14 = iStack_444 + uVar19;
      }
      lVar24 = lStack_3f8;
      puStack_488 = (uint *)CONCAT44(puStack_488._4_4_,uVar19);
      FUN_141787330(iVar14,*(undefined1 *)(lStack_3f8 + 8),bVar11,1);
      iVar14 = iStack_3a8;
      puVar26 = puStack_3f0;
      if ((0 < iStack_3a8) &&
         (cVar10 = (**(code **)(*(longlong *)puStack_3f0 + 0x48))(puStack_3f0), cVar10 != '\0')) {
        uVar28 = puVar26[0xc0];
        uVar19 = uVar28 + iVar14;
        if (99999 < uVar19) {
          uVar19 = 99999;
        }
        puVar26[0xc0] = uVar19;
        lVar24 = lStack_3f8;
        if (uVar19 != uVar28) {
          FUN_14124e4c0(auStack_2e2,0,0x80);
          uStack_260 = 0;
          FUN_14124e4c0(auStack_25c,0,0x208);
          uStack_54 = 0xffffffff;
          uStack_2e8 = 1;
          uStack_2e4 = (undefined2)puVar26[2];
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = (undefined2)puVar26[2];
          _DAT_142c65d70 = uVar19 - uVar28;
          puVar23 = (uint *)(**(code **)(_DAT_142c64650 + 8))
                                      (&DAT_142c64650,((int)uVar19 <= (int)uVar28) + 0x3aa16);
          uVar34 = FUN_140014c70();
          puStack_488 = puVar23;
          FUN_140014c50(uVar34,auStack_25c,0x208,&UNK_142082c7c);
          FUN_141389590(0x142edbb60,&uStack_2e8,1);
          lVar24 = lStack_3f8;
        }
      }
      if (((bStack_448 == 0xc) &&
          (cVar10 = (**(code **)(*(longlong *)puVar26 + 0x48))(puVar26), cVar10 != '\0')) &&
         (puVar26 == *(uint **)(_DAT_142e98bc8 + 0xe0))) {
        uVar19 = *(ushort *)(_DAT_142e98bc8 + 0x5bdc) + 1;
        uVar13 = (undefined2)uVar19;
        if (0xffff < uVar19) {
          uVar13 = 0xffff;
        }
        *(undefined2 *)(_DAT_142e98bc8 + 0x5bdc) = uVar13;
      }
      puVar26 = puVar32;
      if ((*(longlong **)(lVar24 + 0x90) != (longlong *)0x0) &&
         (cVar10 = (**(code **)(**(longlong **)(lVar24 + 0x90) + 0x48))(), cVar10 != '\0')) {
        puVar26 = *(uint **)(*(longlong *)(lVar24 + 0x90) + 0x10);
      }
      cVar10 = FUN_1417b9540(puVar26);
      if (cVar10 != '\0') {
        iVar14 = *(int *)(lVar24 + 0x100);
        iVar15 = *(int *)(lVar24 + 0xc4);
        if (iVar15 < iVar14) {
          uVar19 = 1;
          psStack_438 = (short *)0x1f500000001;
          uVar22 = 1;
          puVar26 = puVar32;
          do {
            iVar16 = FUN_1417abbf0(uVar22 & 0xffff);
            if (iVar16 != 0) {
              puVar23 = puVar32;
              if ((ushort)((short)uVar22 - 1U) < 500) {
                if (500 < (uVar22 & 0xffff)) {
                  FUN_140584f70();
                  pcVar7 = (code *)swi(3);
                  (*pcVar7)();
                  return;
                }
                puVar23 = *(uint **)(_DAT_142e98bc8 + 0x588ef0 + (uVar22 & 0xffff) * 8);
              }
              cVar10 = (**(code **)(*(longlong *)puVar23 + 0x48))(puVar23);
              if (cVar10 != '\0') {
                if (*(char *)((longlong)puVar23 + 0xe) == '6') {
                  puVar26 = (uint *)(ulonglong)
                                    ((int)puVar26 + (uint)*(ushort *)((longlong)puVar23 + 0x12));
                }
                if ((char)puVar23[5] == '6') {
                  puVar26 = (uint *)(ulonglong)((int)puVar26 + (uint)(ushort)puVar23[6]);
                }
                if (*(char *)((longlong)puVar23 + 0x1a) == '6') {
                  puVar26 = (uint *)(ulonglong)
                                    ((int)puVar26 + (uint)*(ushort *)((longlong)puVar23 + 0x1e));
                }
              }
            }
            uVar19 = uVar19 + 1;
            uVar22 = (ulonglong)uVar19;
          } while (uVar19 != 0x1f5);
          if (0 < (int)puVar26) {
            lVar24 = FUN_140685840();
            iVar16 = *(int *)(lVar24 + 0xbf8);
            lVar24 = FUN_140685840();
            uVar19 = *(int *)(lVar24 + 0xbfc) * iVar16;
            uStack_370 = 1;
            if (1 < (int)uVar19) {
              uStack_370 = (ulonglong)uVar19;
            }
            puVar23 = puVar32;
            if (1 < (int)uStack_370) {
              bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
              sVar4 = *(short *)(_DAT_142e98bc8 + 0x72d0);
              uVar12 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
              bVar11 = *(byte *)(lStack_3f8 + 8);
              bVar2 = *(byte *)((longlong)puStack_3f0 + 0xee);
              uVar19 = (uint)bStack_447;
              plVar5 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
              if ((plVar5 != (longlong *)0x0) &&
                 (cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 != '\0')) {
                uVar29 = (uint)*(ushort *)(plVar5 + 1);
              }
              uVar29 = (uint)(ushort)((bVar1 - 1) + sVar4 * 0xc) + (uint)uVar12 + (uint)bVar11 +
                       (uint)bVar2 + uVar19 + uVar29;
              uVar19 = (uVar29 & 0xf) + 1;
              uVar22 = (ulonglong)uVar19;
              if (uVar19 != 0) {
                do {
                  uVar29 = uVar29 * 0x693d4b5 + 0xd6faaf49;
                  uVar29 = uVar29 * 0x10000 | uVar29 >> 0x10;
                  uVar22 = uVar22 - 1;
                } while (uVar22 != 0);
              }
              uVar29 = uVar29 * 0x41c64e6d + 0x3039;
              puVar23 = (uint *)((longlong)(int)(uVar29 * 0x10000 & 0x7fffffff | uVar29 >> 0x10) %
                                 (longlong)(int)uStack_370 & 0xffffffff);
            }
            iVar16 = (int)puVar26 * iVar16 + (int)puVar23;
            iVar14 = iVar14 - iVar15;
            if (iVar14 <= iVar16) {
              iVar16 = iVar14;
            }
            bVar1 = *(byte *)(lStack_3f8 + 8);
            if ((byte)(bVar1 - 1) < 0x33) {
              if (0x33 < (ulonglong)bVar1) {
                FUN_140584f70();
                goto LAB_141789bae;
              }
              puVar32 = *(uint **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar1 * 8);
            }
            uStack_478 = CONCAT71(uStack_478._1_7_,1);
            puStack_480 = (uint *)CONCAT71(puStack_480._1_7_,1);
            puStack_488 = (uint *)((ulonglong)puStack_488 & 0xffffffffffffff00);
            FUN_1417b01f0(puVar32,iVar16,0,0);
            FUN_1417843e0(puVar32,iVar16);
          }
        }
      }
      FUN_1417854a0(bStack_448,puStack_3f0,0);
      uVar34 = FUN_1400b1bc0();
      FUN_14150fd70(uVar34,0x20,bStack_448);
      puVar26 = puStack_388;
      puVar23 = puStack_398;
      if ((puStack_388 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar26);
        FUN_140015180(0x1434c8668,puVar26);
        puVar23 = puStack_398;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
          puVar23 = puStack_398;
        }
      }
    }
    else {
      FUN_141787860(puVar26,puVar30,lVar24);
      FUN_1417854a0(bVar1,puVar26,0);
      uVar34 = FUN_1400b1bc0();
      FUN_14150fd70(uVar34,0x20,bVar1);
    }
    if ((puVar23 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar23);
      FUN_140015180(0x1434c8668,puVar23);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
LAB_141789b7e:
    FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_4a8);
    return;
  }
LAB_141789bae:
  FUN_140584f70();
LAB_141789bb4:
  FUN_140584f70();
LAB_141789bba:
  FUN_140584f70();
  pcVar7 = (code *)swi(3);
  (*pcVar7)();
  return;
}

