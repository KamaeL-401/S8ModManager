
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_141b416b0(longlong *param_1)

{
  undefined2 uVar1;
  longlong *plVar2;
  uint uVar3;
  longlong lVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  longlong *plVar8;
  ulonglong uVar9;
  longlong lVar10;
  longlong lVar11;
  uint uVar12;
  ulonglong uVar13;
  longlong lVar14;
  ulonglong uVar15;
  ushort uVar16;
  undefined4 uVar17;
  undefined8 *puVar18;
  uint uVar19;
  int iVar20;
  int aiStackX_8 [2];
  int aiStackX_10 [2];
  undefined4 auStackX_18 [2];
  undefined4 auStackX_20 [2];
  
  lVar4 = _DAT_142e9c960;
  uVar13 = 0;
  uVar12 = 0;
  uVar7 = 0;
  uVar16 = uVar7;
  if ((param_1 != (longlong *)0x0) && (cVar5 = (**(code **)(*param_1 + 0x48))(), cVar5 != '\0')) {
    uVar16 = *(ushort *)(param_1 + 1);
  }
  uVar6 = uVar7;
  if ((param_1 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*param_1 + 0x48))(param_1), cVar5 != '\0')) {
    uVar6 = *(ushort *)(param_1 + 1);
  }
  lVar11 = 0x50;
  if (uVar16 < 0x1f5) {
    lVar11 = 0x68;
  }
  plVar2 = *(longlong **)(lVar11 + lVar4);
  plVar8 = (longlong *)*plVar2;
  iVar20 = *(int *)(plVar8[2] + 8);
  uVar15 = uVar13;
  if (plVar8 != plVar2) {
    uVar19 = 0x1f5;
    if (uVar6 < 0x1f5) {
      uVar19 = 1;
    }
    do {
      uVar3 = uVar19 - 1;
      if (*(int *)(plVar8[2] + 8) == iVar20) {
        uVar3 = uVar19;
      }
      uVar15 = plVar8[2];
      if (uVar3 == uVar6) break;
      plVar8 = (longlong *)*plVar8;
      uVar19 = uVar3 + 1;
      iVar20 = iVar20 + 1;
      uVar15 = uVar13;
    } while (plVar8 != plVar2);
  }
  uVar1 = *(undefined2 *)(lVar4 + 0x3b0);
  *(ulonglong *)(lVar4 + 0x3a8) = uVar15;
  if ((param_1 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*param_1 + 0x48))(param_1), cVar5 != '\0')) {
    uVar7 = *(ushort *)(param_1 + 1);
  }
  *(ushort *)(lVar4 + 0x3b0) = uVar7;
  uVar9 = uVar13;
  if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
    uVar9 = (ulonglong)**(uint **)(_DAT_142e9c960 + 0x3a8);
  }
  lVar11 = _DAT_142e9c960 + 0x220 + uVar9 * 0x58;
  if (lVar11 != 0) {
    FUN_140010c50(lVar11 + 0x10);
    *(undefined4 *)(lVar11 + 8) = 0xffffffff;
  }
  uVar17 = 1;
  if (uVar15 != 0) {
    if (*(uint **)(_DAT_142e9c960 + 0x3a8) != (uint *)0x0) {
      uVar12 = **(uint **)(_DAT_142e9c960 + 0x3a8);
    }
    lVar14 = _DAT_142e9c960 + 0x220 + (ulonglong)uVar12 * 0x58;
    if (lVar14 != 0) {
      *(int *)(lVar14 + 8) = *(int *)(uVar15 + 0xc) + *(int *)(uVar15 + 8);
      *(undefined1 *)(lVar14 + 0x3a) = 0;
    }
    lVar10 = *(longlong *)(uVar15 + 0x28);
    auStackX_18[0] = 1;
    if (lVar10 != 0) {
      aiStackX_8[0] = 0;
      puVar18 = (undefined8 *)&UNK_14209edf0;
      uVar9 = uVar13;
      do {
        lVar10 = (*(code *)*puVar18)(lVar10,auStackX_18,aiStackX_8);
        if (aiStackX_8[0] != 0) goto LAB_141b418ca;
        uVar12 = (int)uVar9 + 1;
        uVar9 = (ulonglong)uVar12;
        puVar18 = puVar18 + 1;
      } while (uVar12 < 0x5b);
      auStackX_20[0] = 0;
      puVar18 = (undefined8 *)&UNK_14209e6c0;
      aiStackX_10[0] = 0;
      do {
        lVar10 = (*(code *)*puVar18)(lVar10,auStackX_20,aiStackX_10,0);
        if (aiStackX_10[0] != 0) break;
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
        puVar18 = puVar18 + 1;
      } while (uVar12 < 0xe6);
    }
LAB_141b418ca:
    uVar17 = auStackX_18[0];
    if (lVar14 != 0) {
      *(int *)(lVar14 + 8) = *(int *)(uVar15 + 0xc) + *(int *)(uVar15 + 8);
      *(undefined1 *)(lVar14 + 0x3a) = 0;
    }
  }
  if (lVar11 != 0) {
    FUN_140010c50(lVar11 + 0x10);
    *(undefined4 *)(lVar11 + 8) = 0xffffffff;
  }
  *(undefined8 *)(lVar4 + 0x3a8) = 0;
  *(undefined2 *)(lVar4 + 0x3b0) = uVar1;
  return uVar17;
}

