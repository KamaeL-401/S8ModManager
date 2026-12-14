
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141619bb0(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong lStackX_8;
  
  FUN_141ef56f0(param_1 + 0x498);
  if (*(longlong **)(param_1 + 0x488) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x488) + 0x2a8))();
    (**(code **)(**(longlong **)(param_1 + 0x488) + 0x38))(*(longlong **)(param_1 + 0x488),param_2);
    puVar1 = *(undefined8 **)(param_1 + 0x488);
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
      *(undefined8 *)(param_1 + 0x488) = 0;
    }
  }
  plVar2 = *(longlong **)(param_1 + 0x48);
  if (plVar2 != (longlong *)0x0) {
    lStackX_8 = param_1;
    (**(code **)(*plVar2 + 0x10))(plVar2,&lStackX_8);
  }
  _DAT_142c7c4d8 = 1;
  _DAT_142c7c4d4 = 0;
  return;
}

