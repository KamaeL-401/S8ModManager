
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141609ed0(longlong param_1,undefined8 param_2,undefined1 param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  uint *puVar3;
  int *piVar4;
  longlong lVar5;
  code *pcVar6;
  undefined1 uVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  longlong *plVar10;
  longlong lVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  longlong *plVar15;
  undefined8 uStackX_20;
  undefined8 uStack_28;
  
  plVar15 = (longlong *)(param_1 + 0x1a0);
  uVar12 = 0;
  plVar10 = plVar15;
  do {
    if (*plVar10 == 0) {
      return;
    }
    FUN_14160b490();
    uVar12 = uVar12 + 1;
    plVar10 = plVar10 + 1;
  } while (uVar12 < 8);
  switch(param_3) {
  case 2:
    FUN_1416094b0(param_1);
    break;
  case 3:
    FUN_141608f90(param_1);
    break;
  case 4:
    FUN_1416085c0(param_1);
    break;
  case 5:
    FUN_1416080b0(param_1);
    break;
  case 6:
    FUN_141607ba0(param_1);
    break;
  case 7:
    FUN_141607280(param_1);
    break;
  case 8:
    FUN_1416066d0(param_1);
    break;
  case 9:
    FUN_141606070(param_1);
    break;
  case 10:
    FUN_141605e20(param_1);
  }
  iVar13 = *(int *)(param_1 + 0x150);
  if (iVar13 < 3) goto LAB_14160a09a;
  iVar14 = 0;
  plVar10 = (longlong *)(param_1 + 0x170);
  do {
    if (*plVar10 != 0) {
      puVar3 = *(uint **)(*plVar10 + 8);
      if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14160a01c:
        puVar8 = (undefined8 *)0x0;
      }
      else {
        uVar12 = *puVar3;
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar12)) goto LAB_14160a01c;
        puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
      }
      for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
        if (*(int *)*puVar8 == 2) {
          lVar11 = *(longlong *)((int *)*puVar8 + 2);
          if (lVar11 != 0) goto LAB_14160a09c;
          goto LAB_14160a04c;
        }
      }
    }
    iVar14 = iVar14 + 1;
    plVar10 = plVar10 + 1;
  } while (iVar14 < 2);
LAB_14160a04c:
  if ((iVar13 < 3) || (*(longlong *)(param_1 + 0x180) == 0)) goto LAB_14160a09a;
  puVar3 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
  if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14160a07d:
    puVar8 = (undefined8 *)0x0;
  }
  else {
    uVar12 = *puVar3;
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar12)) goto LAB_14160a07d;
    puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
  }
  for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
    piVar4 = (int *)*puVar8;
    if ((piVar4 != (int *)0x0) && (*piVar4 == 2)) {
      lVar11 = *(longlong *)(piVar4 + 2);
      goto LAB_14160a09c;
    }
  }
LAB_14160a09a:
  lVar11 = 0;
LAB_14160a09c:
  if ((iVar13 < 3) || (lVar5 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x10), lVar5 == 0)) {
    if (lVar11 == 0) {
      uStackX_20 = 0;
      uVar9 = uStackX_20;
    }
    else {
      uVar9 = *(undefined8 *)(lVar11 + 0x28);
    }
  }
  else {
    uVar2 = *(undefined4 *)(lVar5 + 0xf0);
    uStackX_20 = CONCAT44((int)(short)((uint)uVar2 >> 0x10),(int)(short)uVar2);
    uVar9 = uStackX_20;
  }
  iVar13 = 0;
  if (*(longlong *)(param_1 + 0x228) != 0) {
    uVar12 = 0;
    iVar13 = 0;
    do {
      if ((*plVar15 != 0) && (uVar1 = *(ushort *)(*plVar15 + 0x288), uVar1 < 0xa6)) {
        uStackX_20 = CONCAT62(uStackX_20._2_6_,uVar1);
        plVar10 = *(longlong **)(param_1 + 0x228);
        if (plVar10 == (longlong *)0x0) {
          FUN_141227b58();
          pcVar6 = (code *)swi(3);
          (*pcVar6)();
          return;
        }
        uVar7 = (**(code **)(*plVar10 + 0x10))(plVar10,&uStackX_20);
        (**(code **)(*(longlong *)*plVar15 + 0x110))((longlong *)*plVar15,uVar7);
        iVar14 = FUN_14160af00(*plVar15);
        if (iVar13 < iVar14) {
          iVar13 = iVar14;
        }
      }
      uVar12 = uVar12 + 1;
      plVar15 = plVar15 + 1;
    } while (uVar12 < 8);
  }
  uStack_28._0_4_ = (int)uVar9;
  uStack_28 = CONCAT44((int)((ulonglong)uVar9 >> 0x20),(int)uStack_28 + iVar13);
  if (*(longlong *)(param_1 + 0x1e8) != 0) {
    *(undefined8 *)(*(longlong *)(param_1 + 0x1e8) + 0x90) = uStack_28;
  }
  plVar15 = *(longlong **)(param_1 + 0x1e0);
  if (plVar15 != (longlong *)0x0) {
    (**(code **)(*plVar15 + 0x240))(plVar15,_DAT_142c0a268);
    (**(code **)(**(longlong **)(param_1 + 0x1e0) + 0x108))(*(longlong **)(param_1 + 0x1e0),0);
    lVar11 = *(longlong *)(param_1 + 0x1e8);
    plVar15 = *(longlong **)(lVar11 + 0x10);
    if (plVar15 != (longlong *)0x0) {
      (**(code **)(*plVar15 + 0x108))(plVar15,0);
    }
    *(undefined8 *)(lVar11 + 8) = 0;
  }
  return;
}

