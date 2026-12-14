
undefined8 FUN_1417aad60(longlong *param_1,short param_2)

{
  longlong *plVar1;
  char cVar2;
  uint uVar3;
  
  if ((param_1 != (longlong *)0x0) && (cVar2 = (**(code **)(*param_1 + 0x48))(), cVar2 != '\0')) {
    uVar3 = 0;
    param_1 = param_1 + 0x11;
    do {
      plVar1 = (longlong *)*param_1;
      if (((plVar1 != (longlong *)0x0) &&
          (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
         ((short)plVar1[1] == param_2)) {
        return 1;
      }
      uVar3 = uVar3 + 1;
      param_1 = param_1 + 1;
    } while (uVar3 < 3);
  }
  return 0;
}

