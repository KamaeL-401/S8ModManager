
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1413020a0(longlong param_1)

{
  short sVar1;
  int iVar2;
  longlong *plVar3;
  int iVar4;
  char cVar5;
  
  sVar1 = *(short *)(param_1 + 8);
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar3 != (longlong *)0x0) {
    cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3);
    if ((cVar5 != '\0') && ((ushort)(sVar1 - 1U) < 3)) {
      iVar2 = *(int *)(param_1 + 4);
      if (sVar1 == 1) {
        *(int *)(plVar3 + 0x60) = iVar2;
        return;
      }
      if (iVar2 != 0) {
        iVar4 = -iVar2;
        if (sVar1 != 3) {
          iVar4 = iVar2;
        }
        func_0x0001417103a0(plVar3,iVar4);
      }
    }
  }
  return;
}

