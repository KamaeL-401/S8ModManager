
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1418fd750(undefined8 param_1,longlong param_2,longlong param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (((plVar1 != (longlong *)0x0) && (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')
      ) && (((cVar3 = FUN_141899380(param_1), cVar3 != '\0' ||
             ((short)plVar1[1] == *(short *)(param_2 + 8))) ||
            ((((plVar2 = (longlong *)plVar1[2], plVar2 != (longlong *)0x0 &&
               (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')) &&
              ((byte)((char)plVar2[1] - 4U) < 3)) && ((short)plVar1[1] == *(short *)(param_3 + 8))))
            ))) {
    return 1;
  }
  return 0;
}

