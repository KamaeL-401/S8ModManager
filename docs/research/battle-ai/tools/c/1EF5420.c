
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141ef5420(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  bool bVar8;
  int *piVar9;
  ulonglong uVar10;
  
  puVar3 = *(undefined8 **)(param_1 + 8);
  puVar4 = (undefined8 *)*puVar3;
  lVar7 = _DAT_142ea6838;
  do {
    if (puVar4 == puVar3) {
      _DAT_142ea6838 = lVar7;
      return 1;
    }
    iVar2 = *(int *)(puVar4 + 2);
    lVar5 = *(longlong *)(lVar7 + 0x40);
    _DAT_142ea6838 = lVar7;
    piVar9 = (int *)FUN_141ee4fd0(param_1,iVar2);
    if (piVar9 == (int *)0x0) {
LAB_141ef54a1:
      bVar8 = false;
    }
    else {
      bVar8 = false;
      if (*piVar9 - 0x2eU < 0x19) {
        lVar1 = (longlong)*piVar9 + -0x2e;
        lVar6 = *(longlong *)(lVar5 + lVar1 * 0x18);
        uVar10 = *(longlong *)(lVar5 + 0x10 + lVar1 * 0x18) - lVar6 & 0xffffffffffffffe0;
        if ((*(int *)((uVar10 - 8) + lVar6) < 0) || (*(int *)((uVar10 - 0x20) + lVar6) != iVar2))
        goto LAB_141ef54a1;
        bVar8 = true;
      }
    }
    param_1 = *(longlong *)(lVar7 + 8);
    lVar7 = *(longlong *)(param_1 + (longlong)iVar2 * 8);
    if (((lVar7 == 0) || (*(longlong *)(lVar7 + 8) == 0)) || (bVar8)) {
      return 0;
    }
    puVar4 = (undefined8 *)*puVar4;
    lVar7 = _DAT_142ea6838;
  } while( true );
}

