
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c99ca0(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined8 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  
  if (*(longlong **)(param_1 + 0x278) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x278) + 0x38))();
    puVar10 = *(undefined8 **)(param_1 + 0x278);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0x278) = 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 0x1d8);
  if (plVar1 != (longlong *)0x0) {
    uVar6 = FUN_14000f410();
    iVar5 = FUN_141ec1f90(uVar6,plVar1);
    if (iVar5 != 0) {
      (**(code **)(*plVar1 + 0x50))(plVar1);
    }
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar10 = *(undefined8 **)(param_1 + 0x1d8);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0x1d8) = 0;
    }
  }
  plVar1 = *(longlong **)(param_1 + 0x1e8);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar10 = *(undefined8 **)(param_1 + 0x1e8);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0x1e8) = 0;
    }
  }
  FUN_141d0e7f0(param_1 + 0x140);
  uVar6 = 0xfffffffffffffffe;
  lVar2 = *(longlong *)(param_1 + 0x118);
  uVar9 = 0;
  if (lVar2 != 0) {
    lVar7 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x58))(*(longlong **)(lVar7 + 0x28),lVar2);
    *(undefined8 *)(param_1 + 0x118) = 0;
  }
  if (*(longlong *)(param_1 + 0x110) != 0) {
    FUN_140ac4f80();
    lVar2 = *(longlong *)(param_1 + 0x110);
    if (lVar2 != 0) {
      FUN_140ac4f80(lVar2);
      func_0x000141228704(lVar2,0x40);
      *(undefined8 *)(param_1 + 0x110) = 0;
    }
  }
  puVar10 = *(undefined8 **)(param_1 + 0xf8);
  uVar8 = (ulonglong)((longlong)*(undefined8 **)(param_1 + 0x100) + (7 - (longlong)puVar10)) >> 3;
  if (*(undefined8 **)(param_1 + 0x100) < puVar10) {
    uVar8 = uVar9;
  }
  if (uVar8 != 0) {
    do {
      puVar3 = (undefined4 *)*puVar10;
      lVar2 = *(longlong *)(_DAT_142ea6838 + 0x18);
      puVar4 = *(undefined4 **)(lVar2 + 0x20);
      if (*(undefined4 **)(lVar2 + 0x28) == puVar4) {
        FUN_1400342b0(lVar2 + 0x18,puVar4,&stack0x00000008);
      }
      else {
        *puVar4 = *puVar3;
        *(longlong *)(lVar2 + 0x20) = *(longlong *)(lVar2 + 0x20) + 4;
      }
      func_0x000141228704(puVar3,0x18);
      puVar10 = puVar10 + 1;
      uVar9 = uVar9 + 1;
    } while (uVar9 != uVar8);
    puVar10 = *(undefined8 **)(param_1 + 0xf8);
  }
  *(undefined8 **)(param_1 + 0x100) = puVar10;
  FUN_141ed6e60(param_1,param_2);
  if (*(longlong *)(lRam0000000142e9a748 + 0x60) != 0) {
    FUN_140b80570(*(undefined8 *)(*(longlong *)(lRam0000000142e9a748 + 0x60) + 0x20),0,param_2,
                  *(undefined8 *)(param_1 + 0x90),uVar6);
  }
  if (*(longlong *)(param_1 + 0x90) != 0) {
    FUN_14012c590(*(longlong *)(param_1 + 0x90),0,param_2);
    *(undefined8 *)(param_1 + 0x90) = 0;
  }
  return;
}

