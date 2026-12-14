
undefined8 *
FUN_1417d7010(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined4 auStack_20 [2];
  undefined8 uStack_18;
  
  FUN_14124e4c0(param_1,0,0x1f0,param_4,0xfffffffffffffffe);
  FUN_141ede250(param_1);
  *(undefined1 *)(param_1 + 0x34) = 0;
  uVar2 = 0;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  param_1[0x37] = 0;
  param_1[0x38] = 0;
  *(undefined2 *)(param_1 + 0x39) = 0;
  *param_1 = &UNK_142575cd0;
  *(undefined4 *)(param_1 + 0x3a) = 0xffffffff;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  param_1[0x3d] = 0;
  lVar1 = FUN_140014ed0();
  auStack_20[0] = 0x35;
  uStack_18 = 0;
  lVar1 = (**(code **)(**(longlong **)(lVar1 + 0x118) + 0x28))
                    (*(longlong **)(lVar1 + 0x118),0x1d8,auStack_20);
  if (lVar1 != 0) {
    uVar2 = FUN_141698330(lVar1);
  }
  param_1[0x3b] = uVar2;
  FUN_1416983a0(uVar2,0);
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x40000;
  *param_1 = &UNK_142691800;
  FUN_140583360(param_1 + 0x3e);
  param_1[0x452] = 0;
  param_1[0x454] = 0;
  param_1[0x455] = 0;
  return param_1;
}

