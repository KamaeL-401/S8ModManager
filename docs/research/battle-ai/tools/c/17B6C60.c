
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b6c60(longlong *param_1,longlong param_2,char param_3,char param_4,char param_5,
                  char param_6)

{
  uint *puVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong *plVar4;
  uint *puVar5;
  char cVar6;
  uint uVar7;
  longlong *plVar8;
  ulonglong uVar9;
  uint uVar10;
  longlong *plVar11;
  longlong *plVar12;
  undefined8 uVar13;
  longlong *plVar14;
  uint *puVar15;
  longlong lVar16;
  longlong *plVar17;
  longlong lVar18;
  longlong *plStackX_10;
  undefined8 uStack_88;
  longlong *plStack_80;
  undefined8 uStack_78;
  undefined *puStack_70;
  uint *puStack_68;
  undefined *puStack_60;
  uint *puStack_58;
  longlong *plStack_50;
  longlong *plStack_48;
  
  uStack_78 = 0xfffffffffffffffe;
  puVar1 = *(uint **)(param_2 + 8);
  if (puVar1 == (uint *)0x0) {
    uVar9 = 0x14000;
  }
  else {
    uVar9 = (ulonglong)*puVar1;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar9 * 8) == 0) {
    return;
  }
  if (param_6 == '\0') {
    plVar14 = (longlong *)0x0;
    puStack_60 = &UNK_14258c038;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_58 = (uint *)0x0;
    }
    else {
      puStack_58 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar1 = puStack_58;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    puStack_70 = &UNK_14258c038;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_68 = (uint *)0x0;
    }
    else {
      puStack_68 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar5 = puStack_68;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    plStackX_10 = plVar14;
    plVar17 = plVar14;
    puVar15 = puStack_68;
    if ((*(uint **)(param_2 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar10 = **(uint **)(param_2 + 8);
      if ((_DAT_1434c8630 != 0) && (uVar10 < _DAT_1434c8660)) {
        plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar10 * 8);
      }
    }
    do {
      puStack_68 = puVar15;
      if (plVar17 == (longlong *)0x0) {
        uVar10 = 0x14000;
        if (puVar1 == (uint *)0x0) {
          uVar7 = 0x14000;
        }
        else {
          uVar7 = *puVar1;
        }
        if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar7 * 8) != 0) {
          if (param_3 != '\0') {
            if (((param_1 == (longlong *)0x0) ||
                (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 == '\0')) ||
               (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
              puVar15 = puStack_68;
              if (puStack_68 == (uint *)0x0) {
                uVar7 = 0x14000;
              }
              else {
                uVar7 = *puStack_68;
              }
              if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar7 * 8) != 0) {
                lVar16 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
                if (puStack_68 == (uint *)0x0) {
                  uVar7 = 0x14000;
                }
                else {
                  uVar7 = *puStack_68;
                }
                if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar7 * 8) == 1) {
                  plVar17 = plVar14;
                  if ((puStack_68 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                    if ((_DAT_1434c8630 != 0) && (*puStack_68 < _DAT_1434c8660)) {
                      plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_68 * 8);
                    }
                  }
                  lVar18 = *plVar17;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = *(undefined2 *)(lVar16 + 8);
                  _DAT_142c671d4 = *(undefined2 *)(lVar18 + 8);
                  uVar13 = FUN_14171cec0(&DAT_142c64650,0xeab7);
                  FUN_14000fd60(uVar13,0,0);
                }
                else {
                  plVar17 = plVar14;
                  if ((puStack_68 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                    if ((_DAT_1434c8630 != 0) && (*puStack_68 < _DAT_1434c8660)) {
                      plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_68 * 8);
                    }
                  }
                  lVar18 = *plVar17;
                  FUN_141720240(&DAT_142c64650);
                  _DAT_142c67198 = *(undefined2 *)(lVar16 + 8);
                  _DAT_142c671d4 = *(undefined2 *)(lVar18 + 8);
                  if (puVar15 != (uint *)0x0) {
                    uVar10 = *puVar15;
                  }
                  _DAT_142c65d70 =
                       (undefined4)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
                  uVar13 = FUN_14171cec0(&DAT_142c64650,0xeab8);
                  FUN_14000fd60(uVar13,0,0);
                }
              }
            }
            else {
              FUN_141720240(&DAT_142c64650);
              _DAT_142c67198 = (undefined2)param_1[1];
              _DAT_142c671d4 = (undefined2)plStackX_10[1];
              if (param_4 == '\0') {
                if (puVar1 == (uint *)0x0) {
                  uVar9 = 0x14000;
                }
                else {
                  uVar9 = (ulonglong)*puVar1;
                }
                if (*(longlong *)(_DAT_1434c8648 + uVar9 * 8) == 1) {
                  uVar13 = 0xeab3;
                }
                else {
                  if (puVar1 != (uint *)0x0) {
                    uVar10 = *puVar1;
                  }
                  _DAT_142c65d70 =
                       (undefined4)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
                  uVar13 = 0xeab4;
                }
              }
              else {
                if (puVar1 == (uint *)0x0) {
                  uVar9 = 0x14000;
                }
                else {
                  uVar9 = (ulonglong)*puVar1;
                }
                if (*(longlong *)(_DAT_1434c8648 + uVar9 * 8) == 1) {
                  uVar13 = 0xeab5;
                }
                else {
                  if (puVar1 != (uint *)0x0) {
                    uVar10 = *puVar1;
                  }
                  _DAT_142c65d70 =
                       (undefined4)*(undefined8 *)(_DAT_1434c8648 + (ulonglong)uVar10 * 8);
                  uVar13 = 0xeab6;
                }
              }
              uVar13 = FUN_14171cec0(&DAT_142c64650,uVar13);
              FUN_14000fd60(uVar13,0,0);
              puVar15 = puStack_68;
            }
          }
          if ((((param_5 == '\0') && (param_1 != (longlong *)0x0)) &&
              (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 != '\0')) &&
             (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
            if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if ((_DAT_1434c8630 != 0) && (plVar14 = (longlong *)0x0, *puVar1 < _DAT_1434c8660)) {
                plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
              }
            }
            for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
              FUN_141760c40(CONCAT71((uint7)(byte)((ushort)*(undefined2 *)(*plVar14 + 8) >> 8),4),0,
                            0,0,*(undefined2 *)(*plVar14 + 8),0);
            }
          }
        }
        if ((puVar15 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar15);
          FUN_140015180(0x1434c8668,puVar15);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        if (puVar1 == (uint *)0x0) {
          return;
        }
        if (_DAT_1434c8628 == 0) {
          return;
        }
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar1);
        FUN_140015180(0x1434c8668,puVar1);
        if (_DAT_142e9a6ec == 0) {
          return;
        }
        LeaveCriticalSection(0x142e9a720);
        return;
      }
      plVar2 = (longlong *)*plVar17;
      if (((plVar2 != (longlong *)0x0) &&
          (cVar6 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar6 != '\0')) &&
         ((plVar3 = (longlong *)plVar2[6], param_1 == (longlong *)0x0 ||
          ((cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 == '\0' || (param_1 != plVar3))))
         )) {
        if ((plStackX_10 == (longlong *)0x0) ||
           ((cVar6 = (**(code **)(*plStackX_10 + 0x48))(plStackX_10), cVar6 == '\0' ||
            (*(byte *)((longlong)plStackX_10 + 0x26) < *(byte *)((longlong)plVar2 + 0x26))))) {
          plStackX_10 = plVar2;
        }
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar1 == (uint *)0x0) {
          uVar10 = 0x14000;
        }
        else {
          uVar10 = *puVar1;
        }
        plVar8 = (longlong *)FUN_140011050(0x1434c8620,uVar10,1);
        if (plVar8 != (longlong *)0x0) {
          *plVar8 = (longlong)plVar2;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        if (((plVar3 != (longlong *)0x0) &&
            (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0')) &&
           (plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar5 == (uint *)0x0) {
            uVar10 = 0x14000;
          }
          else {
            uVar10 = *puVar5;
          }
          plVar8 = (longlong *)FUN_140011050(0x1434c8620,uVar10,1);
          if (plVar8 != (longlong *)0x0) {
            *plVar8 = (longlong)plVar2;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        FUN_1417114e0(plVar2,param_1);
        if (((param_1 != (longlong *)0x0) &&
            (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 != '\0')) &&
           (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          *(undefined1 *)((longlong)plVar2 + 0x39) = 1;
        }
        if (((plVar3 == (longlong *)0x0) ||
            (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 == '\0')) &&
           ((param_1 != (longlong *)0x0 &&
            (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 != '\0')))) {
          uStack_88 = 0;
          plStack_80 = plVar14;
          if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            uVar10 = **(uint **)(_DAT_142e98bc8 + 0x10);
            if ((_DAT_1434c8630 != 0) && (uVar10 < _DAT_1434c8660)) {
              plStack_80 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar10 * 8);
            }
          }
          func_0x00014002fda0(&plStack_50,&plStack_80,&uStack_88);
          plVar8 = plStack_48;
          for (plVar3 = plStack_50; plVar3 != plVar8; plVar3 = (longlong *)plVar3[1]) {
            plVar4 = (longlong *)*plVar3;
            if ((plVar4 != (longlong *)0x0) &&
               (cVar6 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar6 != '\0')) {
              plVar12 = plVar4 + 0x49;
              plVar11 = plVar14;
              do {
                uVar10 = (uint)plVar11;
                if ((longlong *)*plVar12 == plVar2) {
                  if (((uVar10 < 3) && ((char)plVar4[(longlong)plVar11 * 3 + 0x4a] == '\0')) &&
                     (uVar10 < 3)) {
                    *(undefined1 *)(plVar4 + (longlong)plVar11 * 3 + 0x4a) = 1;
                  }
                  break;
                }
                plVar11 = (longlong *)(ulonglong)(uVar10 + 1);
                plVar12 = plVar12 + 3;
              } while (uVar10 + 1 < 3);
            }
          }
        }
      }
      plVar17 = (longlong *)plVar17[1];
      puVar15 = puStack_68;
      puVar5 = puStack_68;
    } while( true );
  }
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar1 < _DAT_1434c8660)) {
      plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
      goto joined_r0x0001417b6cec;
    }
  }
  plVar14 = (longlong *)0x0;
joined_r0x0001417b6cec:
  for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
    plVar17 = (longlong *)*plVar14;
    if ((plVar17 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar6 != '\0')) {
      FUN_1417114e0(plVar17,param_1);
    }
  }
  return;
}

