
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141ef4d40(longlong param_1,int param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  byte bVar3;
  ulonglong uVar4;
  int *piVar5;
  
  lVar2 = *(longlong *)(param_1 + 0x18);
  iVar1 = *(int *)(lVar2 + 8);
  if ((param_2 < iVar1) || (*(int *)(lVar2 + 0xc) + iVar1 <= param_2)) {
    return 1;
  }
  if (*(int *)(*(longlong *)(lVar2 + 0x10) + (longlong)(param_2 - iVar1) * 4) == 0) {
    uVar4 = FUN_141eeac20(_DAT_142ea6838,param_2,param_3,0);
    piVar5 = (int *)(*(longlong *)(lVar2 + 0x10) + (longlong)(param_2 - *(int *)(lVar2 + 8)) * 4);
    *piVar5 = *piVar5 + 1;
    return uVar4;
  }
  piVar5 = (int *)FUN_141ee4fd0((longlong)(param_2 - iVar1),param_2);
  if ((piVar5 != (int *)0x0) && (*piVar5 - 0x2eU < 0x19)) {
    bVar3 = func_0x000141ee8ae0(*(undefined8 *)(_DAT_142ea6838 + 0x40),*piVar5,param_2);
    piVar5 = (int *)(*(longlong *)(lVar2 + 0x10) + (longlong)(param_2 - *(int *)(lVar2 + 8)) * 4);
    *piVar5 = *piVar5 + 1;
    return (ulonglong)((uint)bVar3 * 2);
  }
  piVar5 = (int *)(*(longlong *)(lVar2 + 0x10) + (longlong)(param_2 - *(int *)(lVar2 + 8)) * 4);
  *piVar5 = *piVar5 + 1;
  return 0;
}

