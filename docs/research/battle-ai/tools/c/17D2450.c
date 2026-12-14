
undefined8 FUN_1417d2450(longlong *param_1)

{
  longlong *plVar1;
  char cVar2;
  
  cVar2 = FUN_141ee1a50();
  if (cVar2 == '\0') {
    if (*(longlong **)(param_1[0x453] + 0x1a0) == (longlong *)0x0) {
      return 0;
    }
    cVar2 = (**(code **)(**(longlong **)(param_1[0x453] + 0x1a0) + 0x270))();
    if (cVar2 == '\0') {
      return 0;
    }
  }
  cVar2 = (**(code **)(*param_1 + 0x2c0))(param_1);
  if ((((cVar2 == '\0') && (cVar2 = (**(code **)(*param_1 + 0x2c8))(param_1), cVar2 == '\0')) &&
      (param_1[0x453] != 0)) && (cVar2 = FUN_14165d180(), cVar2 != '\0')) {
    if ((*(longlong **)(param_1[0x453] + 0x1a0) != (longlong *)0x0) &&
       (cVar2 = (**(code **)(**(longlong **)(param_1[0x453] + 0x1a0) + 0x270))(), cVar2 != '\0')) {
      cVar2 = FUN_14165b9c0();
      if (cVar2 == '\0') {
        return 1;
      }
      FUN_1417d23e0(param_1);
      FUN_1417ee130();
      return 0;
    }
    cVar2 = FUN_14165ba40();
    if (cVar2 != '\0') {
      plVar1 = *(longlong **)(param_1[0x453] + 0x1a0);
      if (plVar1 != (longlong *)0x0) {
        (**(code **)(*plVar1 + 0x238))(plVar1,0);
      }
      return 0;
    }
  }
  return 1;
}

