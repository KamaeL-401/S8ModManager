
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141882ff0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 uVar2;
  code *pcVar3;
  char cVar4;
  uint *puVar5;
  longlong *plVar6;
  uint *puVar7;
  uint uVar8;
  longlong *plVar9;
  ulonglong uVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  
  cVar4 = FUN_141707990(_DAT_142e98bc8 + 0x72c8,*(undefined8 *)(param_1 + 0x238),
                        *(undefined8 *)(param_1 + 0x240),param_4,0xfffffffffffffffe);
  puVar11 = (uint *)0x0;
  if ((cVar4 == 'c') && (*(short *)(_DAT_142e98bc8 + 0xf8) != 0)) {
    puVar11 = *(uint **)(_DAT_142e98bc8 + 0x574a60);
  }
  else {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    puVar5 = puVar11;
    if (_DAT_1434c86a0 != _DAT_1434c8698) {
      puVar5 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    plVar9 = (longlong *)(_DAT_142e98bc8 + 0x575918);
    puVar7 = (uint *)((ulonglong)((longlong)(_DAT_142e98bc8 + 0x5759c0U) + (7 - (longlong)plVar9))
                     >> 3);
    if ((longlong *)(_DAT_142e98bc8 + 0x5759c0U) < plVar9) {
      puVar7 = puVar11;
    }
    uVar13 = 0x14000;
    puVar12 = puVar11;
    if (puVar7 != (uint *)0x0) {
      do {
        plVar1 = (longlong *)*plVar9;
        if ((plVar1 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar5 == (uint *)0x0) {
            uVar8 = 0x14000;
          }
          else {
            uVar8 = *puVar5;
          }
          plVar6 = (longlong *)FUN_140011050(0x1434c8620,uVar8,1);
          if (plVar6 != (longlong *)0x0) {
            *plVar6 = (longlong)plVar1;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        plVar9 = plVar9 + 1;
        puVar12 = (uint *)((longlong)puVar12 + 1);
      } while (puVar12 != puVar7);
    }
    if (puVar5 != (uint *)0x0) {
      uVar13 = *puVar5;
    }
    if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar13 * 8) == 0) {
      if (puVar5 == (uint *)0x0) {
        return;
      }
      if (_DAT_1434c8628 == 0) {
        return;
      }
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar5);
      FUN_140015180(0x1434c8668,puVar5);
      if (_DAT_142e9a6ec == 0) {
        return;
      }
      LeaveCriticalSection(0x142e9a720);
      return;
    }
    uVar2 = *(undefined8 *)(param_1 + 0x240);
    puVar7 = puVar11;
    if (puVar5 != (uint *)0x0) {
      if (_DAT_1434c8628 != 0) {
        if ((_DAT_142e9a6ec != 0) && (EnterCriticalSection(0x142e9a720), _DAT_142e9a6ec != 0)) {
          LeaveCriticalSection(0x142e9a720);
        }
        FUN_1405de5a0(0x1434c8620,*puVar5,uVar2);
      }
      if ((puVar5 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar5 < _DAT_1434c8660)) {
          puVar7 = *(uint **)(_DAT_1434c8630 + (ulonglong)*puVar5 * 8);
        }
      }
    }
    if ((ushort)(*(byte *)(*(longlong *)puVar7 + 8) + 0xf9) < 400) {
      uVar10 = (ulonglong)(ushort)(*(byte *)(*(longlong *)puVar7 + 8) + 0xfa);
      if (400 < uVar10) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      puVar11 = *(uint **)(_DAT_142e98bc8 + 0x574290 + uVar10 * 8);
    }
    if ((puVar5 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar5);
      FUN_140015180(0x1434c8668,puVar5);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  if ((puVar11 != (uint *)0x0) &&
     (cVar4 = (**(code **)(*(longlong *)puVar11 + 0x48))(puVar11), cVar4 != '\0')) {
    *(uint **)(param_1 + 0x298) = puVar11;
  }
  *(undefined8 *)(param_1 + 0x2ac) = 0;
  *(undefined4 *)(param_1 + 0x2b4) = 0;
  return;
}

