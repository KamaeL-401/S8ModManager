
longlong FUN_141711720(longlong param_1,longlong *param_2)

{
  char cVar1;
  
  if ((((param_2 != (longlong *)0x0) &&
       (cVar1 = (**(code **)(*param_2 + 0x48))(param_2), cVar1 != '\0')) &&
      (*(longlong **)(param_1 + 0x10) != (longlong *)0x0)) &&
     (((cVar1 = (**(code **)(**(longlong **)(param_1 + 0x10) + 0x48))(), cVar1 != '\0' &&
       (*(longlong **)(param_1 + 0x18) != (longlong *)0x0)) &&
      ((cVar1 = (**(code **)(**(longlong **)(param_1 + 0x18) + 0x48))(), cVar1 != '\0' &&
       ((byte)(*(char *)(param_1 + 8) - 1U) < 7)))))) {
    if ((short)param_2[1] == *(short *)(*(longlong *)(param_1 + 0x10) + 8)) {
      return *(longlong *)(param_1 + 0x18);
    }
    if ((short)param_2[1] == *(short *)(*(longlong *)(param_1 + 0x18) + 8)) {
      return *(longlong *)(param_1 + 0x10);
    }
  }
  return 0;
}

