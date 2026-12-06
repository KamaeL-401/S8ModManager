
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1417b0580(longlong *param_1)

{
  char cVar1;
  
  if (param_1 != (longlong *)0x0) {
    cVar1 = (**(code **)(*param_1 + 0x48))();
    if (cVar1 != '\0') {
      return param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
    }
  }
  return false;
}

