
void FUN_1417117e0(longlong param_1,short param_2,short param_3,char param_4)

{
  uint uVar1;
  
  if (((param_2 != param_3) && (uVar1 = func_0x000141706e30(), -1 < (int)uVar1)) &&
     (uVar1 < 0x18bba4)) {
    if (param_4 < -0x1e) {
      param_4 = -0x1e;
    }
    else if ('d' < param_4) {
      param_4 = 'd';
    }
    *(char *)((longlong)(int)uVar1 + 0xf0 + param_1) = param_4;
  }
  return;
}

