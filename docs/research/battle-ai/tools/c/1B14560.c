
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b14560(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  uint *puVar3;
  char cVar4;
  ulonglong uVar5;
  longlong *plVar6;
  undefined *puStack_20;
  uint *puStack_18;
  
  if ((((*(int *)(_DAT_142e9a920 + 0xb8) != 0) && (*(longlong *)(param_1 + 0x10) != 0)) &&
      (*(longlong **)(param_1 + 8) != (longlong *)0x0)) &&
     (cVar4 = (**(code **)(**(longlong **)(param_1 + 8) + 0x48))(), cVar4 != '\0')) {
    puStack_20 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    plVar6 = (longlong *)0x0;
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_18 = (uint *)0x0;
    }
    else {
      puStack_18 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_141b87c80(*(undefined8 *)(param_1 + 8),&puStack_20);
    puVar3 = puStack_18;
    if (puStack_18 == (uint *)0x0) {
      uVar5 = 0x14000;
    }
    else {
      uVar5 = (ulonglong)*puStack_18;
    }
    if (*(longlong *)(_DAT_1434c8630 + uVar5 * 8) == 0) {
      FUN_140648800(param_1,0,*(undefined8 *)(_DAT_142e98bc8 + 0xe0));
    }
    else {
      plVar2 = plVar6;
      if ((puStack_18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puStack_18 < _DAT_1434c8660)) {
          plVar2 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_18 * 8);
        }
      }
      for (; plVar2 != (longlong *)0x0; plVar2 = (longlong *)plVar2[1]) {
        plVar1 = (longlong *)*plVar2;
        if (2 < (int)plVar6) break;
        if ((plVar1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
          FUN_140648800(param_1,plVar6,plVar1);
          plVar6 = (longlong *)(ulonglong)((int)plVar6 + 1);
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
  return;
}

