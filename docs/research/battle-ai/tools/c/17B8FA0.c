
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b8fa0(undefined8 param_1,undefined8 param_2,undefined1 param_3,undefined8 param_4,
                  undefined1 param_5,undefined1 param_6)

{
  undefined4 *puVar1;
  undefined8 *puVar2;
  undefined4 uVar3;
  undefined *puStack_20;
  undefined4 *puStack_18;
  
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
  puVar1 = puStack_18;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar1 == (undefined4 *)0x0) {
    uVar3 = 0x14000;
  }
  else {
    uVar3 = *puVar1;
  }
  puVar2 = (undefined8 *)FUN_140011050(0x1434c8620,uVar3,1);
  if (puVar2 != (undefined8 *)0x0) {
    *puVar2 = param_2;
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1417b6c60(param_1,&puStack_20,param_3,0,param_5,param_6);
  puVar1 = puStack_18;
  if ((puStack_18 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar1);
    FUN_140015180(0x1434c8668,puVar1);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

