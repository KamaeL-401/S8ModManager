
/* WARNING: Removing unreachable block (ram,0x00014189c572) */

int FUN_14189c540(longlong param_1)

{
  longlong lVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  cVar2 = FUN_14189be90();
  if (cVar2 != '\0') {
    iVar5 = 0;
    uVar4 = 0;
    do {
      lVar1 = param_1 + (ulonglong)uVar4 * 0x48;
      if ((((*(longlong **)(lVar1 + 0x30) != (longlong *)0x0) &&
           (cVar2 = (**(code **)(**(longlong **)(lVar1 + 0x30) + 0x48))(), cVar2 != '\0')) &&
          (*(longlong **)(lVar1 + 0x48) != (longlong *)0x0)) &&
         ((cVar2 = (**(code **)(**(longlong **)(lVar1 + 0x48) + 0x48))(), cVar2 != '\0' &&
          (0 < *(int *)(lVar1 + 0x58))))) {
        iVar3 = FUN_141898bf0(lVar1 + 0x30);
        iVar5 = iVar5 + iVar3;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 10);
    return iVar5;
  }
  return 0;
}

