
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141605c20(longlong param_1)

{
  uint uVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 *puVar4;
  
  FUN_141ede800();
  FUN_141ed4880(param_1 + 0xa8,_DAT_142115b10,0,_DAT_142756574);
  plVar2 = *(longlong **)(param_1 + 0x1e0);
  puVar4 = (undefined8 *)0x0;
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x240))(plVar2,_DAT_142c0a268);
    (**(code **)(**(longlong **)(param_1 + 0x1e0) + 0x108))(*(longlong **)(param_1 + 0x1e0),0);
    lVar3 = *(longlong *)(param_1 + 0x1e8);
    plVar2 = *(longlong **)(lVar3 + 0x10);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x108))(plVar2,0);
    }
    *(undefined8 *)(lVar3 + 8) = 0;
  }
  *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
  if ((*(uint **)(param_1 + 0x68) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar1 = **(uint **)(param_1 + 0x68);
    if ((_DAT_1434c8630 != 0) && (puVar4 = (undefined8 *)0x0, uVar1 < _DAT_1434c8660)) {
      puVar4 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
    }
  }
  for (; puVar4 != (undefined8 *)0x0; puVar4 = (undefined8 *)puVar4[1]) {
    (**(code **)(*(longlong *)*puVar4 + 0x128))((longlong *)*puVar4,0,1);
  }
  *(undefined4 *)(param_1 + 0x2b0) = 3;
  return;
}

