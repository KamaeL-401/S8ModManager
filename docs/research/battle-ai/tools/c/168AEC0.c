
void FUN_14168aec0(undefined8 param_1,undefined4 param_2,longlong *param_3)

{
  char cVar1;
  
  if ((param_3 != (longlong *)0x0) &&
     (cVar1 = (**(code **)(*param_3 + 0x48))(param_3), cVar1 != '\0')) {
    FUN_14168bb50(param_1,param_2,*(undefined2 *)((longlong)param_3 + 0x2e));
  }
  return;
}

