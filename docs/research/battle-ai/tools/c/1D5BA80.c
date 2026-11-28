
undefined8 FUN_141d5ba80(longlong param_1,longlong *param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  char cVar3;
  
  if ((((param_2 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) &&
      (*(char *)(param_1 + 0xc) == '\0')) &&
     (((char)param_2[0x3c] != '\0' || ((*(byte *)(param_2 + 0x51) & 4) != 0)))) {
    iVar2 = (*(int *)(param_1 + 8) * param_4) / 100;
    iVar1 = ((param_3 - *(int *)(param_1 + 8)) * param_5) / 100;
    if (iVar1 < 1) {
      iVar1 = 0;
    }
    if (iVar2 < 1) {
      iVar2 = 0;
    }
    func_0x0001416fcdf0(param_2,iVar1 + iVar2);
    *(undefined1 *)(param_1 + 0xc) = 1;
    return 1;
  }
  return 0;
}

