
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f0cb0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint *puVar1;
  undefined8 uVar2;
  longlong *plVar3;
  undefined8 uVar4;
  undefined *puStack_20;
  uint *puStack_18;
  
  if (*(longlong **)(param_1 + 0x1a0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x50))();
  }
  uVar4 = 0xfffffffffffffffe;
  uVar2 = FUN_14000f410();
  FUN_141ec2100(uVar2,param_1,param_3,param_4,uVar4);
  if (*(longlong **)(param_1 + 0x168) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x168) + 0x50))();
  }
  puStack_20 = &UNK_142702118;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  plVar3 = (longlong *)0x0;
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_18 = (uint *)0x0;
  }
  else {
    puStack_18 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar1 = puStack_18;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_141d0cee0(param_1 + 0x140,&puStack_20);
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (plVar3 = (longlong *)0x0, *puVar1 < _DAT_1434c8660)) {
      plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar1 * 8);
    }
  }
  for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
    if ((longlong *)*plVar3 != (longlong *)0x0) {
      (**(code **)(*(longlong *)*plVar3 + 0x50))();
    }
  }
  if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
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

