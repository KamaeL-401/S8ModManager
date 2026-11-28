
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f2ca0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  longlong lVar5;
  undefined4 uVar6;
  longlong *plVar7;
  undefined8 uVar8;
  
  *param_1 = &UNK_1426b0d10;
  plVar3 = (longlong *)param_1[0x3d];
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x20))
              (plVar3,plVar3 != param_1 + 0x36,param_3,param_4,0xfffffffffffffffe);
    param_1[0x3d] = 0;
  }
  uVar8 = 0xfffffffffffffffe;
  plVar3 = param_1 + 0x31;
  lVar1 = *plVar3;
  lVar5 = lVar1;
  plVar7 = *(longlong **)(lVar1 + 8);
  if (*(char *)((longlong)*(longlong **)(lVar1 + 8) + 0x19) == '\0') {
    do {
      FUN_14059cde0(plVar3,plVar7[2],param_3,param_4,uVar8);
      plVar2 = (longlong *)*plVar7;
      func_0x000141228704(plVar7,0x30);
      plVar7 = plVar2;
    } while (*(char *)((longlong)plVar2 + 0x19) == '\0');
    lVar5 = *plVar3;
  }
  *(longlong *)(lVar5 + 8) = lVar1;
  *(longlong *)*plVar3 = lVar1;
  *(longlong *)(*plVar3 + 0x10) = lVar1;
  param_1[0x32] = 0;
  func_0x000141228704(*plVar3,0x30);
  uVar8 = 0xfffffffffffffffe;
  *param_1 = &UNK_14271d470;
  FUN_141ed7040();
  param_1[0x14] = 0;
  param_1[0x12] = 0;
  param_1[0x22] = 0;
  *(undefined4 *)((longlong)param_1 + 0x134) = 0;
  lVar1 = param_1[0x1f];
  if (lVar1 != 0) {
    lVar5 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x58))
              (*(longlong **)(lVar5 + 0x28),lVar1,param_3,param_4,uVar8);
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
  }
  FUN_141ed0ac0(param_1 + 0x15);
  uVar8 = 0xfffffffffffffffe;
  *param_1 = &UNK_14271e200;
  FUN_141ed7040();
  FUN_141ebf4d0();
  param_1[0xc] = &UNK_1425869f8;
  puVar4 = (undefined4 *)param_1[0xd];
  if ((puVar4 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar4 = (undefined4 *)param_1[0xd];
    }
    if (puVar4 == (undefined4 *)0x0) {
      uVar6 = 0x14000;
    }
    else {
      uVar6 = *puVar4;
    }
    FUN_140015010(0x1434c8620,uVar6,param_3,param_4,uVar8);
    FUN_140015180(0x1434c8668,param_1[0xd]);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection();
    }
  }
  param_1[0xd] = 0;
  param_1[7] = &UNK_14271e3b8;
  *(undefined4 *)(param_1 + 8) = 0;
  param_1[3] = &UNK_14271e3a8;
  param_1[4] = 0;
  param_1[5] = 0;
  *(undefined4 *)(param_1 + 6) = 0xff;
  return;
}

