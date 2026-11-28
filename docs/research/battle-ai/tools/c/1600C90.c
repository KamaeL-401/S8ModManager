
void FUN_141600c90(longlong param_1,char param_2)

{
  longlong lVar1;
  
  FUN_141ededd0();
  if (param_2 != '\0') {
    *(undefined2 *)(param_1 + 0x29e) = 0xffff;
  }
  if (((*(longlong **)(param_1 + 0x1d0) != (longlong *)0x0) &&
      (lVar1 = *(longlong *)(**(longlong **)(param_1 + 0x1d0) + 0x10), lVar1 != 0)) &&
     (*(longlong *)(lVar1 + 0x1f8) != 0)) {
    FUN_14157a710();
  }
  return;
}

