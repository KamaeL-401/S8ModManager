
void FUN_1412facc0(longlong *param_1,short param_2,uint param_3,short param_4)

{
  char cVar1;
  
  if (((param_1 != (longlong *)0x0) && (cVar1 = (**(code **)(*param_1 + 0x48))(), cVar1 != '\0')) &&
     ((ushort)(param_4 - 1U) < 3)) {
    if (param_4 == 1) {
      if (param_2 == 1) {
        if (999999 < param_3) {
          param_3 = 999999;
        }
        *(uint *)((longlong)param_1 + 0xbc) = param_3;
      }
      else if (param_2 == 2) {
        if (999999 < param_3) {
          param_3 = 999999;
        }
        *(uint *)(param_1 + 0x18) = param_3;
      }
      else if (param_2 == 3) {
        if (999999 < param_3) {
          param_3 = 999999;
        }
        *(uint *)((longlong)param_1 + 0xc4) = param_3;
      }
    }
    else if (param_3 != 0) {
      if (param_4 == 3) {
        param_3 = -param_3;
      }
      if (param_2 == 1) {
        func_0x000141710f00(param_1,param_3);
      }
      else if (param_2 == 2) {
        func_0x000141710f60(param_1,param_3);
      }
      else if (param_2 == 3) {
        f_1710FC0(param_1,param_3);
      }
    }
  }
  return;
}

