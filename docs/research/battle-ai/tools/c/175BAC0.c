
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14175bac0(longlong *param_1,undefined1 param_2,undefined1 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  
  if ((param_1 != (longlong *)0x0) && (cVar1 = (**(code **)(*param_1 + 0x48))(), cVar1 != '\0')) {
    iVar2 = FUN_141796470(param_1,param_2,param_3,-param_4);
    FUN_1416f6290(param_1,-iVar2);
    cVar1 = (**(code **)(*param_1 + 0x48))(param_1);
    if ((cVar1 != '\0') && ((param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0) && (-iVar2 < 0)))) {
      iVar2 = (uint)*(ushort *)(_DAT_142e98bc8 + 0x5bc4) + iVar2;
      if (iVar2 < 0) {
        iVar2 = 0;
      }
      else if (0xffff < iVar2) {
        iVar2 = 0xffff;
      }
      *(short *)(_DAT_142e98bc8 + 0x5bc4) = (short)iVar2;
    }
  }
  return;
}

