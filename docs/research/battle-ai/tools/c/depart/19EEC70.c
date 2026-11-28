
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419eec70(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined4 *puVar4;
  longlong lVar5;
  undefined4 uVar6;
  longlong *plVar7;
  undefined8 uVar8;
  
  uVar8 = 0xfffffffffffffffe;
  *param_1 = &UNK_1426b0810;
  lVar5 = param_1[0x132];
  if (lVar5 != 0) {
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),lVar5);
    param_1[0x132] = 0;
    param_1[0x133] = 0;
    param_1[0x134] = 0;
  }
  plVar2 = (longlong *)param_1[0x131];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0x12a);
    param_1[0x131] = 0;
  }
  plVar2 = (longlong *)param_1[0x125];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0x11e);
    param_1[0x125] = 0;
  }
  FUN_141228da4(param_1 + 0x51,0x48,10,&UNK_14189e780,uVar8);
  *param_1 = &UNK_142591758;
  plVar2 = (longlong *)param_1[0x44];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0x3d);
    param_1[0x44] = 0;
  }
  *param_1 = &UNK_14271c670;
  lVar5 = param_1[0x35];
  if (lVar5 != 0) {
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),lVar5);
    param_1[0x35] = 0;
    param_1[0x36] = 0;
    param_1[0x37] = 0;
  }
  *param_1 = &UNK_14271ddc8;
  lVar5 = FUN_14000f410();
  if (*(undefined8 **)(lVar5 + 0x5c0) == param_1) {
    if (*(int *)(lVar5 + 0x5c8) != 2) {
      *(undefined1 *)(*(undefined8 **)(lVar5 + 0x5c0) + 0x34) = 0;
    }
    *(undefined4 *)(lVar5 + 0x5c8) = 0;
    *(undefined8 *)(lVar5 + 0x5c0) = 0;
    *(undefined4 *)(lVar5 + 0x60c) = 3;
  }
  if (((_DAT_142e99460 != 0) && (lVar5 = *(longlong *)(_DAT_142e99460 + 0x28), lVar5 != 0)) &&
     (*(undefined8 **)(lVar5 + 0x250) != (undefined8 *)0x0 &&
      *(undefined8 **)(lVar5 + 0x250) == param_1)) {
    *(undefined8 *)(lVar5 + 0x250) = 0;
  }
  plVar2 = param_1 + 0x31;
  lVar5 = *plVar2;
  lVar3 = lVar5;
  plVar7 = *(longlong **)(lVar5 + 8);
  if (*(char *)((longlong)*(longlong **)(lVar5 + 8) + 0x19) == '\0') {
    do {
      FUN_14059cde0(plVar2,plVar7[2]);
      plVar1 = (longlong *)*plVar7;
      func_0x000141228704(plVar7,0x30);
      plVar7 = plVar1;
    } while (*(char *)((longlong)plVar1 + 0x19) == '\0');
    lVar3 = *plVar2;
  }
  *(longlong *)(lVar3 + 8) = lVar5;
  *(longlong *)*plVar2 = lVar5;
  *(longlong *)(*plVar2 + 0x10) = lVar5;
  param_1[0x32] = 0;
  func_0x000141228704(*plVar2,0x30);
  *param_1 = &UNK_14271d470;
  FUN_141ed7040();
  param_1[0x14] = 0;
  param_1[0x12] = 0;
  param_1[0x22] = 0;
  *(undefined4 *)((longlong)param_1 + 0x134) = 0;
  lVar5 = param_1[0x1f];
  if (lVar5 != 0) {
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),lVar5);
    param_1[0x1f] = 0;
    param_1[0x20] = 0;
    param_1[0x21] = 0;
  }
  FUN_141ed0ac0(param_1 + 0x15);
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

