
void FUN_1419f31e0(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  
  FUN_141d0e7f0(param_1 + 0x140);
  FUN_141eda090(param_1,param_2);
  puVar1 = *(undefined8 **)(param_1 + 0x1a8);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
    *(undefined8 *)(param_1 + 0x1a8) = 0;
  }
  plVar2 = *(longlong **)(param_1 + 0x1a0);
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x38))(plVar2,param_2);
    puVar1 = *(undefined8 **)(param_1 + 0x1a0);
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
      *(undefined8 *)(param_1 + 0x1a0) = 0;
    }
  }
  puVar1 = *(undefined8 **)(param_1 + 0x230);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
    *(undefined8 *)(param_1 + 0x230) = 0;
  }
  return;
}

