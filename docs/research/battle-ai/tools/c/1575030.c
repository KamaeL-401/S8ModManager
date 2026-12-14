
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141575030(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  
  FUN_141ed4880(param_1 + 0xa8,_DAT_142115740,0,_DAT_142756574);
  lVar1 = *(longlong *)(param_1 + 0x200);
  if (lVar1 != 0) {
    FUN_141ed4880(lVar1 + 0xa8,_DAT_1421159d8,0,_DAT_142756574);
    if (*(longlong *)(lVar1 + 0x1a8) != 0) {
      FUN_1415e3e10();
    }
    if (*(longlong *)(lVar1 + 0x1b0) != 0) {
      FUN_1415e3e10();
    }
  }
  if (*(longlong *)(param_1 + 0x218) != 0) {
    iVar2 = FUN_141ed1040(*(longlong *)(param_1 + 0x218) + 0xa8,_DAT_142116e58);
    if (iVar2 == 0) {
      FUN_14168ae60(*(undefined8 *)(param_1 + 0x218));
    }
  }
  if (*(longlong *)(param_1 + 0x1f8) != 0) {
    FUN_14157a7b0();
  }
  return;
}

