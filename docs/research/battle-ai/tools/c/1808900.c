
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_141808900(longlong param_1,char param_2,int param_3)

{
  uint *puVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong lVar4;
  uint *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  uint uVar8;
  ulonglong uVar9;
  int *piVar10;
  int iVar11;
  longlong lVar12;
  int *piVar13;
  uint uVar14;
  uint uVar15;
  bool bVar16;
  
  plVar7 = _DAT_142e9a748;
  lVar4 = _DAT_142e99c98;
  uVar3 = *(undefined8 *)(_DAT_142e99c98 + 400);
  if (param_2 == '\0') {
    if (((*_DAT_142e9a748 != 0) &&
        (plVar6 = *(longlong **)(*_DAT_142e9a748 + 0x20), plVar6 != (longlong *)0x0)) &&
       (_DAT_142e9a748[1] != 0)) {
      (**(code **)(*plVar6 + 0x38))(plVar6);
      FUN_140b80570(plVar6,0,uVar3,plVar7[1]);
      (**(code **)(*plVar6 + 0x38))();
    }
    lVar4 = _DAT_142e99c98;
    *(undefined4 *)(param_1 + 0x98) = 0;
    piVar13 = *(int **)(lVar4 + 400);
    piVar13[0xbe] = 0;
    return piVar13;
  }
  if (param_3 == 0) {
    piVar13 = *(int **)(param_1 + 0x88);
    if (*(int **)(param_1 + 0x80) == piVar13) {
      return piVar13;
    }
    iVar11 = piVar13[-1];
  }
  else {
    piVar13 = *(int **)(param_1 + 0x88);
    piVar10 = *(int **)(param_1 + 0x80);
    if (piVar10 == piVar13) {
      return piVar10;
    }
    while (*piVar10 != param_3) {
      piVar10 = piVar10 + 2;
      if (piVar10 == piVar13) {
        return piVar10;
      }
    }
    if (piVar10 == piVar13) {
      return piVar10;
    }
    iVar11 = piVar10[1];
  }
  *(int *)(param_1 + 0x98) = iVar11;
  piVar13 = *(int **)(lVar4 + 400);
  piVar13[0xbe] = iVar11;
  if (((*plVar7 == 0) || (lVar4 = *(longlong *)(*plVar7 + 0x20), lVar4 == 0)) ||
     (puVar5 = (uint *)plVar7[1], puVar5 == (uint *)0x0)) {
    return piVar13;
  }
  FUN_140b1d080(lVar4 + 0x24);
  uVar8 = *(uint *)(lVar4 + 0x1c);
  uVar9 = 0;
  uVar15 = 0xffffffff;
  if (uVar8 != 0) {
    lVar12 = *(longlong *)(lVar4 + 8);
    do {
      puVar1 = *(uint **)(lVar12 + uVar9 * 8);
      if (puVar1 == puVar5) goto code_r0x000140b804ea;
      if ((uVar15 == 0xffffffff) && ((puVar1 == (uint *)0x0 || (*(longlong *)(puVar1 + 8) == 0)))) {
        uVar15 = (uint)uVar9;
      }
      uVar14 = (uint)uVar9 + 1;
      uVar9 = (ulonglong)uVar14;
    } while (uVar14 < uVar8);
    if (uVar15 != 0xffffffff) {
      lVar2 = *(longlong *)((ulonglong)uVar15 * 8 + lVar12);
      if (lVar2 != 0) {
        FUN_14012c380(lVar2,0,uVar3);
        lVar12 = *(longlong *)(lVar4 + 8);
      }
      *(uint **)((ulonglong)uVar15 * 8 + lVar12) = puVar5;
      if (puVar5 != (uint *)0x0) {
        LOCK();
        uVar8 = *puVar5;
        if (uVar8 == 0) {
          *puVar5 = 0;
          uVar8 = 0;
        }
        UNLOCK();
        do {
          LOCK();
          uVar15 = *puVar5;
          bVar16 = uVar8 == uVar15;
          if (bVar16) {
            *puVar5 = (uVar8 & 0x7fff) + 1 | uVar8 & 0x7fff0000;
            uVar15 = uVar8;
          }
          uVar8 = uVar15;
          UNLOCK();
        } while (!bVar16);
      }
code_r0x000140b804ea:
      uVar9 = 0;
      LOCK();
      uVar8 = *(uint *)(lVar4 + 0x24);
      if (uVar8 == 1) {
        *(uint *)(lVar4 + 0x24) = 0;
      }
      else {
        uVar9 = (ulonglong)uVar8;
      }
      UNLOCK();
      return (int *)CONCAT71((int7)(uVar9 >> 8),1);
    }
  }
  piVar13 = (int *)0x0;
  if (uVar8 < *(uint *)(lVar4 + 0x18)) {
    piVar13 = (int *)0x1;
    *(uint *)(lVar4 + 0x1c) = uVar8 + 1;
    *(uint **)(*(longlong *)(lVar4 + 8) + (ulonglong)uVar8 * 8) = puVar5;
    if (puVar5 != (uint *)0x0) {
      LOCK();
      uVar8 = *puVar5;
      if (uVar8 == 0) {
        *puVar5 = 0;
        uVar8 = 0;
      }
      UNLOCK();
      do {
        LOCK();
        uVar15 = *puVar5;
        bVar16 = uVar8 == uVar15;
        if (bVar16) {
          *puVar5 = (uVar8 & 0x7fff) + 1 | uVar8 & 0x7fff0000;
          uVar15 = uVar8;
        }
        uVar8 = uVar15;
        UNLOCK();
      } while (!bVar16);
    }
  }
  LOCK();
  if (*(int *)(lVar4 + 0x24) == 1) {
    *(int *)(lVar4 + 0x24) = 0;
  }
  UNLOCK();
  return piVar13;
}

