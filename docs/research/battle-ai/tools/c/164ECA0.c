
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14164eca0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined4 *puVar2;
  ulonglong uVar3;
  longlong *plVar4;
  undefined4 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined *puStack_30;
  undefined4 *puStack_28;
  
  puStack_30 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  uVar7 = 0;
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_28 = (undefined4 *)0x0;
  }
  else {
    puStack_28 = (undefined4 *)FUN_140011170(0x1434c8668);
  }
  puVar2 = puStack_28;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar6 = (longlong *)(_DAT_142e98bc8 + 0x546808);
  uVar8 = (ulonglong)((longlong)(_DAT_142e98bc8 + 0x5469a8U) + (7 - (longlong)plVar6)) >> 3;
  if ((longlong *)(_DAT_142e98bc8 + 0x5469a8U) < plVar6) {
    uVar8 = uVar7;
  }
  if (uVar8 != 0) {
    do {
      lVar1 = *plVar6;
      if ((lVar1 != 0) && (*(longlong *)(lVar1 + 0x18) != 0)) {
        if (*(uint **)(param_2 + 8) == (uint *)0x0) {
          uVar3 = 0x14000;
        }
        else {
          uVar3 = (ulonglong)**(uint **)(param_2 + 8);
        }
        if ((_DAT_1434c8630 != 0) && ((uint)uVar3 < _DAT_1434c8660)) {
          for (plVar4 = *(longlong **)(_DAT_1434c8630 + uVar3 * 8); plVar4 != (longlong *)0x0;
              plVar4 = (longlong *)plVar4[1]) {
            if (*plVar4 == *(longlong *)(lVar1 + 0x18)) {
              if (plVar4 != (longlong *)0x0) {
                if (_DAT_142e9a6ec != 0) {
                  EnterCriticalSection(0x142e9a720);
                }
                if (puVar2 == (undefined4 *)0x0) {
                  uVar5 = 0x14000;
                }
                else {
                  uVar5 = *puVar2;
                }
                plVar4 = (longlong *)FUN_140011050(0x1434c8620,uVar5,1);
                if (plVar4 != (longlong *)0x0) {
                  *plVar4 = lVar1;
                }
                if (_DAT_142e9a6ec != 0) {
                  LeaveCriticalSection(0x142e9a720);
                }
              }
              break;
            }
          }
        }
      }
      plVar6 = plVar6 + 1;
      uVar7 = uVar7 + 1;
    } while (uVar7 != uVar8);
  }
  FUN_141692cb0(param_1,&puStack_30);
  if ((puVar2 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar2);
    FUN_140015180(0x1434c8668,puVar2);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

