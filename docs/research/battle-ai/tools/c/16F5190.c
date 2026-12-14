
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416f5190(longlong param_1,longlong *param_2)

{
  char cVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  longlong *aplStackX_10 [3];
  
  if ((param_2 != (longlong *)0x0) &&
     (aplStackX_10[0] = param_2, cVar1 = (**(code **)(*param_2 + 0x48))(param_2), cVar1 != '\0')) {
    if (*(uint **)(param_1 + 0x360) == (uint *)0x0) {
      uVar2 = 0x14000;
    }
    else {
      uVar2 = (ulonglong)**(uint **)(param_1 + 0x360);
    }
    if (((_DAT_1434c8630 != 0) && ((uint)uVar2 < _DAT_1434c8660)) &&
       (puVar3 = *(undefined8 **)(_DAT_1434c8630 + uVar2 * 8), puVar3 != (undefined8 *)0x0)) {
      while ((longlong *)*puVar3 != param_2) {
        puVar3 = (undefined8 *)puVar3[1];
        if (puVar3 == (undefined8 *)0x0) {
          return;
        }
      }
      if (puVar3 != (undefined8 *)0x0) {
        FUN_14001c5a0(param_1 + 0x358,aplStackX_10);
        *(undefined4 *)(param_1 + 0x374) = 0xffffffff;
      }
    }
  }
  return;
}

