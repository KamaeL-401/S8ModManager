
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14016e7a0(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  int iVar4;
  undefined2 auStackX_8 [4];
  
  lVar1 = *(longlong *)(param_1 + 8);
  lVar2 = *param_2;
  iVar4 = FUN_141ed1040(lVar1 + 0xa8,_DAT_142115b10);
  if (iVar4 == 0) {
    iVar4 = FUN_141ed1040(lVar1 + 0xa8,_DAT_142115b08);
    if ((((iVar4 == 0) && (lVar2 != 0)) && ((*(byte *)(lVar2 + 0x40) & 4) != 0)) &&
       (plVar3 = *(longlong **)(lVar1 + 0x268), plVar3 != (longlong *)0x0)) {
      auStackX_8[0] = *(undefined2 *)(lVar2 + 0x288);
      (**(code **)(*plVar3 + 0x10))(plVar3,auStackX_8);
    }
  }
  return;
}

