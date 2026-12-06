
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141875a70(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  longlong lVar7;
  longlong lVar8;
  longlong *plVar9;
  uint uVar10;
  undefined *puStack_68;
  longlong lStack_60;
  undefined **ppuStack_30;
  
  if (*(int *)(param_1 + 8) == 0) {
    *(undefined4 *)(param_1 + 8) = 1;
    lVar7 = FUN_14000f0b0();
    lVar7 = *(longlong *)(lVar7 + 0x48);
    *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(param_1 + 0x18);
    puStack_68 = &UNK_142699e00;
    ppuStack_30 = &puStack_68;
    *(undefined8 *)(param_1 + 0x20) = *(undefined8 *)(param_1 + 0x10);
    lStack_60 = lVar7;
    uVar6 = FUN_14000f0b0();
    FUN_1405dd400(uVar6);
    if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
      plVar9 = (longlong *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x1a0);
      lVar8 = 2;
      do {
        lVar1 = *plVar9;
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
        plVar9 = plVar9 + 1;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
    }
    lVar7 = *(longlong *)(lVar7 + 0x50);
    if (lVar7 != 0) {
      LOCK();
      *(undefined4 *)(lVar7 + 0x70) = 1;
      UNLOCK();
      SetEvent(*(undefined8 *)(lVar7 + 0x60));
      WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar7 + 8) + 0x20),0xffffffff);
    }
  }
  else if (*(int *)(param_1 + 8) == 1) {
    if (((*(int *)(param_1 + 0x40) == 0) && (*(longlong **)(param_1 + 0x48) != (longlong *)0x0)) &&
       (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x48) + 0x48))(), cVar4 != '\0')) {
      if (*(char *)(*(longlong *)(param_1 + 0x48) + 0xe) == '\x19') {
        uVar10 = (uint)*(ushort *)(_DAT_142e98bc8 + 0xf8);
        FUN_141720240(0x142c64650);
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)(param_1 + 0x18) + 8);
        _DAT_142c65d74 = uVar10 - 1;
        _DAT_142c65d78 = 0;
        _DAT_142c65d80 = 0;
        _DAT_142c65d70 = uVar10;
        uVar6 = FUN_14171cec0(0x142c64650,0x27118);
        iVar5 = FUN_140016710(uVar6,0x4d0,0x4ac,0,0x7fffffff,0);
        if (iVar5 == 0) {
          *(undefined4 *)(param_1 + 0x40) = 0x7fffffff;
          *(undefined4 *)(param_1 + 8) = 0;
          return;
        }
      }
      FUN_141857f70(*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),
                    *(undefined8 *)(param_1 + 0x48));
    }
    *(undefined4 *)(param_1 + 8) = 2;
    return;
  }
  return;
}

