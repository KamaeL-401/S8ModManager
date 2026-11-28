
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419e3270(longlong param_1)

{
  uint uVar1;
  uint *puVar2;
  int *piVar3;
  longlong *plVar4;
  bool bVar5;
  char cVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 *puVar11;
  undefined8 uVar12;
  uint uVar13;
  ulonglong uVar14;
  int *piVar15;
  undefined *puStack_40;
  uint *puStack_38;
  
  plVar10 = *(longlong **)(param_1 + 0x238);
  lVar8 = FUN_140685840();
  uVar14 = 0;
  uVar13 = 0;
  if (((longlong *)*plVar10 == (longlong *)0x0) ||
     (cVar6 = (**(code **)(*(longlong *)*plVar10 + 0x48))(), cVar6 == '\0')) {
    if (((longlong *)plVar10[1] != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*(longlong *)plVar10[1] + 0x48))(), cVar6 != '\0')) {
      uVar13 = *(uint *)(plVar10[1] + 0x1fc);
    }
  }
  else {
    uVar13 = *(uint *)(*plVar10 + 0xc4);
  }
  iVar7 = FUN_14189d160(plVar10);
  if (uVar13 < (uint)(iVar7 + *(int *)(lVar8 + 0x468))) {
    bVar5 = false;
  }
  else {
    puStack_40 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_38 = (uint *)0x0;
    }
    else {
      puStack_38 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar2 = puStack_38;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_14189c930(plVar10,&puStack_40);
    if (puVar2 == (uint *)0x0) {
      uVar13 = 0x14000;
    }
    else {
      uVar13 = *puVar2;
    }
    if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar13 * 8) == 0) {
      if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar2);
        FUN_140015180(0x1434c8668,puVar2);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      bVar5 = false;
    }
    else {
      if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar2);
        FUN_140015180(0x1434c8668,puVar2);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      bVar5 = true;
    }
  }
  piVar15 = (int *)(param_1 + 0x1d0);
  do {
    lVar8 = *(longlong *)(param_1 + 0x238);
    uVar13 = (uint)uVar14;
    lVar9 = lVar8;
    if (uVar13 < 10) {
      lVar9 = lVar8 + uVar14 * 0x48;
    }
    iVar7 = *piVar15;
    plVar10 = (longlong *)FUN_141d15440(param_1 + 0x140);
    if (plVar10 == (longlong *)0x0) {
      if ((iVar7 < 0) || (*(int *)(param_1 + 0x150) <= iVar7)) {
        plVar10 = (longlong *)0x0;
      }
      else {
        if (*(longlong *)(param_1 + 0x180) != 0) {
          puVar2 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
          if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1419e34e8:
            puVar11 = (undefined8 *)0x0;
          }
          else {
            uVar1 = *puVar2;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar1)) goto LAB_1419e34e8;
            puVar11 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
          for (; puVar11 != (undefined8 *)0x0; puVar11 = (undefined8 *)puVar11[1]) {
            piVar3 = (int *)*puVar11;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar7)) {
              plVar10 = *(longlong **)(piVar3 + 2);
              goto LAB_1419e350f;
            }
          }
        }
        plVar10 = (longlong *)0x0;
      }
    }
LAB_1419e350f:
    if (plVar10 != (longlong *)0x0) {
      if ((int)uVar13 < *(int *)(param_1 + 0x56c)) {
        FUN_1416990a0(plVar10,(longlong *)(lVar9 + 0x30),*(undefined8 *)(lVar8 + 0x300),
                      *(undefined1 *)(param_1 + 0x578));
        plVar4 = *(longlong **)(lVar9 + 0x30);
        if ((((plVar4 == (longlong *)0x0) ||
             (cVar6 = (**(code **)(*plVar4 + 0x48))(), cVar6 == '\0')) ||
            (*(longlong **)(lVar9 + 0x48) == (longlong *)0x0)) ||
           ((cVar6 = (**(code **)(**(longlong **)(lVar9 + 0x48) + 0x48))(), cVar6 == '\0' ||
            (*(int *)(lVar9 + 0x58) < 1)))) {
          uVar12 = 1;
          if (!bVar5) {
            uVar12 = 0;
          }
        }
        else {
          uVar12 = 1;
        }
        (**(code **)(*plVar10 + 0x110))(plVar10,uVar12);
      }
      else {
        (**(code **)(*plVar10 + 0x108))(plVar10,0);
      }
    }
    uVar14 = (ulonglong)(uVar13 + 1);
    piVar15 = piVar15 + 1;
    if (9 < uVar13 + 1) {
      return;
    }
  } while( true );
}

