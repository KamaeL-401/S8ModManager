
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bcc0a0(undefined8 *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined4 *)(param_1 + 0x298) = 0;
  *(undefined2 *)((longlong)param_1 + 0x14c4) = 0;
  param_1[0x29d] = 0;
  *(undefined4 *)(param_1 + 0x29e) = 0;
  *(undefined8 *)((longlong)param_1 + 0x1c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x24) = 0;
  *(undefined8 *)((longlong)param_1 + 0x2c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x34) = 0;
  *(undefined8 *)((longlong)param_1 + 0x3c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x44) = 0;
  *(undefined8 *)((longlong)param_1 + 0x4c) = 0;
  *(undefined8 *)((longlong)param_1 + 0x54) = 0;
  *(undefined8 *)((longlong)param_1 + 0x5c) = 0;
  *(undefined8 *)((longlong)param_1 + 100) = 0;
  *(undefined4 *)((longlong)param_1 + 0x6c) = 0;
  param_1[0xe] = 0xffffffffffffffff;
  param_1[0xf] = 0xffffffffffffffff;
  param_1[0x10] = 0xffffffffffffffff;
  param_1[0x11] = 0xffffffffffffffff;
  param_1[0x12] = 0xffffffffffffffff;
  do {
    FUN_14124e4c0(param_1 + uVar3 * 0x40 + 0x13,0,0x100);
    FUN_140014c70();
    uVar2 = (int)uVar3 + 1;
    uVar3 = (ulonglong)uVar2;
  } while (uVar2 < 10);
  puVar1 = (undefined4 *)param_1[0x29c];
  if ((puVar1 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar1 = (undefined4 *)param_1[0x29c];
    }
    if ((puVar1 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      FUN_140015010(0x1434c8620,*puVar1);
    }
    if (_DAT_142e9a6ec != 0) {
                    /* WARNING: Could not recover jumptable at 0x000140010a8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      LeaveCriticalSection(0x142e9a720);
      return;
    }
  }
  return;
}

