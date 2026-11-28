
int * FUN_140660370(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  char cVar1;
  longlong lVar2;
  uint uVar3;
  
  *param_3 = 0;
  if (*param_1 == 0x32) {
    if (param_4 == 0) {
      uVar3 = *param_2;
    }
    else {
      lVar2 = FUN_1417ea330();
      cVar1 = func_0x0001417ea420(lVar2 + 8,0x3a);
      uVar3 = (uint)(cVar1 == '\0');
      *param_2 = uVar3;
    }
    if (param_1[1] == 0) {
      *param_2 = uVar3;
      param_1 = param_1 + 2;
      *param_3 = 1;
    }
    else {
      param_1 = param_1 + 2;
      *param_2 = (uint)(uVar3 == 0);
      *param_3 = 1;
    }
  }
  return param_1;
}

