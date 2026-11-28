
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_141b87af0(longlong *param_1)

{
  undefined2 uVar1;
  longlong *plVar2;
  uint uVar3;
  longlong lVar4;
  char cVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  longlong *plVar9;
  ulonglong uVar10;
  longlong lVar11;
  longlong lVar12;
  ushort uVar13;
  uint uVar14;
  int iVar15;
  
  lVar4 = _DAT_142e9c960;
  uVar8 = 0xffffffff;
  if ((param_1 == (longlong *)0x0) || (cVar5 = (**(code **)(*param_1 + 0x48))(), cVar5 == '\0')) {
    uVar13 = 0;
  }
  else {
    uVar13 = *(ushort *)(param_1 + 1);
  }
  if ((param_1 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*param_1 + 0x48))(param_1), cVar5 == '\0')) {
    uVar6 = 0;
  }
  else {
    uVar6 = *(ushort *)(param_1 + 1);
  }
  lVar11 = 0x50;
  if (uVar13 < 0x1f5) {
    lVar11 = 0x68;
  }
  plVar2 = *(longlong **)(lVar11 + lVar4);
  plVar9 = (longlong *)*plVar2;
  iVar15 = *(int *)(plVar9[2] + 8);
  if (plVar9 != plVar2) {
    uVar14 = 0x1f5;
    if (uVar6 < 0x1f5) {
      uVar14 = 1;
    }
    do {
      lVar11 = plVar9[2];
      uVar3 = uVar14 - 1;
      if (*(int *)(lVar11 + 8) == iVar15) {
        uVar3 = uVar14;
      }
      if (uVar3 == uVar6) goto LAB_141b87bb6;
      plVar9 = (longlong *)*plVar9;
      iVar15 = iVar15 + 1;
      uVar14 = uVar3 + 1;
    } while (plVar9 != plVar2);
  }
  lVar11 = 0;
LAB_141b87bb6:
  uVar1 = *(undefined2 *)(lVar4 + 0x3b0);
  *(longlong *)(lVar4 + 0x3a8) = lVar11;
  if ((param_1 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*param_1 + 0x48))(param_1), cVar5 == '\0')) {
    uVar7 = 0;
  }
  else {
    uVar7 = (undefined2)param_1[1];
  }
  *(undefined2 *)(lVar4 + 0x3b0) = uVar7;
  if (*(uint **)(_DAT_142e9c960 + 0x3a8) == (uint *)0x0) {
    uVar10 = 0;
  }
  else {
    uVar10 = (ulonglong)**(uint **)(_DAT_142e9c960 + 0x3a8);
  }
  lVar12 = _DAT_142e9c960 + 0x220 + uVar10 * 0x58;
  if (lVar12 != 0) {
    FUN_140010c50(lVar12 + 0x10);
    *(undefined4 *)(lVar12 + 8) = 0xffffffff;
  }
  if (lVar11 != 0) {
    uVar8 = FUN_141b48190(lVar11);
  }
  if (lVar12 != 0) {
    FUN_140010c50(lVar12 + 0x10);
    *(undefined4 *)(lVar12 + 8) = 0xffffffff;
  }
  *(undefined2 *)(lVar4 + 0x3b0) = uVar1;
  *(undefined8 *)(lVar4 + 0x3a8) = 0;
  return uVar8;
}

