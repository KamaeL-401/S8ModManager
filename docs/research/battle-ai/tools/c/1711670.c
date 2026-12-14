
ulonglong FUN_141711670(longlong param_1)

{
  longlong *plVar1;
  ulonglong in_RAX;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
    in_RAX = (**(code **)(*plVar1 + 0x48))(plVar1);
    if ((char)in_RAX != '\0') {
      return (ulonglong)(2 < (byte)((char)plVar1[1] - 0xcU));
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

