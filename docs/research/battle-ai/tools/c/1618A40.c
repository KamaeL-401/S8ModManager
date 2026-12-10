
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141618a40(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  
  piVar5 = (int *)FUN_140172990();
  if ((piVar5[4] != 0) || (*piVar5 != 0)) {
    lVar6 = FUN_140172990();
    *(undefined4 *)(lVar6 + 0x18) = 1;
  }
  lVar6 = *(longlong *)(param_1 + 0x210);
  if (lVar6 != 0) {
    lVar7 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar7 + 0x100) + 0x58))(*(longlong **)(lVar7 + 0x100),lVar6);
    *(undefined8 *)(param_1 + 0x210) = 0;
  }
  plVar1 = *(longlong **)(param_1 + 0x240);
  if (plVar1 != (longlong *)0x0) {
    plVar1[0x36] = 0;
    (**(code **)(plVar1[2] + 0x50))(plVar1 + 2);
    (**(code **)(plVar1[2] + 0x38))(plVar1 + 2,*(undefined8 *)(_DAT_142e99c98 + 400));
    lVar6 = *plVar1;
    if (lVar6 != 0) {
      lVar7 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar7 + 0x100) + 0x58))(*(longlong **)(lVar7 + 0x100),lVar6);
      *plVar1 = 0;
    }
    lVar6 = plVar1[1];
    if (lVar6 != 0) {
      lVar7 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar7 + 0x100) + 0x58))(*(longlong **)(lVar7 + 0x100),lVar6);
      plVar1[1] = 0;
    }
    (**(code **)plVar1[0x39])();
    lVar6 = plVar1[0x38];
    if (lVar6 != 0) {
      lVar7 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar7 + 0x100) + 0x58))(*(longlong **)(lVar7 + 0x100),lVar6);
      plVar1[0x38] = 0;
    }
    plVar1[0x41] = 0;
    lVar6 = *(longlong *)(param_1 + 0x240);
    if (lVar6 != 0) {
      FUN_141228da4(lVar6 + 0x200,0x10,1,&UNK_1417db080);
      *(undefined **)(lVar6 + 0x1c8) = &UNK_1426931e0;
      FUN_1417da790();
      FUN_14000f2c0(lVar6 + 0x10);
      func_0x000141228704(lVar6,0x238);
      *(undefined8 *)(param_1 + 0x240) = 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 0x220);
  if (plVar1 != (longlong *)0x0) {
    uVar8 = FUN_14000f410();
    iVar4 = FUN_141ec1f90(uVar8,plVar1);
    if (iVar4 != 0) {
      (**(code **)(*plVar1 + 0x50))(plVar1);
    }
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x220);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
    }
    *(undefined8 *)(param_1 + 0x220) = 0;
  }
  if (*(longlong *)(param_1 + 0x228) != 0) {
    FUN_14012c590(*(longlong *)(param_1 + 0x228),0,param_2);
    *(undefined8 *)(param_1 + 0x228) = 0;
  }
  if (*(longlong *)(param_1 + 0x1f8) != 0) {
    FUN_14012c590(*(longlong *)(param_1 + 0x1f8),0,param_2);
    *(undefined8 *)(param_1 + 0x1f8) = 0;
  }
  if (*(longlong *)(param_1 + 0x248) != 0) {
    FUN_141697d10(*(longlong *)(param_1 + 0x248),0);
    (**(code **)(**(longlong **)(param_1 + 0x248) + 0x38))(*(longlong **)(param_1 + 0x248),param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x248);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x248) = 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 0x1d8);
  if (plVar1 != (longlong *)0x0) {
    uVar8 = FUN_14000f410();
    iVar4 = FUN_141ec1f90(uVar8,plVar1);
    if (iVar4 != 0) {
      (**(code **)(*plVar1 + 0x50))(plVar1);
    }
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x1d8);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x1d8) = 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 0x1e8);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar11 = *(undefined8 **)(param_1 + 0x1e8);
    if (puVar11 != (undefined8 *)0x0) {
      (**(code **)*puVar11)(puVar11,1);
      *(undefined8 *)(param_1 + 0x1e8) = 0;
    }
  }
  FUN_141d0e7f0(param_1 + 0x140);
  uVar8 = 0xfffffffffffffffe;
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
      lVar6 = *(longlong *)(_DAT_142ea6838 + 0x18);
      puVar3 = *(undefined4 **)(lVar6 + 0x20);
      if (*(undefined4 **)(lVar6 + 0x28) == puVar3) {
        FUN_1400342b0(lVar6 + 0x18,puVar3,&stack0x00000008);
      }
      else {
        *puVar3 = *puVar2;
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

