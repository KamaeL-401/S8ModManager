
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141865bc0(longlong param_1)

{
  short sVar1;
  longlong *plVar2;
  ulonglong uVar3;
  longlong lVar4;
  undefined1 uVar5;
  char cVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong *plVar10;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  ushort *puVar14;
  longlong lStackX_8;
  longlong lStackX_10;
  longlong *plStackX_18;
  longlong lStackX_20;
  
  plVar10 = (longlong *)(**(longlong **)(param_1 + 0x18) + 0x58);
  lVar13 = *plVar10;
  lVar9 = *(longlong *)(lVar13 + 0x20);
  lStackX_8 = param_1;
  plStackX_18 = plVar10;
  lStackX_20 = lVar13;
  if (lVar9 != 0) {
    if (*(longlong *)(lVar9 + 0x1b0) != 0) {
      FUN_141886ab0(*(longlong *)(lVar9 + 0x1b0),
                    *(undefined8 *)(**(longlong **)(**(longlong **)(lVar9 + 0x1a0) + 8) + 0x60));
    }
    FUN_14187a250(lVar9);
    lVar4 = _DAT_142e99460;
    if (_DAT_142e99460 != 0) {
      uVar8 = FUN_1417f4470();
      lStackX_10 = FUN_140014490(uVar8);
      uVar11 = 0;
      puVar14 = (ushort *)(lVar4 + 0x50);
      lVar12 = 0x1d8;
      do {
        if (*puVar14 < 0xa6) {
          uVar5 = func_0x0001418768b0(lVar9,*puVar14,&lStackX_10);
          lVar13 = *(longlong *)(lVar4 + 0x10);
          if (lVar13 != 0) {
            plVar10 = (longlong *)(lVar13 + 0x1a0);
            lVar13 = 2;
            do {
              if ((*plVar10 != 0) &&
                 (plVar2 = *(longlong **)(lVar12 + *plVar10), plVar2 != (longlong *)0x0)) {
                (**(code **)(*plVar2 + 0x110))(plVar2,uVar5);
              }
              plVar10 = plVar10 + 1;
              lVar13 = lVar13 + -1;
            } while (lVar13 != 0);
          }
        }
        uVar11 = uVar11 + 1;
        puVar14 = puVar14 + 1;
        lVar12 = lVar12 + 8;
        plVar10 = plStackX_18;
        lVar13 = lStackX_20;
        param_1 = lStackX_8;
      } while (uVar11 < 7);
    }
  }
  lVar9 = *plVar10;
  plVar10 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60);
  if ((plVar10 == (longlong *)0x0) ||
     (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 == '\0')) {
    uVar8 = 0;
  }
  else if ((((longlong *)plVar10[2] == (longlong *)0x0) ||
           (cVar6 = (**(code **)(*(longlong *)plVar10[2] + 0x48))(), cVar6 == '\0')) ||
          (*(char *)(plVar10[2] + 8) != '\x01')) {
    if (((longlong *)plVar10[3] == (longlong *)0x0) ||
       (cVar6 = (**(code **)(*(longlong *)plVar10[3] + 0x48))(), cVar6 == '\0')) {
      uVar8 = 6;
    }
    else {
      uVar8 = 5;
    }
  }
  else {
    uVar8 = 4;
  }
  FUN_141875450(lVar9 + 0x58,uVar8);
  *(undefined8 *)(_DAT_142e98bc8 + 0x7268) = *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x60)
  ;
  lVar9 = *(longlong *)(lVar13 + 0x20);
  if ((lVar9 != 0) && (plVar10 = *(longlong **)(lVar9 + 0x1b0), plVar10 != (longlong *)0x0)) {
    (**(code **)(*plVar10 + 0x108))(plVar10);
    lVar9 = *(longlong *)(lVar13 + 0x20);
  }
  if (lVar9 != 0) {
    FUN_141895270();
  }
  lVar13 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    FUN_141d08780(_DAT_142e99460);
    FUN_141d0be10(lVar13);
  }
  if (_DAT_142ea6858 == 0) {
    lVar13 = 0;
  }
  else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
    iVar7 = FUN_14125eb40();
    lVar13 = (longlong)iVar7;
  }
  else {
    QueryPerformanceCounter(&lStackX_8);
    lVar13 = lStackX_8;
  }
  uVar3 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
  *(undefined1 *)(param_1 + 0x28) = 1;
  *(ulonglong *)(param_1 + 0x20) = (ulonglong)(lVar13 * 1000) / uVar3;
  FUN_141388f50(0x142edbb60,(ulonglong)(lVar13 * 1000) % uVar3);
  _DAT_142efd524 = 0;
  _DAT_142efd53c = 0;
  if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
    *(undefined1 *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x226) = 0;
  }
  plVar2 = _DAT_14350a4b8;
  plVar10 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60);
  if ((((plVar10 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 != '\0')) &&
      (lVar13 = plVar2[1], lVar13 != 0)) && (lVar9 = *(longlong *)(lVar13 + 0x1a0), lVar9 != 0)) {
    sVar1 = *(short *)((longlong)plVar10 + 0x2e);
    if (sVar1 != *(short *)(lVar9 + 0x1d4)) {
      FUN_14168c8b0();
      lVar9 = *(longlong *)(lVar13 + 0x1a0);
    }
    FUN_141693b50(lVar9,sVar1,1);
  }
  if (*(int *)((longlong)_DAT_14350a4b8 + 0x14) == 2) {
    FUN_14168ca70(_DAT_14350a4b8,1,2,0,1);
  }
  plVar2 = _DAT_14350a4b8;
  plVar10 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (((plVar10 != (longlong *)0x0) &&
      (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 != '\0')) &&
     ((lVar13 = *plVar2, lVar13 != 0 && (lVar9 = *(longlong *)(lVar13 + 0x1a0), lVar9 != 0)))) {
    sVar1 = *(short *)((longlong)plVar10 + 0x2e);
    if (sVar1 != *(short *)(lVar9 + 0x1d4)) {
      FUN_14168c8b0();
      lVar9 = *(longlong *)(lVar13 + 0x1a0);
    }
    FUN_141693b50(lVar9,sVar1,1);
  }
  if ((int)_DAT_14350a4b8[2] == 2) {
    FUN_14168ca70(_DAT_14350a4b8,0,0,0,1);
  }
  return;
}

