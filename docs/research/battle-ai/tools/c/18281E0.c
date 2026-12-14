
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418281e0(longlong param_1)

{
  longlong *plVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  
  lVar4 = *(longlong *)(param_1 + 0x18);
  plVar1 = *(longlong **)
            (*(longlong *)(*(longlong *)(*(longlong *)(lVar4 + 0x130) + 0x60) + 0x10) + 0x1e8);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x50))();
    lVar4 = *(longlong *)(param_1 + 0x18);
  }
  FUN_141579340(*(undefined8 *)(*(longlong *)(*(longlong *)(lVar4 + 0x130) + 0x60) + 0x10));
  if ((*(char *)(param_1 + 0x2c) == '\0') &&
     (lVar4 = *(longlong *)
               (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 0x10),
     lVar4 != 0)) {
    if ((*(int *)(lVar4 + 0x248) != 0) &&
       (iVar2 = *(int *)(lVar4 + 0x248) + -1, *(int *)(lVar4 + 0x248) = iVar2, iVar2 == 0)) {
      if (*(char *)(lVar4 + 0x23e) != '\0') {
        if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0) {
          FUN_14168aec0(_DAT_14350a4b8,0,*(undefined8 *)(_DAT_142e98bc8 + 0xe0));
        }
        FUN_14168ca70(_DAT_14350a4b8,0,0,0,1);
      }
      if (*(char *)(lVar4 + 0x240) != '\0') {
        FUN_141d0be10(_DAT_142e99460);
      }
      plVar1 = *(longlong **)(lVar4 + 0x1f8);
      if ((plVar1 != (longlong *)0x0) && (*(char *)(lVar4 + 0x243) != '\0')) {
        (**(code **)(*plVar1 + 0x108))(plVar1,1);
      }
      if (*(char *)(lVar4 + 0x244) != '\0') {
        plVar1 = *(longlong **)(lVar4 + 0x200);
        if (plVar1 != (longlong *)0x0) {
          (**(code **)(*plVar1 + 0x108))(plVar1,1);
        }
        plVar1 = *(longlong **)(lVar4 + 0x208);
        if (plVar1 != (longlong *)0x0) {
          (**(code **)(*plVar1 + 0x108))(plVar1,1);
        }
        if (*(longlong *)(lVar4 + 0x218) != 0) {
          FUN_14168af10();
        }
      }
      lVar3 = FUN_14184ed70();
      if ((lVar3 != 0) && (*(char *)(lVar4 + 0x245) != '\0')) {
        *(undefined1 *)(lVar3 + 0x261) = 0;
        FUN_141611150(lVar3);
      }
      *(undefined8 *)(lVar4 + 0x23e) = 0;
      FUN_141ed4880(lVar4 + 0xa8,_UNK_142115720,0,_DAT_142756574);
      lVar3 = *(longlong *)(lVar4 + 0x200);
      if (lVar3 != 0) {
        FUN_1415ded30(lVar3);
        FUN_141ed4880(lVar3 + 0xa8,_UNK_1421159c8,0,_DAT_142756574);
        if (*(longlong *)(lVar3 + 0x1a8) != 0) {
          FUN_1415e3e10();
        }
        if (*(longlong *)(lVar3 + 0x1b0) != 0) {
          FUN_1415e3e10();
        }
      }
      if (*(longlong *)(lVar4 + 0x218) != 0) {
        iVar2 = FUN_141ed1040(*(longlong *)(lVar4 + 0x218) + 0xa8,_UNK_142116e48);
        if (iVar2 == 0) {
          FUN_14168af10(*(undefined8 *)(lVar4 + 0x218));
        }
      }
      if (*(longlong *)(lVar4 + 0x1f8) != 0) {
        FUN_14157a7b0();
      }
      return;
    }
    return;
  }
  return;
}

