
undefined8 FUN_1417121d0(longlong param_1)

{
  char cVar1;
  
  if (*(longlong **)(param_1 + 0x90) != (longlong *)0x0) {
    cVar1 = (**(code **)(**(longlong **)(param_1 + 0x90) + 0x48))();
    if (cVar1 != '\0') {
      return *(undefined8 *)(*(longlong *)(param_1 + 0x90) + 0x10);
    }
  }
  return 0;
}

