
void FUN_141706f60(longlong param_1,longlong *param_2,longlong *param_3,char param_4)

{
  char cVar1;
  uint uVar2;
  
  if ((((param_2 != (longlong *)0x0) &&
       (cVar1 = (**(code **)(*param_2 + 0x48))(param_2), cVar1 != '\0')) &&
      (param_3 != (longlong *)0x0)) &&
     (((cVar1 = (**(code **)(*param_3 + 0x48))(param_3), cVar1 != '\0' &&
       ((short)param_2[1] != (short)param_3[1])) &&
      ((uVar2 = func_0x000141706e30(), -1 < (int)uVar2 && (uVar2 < 0x18bba4)))))) {
    if (param_4 < -0x1e) {
      param_4 = -0x1e;
    }
    else if ('d' < param_4) {
      param_4 = 'd';
    }
    *(char *)((longlong)(int)uVar2 + 0xf0 + param_1) = param_4;
  }
  return;
}

