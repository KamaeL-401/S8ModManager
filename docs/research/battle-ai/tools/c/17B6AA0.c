
ulonglong FUN_1417b6aa0(longlong *param_1,longlong *param_2,undefined8 param_3)

{
  char cVar1;
  ulonglong in_RAX;
  longlong *plVar2;
  
  if (param_1 != (longlong *)0x0) {
    in_RAX = (**(code **)(*param_1 + 0x48))();
    if (((char)in_RAX != '\0') && (param_2 != (longlong *)0x0)) {
      in_RAX = (**(code **)(*param_2 + 0x48))(param_2);
      if ((char)in_RAX != '\0') {
        plVar2 = (longlong *)FUN_141795d90(param_1,param_2,param_3);
        if (plVar2 != (longlong *)0x0) {
          cVar1 = (**(code **)(*plVar2 + 0x48))(plVar2);
          if (cVar1 != '\0') {
            return (ulonglong)*(byte *)(plVar2 + 1);
          }
        }
        return 0;
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

