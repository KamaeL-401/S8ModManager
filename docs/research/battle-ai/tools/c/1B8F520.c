
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8f520(longlong param_1)

{
  int *piVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  short *psVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  longlong lVar8;
  int iVar9;
  undefined1 *puVar10;
  ulonglong uVar11;
  uint uVar12;
  short *psVar13;
  int *piVar14;
  longlong unaff_GS_OFFSET;
  undefined8 *puStack_48;
  longlong lStack_40;
  undefined1 *puStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0xfffffffffffffffe;
  uVar11 = 0;
  piVar14 = (int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 4);
  psVar13 = (short *)(param_1 + 0x1b46);
  do {
    if (*piVar14 < _DAT_142e99204) goto LAB_141b8f7c5;
LAB_141b8f57f:
    if ((psVar13 == (short *)0x0) || (psVar5 = psVar13, iVar9 = 0, *psVar13 == 0))
    goto LAB_141b8f73f;
    do {
      psVar5 = psVar5 + 1;
      iVar9 = iVar9 + 1;
    } while (*psVar5 != 0);
    if (iVar9 == 0) goto LAB_141b8f73f;
    if ((*piVar14 < _DAT_142e98be8) && (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
      _DAT_142e98bd8 = 0;
      _DAT_142e98be0 = 6;
      FUN_141228cf0(FUN_141fa7b80);
      FUN_1412288c4(&DAT_142e98be8);
    }
    if (_DAT_142e98be0 == 4) {
LAB_141b8f5e2:
      if ((*piVar14 < _DAT_142e98be8) && (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
        _DAT_142e98bd8 = 0;
        _DAT_142e98be0 = 6;
        FUN_141228cf0(FUN_141fa7b80);
        FUN_1412288c4(&DAT_142e98be8);
      }
      FUN_141d0f360(&DAT_142e98bd8);
      if ((1 < *(int *)(_DAT_142e98bd8 + 0x150)) &&
         (plVar2 = *(longlong **)(*(longlong *)(_DAT_142e98bd8 + 0x148) + 8), iVar9 = 0,
         plVar2 != (longlong *)0x0)) {
        do {
          (**(code **)(*plVar2 + 0x20))(plVar2,iVar9,0xff000000);
          iVar9 = iVar9 + 1;
        } while (iVar9 < 4);
      }
      piVar1 = (int *)(_DAT_142e98bd8 + 0x1c0);
      FUN_1416291f0(_DAT_142e98bd8,0,piVar1);
      _DAT_142e98be0 = 3 - (*piVar1 != 0);
    }
    else {
      if ((*piVar14 < _DAT_142e98be8) && (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
        _DAT_142e98bd8 = 0;
        _DAT_142e98be0 = 6;
        FUN_141228cf0(FUN_141fa7b80);
        FUN_1412288c4(&DAT_142e98be8);
      }
      if (_DAT_142e98be0 < 2) goto LAB_141b8f5e2;
    }
    puVar10 = (undefined1 *)(param_1 + 0x1b46 + uVar11 * 0x100);
    puStack_48 = (undefined8 *)0x0;
    lStack_40 = 0;
    puStack_38 = puVar10;
    puVar6 = (undefined8 *)FUN_140010f60();
    puVar3 = (undefined8 *)puVar6[1];
    puStack_48 = puVar6;
    uVar7 = FUN_140013450();
    if (lStack_40 == 0xaaaaaaaaaaaaaa9) {
      FUN_141227b78(&UNK_142575aa0);
LAB_141b8f7c5:
      FUN_141228924(&DAT_142e99204);
      if (_DAT_142e99204 == -1) {
        FUN_141228cf0(&UNK_141fa7bf0);
        FUN_1412288c4(&DAT_142e99204);
      }
      goto LAB_141b8f57f;
    }
    lStack_40 = lStack_40 + 1;
    puVar6[1] = uVar7;
    *puVar3 = uVar7;
    FUN_14000f990(&puStack_48,0);
    puVar6 = puStack_48;
    puVar3 = (undefined8 *)*puStack_48;
    *puStack_48 = puStack_48;
    puStack_48[1] = puStack_48;
    lStack_40 = 0;
    while (puVar3 != puVar6) {
      puVar4 = (undefined8 *)*puVar3;
      lVar8 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),puVar3);
      puVar3 = puVar4;
    }
    lVar8 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))();
    for (lVar8 = 0x100; lVar8 != 0; lVar8 = lVar8 + -1) {
      *puVar10 = 0;
      puVar10 = puVar10 + 1;
    }
LAB_141b8f73f:
    uVar12 = (int)uVar11 + 1;
    uVar11 = (ulonglong)uVar12;
    psVar13 = psVar13 + 0x80;
    if (4 < uVar12) {
      return;
    }
  } while( true );
}

