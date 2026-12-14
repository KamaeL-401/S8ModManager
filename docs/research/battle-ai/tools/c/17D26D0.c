
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417d26d0(longlong param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined8 unaff_RBX;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  undefined8 uStackX_8;
  undefined8 uStackX_10;
  
  lVar6 = *(longlong *)(param_1 + 0x2208);
  if (lVar6 != 0) {
    if (((*(longlong *)(lVar6 + 0x488) != 0) &&
        (lVar7 = *(longlong *)(*(longlong *)(lVar6 + 0x488) + 0x1e0), lVar7 != 0)) &&
       (lVar7 = *(longlong *)(lVar7 + 0x1a8), lVar7 != 0)) {
      lVar7 = lVar7 + 0x140;
      plVar5 = (longlong *)FUN_141d15440(lVar7,4);
      if (plVar5 == (longlong *)0x0) {
        plVar5 = (longlong *)func_0x000141d15980(lVar7);
      }
      if (plVar5 != (longlong *)0x0) {
        (**(code **)(*plVar5 + 0x110))(plVar5,1);
        lVar6 = *(longlong *)(param_1 + 0x2208);
      }
    }
    if (((*(longlong *)(lVar6 + 0x488) != 0) &&
        (lVar6 = *(longlong *)(*(longlong *)(lVar6 + 0x488) + 0x1e0), lVar6 != 0)) &&
       (lVar6 = *(longlong *)(lVar6 + 0x1a8), lVar6 != 0)) {
      uVar8 = 3;
      if (*(int *)(lVar6 + 0x1b8) == 0) {
        uVar8 = 0x7fffffff;
      }
      plVar5 = (longlong *)FUN_141d15440(lVar6 + 0x140,uVar8);
      if (plVar5 == (longlong *)0x0) {
        plVar5 = (longlong *)func_0x000141d15980(lVar6 + 0x140);
        if (plVar5 == (longlong *)0x0) goto LAB_1417d27d3;
      }
      (**(code **)(*plVar5 + 0x110))(plVar5,1);
    }
  }
LAB_1417d27d3:
  plVar5 = *(longlong **)(param_1 + 0x22a8);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x38))(plVar5,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x22a8);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x22a8) = 0;
    }
  }
  plVar5 = *(longlong **)(param_1 + 0x1d8);
  uStackX_8 = unaff_RBX;
  if (plVar5 != (longlong *)0x0) {
    uVar8 = FUN_14000f410();
    iVar4 = FUN_141ec1f90(uVar8,plVar5);
    if (iVar4 != 0) {
      (**(code **)(*plVar5 + 0x50))(plVar5);
    }
    (**(code **)(*plVar5 + 0x38))(plVar5,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x1d8);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x1d8) = 0;
    }
  }
  plVar5 = *(longlong **)(param_1 + 0x1e8);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x38))(plVar5,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x1e8);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x1e8) = 0;
    }
  }
  FUN_141d0e7f0(param_1 + 0x140);
  uVar8 = 0xfffffffffffffffe;
  uStackX_10 = uStackX_8;
  lVar6 = *(longlong *)(param_1 + 0x118);
  uVar10 = 0;
  if (lVar6 != 0) {
    lVar7 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar6);
    *(undefined8 *)(param_1 + 0x118) = 0;
  }
  if (*(longlong *)(param_1 + 0x110) != 0) {
    FUN_140ac4f80();
    lVar6 = *(longlong *)(param_1 + 0x110);
    if (lVar6 != 0) {
      FUN_140ac4f80(lVar6);
      func_0x000141228704(lVar6,0x40);
      *(undefined8 *)(param_1 + 0x110) = 0;
    }
  }
  puVar11 = *(undefined8 **)(param_1 + 0xf8);
  uVar9 = (ulonglong)((longlong)*(undefined8 **)(param_1 + 0x100) + (7 - (longlong)puVar11)) >> 3;
  if (*(undefined8 **)(param_1 + 0x100) < puVar11) {
    uVar9 = uVar10;
  }
  if (uVar9 != 0) {
    do {
      puVar2 = (undefined4 *)*puVar11;
      uVar1 = *puVar2;
      uStackX_8 = CONCAT44(uStackX_8._4_4_,uVar1);
      lVar6 = *(longlong *)(_DAT_142ea6838 + 0x18);
      puVar3 = *(undefined4 **)(lVar6 + 0x20);
      if (*(undefined4 **)(lVar6 + 0x28) == puVar3) {
        FUN_1400342b0(lVar6 + 0x18,puVar3,&uStackX_8);
      }
      else {
        *puVar3 = uVar1;
        *(longlong *)(lVar6 + 0x20) = *(longlong *)(lVar6 + 0x20) + 4;
      }
      func_0x000141228704(puVar2,0x18);
      puVar11 = puVar11 + 1;
      uVar10 = uVar10 + 1;
    } while (uVar10 != uVar9);
    puVar11 = *(undefined8 **)(param_1 + 0xf8);
  }
  *(undefined8 **)(param_1 + 0x100) = puVar11;
  FUN_141ed6e60(param_1,param_2);
  if (*(longlong *)(_DAT_142e9a748 + 0x60) != 0) {
    FUN_140b80570(*(undefined8 *)(*(longlong *)(_DAT_142e9a748 + 0x60) + 0x20),0,param_2,
                  *(undefined8 *)(param_1 + 0x90),uVar8);
  }
  if (*(longlong *)(param_1 + 0x90) != 0) {
    FUN_14012c590(*(longlong *)(param_1 + 0x90),0,param_2);
    *(undefined8 *)(param_1 + 0x90) = 0;
  }
  return;
}

