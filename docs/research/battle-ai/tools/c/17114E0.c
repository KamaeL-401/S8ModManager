
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417114e0(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  char cVar3;
  ulonglong uVar4;
  longlong *plStackX_8;
  
  plVar1 = (longlong *)param_1[6];
  if (((plVar1 != param_2) && (plVar1 != (longlong *)0x0)) &&
     (plStackX_8 = param_1, cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 != '\0')) {
    if ((uint *)plVar1[0x6c] == (uint *)0x0) {
      uVar4 = 0x14000;
    }
    else {
      uVar4 = (ulonglong)*(uint *)plVar1[0x6c];
    }
    if ((_DAT_1434c8630 != 0) && ((uint)uVar4 < _DAT_1434c8660)) {
      for (puVar2 = *(undefined8 **)(_DAT_1434c8630 + uVar4 * 8); puVar2 != (undefined8 *)0x0;
          puVar2 = (undefined8 *)puVar2[1]) {
        if ((longlong *)*puVar2 == param_1) {
          if (puVar2 != (undefined8 *)0x0) {
            FUN_14001c5a0(plVar1 + 0x6b,&plStackX_8);
            *(undefined4 *)((longlong)plVar1 + 0x374) = 0xffffffff;
          }
          break;
        }
      }
    }
  }
  param_1[6] = (longlong)param_2;
  if (((param_2 != (longlong *)0x0) &&
      (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) && (param_1[6] != 0)) {
    FUN_141707360(param_1[6],param_1);
  }
  return;
}

