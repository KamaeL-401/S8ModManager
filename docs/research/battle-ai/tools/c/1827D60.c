
void FUN_141827d60(longlong param_1)

{
  longlong lVar1;
  
  if (((*(longlong *)(param_1 + 0x20) != 0) &&
      (lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x1d8), lVar1 != 0)) &&
     (*(int *)(lVar1 + 0x1c8) != 0)) {
    FUN_141697d10(lVar1,0);
  }
  *(undefined4 *)(param_1 + 0x28) = 0xb;
  return;
}

