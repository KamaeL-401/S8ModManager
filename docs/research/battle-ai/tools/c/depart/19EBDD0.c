
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419ebdd0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  undefined4 *puVar3;
  longlong lVar4;
  longlong lVar5;
  undefined4 uVar6;
  longlong *plVar7;
  
  *param_1 = &UNK_1426b0578;
  plVar2 = (longlong *)param_1[0xc9];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))
              (plVar2,plVar2 != param_1 + 0xc2,param_3,param_4,0xfffffffffffffffe);
    param_1[0xc9] = 0;
  }
  plVar2 = (longlong *)param_1[0xc1];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0xba);
    param_1[0xc1] = 0;
  }
  param_1[0xab] = &UNK_1425af5d8;
  puVar3 = (undefined4 *)param_1[0xac];
  if ((puVar3 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar3 = (undefined4 *)param_1[0xac];
    }
    if (puVar3 == (undefined4 *)0x0) {
      uVar6 = 0x14000;
    }
    else {
      uVar6 = *puVar3;
    }
    FUN_140015010(0x1434c8620,uVar6);
    FUN_140015180(0x1434c8668,param_1[0xac]);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  param_1[0xac] = 0;
  FUN_141228da4(param_1 + 0x4e,0x48,10,&UNK_14189e780);
  *param_1 = &UNK_14271c670;
  lVar4 = param_1[0x35];
  if (lVar4 != 0) {
    lVar5 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x58))(*(longlong **)(lVar5 + 0x28),lVar4);
    param_1[0x35] = 0;
    param_1[0x36] = 0;
    param_1[0x37] = 0;
  }
  *param_1 = &UNK_14271ddc8;
  lVar4 = FUN_14000f410();
  if (*(undefined8 **)(lVar4 + 0x5c0) == param_1) {
    if (*(int *)(lVar4 + 0x5c8) != 2) {
      *(undefined1 *)(*(undefined8 **)(lVar4 + 0x5c0) + 0x34) = 0;
    }
    *(undefined4 *)(lVar4 + 0x5c8) = 0;
    *(undefined8 *)(lVar4 + 0x5c0) = 0;
    *(undefined4 *)(lVar4 + 0x60c) = 3;
  }
  if (((_DAT_142e99460 != 0) && (lVar4 = *(longlong *)(_DAT_142e99460 + 0x28), lVar4 != 0)) &&
     (*(undefined8 **)(lVar4 + 0x250) != (undefined8 *)0x0 &&
      *(undefined8 **)(lVar4 + 0x250) == param_1)) {
    *(undefined8 *)(lVar4 + 0x250) = 0;
  }
  plVar2 = param_1 + 0x31;
  lVar4 = *plVar2;
  lVar5 = lVar4;
  plVar7 = *(longlong **)(lVar4 + 8);
  if (*(char *)((longlong)*(longlong **)(lVar4 + 8) + 0x19) == '\0') {
    do {
      FUN_14059cde0(plVar2,plVar7[2]);
      plVar1 = (longlong *)*plVar7;
      func_0x000141228704(plVar7,0x30);
      plVar7 = plVar1;
    } while (*(char *)((longlong)plVar1 + 0x19) == '\0');
    lVar5 = *plVar2;
  }
  *(longlong *)(lVar5 + 8) = lVar4;
  *(longlong *)*plVar2 = lVar4;
  *(longlong *)(*plVar2 + 0x10) = lVar4;
  param_1[0x32] = 0;
  func_0x000141228704(*plVar2,0x30);
  *param_1 = &UNK_14271d470;
  FUN_141ed7040();
  param_1[0x14] = 0;
  param_1[0x12] = 0;
  param_1[0x22] = 0;
  *(undefined4 *)((longlong)param_1 + 0x134) = 0;
  lVar4 = param_1[0x1f];
  if (lVar4 != 0) {
    lVar5 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x58))(*(longlong **)(lVar5 + 0x28),lVar4);
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
  }
  FUN_141ed0ac0(param_1 + 0x15);
  *param_1 = &UNK_14271e200;
  FUN_141ed7040();
  FUN_141ebf4d0();
  param_1[0xc] = &UNK_1425869f8;
  puVar3 = (undefined4 *)param_1[0xd];
  if ((puVar3 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar3 = (undefined4 *)param_1[0xd];
    }
    if (puVar3 == (undefined4 *)0x0) {
      uVar6 = 0x14000;
    }
    else {
      uVar6 = *puVar3;
    }
    FUN_140015010(0x1434c8620,uVar6);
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

