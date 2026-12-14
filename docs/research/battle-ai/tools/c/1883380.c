
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141883380(longlong *param_1)

{
  int iVar1;
  code *pcVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  uint *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  undefined8 uVar12;
  longlong lVar13;
  undefined4 *puVar14;
  uint *puVar15;
  undefined4 uVar16;
  uint *puVar17;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  uint uVar18;
  undefined4 uVar19;
  undefined8 auStackX_8 [2];
  undefined8 auStackX_18 [2];
  longlong lStack_25b8;
  longlong lStack_25b0;
  undefined8 uStack_25a0;
  undefined4 uStack_2598;
  undefined8 uStack_2594;
  undefined1 *puStack_2588;
  longlong lStack_2580;
  undefined1 *puStack_2528;
  undefined4 uStack_2520;
  undefined4 uStack_250c;
  undefined1 uStack_2508;
  undefined4 uStack_2504;
  undefined1 uStack_2500;
  undefined4 uStack_24a0;
  undefined1 *puStack_2488;
  undefined1 auStack_2478 [8784];
  undefined1 auStack_228 [496];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x14188339c;
  lVar6 = FUN_141229490();
  lVar6 = -lVar6;
  *(undefined8 *)(&stack0x00002650 + lVar6) = unaff_RBX;
  *(undefined8 *)(&stack0x00002658 + lVar6) = unaff_RSI;
  *(undefined8 *)(&stack0x00002660 + lVar6) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar6);
  iVar1 = (int)param_1[0x55];
  if (iVar1 == 0) {
    if (*(char *)(param_1[0x4f] + 0x208) != '\0') {
      *(undefined4 *)(param_1 + 0x55) = 2;
    }
    if (*(char *)(param_1[0x50] + 0x208) != '\0') {
      *(undefined4 *)(param_1 + 0x55) = 3;
    }
  }
  else if (iVar1 == 1) {
    *(undefined **)((longlong)auStackX_8 + lVar6) = &UNK_14258c038;
    plVar9 = (longlong *)0x0;
    *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_14188387a;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188389d;
      uVar12 = FUN_140011170(0x1434c8668);
      *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8) = uVar12;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418838b8;
      LeaveCriticalSection(0x142e9a720);
    }
    *(undefined **)((longlong)auStackX_18 + lVar6) = &UNK_14258c038;
    *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418838d9;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418838fc;
      uVar12 = FUN_140011170(0x1434c8668);
      *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = uVar12;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883917;
      LeaveCriticalSection(0x142e9a720);
    }
    pcVar2 = *(code **)(*param_1 + 0x240);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883924;
    (*pcVar2)(param_1);
    param_1[0x54] = 0;
    uVar12 = *(undefined8 *)(_DAT_142e98bc8 + 0xe0);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883946;
    FUN_1417b6b40(uVar12,(longlong)auStackX_8 + lVar6,1);
    plVar11 = (longlong *)(_DAT_142e98bc8 + 0x574290);
    uVar19 = 0x14000;
    if (plVar11 != (longlong *)(_DAT_142e98bc8 + 0x574f18)) {
      do {
        plVar3 = (longlong *)*plVar11;
        if (plVar3 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar3 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883985;
          cVar4 = (*pcVar2)(plVar3);
          if (cVar4 != '\0') {
            if (*(char *)((longlong)plVar3 + 0xe) == '\x1a') {
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418839ad;
                EnterCriticalSection(0x142e9a720);
              }
              puVar14 = *(undefined4 **)((longlong)auStackX_8 + lVar6 + 8);
              if (puVar14 == (undefined4 *)0x0) {
                uVar16 = 0x14000;
              }
              else {
                uVar16 = *puVar14;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418839cd;
              plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar16,1);
              if (plVar10 != (longlong *)0x0) {
                *plVar10 = (longlong)plVar3;
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418839eb;
                LeaveCriticalSection(0x142e9a720);
              }
              iVar1 = *(int *)(param_1[0x47] + 0x300);
              *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883a00;
              iVar5 = FUN_1416fb430(plVar3);
              if (iVar1 < iVar5) {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883a1a;
                  EnterCriticalSection(0x142e9a720);
                }
                puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar6 + 8);
                if (puVar14 == (undefined4 *)0x0) {
                  uVar16 = 0x14000;
                }
                else {
                  uVar16 = *puVar14;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883a3a;
                plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar16,1);
                if (plVar10 != (longlong *)0x0) {
                  *plVar10 = (longlong)plVar3;
                }
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883a58;
                  LeaveCriticalSection(0x142e9a720);
                }
              }
            }
            if ((*(char *)((longlong)plVar3 + 0xe) == '\x19') &&
               (*(short *)(_DAT_142e98bc8 + 0xf8) != 0)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883a8d;
                EnterCriticalSection(0x142e9a720);
              }
              puVar14 = *(undefined4 **)((longlong)auStackX_8 + lVar6 + 8);
              if (puVar14 == (undefined4 *)0x0) {
                uVar16 = 0x14000;
              }
              else {
                uVar16 = *puVar14;
              }
              *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883aad;
              plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar16,1);
              if (plVar10 != (longlong *)0x0) {
                *plVar10 = (longlong)plVar3;
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883acb;
                LeaveCriticalSection(0x142e9a720);
              }
              lVar13 = param_1[0x48];
              lVar7 = param_1[0x47];
              *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883aec;
              cVar4 = FUN_141707990(_DAT_142e98bc8 + 0x72c8,lVar7,lVar13);
              if (cVar4 != 'c') {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883b06;
                  EnterCriticalSection(0x142e9a720);
                }
                puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar6 + 8);
                if (puVar14 == (undefined4 *)0x0) {
                  uVar16 = 0x14000;
                }
                else {
                  uVar16 = *puVar14;
                }
                *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883b26;
                plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar16,1);
                if (plVar10 != (longlong *)0x0) {
                  *plVar10 = (longlong)plVar3;
                }
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883b44;
                  LeaveCriticalSection(0x142e9a720);
                }
              }
            }
          }
        }
        plVar11 = plVar11 + 1;
      } while (plVar11 != (longlong *)(_DAT_142e98bc8 + 0x574f18));
    }
    *(undefined **)(&stack0x00000028 + lVar6) = &UNK_14258c038;
    *(undefined8 *)(&stack0x00000030 + lVar6) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883b7e;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)(&stack0x00000030 + lVar6) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883ba1;
      uVar12 = FUN_140011170(0x1434c8668);
      *(undefined8 *)(&stack0x00000030 + lVar6) = uVar12;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883bbc;
      LeaveCriticalSection(0x142e9a720);
    }
    if ((longlong *)param_1[0x53] != (longlong *)0x0) {
      pcVar2 = *(code **)(*(longlong *)param_1[0x53] + 0x48);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883bcf;
      cVar4 = (*pcVar2)();
      if (cVar4 != '\0') {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883be9;
          EnterCriticalSection(0x142e9a720);
        }
        lVar13 = param_1[0x53];
        if (*(undefined4 **)(&stack0x00000030 + lVar6) == (undefined4 *)0x0) {
          uVar16 = 0x14000;
        }
        else {
          uVar16 = **(undefined4 **)(&stack0x00000030 + lVar6);
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c10;
        plVar11 = (longlong *)FUN_140011050(0x1434c8620,uVar16,1);
        if (plVar11 != (longlong *)0x0) {
          *plVar11 = lVar13;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883c2e;
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c33;
    uVar12 = FUN_1417f4470();
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c3b;
    lVar13 = FUN_140014490(uVar12);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c4a;
    FUN_141720240(&DAT_142c64650);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c5b;
    uVar12 = FUN_14171cec0(&DAT_142c64650,0x27114);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c66;
    FUN_141720190(lVar13,uVar12);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c6f;
    FUN_14001a2a0(&lStack_25b8);
    *(undefined **)(&stack0x00000040 + lVar6) = &UNK_14269b0b0;
    *(longlong **)(&stack0x00000048 + lVar6) = param_1;
    plVar11 = (longlong *)(&stack0x00000040 + lVar6);
    *(undefined1 **)(&stack0x00000038 + lVar6) = &stack0x00000040 + lVar6;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883c99;
    lStack_25b0 = FUN_140186360();
    lStack_25b8 = (longlong)auStackX_8 + lVar6;
    lStack_2580 = (longlong)auStackX_18 + lVar6;
    lStack_25b0 = lStack_25b0 + 0x124d38;
    uStack_25a0 = 0x142c780b0;
    uStack_2598 = 1;
    uStack_2594 = 1;
    puStack_2588 = &stack0x00000028 + lVar6;
    puStack_2528 = &stack0x00000028 + lVar6;
    uStack_2520 = 1;
    uStack_250c = 0xd;
    uStack_2508 = 0;
    uStack_2504 = 0xe;
    uStack_2500 = 0;
    if (lVar13 == 0) {
      puStack_2488 = (undefined1 *)0x0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883d12;
      FUN_141720190(auStack_2478,lVar13);
      puStack_2488 = auStack_2478;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883d3a;
    FUN_140010830(auStack_228,&stack0x00000040 + lVar6);
    if (plVar11 != (longlong *)0x0) {
      pcVar2 = *(code **)(*plVar11 + 0x20);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883d55;
      (*pcVar2)(plVar11,plVar11 != (longlong *)(&stack0x00000040 + lVar6));
    }
    uStack_24a0 = 0x527;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883d6e;
    FUN_140031e60(&lStack_25b8,1);
    puVar17 = *(uint **)(&stack0x00000030 + lVar6);
    if (puVar17 == (uint *)0x0) {
      uVar18 = 0x14000;
    }
    else {
      uVar18 = *puVar17;
    }
    if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar18 * 8) != 0) {
      if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar17 < _DAT_1434c8660)) {
          plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar17 * 8);
        }
      }
      plVar9 = (longlong *)*plVar9;
      if (plVar9 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar9 + 0x48);
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883dce;
        cVar4 = (*pcVar2)(plVar9);
        if (cVar4 != '\0') {
          pcVar2 = *(code **)(*plVar9 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883ddb;
          cVar4 = (*pcVar2)(plVar9);
          if (cVar4 != '\0') {
            param_1[0x53] = (longlong)plVar9;
          }
          *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883dee;
          FUN_141882cc0(param_1);
        }
      }
    }
    pcVar2 = *(code **)(*param_1 + 0x238);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883dfc;
    (*pcVar2)(param_1,1);
    *(undefined4 *)(param_1 + 0x55) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883e0c;
    FUN_1400179f0(&lStack_25b8);
    *(undefined **)(&stack0x00000028 + lVar6) = &UNK_14258c038;
    puVar14 = *(undefined4 **)(&stack0x00000030 + lVar6);
    if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883e3c;
        EnterCriticalSection(0x142e9a720);
        puVar14 = *(undefined4 **)(&stack0x00000030 + lVar6);
      }
      if (puVar14 == (undefined4 *)0x0) {
        uVar16 = 0x14000;
      }
      else {
        uVar16 = *puVar14;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883e59;
      FUN_140015010(0x1434c8620,uVar16);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883e6a;
      FUN_140015180(0x1434c8668,*(undefined8 *)(&stack0x00000030 + lVar6));
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883e80;
        LeaveCriticalSection(0x142e9a720);
      }
    }
    *(undefined8 *)(&stack0x00000030 + lVar6) = 0;
    *(undefined **)((longlong)auStackX_18 + lVar6) = &UNK_14258c038;
    puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar6 + 8);
    if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883eb4;
        EnterCriticalSection(0x142e9a720);
        puVar14 = *(undefined4 **)((longlong)auStackX_18 + lVar6 + 8);
      }
      if (puVar14 == (undefined4 *)0x0) {
        uVar16 = 0x14000;
      }
      else {
        uVar16 = *puVar14;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883ed1;
      FUN_140015010(0x1434c8620,uVar16);
      uVar12 = *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883ee2;
      FUN_140015180(0x1434c8668,uVar12);
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883ef8;
        LeaveCriticalSection(0x142e9a720);
      }
    }
    *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = 0;
    *(undefined **)((longlong)auStackX_8 + lVar6) = &UNK_14258c038;
    puVar14 = *(undefined4 **)((longlong)auStackX_8 + lVar6 + 8);
    if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883f2c;
        EnterCriticalSection(0x142e9a720);
        puVar14 = *(undefined4 **)((longlong)auStackX_8 + lVar6 + 8);
      }
      if (puVar14 != (undefined4 *)0x0) {
        uVar19 = *puVar14;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883f48;
      FUN_140015010(0x1434c8620,uVar19);
      uVar12 = *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883f59;
      FUN_140015180(0x1434c8668,uVar12);
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883f6f;
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  else if (iVar1 == 2) {
    pcVar2 = *(code **)(*param_1 + 0x240);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883632;
    (*pcVar2)(param_1);
    lVar13 = param_1[0x4f];
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188364a;
    lVar7 = FUN_141d15440(lVar13 + 0x140,4);
    if (lVar7 == 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_14188365b;
      lVar7 = func_0x000141d15980(lVar13 + 0x140);
    }
    param_1[0x54] = lVar7;
    lVar13 = param_1[0x47];
    *(undefined **)((longlong)auStackX_18 + lVar6) = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_14188368b;
      EnterCriticalSection(0x142e9a720);
    }
    puVar17 = (uint *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = 0;
      puVar8 = puVar17;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418836b4;
      puVar8 = (uint *)FUN_140011170(0x1434c8668);
      *(uint **)((longlong)auStackX_18 + lVar6 + 8) = puVar8;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418836d2;
      LeaveCriticalSection(0x142e9a720);
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418836e9;
      EnterCriticalSection(0x142e9a720);
    }
    if (puVar8 == (uint *)0x0) {
      uVar18 = 0x14000;
    }
    else {
      uVar18 = *puVar8;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188370b;
    plVar9 = (longlong *)FUN_140011050(0x1434c8620,uVar18,1);
    if (plVar9 != (longlong *)0x0) {
      *plVar9 = lVar13;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883729;
      LeaveCriticalSection(0x142e9a720);
    }
    *(undefined **)((longlong)auStackX_8 + lVar6) = &UNK_142578a30;
    *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188373d;
    FUN_140010d10((longlong)auStackX_8 + lVar6);
    *(undefined8 *)(&stack0x00000038 + lVar6) = 0;
    puVar15 = puVar17;
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar8 < _DAT_1434c8660)) {
        puVar15 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar8 * 8);
      }
    }
    *(uint **)(&stack0x00000028 + lVar6) = puVar15;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883789;
    FUN_140030340((longlong)auStackX_8 + lVar6,&stack0x00000028 + lVar6,&stack0x00000038 + lVar6);
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar8 < _DAT_1434c8660)) {
        puVar17 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar8 * 8);
      }
    }
    (&stack0xfffffffffffffff8)[lVar6] = 1;
    uVar12 = *(undefined8 *)puVar17;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418837cf;
    FUN_14016b6d0((longlong)auStackX_8 + lVar6,uVar12);
    *(undefined1 *)(param_1[0x4f] + 0x208) = 0;
    pcVar2 = *(code **)(*param_1 + 0x238);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418837eb;
    (*pcVar2)(param_1,1);
    *(undefined4 *)(param_1 + 0x55) = 0;
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883817;
        EnterCriticalSection(0x142e9a720);
      }
      uVar18 = *puVar8;
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883825;
      FUN_140015010(0x1434c8620,uVar18);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883834;
      FUN_140015180(0x1434c8668,puVar8);
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188384a;
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  else if (iVar1 == 3) {
    pcVar2 = *(code **)(*param_1 + 0x240);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883408;
    (*pcVar2)(param_1);
    lVar13 = param_1[0x50];
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883420;
    lVar7 = FUN_141d15440(lVar13 + 0x140,4);
    if (lVar7 == 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883431;
      lVar7 = func_0x000141d15980(lVar13 + 0x140);
    }
    param_1[0x54] = lVar7;
    lVar13 = param_1[0x48];
    *(undefined **)((longlong)auStackX_18 + lVar6) = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_141883461;
      EnterCriticalSection(0x142e9a720);
    }
    puVar17 = (uint *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)auStackX_18 + lVar6 + 8) = 0;
      puVar8 = puVar17;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188348a;
      puVar8 = (uint *)FUN_140011170(0x1434c8668);
      *(uint **)((longlong)auStackX_18 + lVar6 + 8) = puVar8;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418834a8;
      LeaveCriticalSection(0x142e9a720);
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418834bf;
      EnterCriticalSection(0x142e9a720);
    }
    if (puVar8 == (uint *)0x0) {
      uVar18 = 0x14000;
    }
    else {
      uVar18 = *puVar8;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418834e1;
    plVar9 = (longlong *)FUN_140011050(0x1434c8620,uVar18,1);
    if (plVar9 != (longlong *)0x0) {
      *plVar9 = lVar13;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418834ff;
      LeaveCriticalSection(0x142e9a720);
    }
    *(undefined **)((longlong)auStackX_8 + lVar6) = &UNK_142578a30;
    *(undefined8 *)((longlong)auStackX_8 + lVar6 + 8) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883513;
    FUN_140010d10((longlong)auStackX_8 + lVar6);
    *(undefined8 *)(&stack0x00000028 + lVar6) = 0;
    puVar15 = puVar17;
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar8 < _DAT_1434c8660)) {
        puVar15 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar8 * 8);
      }
    }
    *(uint **)(&stack0x00000038 + lVar6) = puVar15;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188355f;
    FUN_140030340((longlong)auStackX_8 + lVar6,&stack0x00000038 + lVar6,&stack0x00000028 + lVar6);
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar8 < _DAT_1434c8660)) {
        puVar17 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar8 * 8);
      }
    }
    (&stack0xfffffffffffffff8)[lVar6] = 1;
    uVar12 = *(undefined8 *)puVar17;
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418835a5;
    FUN_14016b6d0((longlong)auStackX_8 + lVar6,uVar12);
    *(undefined1 *)(param_1[0x50] + 0x208) = 0;
    pcVar2 = *(code **)(*param_1 + 0x238);
    *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418835c1;
    (*pcVar2)(param_1,1);
    *(undefined4 *)(param_1 + 0x55) = 0;
    if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar6) = &LAB_1418835ed;
        EnterCriticalSection(0x142e9a720);
      }
      uVar18 = *puVar8;
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x1418835fb;
      FUN_140015010(0x1434c8620,uVar18);
      *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x14188360a;
      FUN_140015180(0x1434c8668,puVar8);
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883620;
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar6) = 0x141883fb7;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar6));
  return;
}

