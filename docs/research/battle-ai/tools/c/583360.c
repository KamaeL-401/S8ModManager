
undefined8 *
FUN_140583360(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  
  param_1[0x406] = 0;
  param_1[0x407] = 0;
  param_1[0x408] = 0;
  param_1[0x410] = 0;
  param_1[0x407] = param_1[0x406];
  plVar1 = (longlong *)param_1[0x410];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))
              (plVar1,plVar1 != param_1 + 0x409,param_3,param_4,0xfffffffffffffffe);
    param_1[0x410] = 0;
  }
  *param_1 = 0;
  *(undefined4 *)(param_1 + 1) = 0;
  param_1[2] = 0;
  FUN_14124e4c0(param_1 + 3,0,0x2000);
  param_1[0x403] = 0;
  param_1[0x404] = 0;
  *(undefined4 *)(param_1 + 0x405) = 0;
  param_1[0x411] = 0;
  param_1[0x412] = 0;
  *(undefined4 *)(param_1 + 0x413) = 0;
  return param_1;
}

