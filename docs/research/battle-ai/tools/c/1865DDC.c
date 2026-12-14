
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1865DDC(void)

{
  short sVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong *plVar4;
  char cVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  longlong unaff_RSI;
  longlong in_stack_00000080;
  
  FUN_141895270();
  lVar7 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    FUN_141d08780(_DAT_142e99460);
    FUN_141d0be10(lVar7);
  }
  if (_DAT_142ea6858 == 0) {
    lVar7 = 0;
  }
  else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
    iVar6 = FUN_14125eb40();
    lVar7 = (longlong)iVar6;
  }
  else {
    QueryPerformanceCounter(&stack0x00000080);
    lVar7 = in_stack_00000080;
  }
  uVar2 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
  *(undefined1 *)(unaff_RSI + 0x28) = 1;
  *(ulonglong *)(unaff_RSI + 0x20) = (ulonglong)(lVar7 * 1000) / uVar2;
  FUN_141388f50(0x142edbb60,(ulonglong)(lVar7 * 1000) % uVar2);
  _DAT_142efd524 = 0;
  _DAT_142efd53c = 0;
  if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
    *(undefined1 *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x226) = 0;
  }
  plVar4 = _DAT_14350a4b8;
  plVar3 = *(longlong **)(**(longlong **)(unaff_RSI + 0x18) + 0x60);
  if ((((plVar3 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
      (lVar7 = plVar4[1], lVar7 != 0)) && (lVar8 = *(longlong *)(lVar7 + 0x1a0), lVar8 != 0)) {
    sVar1 = *(short *)((longlong)plVar3 + 0x2e);
    if (sVar1 != *(short *)(lVar8 + 0x1d4)) {
      FUN_14168c8b0();
      lVar8 = *(longlong *)(lVar7 + 0x1a0);
    }
    FUN_141693b50(lVar8,sVar1,1);
  }
  if (*(int *)((longlong)_DAT_14350a4b8 + 0x14) == 2) {
    FUN_14168ca70(_DAT_14350a4b8,1,2,0,1);
  }
  plVar4 = _DAT_14350a4b8;
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (((plVar3 != (longlong *)0x0) && (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')
      ) && ((lVar7 = *plVar4, lVar7 != 0 && (lVar8 = *(longlong *)(lVar7 + 0x1a0), lVar8 != 0)))) {
    sVar1 = *(short *)((longlong)plVar3 + 0x2e);
    if (sVar1 != *(short *)(lVar8 + 0x1d4)) {
      FUN_14168c8b0();
      lVar8 = *(longlong *)(lVar7 + 0x1a0);
    }
    FUN_141693b50(lVar8,sVar1,1);
  }
  if ((int)_DAT_14350a4b8[2] == 2) {
    FUN_14168ca70(_DAT_14350a4b8,0,0,0,1);
  }
  return;
}

