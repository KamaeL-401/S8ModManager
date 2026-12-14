
void FUN_14168bb50(longlong param_1,uint param_2,short param_3)

{
  longlong lVar1;
  longlong lVar2;
  
  if (((param_2 < 2) && (lVar1 = *(longlong *)(param_1 + (longlong)(int)param_2 * 8), lVar1 != 0))
     && (lVar2 = *(longlong *)(lVar1 + 0x1a0), lVar2 != 0)) {
    if (param_3 != *(short *)(lVar2 + 0x1d4)) {
      FUN_14168c8b0();
      lVar2 = *(longlong *)(lVar1 + 0x1a0);
    }
    FUN_141693b50(lVar2,param_3,1);
  }
  return;
}

