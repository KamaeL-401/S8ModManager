
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_14168b610(longlong param_1,uint param_2,char param_3)

{
  longlong *plVar1;
  undefined8 uVar2;
  longlong lVar3;
  longlong *plVar4;
  
  if (param_2 < 0x12) {
    lVar3 = *(longlong *)(param_1 + 0x1a0);
    if ((*(byte *)(lVar3 + 0x1d0) & 1) != 0) {
      uVar2 = func_0x000141660f50(lVar3);
      FUN_141ed1830(lVar3 + 0xa8,uVar2,0);
      *(uint *)(lVar3 + 0x1d0) = *(uint *)(lVar3 + 0x1d0) & 0xfffffffe;
      lVar3 = *(longlong *)(param_1 + 0x1a0);
    }
    FUN_141ed6fd0(lVar3,_DAT_142116f70);
    uVar2 = (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x160))();
    FUN_140aaa390(uVar2,0,0);
    *(undefined1 *)(param_1 + 0x1bc) = 1;
    uVar2 = func_0x000141638d70();
    FUN_141ed4880(param_1 + 0xa8,uVar2,0,_DAT_142756574);
    if (param_3 != '\0') {
      uVar2 = 0x115;
      if ((&UNK_1420073c0)[(int)param_2] == '\0') {
        uVar2 = 0x114;
      }
      FUN_141565f40(_DAT_142e99738 + 0x140,uVar2,0,0,1);
    }
    if (*(int *)(param_1 + 0x1b8) == 0) {
      plVar4 = *(longlong **)(param_1 + 0x1a8);
    }
    else {
      plVar4 = *(longlong **)(param_1 + 0x1b0);
    }
    if (plVar4 != (longlong *)0x0) {
      plVar1 = *(longlong **)(param_1 + 0x1a8);
      if (plVar1 != plVar4) {
        (**(code **)(*plVar1 + 0x108))(plVar1,0);
      }
      plVar1 = *(longlong **)(param_1 + 0x1b0);
      if (plVar1 != plVar4) {
        (**(code **)(*plVar1 + 0x108))(plVar1,0);
      }
      switch(param_2) {
      case 0:
      case 2:
      case 10:
      case 0xc:
        FUN_141637ea0(plVar4);
        break;
      case 1:
      case 3:
      case 5:
      case 0xb:
      case 0xd:
      case 0xf:
      case 0x11:
        FUN_141637e10(plVar4);
        break;
      case 4:
      case 0xe:
      case 0x10:
        FUN_141637d50(plVar4);
      }
    }
  }
  return;
}

