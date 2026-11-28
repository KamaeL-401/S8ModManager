
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b147e0(longlong param_1,longlong *param_2,char param_3)

{
  code *pcVar1;
  longlong lVar2;
  uint uVar3;
  longlong lVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  longlong *plVar8;
  longlong lVar9;
  int *piVar10;
  longlong *plVar11;
  ulonglong uVar12;
  int iVar13;
  uint uVar14;
  ulonglong uVar16;
  undefined4 uVar17;
  ulonglong uVar18;
  undefined4 uVar19;
  ulonglong uVar15;
  
  lVar4 = _DAT_142e9c960;
  uVar12 = 0;
  *(longlong **)(param_1 + 8) = param_2;
  uVar19 = 0;
  uVar7 = 0;
  uVar6 = uVar7;
  if ((param_2 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) {
    uVar6 = *(ushort *)(param_2 + 1);
  }
  plVar11 = *(longlong **)(lVar4 + 0x50);
  plVar8 = (longlong *)*plVar11;
  iVar13 = *(int *)(plVar8[2] + 8);
  uVar15 = uVar12;
  if (plVar8 != plVar11) {
    uVar14 = 0x1f5;
    if (uVar6 < 0x1f5) {
      uVar14 = 1;
    }
    do {
      uVar3 = uVar14 - 1;
      if (*(int *)(plVar8[2] + 8) == iVar13) {
        uVar3 = uVar14;
      }
      uVar15 = plVar8[2];
      if (uVar3 == uVar6) break;
      plVar8 = (longlong *)*plVar8;
      iVar13 = iVar13 + 1;
      uVar15 = uVar12;
      uVar14 = uVar3 + 1;
    } while (plVar8 != plVar11);
  }
  *(ulonglong *)(param_1 + 0x10) = uVar15;
  plVar11 = (longlong *)(lVar4 + 0x478);
  *(longlong *)(lVar4 + 0x480) = *plVar11;
  *(ulonglong *)(lVar4 + 0x3a8) = uVar15;
  uVar6 = uVar7;
  if ((param_2 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0')) {
    uVar6 = *(ushort *)(param_2 + 1);
  }
  *(ushort *)(lVar4 + 0x3b0) = uVar6;
  *(undefined4 *)(lVar4 + 0x490) = 1;
  if (*(char *)((longlong)param_2 + 0xf9) == '\0') {
    iVar13 = FUN_141b87920(param_2,*(undefined4 *)(_DAT_142e9a920 + 0xbc));
  }
  else {
    iVar13 = (*(char *)((longlong)param_2 + 0xfd) != '\0') + 2;
  }
  *(int *)(param_1 + 0x54) = iVar13;
  if (*(int *)(_DAT_142e9a920 + 0xb8) != 0) {
    if (((*(longlong *)(lVar4 + 0x480) - *plVar11) / 0x240 == 0) &&
       (*(char *)((longlong)param_2 + 0xfd) == '\0')) {
      FUN_141b87af0(param_2);
    }
    plVar8 = (longlong *)(param_1 + 0x18);
    if (plVar8 != plVar11) {
      FUN_140648fe0(plVar8,*plVar11,*(undefined8 *)(lVar4 + 0x480));
    }
    lVar9 = *(longlong *)(param_1 + 0x20) - *plVar8;
    uVar17 = 0;
    lVar2 = lVar9 >> 0x3f;
    lVar9 = lVar9 / 0x240 + lVar2;
    if (lVar9 != lVar2) {
      piVar10 = (int *)(*plVar8 + 0x234);
      uVar15 = uVar12;
      uVar16 = uVar12;
      uVar18 = uVar12;
      do {
        if ((((int)uVar12 == 0) && (piVar10[2] == 0)) &&
           (uVar16 = (ulonglong)((int)uVar16 + 1), *piVar10 != 0)) {
          uVar18 = (ulonglong)((int)uVar18 + 1);
        }
        uVar17 = (undefined4)uVar18;
        uVar19 = (undefined4)uVar16;
        uVar14 = (int)uVar15 + 1;
        uVar15 = (ulonglong)uVar14;
        uVar12 = (ulonglong)(uint)((int)uVar12 + (int)(char)piVar10[1]);
        piVar10 = piVar10 + 0x90;
      } while ((ulonglong)(longlong)(int)uVar14 < (ulonglong)(lVar9 - lVar2));
    }
    *(undefined4 *)(param_1 + 0x48) = uVar19;
    *(undefined4 *)(param_1 + 0x50) = uVar17;
  }
  *(undefined8 *)(lVar4 + 0x3a8) = 0;
  *(undefined2 *)(lVar4 + 0x3b0) = 0;
  *(undefined4 *)(lVar4 + 0x490) = 0;
  *(longlong *)(lVar4 + 0x480) = *plVar11;
  lVar4 = _DAT_142ea65b8;
  if (param_3 != '\0') {
    cVar5 = (**(code **)(*param_2 + 0x48))(param_2);
    if (cVar5 != '\0') {
      uVar7 = *(ushort *)(param_2 + 1);
    }
    uVar14 = uVar7 - 0x1f5;
    if (-1 < (int)uVar14) {
      *(undefined8 *)(lVar4 + 0x2058) = *(undefined8 *)(lVar4 + 0x2050);
      uVar7 = *(ushort *)(lVar4 + 0x1620);
      if ((ushort)(uVar7 - 1) < 0x4b0) {
        if (0x4b0 < (ulonglong)uVar7) {
          FUN_140584f70();
          pcVar1 = (code *)swi(3);
          (*pcVar1)();
          return;
        }
        plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar7 * 8);
        if (plVar11 != (longlong *)0x0) {
          (**(code **)(*plVar11 + 0x48))(plVar11);
        }
      }
      else {
        plVar11 = (longlong *)0x0;
      }
      if (uVar14 < *(uint *)(lVar4 + 0x1628)) {
        FUN_141b94fa0(lVar4,uVar14);
        if ((plVar11 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar5 != '\0')) {
          *(undefined2 *)(lVar4 + 0x1620) = 0;
        }
      }
      else {
        FUN_141b94fa0(lVar4,uVar14 - *(uint *)(lVar4 + 0x1628));
      }
    }
    FUN_1405b3390(param_1 + 0x30,lVar4 + 0x2050);
    *(undefined8 *)(lVar4 + 0x2058) = *(undefined8 *)(lVar4 + 0x2050);
  }
  return;
}

