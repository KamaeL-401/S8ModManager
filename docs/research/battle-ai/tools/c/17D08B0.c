
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 *
FUN_1417d08b0(undefined8 *param_1,undefined2 *param_2,undefined8 param_3,undefined8 param_4)

{
  uint *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined1 *puVar5;
  undefined4 uStackX_10;
  
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  uVar3 = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  *(undefined4 *)(param_1 + 0xb) = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  *(undefined1 *)(param_1 + 0xe) = 0;
  puVar5 = (undefined1 *)((longlong)param_1 + 0x71);
  for (lVar4 = 0x20; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  *param_1 = &UNK_14268eda0;
  param_1[0x8f] = 0;
  param_1[0x90] = 0;
  param_1[0x91] = 0;
  *(undefined4 *)(param_1 + 0x92) = 0;
  param_1[0x93] = 0;
  param_1[0x94] = 0;
  *(undefined1 *)(param_1 + 0x95) = 0;
  param_1[0x96] = &UNK_14271e4b8;
  param_1[0x97] = 0;
  param_1[0x98] = 0;
  uVar2 = FUN_140010f60(0,0,0,param_4,0xfffffffffffffffe);
  param_1[0x97] = uVar2;
  *(undefined1 *)(param_1 + 0x99) = 0;
  *param_1 = &UNK_1426907c0;
  *(undefined1 *)(param_1 + 0x9a) = 0;
  *(undefined2 *)(param_1 + 0x9b) = 0;
  *(undefined4 *)((longlong)param_1 + 0x4da) = 0;
  param_1[0x9f] = 0;
  *(undefined2 *)(param_1 + 0xa0) = 0;
  *(undefined1 *)((longlong)param_1 + 0x502) = 0;
  *(undefined2 *)((longlong)param_1 + 0x504) = *param_2;
  *(undefined4 *)(param_1 + 0xa1) = *(undefined4 *)(param_2 + 2);
  *(undefined4 *)((longlong)param_1 + 0x50c) = *(undefined4 *)(param_2 + 4);
  FUN_141b89470(param_1 + 0xa2);
  lVar4 = *(longlong *)(param_2 + 8);
  param_1[0x91] = lVar4;
  *(uint *)(param_1 + 0x92) = (uint)(lVar4 != 0);
  puVar1 = *(uint **)(_DAT_142ea65b8 + 0x78);
  if (puVar1 != (uint *)0x0) {
    if (*(int *)(_DAT_142ea65b8 + 0xa0) == 0) {
      uStackX_10 = *puVar1;
    }
    else {
      uStackX_10 = CONCAT13((char)*puVar1,
                            CONCAT12(*(undefined1 *)((longlong)puVar1 + 1),
                                     CONCAT11(*(undefined1 *)((longlong)puVar1 + 2),
                                              *(undefined1 *)((longlong)puVar1 + 3))));
    }
    if (*(uint *)(param_1 + 0xa1) <= uStackX_10) {
      uVar3 = func_0x0001417dad60(_DAT_142ea65b8 + 0x70,*(uint *)(param_1 + 0xa1));
    }
  }
  FUN_141b89690(param_1 + 0xa2,uVar3);
  _DAT_142e9a6f8 = param_1;
  *(undefined4 *)(param_1 + 0x94) = *(undefined4 *)(param_2 + 0xc);
  *(undefined4 *)((longlong)param_1 + 0x4a4) = *(undefined4 *)(param_2 + 0xe);
  return param_1;
}

