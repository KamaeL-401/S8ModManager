
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418326c0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 uVar7;
  longlong *plVar8;
  ulonglong uVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  byte bVar13;
  bool bVar14;
  undefined *puStack_50;
  longlong *plStack_48;
  undefined *puStack_40;
  uint *puStack_38;
  
  if ((((*(longlong **)(param_1 + 0x20) == (longlong *)0x0) ||
       (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x20) + 0x48))(), cVar3 == '\0')) ||
      (*(longlong **)(param_1 + 0x28) == (longlong *)0x0)) ||
     (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x28) + 0x48))(), cVar3 == '\0')) {
    *(undefined4 *)(param_1 + 0x38) = 4;
  }
  else {
    puStack_40 = &UNK_14268d678;
    plVar8 = (longlong *)0x0;
    puStack_38 = (uint *)0x0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_38 = (uint *)0x0;
    }
    else {
      puStack_38 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        FUN_140015010(0x1434c8620,*puStack_38);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    uVar12 = 0x14000;
    plVar6 = plVar8;
    plVar5 = plVar8;
    do {
      plVar1 = *(longlong **)(*(longlong *)(param_1 + 0x28) + 0x178 + (longlong)plVar6);
      if ((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_38 == (uint *)0x0) {
          uVar11 = 0x14000;
        }
        else {
          uVar11 = *puStack_38;
        }
        plVar4 = (longlong *)FUN_140011050(0x1434c8620,uVar11,1);
        if (plVar4 != (longlong *)0x0) {
          *plVar4 = (longlong)plVar1;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      uVar11 = (int)plVar5 + 1;
      plVar5 = (longlong *)(ulonglong)uVar11;
      plVar6 = plVar6 + 5;
    } while (uVar11 < 5);
    if (puStack_38 == (uint *)0x0) {
      uVar9 = 0x14000;
    }
    else {
      uVar9 = (ulonglong)*puStack_38;
    }
    if (*(longlong *)(_DAT_1434c8630 + uVar9 * 8) == 0) {
      *(undefined4 *)(param_1 + 0x38) = 4;
    }
    else {
      plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      puStack_50 = &UNK_14268d678;
      plStack_48 = (longlong *)0x0;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      plVar5 = plVar8;
      if (_DAT_1434c86a0 != _DAT_1434c8698) {
        plVar5 = (longlong *)FUN_140011170(0x1434c8668);
      }
      plStack_48 = plVar5;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      if ((plStack_48 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if ((plStack_48 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
          FUN_140015010(0x1434c8620,(int)*plStack_48);
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      cVar3 = (**(code **)(*(longlong *)(_DAT_142e98bc8 + 0xd8) + 0x48))();
      if (cVar3 == '\0') {
        bVar14 = true;
      }
      else {
        uVar11 = FUN_141727870();
        bVar14 = 9 < uVar11;
      }
      if ((plVar6 == (longlong *)0x0) ||
         (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 == '\0')) {
        bVar13 = 0;
      }
      else {
        bVar13 = *(byte *)((longlong)plVar6 + 0xee);
      }
      if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puStack_38 < _DAT_1434c8660)) {
          plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_38 * 8);
        }
      }
      for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
        lVar2 = *plVar8;
        if (*(char *)(lVar2 + 0x18) == '\t') {
          if (bVar13 < *(byte *)(lVar2 + 0x80)) {
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (plStack_48 == (longlong *)0x0) {
LAB_141832a50:
              uVar10 = 0x14000;
            }
            else {
              uVar10 = (undefined4)*plStack_48;
            }
LAB_141832a53:
            plVar6 = (longlong *)FUN_140011050(0x1434c8620,uVar10,1);
            if (plVar6 != (longlong *)0x0) {
              *plVar6 = lVar2;
            }
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
        else if (bVar14) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (plStack_48 == (longlong *)0x0) goto LAB_141832a50;
          uVar10 = (undefined4)*plStack_48;
          goto LAB_141832a53;
        }
      }
      FUN_141720240(&DAT_142c64650);
      uVar7 = FUN_14171cec0(&DAT_142c64650,0xfde88);
      plVar8 = (longlong *)FUN_141831ec0(param_1,&puStack_40,&puStack_50,param_4,uVar7);
      if ((plVar8 == (longlong *)0x0) ||
         (cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 == '\0')) {
        *(undefined4 *)(param_1 + 0x38) = 4;
      }
      else {
        *(longlong **)(param_1 + 0x30) = plVar8;
        *(undefined4 *)(param_1 + 0x38) = 1;
      }
      puStack_50 = &UNK_14268d678;
      if ((plStack_48 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (plStack_48 == (longlong *)0x0) {
          uVar10 = 0x14000;
        }
        else {
          uVar10 = (undefined4)*plStack_48;
        }
        FUN_140015010(0x1434c8620,uVar10);
        FUN_140015180(0x1434c8668,plStack_48);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      plStack_48 = (longlong *)0x0;
    }
    puStack_40 = &UNK_14268d678;
    if ((puStack_38 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_38 != (uint *)0x0) {
        uVar12 = *puStack_38;
      }
      FUN_140015010(0x1434c8620,uVar12);
      FUN_140015180(0x1434c8668,puStack_38);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return;
}

