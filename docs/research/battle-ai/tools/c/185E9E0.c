
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14185e9e0(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  
  plVar5 = *(longlong **)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x20);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x108))(plVar5,0);
  }
  FUN_14168ca70(_DAT_14350a4b8,0,1,0,1);
  FUN_14168ca70(_DAT_14350a4b8,1,3,0,1);
  if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
    FUN_14163a170(*(longlong *)(_DAT_142e99460 + 0x28));
  }
  plVar5 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x108))(plVar5,0);
  }
  plVar5 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x108))(plVar5,0);
  }
  FUN_141d0bcc0(_DAT_142e99460,0);
  if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
    plVar5 = (longlong *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x1a0);
    lVar4 = 2;
    do {
      lVar1 = *plVar5;
      plVar2 = *(longlong **)(lVar1 + 0x248);
      if (plVar2 != (longlong *)0x0) {
        (**(code **)(*plVar2 + 0x240))(plVar2,_DAT_142c0a268);
        (**(code **)(**(longlong **)(lVar1 + 0x248) + 0x108))(*(longlong **)(lVar1 + 0x248),0);
        lVar3 = *(longlong *)(lVar1 + 0x250);
        plVar2 = *(longlong **)(lVar3 + 0x10);
        if (plVar2 != (longlong *)0x0) {
          (**(code **)(*plVar2 + 0x108))(plVar2,0);
        }
        *(undefined8 *)(lVar3 + 8) = 0;
      }
      plVar2 = *(longlong **)(lVar1 + 600);
      if (plVar2 != (longlong *)0x0) {
        (**(code **)(*plVar2 + 0x240))(plVar2,_DAT_142c0a268);
        (**(code **)(**(longlong **)(lVar1 + 600) + 0x108))(*(longlong **)(lVar1 + 600),0);
        lVar1 = *(longlong *)(lVar1 + 0x260);
        plVar2 = *(longlong **)(lVar1 + 0x10);
        if (plVar2 != (longlong *)0x0) {
          (**(code **)(*plVar2 + 0x108))(plVar2,0);
        }
        *(undefined8 *)(lVar1 + 8) = 0;
      }
      plVar5 = plVar5 + 1;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
  }
  return;
}

