
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141727770(void)

{
  longlong *plVar1;
  ulonglong uVar2;
  
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uVar2 = _DAT_142e98bc8;
  if (plVar1 != (longlong *)0x0) {
    uVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
    if (((char)uVar2 != '\0') && ((longlong *)plVar1[2] != (longlong *)0x0)) {
      uVar2 = (**(code **)(*(longlong *)plVar1[2] + 0x48))();
      if (((char)uVar2 != '\0') && (uVar2 = plVar1[2], *(char *)(uVar2 + 8) == '\n')) {
        return CONCAT71((int7)(uVar2 >> 8),1);
      }
    }
  }
  return uVar2 & 0xffffffffffffff00;
}

