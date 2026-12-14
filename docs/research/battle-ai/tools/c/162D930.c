
undefined8 *
FUN_14162d930(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined1 *puVar3;
  
  *(undefined4 *)(param_1 + 1) = 0xffffffff;
  param_1[9] = 0;
  param_1[10] = 0;
  *(undefined4 *)(param_1 + 0xb) = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  *(undefined1 *)(param_1 + 0xe) = 0;
  puVar3 = (undefined1 *)((longlong)param_1 + 0x71);
  for (lVar2 = 0x20; lVar2 != 0; lVar2 = lVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *param_1 = &UNK_1425edce8;
  *(undefined4 *)(param_1 + 0x8f) = 1;
  *(undefined8 *)((longlong)param_1 + 0x47c) = 1;
  *(undefined4 *)((longlong)param_1 + 0x484) = 0;
  param_1[0x91] = 0;
  *(undefined4 *)((longlong)param_1 + 0x494) = 0;
  param_1[0x93] = &UNK_14271e4b8;
  param_1[0x94] = 0;
  param_1[0x95] = 0;
  uVar1 = FUN_140010f60(0,0,0,param_4,0xfffffffffffffffe);
  param_1[0x94] = uVar1;
  *(undefined1 *)(param_1 + 0x96) = 0;
  uVar1 = param_2[1];
  param_1[0x8f] = *param_2;
  param_1[0x90] = uVar1;
  return param_1;
}

