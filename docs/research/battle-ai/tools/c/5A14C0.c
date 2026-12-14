
undefined8 * FUN_1405a14c0(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  longlong lVar2;
  
  *param_1 = *param_2;
  *(undefined4 *)(param_1 + 1) = *(undefined4 *)(param_2 + 1);
  lVar2 = 0x800;
  param_1[2] = param_2[2];
  puVar1 = param_1 + 3;
  do {
    *(undefined2 *)puVar1 =
         *(undefined2 *)(((longlong)param_2 - (longlong)param_1) + (longlong)puVar1);
    *(undefined2 *)((longlong)puVar1 + 2) =
         *(undefined2 *)(((longlong)param_2 - (longlong)param_1) + 2 + (longlong)puVar1);
    puVar1 = (undefined8 *)((longlong)puVar1 + 4);
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  param_1[0x403] = param_2[0x403];
  param_1[0x404] = param_2[0x404];
  *(undefined4 *)(param_1 + 0x405) = *(undefined4 *)(param_2 + 0x405);
  if (param_1 + 0x406 != param_2 + 0x406) {
    FUN_1400e7200(param_1 + 0x406,param_2 + 0x406);
  }
  FUN_140010830(param_1 + 0x409,param_2 + 0x409);
  param_1[0x411] = param_2[0x411];
  param_1[0x412] = param_2[0x412];
  *(undefined4 *)(param_1 + 0x413) = *(undefined4 *)(param_2 + 0x413);
  return param_1;
}

