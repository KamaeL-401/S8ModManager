
ulonglong FUN_1417128f0(longlong param_1)

{
  ulonglong in_RAX;
  
  if (*(longlong **)(param_1 + 0xb8) != (longlong *)0x0) {
    in_RAX = (**(code **)(**(longlong **)(param_1 + 0xb8) + 0x48))();
    if ((char)in_RAX != '\0') {
      return (ulonglong)*(byte *)(*(longlong *)(param_1 + 0xb8) + 8);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

