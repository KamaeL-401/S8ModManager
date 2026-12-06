
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141bd66a0(void)

{
  longlong *plVar1;
  char cVar2;
  undefined8 uVar3;
  
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar1 != (longlong *)0x0) {
    cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
    if (cVar2 != '\0') {
      uVar3 = FUN_14179ca10(plVar1);
      FUN_141825df0(uVar3);
      return 1;
    }
  }
  FUN_141825df0(0);
  return 1;
}

