
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141861dd0(void)

{
  longlong *plVar1;
  longlong lVar2;
  undefined4 uVar3;
  int iVar4;
  
  FUN_14168ca70(_DAT_14350a4b8,0,0,0,1);
  FUN_14168ca70(_DAT_14350a4b8,1,2,0,1);
  plVar1 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x108))(plVar1,0);
  }
  plVar1 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x108))(plVar1,0);
  }
  lVar2 = _DAT_142e99460;
  plVar1 = *(longlong **)(_DAT_142e99460 + 0x28);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x108))(plVar1,1);
    lVar2 = *(longlong *)(lVar2 + 0x28);
    if (lVar2 != 0) {
      iVar4 = FUN_141ed1040(lVar2 + 0xa8,_UNK_142116c48);
      if (iVar4 == 0) {
        iVar4 = FUN_141ed1040(lVar2 + 0xa8,_UNK_142116c50);
        if (iVar4 == 0) {
          FUN_141ede800(lVar2);
          *(undefined1 *)(lVar2 + 0x299) = 0;
          FUN_141ede560(lVar2,1);
          uVar3 = _UNK_142756574;
          FUN_141ed4990(lVar2 + 0xa8,0,_UNK_142116c48,0,_UNK_142756574,1,1);
          FUN_141ed4990(lVar2 + 0xa8,0,_UNK_142116c50,1,uVar3,1,1);
          FUN_141639fb0(lVar2);
        }
      }
    }
  }
  return;
}

