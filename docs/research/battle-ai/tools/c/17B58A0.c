
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b58a0(longlong *param_1,longlong param_2,undefined8 param_3,ulonglong param_4)

{
  uint uVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  char cVar4;
  byte bVar5;
  longlong *plVar6;
  uint *puVar7;
  undefined8 uStackX_8;
  longlong *aplStackX_18 [2];
  undefined *puStack_50;
  uint *puStack_48;
  undefined *puStack_40;
  undefined4 *puStack_38;
  
  if ((param_1 != (longlong *)0x0) && (cVar4 = (**(code **)(*param_1 + 0x48))(), cVar4 != '\0')) {
    puStack_50 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    plVar6 = (longlong *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_48 = (uint *)0x0;
    }
    else {
      puStack_48 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar7 = puStack_48;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if (param_2 == 0) {
      plVar2 = (longlong *)param_1[2];
      if ((plVar2 == (longlong *)0x0) ||
         (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 == '\0')) {
        param_4 = param_4 & 0xffffffffffffff00;
      }
      else {
        param_4 = (ulonglong)*(byte *)(plVar2 + 1);
      }
      FUN_14175b800(&puStack_50,param_1,1,param_4);
      puVar7 = puStack_48;
    }
    else {
      uStackX_8 = 0;
      aplStackX_18[0] = plVar6;
      if ((*(uint **)(param_2 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar1 = **(uint **)(param_2 + 8);
        if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
          aplStackX_18[0] = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
        }
      }
      FUN_140030340(&puStack_50,aplStackX_18,&uStackX_8);
    }
    puStack_40 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_38 = (undefined4 *)0x0;
    }
    else {
      puStack_38 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    puVar3 = puStack_38;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_1417b8c00(param_1,2,&puStack_40);
    if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (plVar6 = (longlong *)0x0, *puVar7 < _DAT_1434c8660)) {
        plVar6 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
      }
    }
    if (plVar6 != (longlong *)0x0) {
      do {
        plVar2 = (longlong *)*plVar6;
        if ((plVar2 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) {
          bVar5 = FUN_14174bcd0(param_1,plVar2,&puStack_40);
          if (100 < bVar5) {
            bVar5 = 100;
          }
          *(byte *)((longlong)plVar2 + 0xec) = bVar5;
        }
        plVar6 = (longlong *)plVar6[1];
      } while (plVar6 != (longlong *)0x0);
    }
    if ((puVar3 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar3);
      FUN_140015180(0x1434c8668,puVar3);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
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
  }
  return;
}

