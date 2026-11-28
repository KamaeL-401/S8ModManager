
void FUN_1419eea70(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  
  FUN_141edf340();
  plVar1 = *(longlong **)(param_1 + 0x938);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,param_2);
  }
  return;
}

