
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141b8b120(byte param_1,byte param_2,int param_3)

{
  longlong *plVar1;
  longlong lVar2;
  uint *puVar3;
  char cVar4;
  short sVar5;
  ushort uVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  longlong *plVar10;
  uint uVar11;
  undefined2 uVar12;
  longlong *plVar13;
  ushort uVar14;
  uint uVar15;
  longlong *plVar16;
  longlong *plVar17;
  undefined4 uVar18;
  longlong lVar19;
  undefined4 uStack_90;
  int iStack_8c;
  undefined4 uStack_88;
  undefined *puStack_80;
  uint *puStack_78;
  undefined *puStack_70;
  uint *puStack_68;
  undefined *puStack_60;
  uint *puStack_58;
  undefined *puStack_50;
  uint *puStack_48;
  
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) == (longlong *)0x0) ||
     (cVar4 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar4 == '\0')) {
    plVar17 = (longlong *)0x0;
  }
  else {
    FUN_141b420e0(&uStack_90,param_1);
    puStack_70 = &UNK_1426ce3c8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    plVar16 = (longlong *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_68 = (uint *)0x0;
    }
    else {
      puStack_68 = (uint *)FUN_140011170(0x1434c8668);
    }
    uVar15 = 0;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_141b42250(&puStack_70);
    puStack_80 = &UNK_1426ce3c8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_78 = (uint *)0x0;
    }
    else {
      puStack_78 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    puStack_60 = &UNK_1426ce3c8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_58 = (uint *)0x0;
    }
    else {
      puStack_58 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar3 = puStack_58;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    lVar2 = _DAT_142e9c960;
    *(ushort *)(_DAT_142e9c960 + 0x472) = (ushort)param_1 * 100 + (ushort)param_2;
    sVar5 = func_0x0001417b0a40();
    plVar17 = plVar16;
    if ((sVar5 != 0) || (1 < (byte)(param_1 - 1))) {
      plVar13 = plVar16;
      if ((puStack_68 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puStack_68 < _DAT_1434c8660)) {
          plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_68 * 8);
        }
      }
      uVar14 = 0;
      uVar8 = 0x14000;
      uVar18 = uStack_88;
      for (; uStack_88 = uVar18, plVar13 != (longlong *)0x0; plVar13 = (longlong *)plVar13[1]) {
        plVar1 = (longlong *)*plVar13;
        if (((plVar1 != (longlong *)0x0) &&
            (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
           (*(byte *)((longlong)plVar1 + 0xd) == param_1)) {
          cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
          uVar12 = 0;
          if (cVar4 != '\0') {
            uVar12 = (undefined2)plVar1[1];
          }
          lVar9 = func_0x000141b878b0(lVar2 + 0x60,uVar12);
          *(undefined8 *)(lVar2 + 0x480) = *(undefined8 *)(lVar2 + 0x478);
          *(longlong *)(lVar2 + 0x3a8) = lVar9;
          cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
          uVar6 = uVar14;
          if (cVar4 != '\0') {
            uVar6 = *(ushort *)(plVar1 + 1);
          }
          *(ushort *)(lVar2 + 0x3b0) = uVar6;
          uVar11 = uVar15;
          if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
            uVar11 = **(uint **)(_DAT_142e9c960 + 0x3a8);
          }
          lVar19 = _DAT_142e9c960 + 0x220 + (ulonglong)uVar11 * 0x58;
          if (lVar19 != 0) {
            FUN_140010c50(lVar19 + 0x10);
            *(undefined4 *)(lVar19 + 8) = 0xffffffff;
          }
          *(undefined1 *)(lVar2 + 0x471) = 0;
          if ((lVar9 != 0) && (iVar7 = FUN_141b48260(lVar9), iVar7 == 0)) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (puStack_78 == (uint *)0x0) {
              uVar11 = 0x14000;
            }
            else {
              uVar11 = *puStack_78;
            }
            plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar11,1);
            if (plVar10 != (longlong *)0x0) {
              *plVar10 = (longlong)plVar1;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            if ((*(char *)(lVar2 + 0x471) != '\0') && (cVar4 = FUN_141b41930(plVar1), cVar4 != '\0')
               ) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar3 == (uint *)0x0) {
                uVar11 = 0x14000;
              }
              else {
                uVar11 = *puVar3;
              }
              plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar11,1);
              if (plVar10 != (longlong *)0x0) {
                *plVar10 = (longlong)plVar1;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
          *(undefined1 *)(lVar2 + 0x471) = 0;
          if (lVar19 != 0) {
            FUN_140010c50(lVar19 + 0x10);
            *(undefined4 *)(lVar19 + 8) = 0xffffffff;
          }
          *(undefined8 *)(lVar2 + 0x3a8) = 0;
          *(undefined2 *)(lVar2 + 0x3b0) = 0;
          *(undefined8 *)(lVar2 + 0x480) = *(undefined8 *)(lVar2 + 0x478);
        }
        uVar18 = uStack_88;
      }
      if (puVar3 != (uint *)0x0) {
        uVar8 = *puVar3;
      }
      if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8) == 0) {
        if ((param_3 == 0) || (param_1 != 2)) {
          if ((byte)(param_2 + 0xb2) < 2) {
            if (_DAT_142ea65b8 != 0) {
              uVar14 = *(ushort *)(_DAT_142ea65b8 + 0x110);
            }
            uVar15 = (uint)uVar14;
          }
          iVar7 = FUN_1417f35d0(uVar18,uStack_90,1,param_2,uVar15,0,0);
          if (iVar7 <= iStack_8c + -1) {
            puStack_50 = &UNK_1426ce3c8;
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_48 = (uint *)0x0;
            }
            else {
              puStack_48 = (uint *)FUN_140011170(0x1434c8668);
            }
            puVar3 = puStack_48;
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            plVar13 = plVar16;
            if ((puStack_78 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if ((_DAT_1434c8630 != 0) && (*puStack_78 < _DAT_1434c8660)) {
                plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_78 * 8);
              }
            }
            for (; plVar13 != (longlong *)0x0; plVar13 = (longlong *)plVar13[1]) {
              plVar1 = (longlong *)*plVar13;
              uVar8 = 0x14000;
              if (puVar3 != (uint *)0x0) {
                uVar8 = *puVar3;
              }
              uVar18 = uStack_88;
              if ((ulonglong)(longlong)iStack_8c <=
                  *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8)) break;
              if (((plVar1 != (longlong *)0x0) &&
                  (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
                 (cVar4 = FUN_141b41930(plVar1), cVar4 != '\0')) {
                if (_DAT_142e9a6ec != 0) {
                  EnterCriticalSection(0x142e9a720);
                }
                if (puVar3 == (uint *)0x0) {
                  uVar8 = 0x14000;
                }
                else {
                  uVar8 = *puVar3;
                }
                plVar10 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
                if (plVar10 != (longlong *)0x0) {
                  *plVar10 = (longlong)plVar1;
                }
                if (_DAT_142e9a6ec != 0) {
                  LeaveCriticalSection(0x142e9a720);
                }
              }
              uVar18 = uStack_88;
            }
            uVar8 = 0x14000;
            if (puVar3 == (uint *)0x0) {
              uVar11 = 0x14000;
            }
            else {
              uVar11 = *puVar3;
            }
            if (*(longlong *)(_DAT_1434c8648 + (ulonglong)uVar11 * 8) != 0) {
              if (puVar3 == (uint *)0x0) {
                uVar11 = 0x14000;
              }
              else {
                uVar11 = *puVar3;
              }
              iVar7 = FUN_1417f35d0(uVar18,*(undefined4 *)(_DAT_1434c8648 + (ulonglong)uVar11 * 8),1
                                    ,param_2,uVar15,0,0);
              if (puVar3 != (uint *)0x0) {
                uVar8 = *puVar3;
              }
              if ((ulonglong)(longlong)iVar7 < *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8)
                 ) {
                plVar13 = plVar16;
                plVar1 = plVar16;
                if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
                  if ((_DAT_1434c8630 != 0) && (*puVar3 < _DAT_1434c8660)) {
                    plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
                  }
                }
                for (; plVar17 = (longlong *)0x0, plVar13 != (longlong *)0x0;
                    plVar13 = (longlong *)plVar13[1]) {
                  plVar10 = (longlong *)*plVar13;
                  if (iVar7 == (int)plVar1) {
                    plVar17 = (longlong *)0x0;
                    if ((plVar10 != (longlong *)0x0) &&
                       (cVar4 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar4 != '\0')) {
                      cVar4 = (**(code **)(*plVar10 + 0x48))(plVar10);
                      if (cVar4 != '\0') {
                        plVar16 = (longlong *)(ulonglong)*(ushort *)(plVar10 + 1);
                      }
                      FUN_141b8e720(plVar16,param_1 != 2);
                      plVar17 = (longlong *)0x1;
                    }
                    break;
                  }
                  plVar1 = (longlong *)(ulonglong)((int)plVar1 + 1);
                }
              }
            }
            if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              FUN_140015010(0x1434c8620,*puVar3);
              FUN_140015180(0x1434c8668,puVar3);
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
        }
      }
      else {
        if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar3 < _DAT_1434c8660)) {
            plVar16 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
          }
        }
        for (; plVar16 != (longlong *)0x0; plVar16 = (longlong *)plVar16[1]) {
          plVar17 = (longlong *)*plVar16;
          uVar6 = uVar14;
          if ((plVar17 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar4 != '\0')) {
            uVar6 = *(ushort *)(plVar17 + 1);
          }
          FUN_141b8e720(uVar6,1);
        }
        plVar17 = (longlong *)0x1;
      }
    }
    puVar3 = puStack_58;
    if ((puStack_58 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar3);
      FUN_140015180(0x1434c8668,puVar3);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puVar3 = puStack_78;
    if ((puStack_78 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar3);
      FUN_140015180(0x1434c8668,puVar3);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puVar3 = puStack_68;
    if ((puStack_68 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar3);
      FUN_140015180(0x1434c8668,puVar3);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return plVar17;
}

