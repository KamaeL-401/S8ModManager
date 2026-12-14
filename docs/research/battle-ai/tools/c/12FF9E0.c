
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412ff9e0(longlong param_1)

{
  longlong *plVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined *puStack_20;
  undefined4 *puStack_18;
  
  if (((ushort)(*(ushort *)(param_1 + 4) - 1) < 0x1450) &&
     (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(param_1 + 4) * 8),
     plVar1 != (longlong *)0x0)) {
    cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1);
    if (cVar3 != '\0') {
      puStack_20 = &UNK_14258c038;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_18 = (undefined4 *)0x0;
      }
      else {
        puStack_18 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      FUN_1417b6b40(plVar1,&puStack_20,0);
      FUN_1417b6c60(0,&puStack_20,0,0,1,0);
      puVar2 = puStack_18;
      if ((puStack_18 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar2);
        FUN_140015180(0x1434c8668,puVar2);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
  }
  return;
}

