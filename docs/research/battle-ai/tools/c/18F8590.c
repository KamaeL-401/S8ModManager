
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte FUN_1418f8590(longlong *param_1,undefined8 *param_2,undefined8 param_3,longlong param_4,
                  longlong param_5,longlong *param_6,longlong param_7,undefined8 *param_8)

{
  longlong *plVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  undefined4 *puVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined8 uVar10;
  uint uVar11;
  uint *puVar12;
  longlong *plVar13;
  longlong *plVar14;
  longlong *plVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  longlong *plVar18;
  byte bStackX_8;
  undefined *puStack_108;
  uint *puStack_100;
  undefined *puStack_f8;
  undefined4 *puStack_f0;
  undefined *puStack_e8;
  undefined4 *puStack_e0;
  undefined1 auStack_d8 [8];
  longlong *plStack_d0;
  undefined **ppuStack_c8;
  undefined **ppuStack_c0;
  undefined8 uStack_b8;
  undefined8 *puStack_b0;
  undefined **ppuStack_a8;
  undefined8 uStack_a0;
  undefined1 uStack_98;
  undefined8 uStack_90;
  longlong lStack_88;
  longlong lStack_80;
  undefined8 uStack_78;
  undefined1 uStack_70;
  undefined *puStack_68;
  undefined4 *puStack_60;
  undefined8 uStack_58;
  undefined4 uStack_50;
  undefined1 uStack_4c;
  undefined8 uStack_48;
  
  uStack_48 = 0xfffffffffffffffe;
  plStack_d0 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  bStackX_8 = 0;
  uVar17 = 0x14000;
  plVar18 = (longlong *)0x0;
  if (((param_1 == (longlong *)0x0) ||
      (cVar3 = (**(code **)(*param_1 + 0x48))(param_1), cVar3 == '\0')) ||
     (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    uVar10 = FUN_14170fb20(param_4,&ppuStack_c8,0);
    iVar4 = FUN_140123a00(uVar10);
    if (iVar4 < 1) {
      *param_2 = &UNK_14258bfe8;
      puVar7 = (undefined4 *)param_2[1];
      uVar17 = 0x14000;
      if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
          puVar7 = (undefined4 *)param_2[1];
        }
        if (puVar7 == (undefined4 *)0x0) {
          uVar16 = 0x14000;
        }
        else {
          uVar16 = *puVar7;
        }
        FUN_140015010(0x1434c8620,uVar16);
        FUN_140015180(0x1434c8668,param_2[1]);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      param_2[1] = 0;
      *param_8 = &UNK_1425af5d8;
      puVar7 = (undefined4 *)param_8[1];
      if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
          puVar7 = (undefined4 *)param_8[1];
        }
        if (puVar7 != (undefined4 *)0x0) {
          uVar17 = *puVar7;
        }
        FUN_140015010(0x1434c8620,uVar17);
        FUN_140015180(0x1434c8668,param_8[1]);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      param_8[1] = 0;
      return 1;
    }
    iVar4 = *(int *)(param_4 + 0xc4);
    lVar8 = FUN_140685840();
    if (iVar4 < *(int *)(lVar8 + 0x468)) {
      cVar3 = func_0x00014001ad90(param_2);
      if (cVar3 != '\0') {
        *param_2 = &UNK_14258bfe8;
        puVar7 = (undefined4 *)param_2[1];
        uVar17 = 0x14000;
        if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
            puVar7 = (undefined4 *)param_2[1];
          }
          if (puVar7 == (undefined4 *)0x0) {
            uVar16 = 0x14000;
          }
          else {
            uVar16 = *puVar7;
          }
          FUN_140015010(0x1434c8620,uVar16);
          FUN_140015180(0x1434c8668,param_2[1]);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        param_2[1] = 0;
        *param_8 = &UNK_1425af5d8;
        puVar7 = (undefined4 *)param_8[1];
        if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
            puVar7 = (undefined4 *)param_8[1];
          }
          if (puVar7 != (undefined4 *)0x0) {
            uVar17 = *puVar7;
          }
          FUN_140015010(0x1434c8620,uVar17);
          FUN_140015180(0x1434c8668,param_8[1]);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        param_8[1] = 0;
        return 1;
      }
      plVar9 = (longlong *)func_0x0001400b1d30(param_2);
      *param_6 = *plVar9;
      FUN_1417121d0(param_4);
      FUN_141464c10();
      plVar9 = plVar18;
      if (((uint *)param_2[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar11 = *(uint *)param_2[1];
        if ((_DAT_1434c8630 != 0) && (uVar11 < _DAT_1434c8660)) {
          plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar11 * 8);
        }
      }
      for (; plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
        plVar1 = (longlong *)*plVar9;
        if ((plVar1 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
          plVar14 = plVar18;
          if (((longlong *)plVar1[0x12] != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*(longlong *)plVar1[0x12] + 0x48))(), cVar3 != '\0')) {
            plVar14 = *(longlong **)(plVar1[0x12] + 0x10);
          }
          plVar13 = plVar18;
          if ((*(longlong **)(param_4 + 0x90) != (longlong *)0x0) &&
             (cVar3 = (**(code **)(**(longlong **)(param_4 + 0x90) + 0x48))(), cVar3 != '\0')) {
            plVar13 = *(longlong **)(*(longlong *)(param_4 + 0x90) + 0x10);
          }
          if (plVar14 == plVar13) {
            lVar8 = *param_6;
            plVar14 = *(longlong **)(lVar8 + 0x90);
            plVar13 = plVar18;
            if ((plVar14 != (longlong *)0x0) &&
               (cVar3 = (**(code **)(*plVar14 + 0x48))(), cVar3 != '\0')) {
              plVar13 = *(longlong **)(*(longlong *)(lVar8 + 0x90) + 0x10);
            }
            plVar14 = plVar18;
            if ((*(longlong **)(param_4 + 0x90) != (longlong *)0x0) &&
               (cVar3 = (**(code **)(**(longlong **)(param_4 + 0x90) + 0x48))(), cVar3 != '\0')) {
              plVar14 = *(longlong **)(*(longlong *)(param_4 + 0x90) + 0x10);
            }
            if (plVar13 != plVar14) {
              *param_6 = (longlong)plVar1;
              goto LAB_1418f91cf;
            }
          }
          plVar14 = plVar18;
          if (((longlong *)plVar1[0x12] != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*(longlong *)plVar1[0x12] + 0x48))(), cVar3 != '\0')) {
            plVar14 = *(longlong **)(plVar1[0x12] + 0x10);
          }
          lVar8 = *param_6;
          plVar13 = *(longlong **)(lVar8 + 0x90);
          plVar15 = plVar18;
          if ((plVar13 != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*plVar13 + 0x48))(), cVar3 != '\0')) {
            plVar15 = *(longlong **)(*(longlong *)(lVar8 + 0x90) + 0x10);
          }
          if (plVar14 == plVar15) {
            iVar4 = FUN_141444440(plVar15,plVar1,auStack_d8);
            iVar5 = FUN_141444440();
            bVar2 = iVar5 - 1U < 2;
            if (iVar4 - 1U < 2) {
              if (bVar2) {
LAB_1418f8f62:
                puStack_108 = &UNK_142578a30;
                if (_DAT_142e9a6ec != 0) {
                  EnterCriticalSection(0x142e9a720);
                }
                if (_DAT_1434c86a0 == _DAT_1434c8698) {
                  puStack_100 = (undefined4 *)0x0;
                }
                else {
                  puStack_100 = (uint *)FUN_140011170(0x1434c8668);
                }
                puVar12 = puStack_100;
                if (_DAT_142e9a6ec != 0) {
                  LeaveCriticalSection(0x142e9a720);
                }
                iVar4 = FUN_14170da70(plVar1,&puStack_108);
                iVar5 = FUN_14170da70(*param_6,&puStack_108);
                if (iVar4 < iVar5) {
                  *param_6 = (longlong)plVar1;
                  puStack_108 = &UNK_142578a30;
                  if ((puVar12 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                    if (_DAT_142e9a6ec != 0) {
                      EnterCriticalSection(0x142e9a720);
                    }
                    FUN_140015010(0x1434c8620,*puVar12);
                    FUN_140015180(0x1434c8668,puVar12);
                    if (_DAT_142e9a6ec != 0) {
                      LeaveCriticalSection(0x142e9a720);
                    }
                  }
                  puStack_100 = (uint *)0x0;
                }
                else if (iVar4 == iVar5) {
                  iVar4 = *(int *)(*param_6 + 0xc4);
                  if (*(int *)((longlong)plVar1 + 0xc4) < iVar4) {
                    *param_6 = (longlong)plVar1;
                    puStack_108 = &UNK_142578a30;
                    if ((puVar12 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                      if (_DAT_142e9a6ec != 0) {
                        EnterCriticalSection(0x142e9a720);
                      }
                      FUN_140015010(0x1434c8620,*puVar12);
                      FUN_140015180(0x1434c8668,puVar12);
                      if (_DAT_142e9a6ec != 0) {
                        LeaveCriticalSection(0x142e9a720);
                      }
                    }
                    puStack_100 = (uint *)0x0;
                  }
                  else {
                    if ((*(int *)((longlong)plVar1 + 0xc4) != iVar4) ||
                       (*(byte *)(*param_6 + 8) <= *(byte *)(plVar1 + 1))) goto LAB_1418f9162;
                    *param_6 = (longlong)plVar1;
                    puStack_108 = &UNK_142578a30;
                    if ((puVar12 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                      if (_DAT_142e9a6ec != 0) {
                        EnterCriticalSection(0x142e9a720);
                      }
                      FUN_140015010(0x1434c8620,*puVar12);
                      FUN_140015180(0x1434c8668,puVar12);
                      if (_DAT_142e9a6ec != 0) {
                        LeaveCriticalSection(0x142e9a720);
                      }
                    }
                    puStack_100 = (uint *)0x0;
                  }
                }
                else {
LAB_1418f9162:
                  puStack_108 = &UNK_142578a30;
                  if ((puVar12 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                    if (_DAT_142e9a6ec != 0) {
                      EnterCriticalSection(0x142e9a720);
                    }
                    FUN_140015010(0x1434c8620,*puVar12);
                    FUN_140015180(0x1434c8668,puVar12);
                    if (_DAT_142e9a6ec != 0) {
                      LeaveCriticalSection(0x142e9a720);
                    }
                  }
                  puStack_100 = (uint *)0x0;
                }
              }
              else {
                *param_6 = (longlong)plVar1;
              }
            }
            else if (!bVar2) goto LAB_1418f8f62;
          }
        }
LAB_1418f91cf:
      }
      if ((*(longlong **)(param_4 + 0x90) == (longlong *)0x0) ||
         (cVar3 = (**(code **)(**(longlong **)(param_4 + 0x90) + 0x48))(), cVar3 == '\0')) {
        FUN_1414657f0();
        bVar2 = false;
      }
      else {
        FUN_1414657f0();
        bVar2 = false;
      }
    }
    else {
      bVar2 = true;
      bStackX_8 = 1;
    }
  }
  else {
    puVar12 = (uint *)param_2[1];
    if (puVar12 == (uint *)0x0) {
      uVar6 = 0x14000;
    }
    else {
      uVar6 = (ulonglong)*puVar12;
    }
    if (*(ulonglong *)(_DAT_1434c8648 + uVar6 * 8) < 2) {
      if (puVar12 == (uint *)0x0) {
        uVar6 = 0x14000;
      }
      else {
        uVar6 = (ulonglong)*puVar12;
      }
      if (*(longlong *)(_DAT_1434c8648 + uVar6 * 8) != 1) {
        *param_2 = &UNK_14258bfe8;
        if ((puVar12 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
            puVar12 = (uint *)param_2[1];
          }
          if (puVar12 == (uint *)0x0) {
            uVar11 = 0x14000;
          }
          else {
            uVar11 = *puVar12;
          }
          FUN_140015010(0x1434c8620,uVar11);
          FUN_140015180(0x1434c8668,param_2[1]);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        param_2[1] = 0;
        *param_8 = &UNK_1425af5d8;
        puVar7 = (undefined4 *)param_8[1];
        if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
            puVar7 = (undefined4 *)param_8[1];
          }
          if (puVar7 != (undefined4 *)0x0) {
            uVar17 = *puVar7;
          }
          FUN_140015010(0x1434c8620,uVar17);
          FUN_140015180(0x1434c8668,param_8[1]);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        param_8[1] = 0;
        return 1;
      }
      if (puVar12 == (uint *)0x0) {
        uVar6 = 0x14000;
      }
      else {
        uVar6 = (ulonglong)*puVar12;
      }
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= (uint)uVar6)) {
        *param_6 = lRam0000000000000000;
        bVar2 = false;
      }
      else {
        *param_6 = **(longlong **)(_DAT_1434c8630 + uVar6 * 8);
        bVar2 = false;
      }
    }
    else {
      puStack_108 = &UNK_14258bfe8;
      puStack_100 = (uint *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_100 = (uint *)0x0;
      }
      else {
        puStack_100 = (uint *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      puStack_e8 = &UNK_14258bfa8;
      puStack_e0 = (undefined4 *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_e0 = (undefined4 *)0x0;
      }
      else {
        puStack_e0 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      puStack_f8 = &UNK_14258bfa8;
      puStack_f0 = (undefined4 *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_f0 = (undefined4 *)0x0;
      }
      else {
        puStack_f0 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      ppuStack_c8 = &puStack_108;
      ppuStack_c0 = &puStack_e8;
      uStack_b8 = 0;
      ppuStack_a8 = &puStack_f8;
      uStack_a0 = 0;
      uStack_98 = 4;
      lStack_88 = param_5;
      uStack_78 = 0;
      uStack_70 = 1;
      puStack_68 = &UNK_14258bfa8;
      puStack_60 = (undefined4 *)0x0;
      puStack_b0 = param_2;
      uStack_90 = param_3;
      lStack_80 = param_4;
      FUN_140010d10(&puStack_68);
      uStack_58 = 0;
      uStack_50 = 0;
      uStack_4c = 0;
      FUN_141438860(&ppuStack_c8);
      puVar7 = puStack_60;
      if (puStack_100 == (uint *)0x0) {
        uVar11 = 0x14000;
      }
      else {
        uVar11 = *puStack_100;
      }
      if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar11 * 8) != 0) {
        if (puStack_100 == (uint *)0x0) {
          uVar11 = 0x14000;
        }
        else {
          uVar11 = *puStack_100;
        }
        plVar9 = plVar18;
        if ((_DAT_1434c8630 != 0) && (uVar11 < _DAT_1434c8660)) {
          plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar11 * 8);
        }
        *param_6 = *plVar9;
      }
      if ((puStack_60 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar7);
        FUN_140015180(0x1434c8668,puVar7);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_f8 = &UNK_14258bfa8;
      if ((puStack_f0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_f0 == (undefined4 *)0x0) {
          uVar17 = 0x14000;
        }
        else {
          uVar17 = *puStack_f0;
        }
        FUN_140015010(0x1434c8620,uVar17);
        FUN_140015180(0x1434c8668,puStack_f0);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_f0 = (undefined4 *)0x0;
      puStack_e8 = &UNK_14258bfa8;
      if ((puStack_e0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_e0 == (undefined4 *)0x0) {
          uVar17 = 0x14000;
        }
        else {
          uVar17 = *puStack_e0;
        }
        FUN_140015010(0x1434c8620,uVar17);
        FUN_140015180(0x1434c8668,puStack_e0);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puStack_e0 = (undefined4 *)0x0;
      puStack_108 = &UNK_14258bfe8;
      if ((puStack_100 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_100 == (uint *)0x0) {
          uVar11 = 0x14000;
        }
        else {
          uVar11 = *puStack_100;
        }
        FUN_140015010(0x1434c8620,uVar11);
        FUN_140015180(0x1434c8668,puStack_100);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      bVar2 = false;
    }
  }
  if (((plStack_d0 != (longlong *)0x0) &&
      (cVar3 = (**(code **)(*plStack_d0 + 0x48))(), cVar3 != '\0')) && (!bVar2)) {
    bVar2 = false;
    if (((uint *)param_8[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar11 = *(uint *)param_8[1];
      if ((_DAT_1434c8630 != 0) && (uVar11 < _DAT_1434c8660)) {
        plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar11 * 8);
      }
    }
    for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
      cVar3 = FUN_141899380(*plVar18);
      if (cVar3 != '\0') {
        bVar2 = true;
        break;
      }
    }
    if ((plStack_d0[3] == param_5) || (bVar2)) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(param_7 + 8);
      DAT_142c671c0 = *(undefined1 *)(*param_6 + 8);
      uVar10 = FUN_14171cec0(&DAT_142c64650,0xeaf9);
      FUN_14000fd60(uVar10,0,0);
    }
  }
  *param_2 = &UNK_14258bfe8;
  puVar7 = (undefined4 *)param_2[1];
  if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar7 = (undefined4 *)param_2[1];
    }
    if (puVar7 == (undefined4 *)0x0) {
      uVar17 = 0x14000;
    }
    else {
      uVar17 = *puVar7;
    }
    FUN_140015010(0x1434c8620,uVar17);
    FUN_140015180(0x1434c8668,param_2[1]);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar17 = 0x14000;
  param_2[1] = 0;
  *param_8 = &UNK_1425af5d8;
  puVar7 = (undefined4 *)param_8[1];
  if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar7 = (undefined4 *)param_8[1];
    }
    if (puVar7 != (undefined4 *)0x0) {
      uVar17 = *puVar7;
    }
    FUN_140015010(0x1434c8620,uVar17);
    FUN_140015180(0x1434c8668,param_8[1]);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  param_8[1] = 0;
  return bStackX_8 ^ 1;
}

