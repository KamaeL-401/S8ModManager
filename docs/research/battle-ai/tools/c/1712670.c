
ulonglong FUN_141712670(longlong param_1,short param_2,short param_3)

{
  uint uVar1;
  ulonglong in_RAX;
  
  if (param_2 != param_3) {
    in_RAX = func_0x000141706e30();
    uVar1 = (uint)in_RAX;
    if ((-1 < (int)uVar1) && (uVar1 < 0x18bba4)) {
      return (ulonglong)*(byte *)((longlong)(int)uVar1 + 0xf0 + param_1);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

