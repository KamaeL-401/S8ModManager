
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141866530(longlong param_1)

{
  short sVar1;
  longlong *plVar2;
  undefined8 uVar3;
  char cVar4;
  ushort uVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  ulonglong in_stack_ffffffffffffffd8;
  char in_stack_ffffffffffffffe8;
  
  plVar8 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60);
  FUN_14175e8b0(&stack0xffffffffffffffe8,*(undefined8 *)(_DAT_142e98bc8 + 0xe0),plVar8,0,
                in_stack_ffffffffffffffd8 & 0xffffffffffffff00);
  if (plVar8 != (longlong *)0x0) {
    cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
    if ((cVar4 != '\0') && ((*(uint *)(plVar8 + 100) & 0x800) != 0)) goto LAB_1418665c0;
  }
  lVar7 = _DAT_142e98bc8;
  if (in_stack_ffffffffffffffe8 == '\0') {
    uVar5 = FUN_141746d50(plVar8);
    if ((ushort)(uVar5 - 1) < 0x1450) {
      plVar8 = *(longlong **)(lVar7 + 0x21bdf0 + (ulonglong)uVar5 * 8);
    }
    else {
      plVar8 = (longlong *)0x0;
    }
  }
LAB_1418665c0:
  plVar2 = _DAT_14350a4b8;
  if (plVar8 != (longlong *)0x0) {
    cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
    if (((cVar4 != '\0') && (lVar7 = plVar2[1], lVar7 != 0)) &&
       (lVar6 = *(longlong *)(lVar7 + 0x1a0), lVar6 != 0)) {
      sVar1 = *(short *)((longlong)plVar8 + 0x2e);
      if (sVar1 != *(short *)(lVar6 + 0x1d4)) {
        FUN_14168c8b0();
        lVar6 = *(longlong *)(lVar7 + 0x1a0);
      }
      FUN_141693b50(lVar6,sVar1,1);
    }
  }
  plVar8 = _DAT_14350a4b8;
  uVar3 = _DAT_142c0a268;
  if (_DAT_14350a4b8[1] != 0) {
    *(undefined4 *)(_DAT_14350a4b8[1] + 0x1b8) = 0;
    lVar7 = plVar8[1];
    if (*(int *)(lVar7 + 0x1b8) == 0) {
      lVar7 = *(longlong *)(lVar7 + 0x1a8);
    }
    else {
      lVar7 = *(longlong *)(lVar7 + 0x1b0);
    }
    if (lVar7 != 0) {
      FUN_141637fb0(lVar7,uVar3);
    }
  }
  FUN_14168ca70(_DAT_14350a4b8,1,2,0,1);
  plVar2 = _DAT_14350a4b8;
  plVar8 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar8 != (longlong *)0x0) {
    cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
    if (((cVar4 != '\0') && (lVar7 = *plVar2, lVar7 != 0)) &&
       (lVar6 = *(longlong *)(lVar7 + 0x1a0), lVar6 != 0)) {
      sVar1 = *(short *)((longlong)plVar8 + 0x2e);
      if (sVar1 != *(short *)(lVar6 + 0x1d4)) {
        FUN_14168c8b0();
        lVar6 = *(longlong *)(lVar7 + 0x1a0);
      }
      FUN_141693b50(lVar6,sVar1,1);
    }
  }
  FUN_14168ca70(_DAT_14350a4b8,0,0,0,1);
  plVar8 = *(longlong **)(param_1 + 0x10);
  cVar4 = (**(code **)(*plVar8 + 0x18))();
  if (cVar4 != '\0') {
    *(undefined1 *)(plVar8 + 7) = 1;
    if (plVar8[6] != 0) {
      *(undefined4 *)((longlong)plVar8 + 0x3c) = 3;
      plVar2 = (longlong *)plVar8[6];
      plVar8[6] = 0;
      (**(code **)(*plVar2 + 0x18))(plVar2);
      FUN_1400ecd10(plVar8 + 1,plVar2);
      *(undefined4 *)((longlong)plVar8 + 0x3c) = 0;
    }
    lVar6 = (**(code **)(*plVar8 + 0x10))(plVar8,3);
    lVar7 = plVar8[6];
    plVar8[6] = lVar6;
    if (lVar7 != 0) {
      FUN_1400ecd10();
    }
    if ((longlong *)plVar8[6] != (longlong *)0x0) {
      (**(code **)(*(longlong *)plVar8[6] + 8))();
    }
    *(undefined1 *)(plVar8 + 7) = 0;
  }
  return;
}

