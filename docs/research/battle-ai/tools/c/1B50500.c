
bool FUN_141b50500(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  
  if (param_2 != (longlong *)0x0) {
    cVar1 = (**(code **)(*param_2 + 0x48))(param_2);
    if (cVar1 != '\0') {
      return *(char *)((longlong)param_2 + 0x309) != '\0';
    }
  }
  return false;
}

