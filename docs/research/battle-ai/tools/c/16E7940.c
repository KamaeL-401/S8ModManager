
undefined8 FUN_1416e7940(longlong *param_1)

{
  char cVar1;
  
  if (param_1 != (longlong *)0x0) {
    cVar1 = (**(code **)(*param_1 + 0x48))();
    if (cVar1 != '\0') {
      return 1;
    }
  }
  return 0;
}

