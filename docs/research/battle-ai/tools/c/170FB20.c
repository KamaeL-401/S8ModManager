
undefined8 *
FUN_14170fb20(undefined8 param_1,undefined8 *param_2,ulonglong param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined1 auStack_60 [32];
  undefined1 auStack_40 [40];
  
  puVar1 = (undefined8 *)FUN_141710880(param_1,auStack_60,param_3,param_4,0xfffffffffffffffe);
  puVar2 = (undefined8 *)FUN_141710900(param_1,auStack_40,param_3 & 0xff);
  *param_2 = &UNK_142595610;
  param_2[4] = &UNK_142595610;
  param_2[1] = puVar2[1];
  param_2[2] = puVar2[2];
  *(undefined1 *)(param_2 + 3) = *(undefined1 *)(puVar2 + 3);
  *(undefined1 *)((longlong)param_2 + 0x19) = *(undefined1 *)((longlong)puVar2 + 0x19);
  param_2[5] = puVar1[1];
  param_2[6] = puVar1[2];
  *(undefined1 *)(param_2 + 7) = *(undefined1 *)(puVar1 + 3);
  *(undefined1 *)((longlong)param_2 + 0x39) = *(undefined1 *)((longlong)puVar1 + 0x19);
  *puVar2 = &UNK_142595628;
  *puVar1 = &UNK_142595628;
  return param_2;
}

