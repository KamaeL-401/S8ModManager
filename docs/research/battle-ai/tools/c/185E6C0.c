
int FUN_14185e6c0(longlong *param_1,byte param_2)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  
  if (param_1 == (longlong *)0x0) {
    return 0;
  }
  cVar2 = (**(code **)(*param_1 + 0x48))();
  if (cVar2 != '\0') {
    if ((((longlong *)param_1[2] == (longlong *)0x0) ||
        (cVar2 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar2 == '\0')) ||
       (*(char *)(param_1[2] + 8) != '\x01')) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (!bVar1) {
      if (((longlong *)param_1[3] != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar2 != '\0')) {
        iVar3 = 5;
        if (param_2 != 0) {
          iVar3 = 0x22;
        }
        return iVar3;
      }
      iVar3 = 6;
      if (param_2 != 0) {
        iVar3 = 0x21;
      }
      return iVar3;
    }
    return (uint)param_2 * 0x20 + 4;
  }
  return 0;
}

