
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ef56f0(longlong param_1)

{
  longlong *plVar1;
  int iVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  longlong lVar7;
  int *piVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 uStackX_8;
  
  puVar4 = *(undefined8 **)(param_1 + 8);
  plVar1 = (longlong *)(param_1 + 8);
  puVar5 = (undefined8 *)*puVar4;
  lVar7 = _DAT_142ea6838;
  do {
    if (puVar5 == puVar4) {
      plVar3 = (longlong *)*plVar1;
      plVar10 = (longlong *)*plVar3;
      *plVar3 = (longlong)plVar3;
      *(longlong *)(*plVar1 + 8) = *plVar1;
      *(undefined8 *)(param_1 + 0x10) = 0;
      if (plVar10 != (longlong *)*plVar1) {
        do {
          plVar3 = (longlong *)*plVar10;
          lVar7 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),plVar10);
          plVar10 = plVar3;
        } while (plVar3 != (longlong *)*plVar1);
      }
      return;
    }
    lVar9 = 0;
    iVar2 = *(int *)(puVar5 + 2);
    if (0 < (longlong)*(int *)(lVar7 + 0x30)) {
      piVar8 = (int *)0x1434f7330;
      do {
        if (*piVar8 == iVar2) {
          if ((piVar8[0x5e] == 0) && ((piVar8[10] != 0 || (piVar8[0x62] != 0)))) goto LAB_141ef57a1;
          break;
        }
        lVar9 = lVar9 + 1;
        piVar8 = piVar8 + 100;
      } while (lVar9 < *(int *)(lVar7 + 0x30));
    }
    lVar9 = *(longlong *)(lVar7 + 0x18);
    uVar6 = (ulonglong)uStackX_8 >> 0x20;
    uStackX_8 = CONCAT44((int)uVar6,iVar2);
    piVar8 = *(int **)(lVar9 + 0x20);
    if (*(int **)(lVar9 + 0x28) == piVar8) {
      FUN_1400342b0(lVar9 + 0x18,piVar8,&uStackX_8);
      lVar7 = _DAT_142ea6838;
    }
    else {
      *piVar8 = iVar2;
      *(longlong *)(lVar9 + 0x20) = *(longlong *)(lVar9 + 0x20) + 4;
    }
LAB_141ef57a1:
    puVar5 = (undefined8 *)*puVar5;
  } while( true );
}

