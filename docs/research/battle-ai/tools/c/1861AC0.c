
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141861ac0(longlong param_1)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong lVar5;
  char cVar6;
  undefined8 uVar7;
  longlong lVar8;
  longlong *plVar9;
  
  puVar1 = *(ulonglong **)(param_1 + 0x18);
  uVar2 = *puVar1;
  uVar7 = 0;
  lVar8 = *(longlong *)(uVar2 + 0x58);
  if (*(char *)(uVar2 + 0x72) != '\0') {
    *(undefined8 *)(_DAT_142e98bc8 + 0x7268) = *(undefined8 *)(uVar2 + 0x60);
    lVar3 = *(longlong *)(uVar2 + 0x58);
    plVar9 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60);
    if ((plVar9 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar6 != '\0')) {
      if (((longlong *)plVar9[2] == (longlong *)0x0) ||
         ((cVar6 = (**(code **)(*(longlong *)plVar9[2] + 0x48))(), cVar6 == '\0' ||
          (*(char *)(plVar9[2] + 8) != '\x01')))) {
        if (((longlong *)plVar9[3] == (longlong *)0x0) ||
           (cVar6 = (**(code **)(*(longlong *)plVar9[3] + 0x48))(), cVar6 == '\0')) {
          uVar7 = 6;
        }
        else {
          uVar7 = 5;
        }
      }
      else {
        uVar7 = 4;
      }
    }
    FUN_141875450(lVar3 + 0x58,uVar7);
  }
  plVar9 = *(longlong **)(lVar8 + 0x20);
  if (plVar9 != (longlong *)0x0) {
    (**(code **)(*plVar9 + 0x108))(plVar9,0);
  }
  FUN_14168ca70(_DAT_14350a4b8,0,1,0,1);
  FUN_14168ca70(_DAT_14350a4b8,1,3,0,1);
  if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
    FUN_14163a170(*(longlong *)(_DAT_142e99460 + 0x28));
  }
  plVar9 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar9 != (longlong *)0x0) {
    (**(code **)(*plVar9 + 0x108))(plVar9,0);
  }
  plVar9 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar9 != (longlong *)0x0) {
    (**(code **)(*plVar9 + 0x108))(plVar9,0);
  }
  FUN_141d0bcc0(_DAT_142e99460,0);
  if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
    plVar9 = (longlong *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x1a0);
    lVar8 = 2;
    do {
      lVar3 = *plVar9;
      plVar4 = *(longlong **)(lVar3 + 0x248);
      if (plVar4 != (longlong *)0x0) {
        (**(code **)(*plVar4 + 0x240))(plVar4,_DAT_142c0a268);
        (**(code **)(**(longlong **)(lVar3 + 0x248) + 0x108))(*(longlong **)(lVar3 + 0x248),0);
        lVar5 = *(longlong *)(lVar3 + 0x250);
        plVar4 = *(longlong **)(lVar5 + 0x10);
        if (plVar4 != (longlong *)0x0) {
          (**(code **)(*plVar4 + 0x108))(plVar4,0);
        }
        *(undefined8 *)(lVar5 + 8) = 0;
      }
      plVar4 = *(longlong **)(lVar3 + 600);
      if (plVar4 != (longlong *)0x0) {
        (**(code **)(*plVar4 + 0x240))(plVar4,_DAT_142c0a268);
        (**(code **)(**(longlong **)(lVar3 + 600) + 0x108))(*(longlong **)(lVar3 + 600),0);
        lVar3 = *(longlong *)(lVar3 + 0x260);
        plVar4 = *(longlong **)(lVar3 + 0x10);
        if (plVar4 != (longlong *)0x0) {
          (**(code **)(*plVar4 + 0x108))(plVar4,0);
        }
        *(undefined8 *)(lVar3 + 8) = 0;
      }
      plVar9 = plVar9 + 1;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  FUN_141388c90(0x142edbb60);
  uVar2 = *puVar1;
  plVar9 = *(longlong **)(uVar2 + 0x60);
  *(longlong **)(param_1 + 0x28) = plVar9;
  if (plVar9 != (longlong *)0x0) {
    cVar6 = (**(code **)(*plVar9 + 0x48))();
    *(uint *)(param_1 + 0x20) = 2 - (uint)(cVar6 != '\0');
    return (ulonglong)(byte)-cVar6;
  }
  *(undefined4 *)(param_1 + 0x20) = 2;
  return uVar2;
}

