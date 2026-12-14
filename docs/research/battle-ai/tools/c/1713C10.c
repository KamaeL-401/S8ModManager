
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141713c10(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  *param_1 = &UNK_142688548;
  param_1[0x6b] = &UNK_14258c038;
  puVar1 = (undefined4 *)param_1[0x6c];
  if ((puVar1 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar1 = (undefined4 *)param_1[0x6c];
    }
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0x14000;
    }
    else {
      uVar2 = *puVar1;
    }
    FUN_140015010(0x1434c8620,uVar2,param_3,param_4,uVar3);
    FUN_140015180(0x1434c8668,param_1[0x6c]);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  param_1[0x6c] = 0;
  *param_1 = &UNK_1426892b0;
  return;
}

