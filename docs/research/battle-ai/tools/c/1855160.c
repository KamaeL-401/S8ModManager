
undefined8 FUN_141855160(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  
  plVar1 = *(longlong **)(param_1 + 0x18);
  if ((((((plVar1 != (longlong *)0x0) &&
         (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 != '\0')) &&
        (plVar2 = *(longlong **)(param_2 + 0x18), plVar2 != (longlong *)0x0)) &&
       (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
      ((((((plVar3 = *(longlong **)(param_1 + 0x10), plVar3 != (longlong *)0x0 &&
           (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) &&
          ((char)plVar3[1] == '\x01')) ||
         (((plVar3 = *(longlong **)(param_1 + 0x10), plVar3 != (longlong *)0x0 &&
           (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) &&
          ((char)plVar3[1] == '\b')))) ||
        (((plVar3 = *(longlong **)(param_1 + 0x10), plVar3 != (longlong *)0x0 &&
          (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) &&
         ((char)plVar3[1] == '\x02')))) ||
       (((plVar3 = *(longlong **)(param_1 + 0x10), plVar3 != (longlong *)0x0 &&
         (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) &&
        ((char)plVar3[1] == '\x03')))))) && (plVar1 == plVar2)) {
    return 1;
  }
  return 0;
}

