
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1BC6548(void)

{
  longlong *plVar1;
  char cVar2;
  undefined8 uVar3;
  longlong unaff_RBX;
  
  plVar1 = *(longlong **)(unaff_RBX + 0x10);
  if (plVar1 != (longlong *)0x0) {
    cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
    if ((cVar2 != '\0') && (2 < (byte)((char)plVar1[1] - 0xcU))) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(unaff_RBX + 8);
      _DAT_142c6719a = 0;
      uVar3 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35b92);
      FUN_14064dd30(uVar3,0,0);
    }
  }
  return;
}

