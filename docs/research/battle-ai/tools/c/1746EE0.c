
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141746ee0(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  char cVar2;
  
  if ((((param_1 != (longlong *)0x0) && (cVar2 = (**(code **)(*param_1 + 0x48))(), cVar2 != '\0'))
      && (param_2 != (longlong *)0x0)) &&
     (((cVar2 = (**(code **)(*param_2 + 0x48))(param_2), cVar2 != '\0' &&
       (plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar1 != (longlong *)0x0)) &&
      (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')))) {
    cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
    if ((cVar2 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      return 1;
    }
    plVar1 = (longlong *)plVar1[2];
    if ((((plVar1 != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
        ((byte)((char)plVar1[1] - 4U) < 3)) &&
       ((cVar2 = (**(code **)(*param_2 + 0x48))(param_2), cVar2 != '\0' &&
        (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
      return 1;
    }
  }
  return 0;
}

