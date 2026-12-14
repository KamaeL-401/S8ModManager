
ulonglong FUN_1417126c0(longlong param_1)

{
  ulonglong in_RAX;
  
  if (*(longlong **)(param_1 + 0x10) != (longlong *)0x0) {
    in_RAX = (**(code **)(**(longlong **)(param_1 + 0x10) + 0x48))();
    if ((char)in_RAX != '\0') {
      return (ulonglong)*(byte *)(*(longlong *)(param_1 + 0x10) + 8);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

