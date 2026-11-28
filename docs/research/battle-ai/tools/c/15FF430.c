
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415ff430(longlong param_1)

{
  int iVar1;
  
  if ((((*(longlong *)(param_1 + 0x1e0) != 0) &&
       (*(int *)(*(longlong *)(param_1 + 0x1e0) + 0x1c8) == 0)) &&
      (iVar1 = FUN_141ed1040(param_1 + 0xa8,_DAT_142115ab8), iVar1 == 0)) &&
     (((-1 < *(int *)(param_1 + 0x28c) &&
       (*(char *)(*(longlong *)(param_1 + 0x1e0) + 0x2b1) == '\0')) &&
      (*(uint *)(param_1 + 0x288) < 2)))) {
    FUN_141ed4880(param_1 + 0xa8,_DAT_142115ab8,0,_DAT_142756574);
    *(undefined4 *)(param_1 + 0x288) = 3;
  }
  return;
}

