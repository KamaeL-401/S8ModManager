
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141707360(longlong param_1,longlong *param_2)

{
  undefined8 *puVar1;
  char cVar2;
  ulonglong uVar3;
  longlong *aplStackX_10 [3];
  
  if ((param_2 != (longlong *)0x0) &&
     (aplStackX_10[0] = param_2, cVar2 = (**(code **)(*param_2 + 0x48))(param_2), cVar2 != '\0')) {
    if (*(uint **)(param_1 + 0x360) == (uint *)0x0) {
      uVar3 = 0x14000;
    }
    else {
      uVar3 = (ulonglong)**(uint **)(param_1 + 0x360);
    }
    if ((_DAT_1434c8630 != 0) && ((uint)uVar3 < _DAT_1434c8660)) {
      for (puVar1 = *(undefined8 **)(_DAT_1434c8630 + uVar3 * 8); puVar1 != (undefined8 *)0x0;
          puVar1 = (undefined8 *)puVar1[1]) {
        if ((longlong *)*puVar1 == param_2) {
          if (puVar1 != (undefined8 *)0x0) {
            return;
          }
          break;
        }
      }
    }
    FUN_14001a0c0(param_1 + 0x358,aplStackX_10);
    *(undefined4 *)(param_1 + 0x374) = 0xffffffff;
  }
  return;
}

