
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419eeb70(longlong *param_1,undefined8 param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  
  (**(code **)(*param_1 + 0x240))();
  plVar1 = (longlong *)param_1[0x127];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar8 = (undefined8 *)param_1[0x127];
    if (puVar8 != (undefined8 *)0x0) {
      (**(code **)*puVar8)(puVar8,1);
      param_1[0x127] = 0;
    }
  }
  puVar8 = (undefined8 *)param_1[0xb5];
  if (puVar8 != (undefined8 *)0x0) {
    (**(code **)*puVar8)(puVar8,1);
    param_1[0xb5] = 0;
  }
  plVar1 = (longlong *)param_1[0xb4];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar8 = (undefined8 *)param_1[0xb4];
    if (puVar8 != (undefined8 *)0x0) {
      (**(code **)*puVar8)(puVar8,1);
      param_1[0xb4] = 0;
    }
  }
  plVar1 = (longlong *)param_1[0xae];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x38))(plVar1,param_2);
    puVar8 = (undefined8 *)param_1[0xae];
    if (puVar8 != (undefined8 *)0x0) {
      (**(code **)*puVar8)(puVar8,1);
      param_1[0xae] = 0;
    }
  }
  FUN_141d0e7f0(param_1 + 0x28);
  uVar9 = 0xfffffffffffffffe;
  lVar2 = param_1[0x23];
  uVar7 = 0;
  if (lVar2 != 0) {
    lVar5 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x58))(*(longlong **)(lVar5 + 0x28),lVar2);
    param_1[0x23] = 0;
  }
  if (param_1[0x22] != 0) {
    FUN_140ac4f80();
    lVar2 = param_1[0x22];
    if (lVar2 != 0) {
      FUN_140ac4f80(lVar2);
      func_0x000141228704(lVar2,0x40);
      param_1[0x22] = 0;
    }
  }
  puVar8 = (undefined8 *)param_1[0x1f];
  uVar6 = (ulonglong)(param_1[0x20] + (7 - (longlong)puVar8)) >> 3;
  if ((undefined8 *)param_1[0x20] < puVar8) {
    uVar6 = uVar7;
  }
  if (uVar6 != 0) {
    do {
      puVar3 = (undefined4 *)*puVar8;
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
      puVar8 = puVar8 + 1;
      uVar7 = uVar7 + 1;
    } while (uVar7 != uVar6);
    puVar8 = (undefined8 *)param_1[0x1f];
  }
  param_1[0x20] = (longlong)puVar8;
  FUN_141ed6e60(param_1,param_2);
  if (*(longlong *)(lRam0000000142e9a748 + 0x60) != 0) {
    FUN_140b80570(*(undefined8 *)(*(longlong *)(lRam0000000142e9a748 + 0x60) + 0x20),0,param_2,
                  param_1[0x12],uVar9);
  }
  if (param_1[0x12] != 0) {
    FUN_14012c590(param_1[0x12],0,param_2);
    param_1[0x12] = 0;
  }
  return;
}

