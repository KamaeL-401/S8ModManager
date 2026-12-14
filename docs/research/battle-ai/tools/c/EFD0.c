
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14000efd0(longlong param_1,int param_2)

{
  uint uVar1;
  int *piVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  longlong alStackX_8 [4];
  
  if ((*(uint **)(param_1 + 0x80) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar1 = **(uint **)(param_1 + 0x80);
    if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
      puVar4 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      goto LAB_14000f00b;
    }
  }
  puVar4 = (undefined8 *)0x0;
LAB_14000f00b:
  if (puVar4 != (undefined8 *)0x0) {
    while (piVar2 = (int *)*puVar4, param_2 != *piVar2) {
      puVar4 = (undefined8 *)puVar4[1];
      if (puVar4 == (undefined8 *)0x0) {
        return;
      }
    }
    if ((piVar2 != (int *)0x0) &&
       (plVar3 = *(longlong **)(piVar2 + 0x10), plVar3 != (longlong *)0x0)) {
      alStackX_8[0] = param_1;
      (**(code **)(*plVar3 + 0x10))(plVar3,alStackX_8);
    }
  }
  return;
}

