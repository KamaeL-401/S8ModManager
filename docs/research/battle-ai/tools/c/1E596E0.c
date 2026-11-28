
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141e596e0(longlong *param_1)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  
  lVar3 = 0x70;
  if (*(char *)(_DAT_142e98bc8 + 0x1ee030) == '\0') {
    lVar3 = 0x118;
  }
  plVar1 = *(longlong **)(lVar3 + 0x1edea0 + _DAT_142e98bc8);
  if ((plVar1 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar1 + 0x48))(), cVar2 != '\0')) {
    if ((param_1 != (longlong *)0x0) &&
       (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) {
      return 0;
    }
    return 1;
  }
  return 0;
}

