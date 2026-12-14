
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8fa10(longlong param_1)

{
  int *piVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  char cVar4;
  short *psVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  uint uVar10;
  ulonglong uVar11;
  short *psVar12;
  undefined1 *puVar13;
  ulonglong uVar14;
  int *piVar15;
  longlong unaff_GS_OFFSET;
  undefined8 *puStack_48;
  longlong lStack_40;
  longlong lStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0xfffffffffffffffe;
  piVar15 = (int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 4);
  psVar12 = (short *)(param_1 + 0x1646);
  uVar14 = 0;
  do {
    if (*piVar15 < _DAT_142e99204) goto LAB_141b8fc80;
    while( true ) {
      if ((psVar12 == (short *)0x0) || (psVar5 = psVar12, uVar11 = 0, *psVar12 == 0))
      goto LAB_141b8fbfa;
      do {
        psVar5 = psVar5 + 1;
        uVar10 = (int)uVar11 + 1;
        uVar11 = (ulonglong)uVar10;
      } while (*psVar5 != 0);
      if (uVar10 == 0) goto LAB_141b8fbfa;
      cVar4 = FUN_141c67f90();
      if (cVar4 != '\0') goto LAB_141b8fbe0;
      if ((*piVar15 < _DAT_142e98be8) && (FUN_141228924(&DAT_142e98be8), _DAT_142e98be8 == -1)) {
        _DAT_142e98bd8 = 0;
        _DAT_142e98be0 = 6;
        FUN_141228cf0(FUN_141fa7b80);
        FUN_1412288c4(&DAT_142e98be8);
      }
      if ((_DAT_142e98be0 == 4) || (lVar6 = FUN_14000f740(), *(uint *)(lVar6 + 8) < 2)) {
        plVar7 = (longlong *)FUN_14000f740();
        FUN_141d0f360(plVar7);
        FUN_141d0f2d0(plVar7);
        piVar1 = (int *)(*plVar7 + 0x1c0);
        FUN_1416291f0(*plVar7,0,piVar1);
        *(uint *)(plVar7 + 1) = 3 - (uint)(*piVar1 != 0);
      }
      lStack_38 = uVar14 * 0x100 + 0x1646 + param_1;
      puStack_48 = (undefined8 *)0x0;
      lStack_40 = 0;
      puVar8 = (undefined8 *)FUN_140010f60();
      puVar2 = (undefined8 *)puVar8[1];
      puStack_48 = puVar8;
      uVar9 = FUN_140013450();
      if (lStack_40 != 0xaaaaaaaaaaaaaa9) break;
      FUN_141227b78(&UNK_142575aa0);
LAB_141b8fc80:
      FUN_141228924(&DAT_142e99204);
      if (_DAT_142e99204 == -1) {
        FUN_141228cf0(&UNK_141fa7bf0);
        FUN_1412288c4(&DAT_142e99204);
      }
    }
    lStack_40 = lStack_40 + 1;
    puVar8[1] = uVar9;
    *puVar2 = uVar9;
    FUN_140596410(&puStack_48,lStack_40,0x37,0xe1);
    puVar8 = puStack_48;
    puVar2 = (undefined8 *)*puStack_48;
    *puStack_48 = puStack_48;
    puStack_48[1] = puStack_48;
    lStack_40 = 0;
    while (puVar2 != puVar8) {
      puVar3 = (undefined8 *)*puVar2;
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),puVar2);
      puVar2 = puVar3;
    }
    lVar6 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))();
LAB_141b8fbe0:
    puVar13 = (undefined1 *)(param_1 + 0x1646 + uVar14 * 0x100);
    for (lVar6 = 0x100; lVar6 != 0; lVar6 = lVar6 + -1) {
      *puVar13 = 0;
      puVar13 = puVar13 + 1;
    }
LAB_141b8fbfa:
    uVar10 = (int)uVar14 + 1;
    uVar14 = (ulonglong)uVar10;
    psVar12 = psVar12 + 0x80;
    if (4 < uVar10) {
      return;
    }
  } while( true );
}

