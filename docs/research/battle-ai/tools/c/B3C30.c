
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400b3c30(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  
  *param_1 = _DAT_142c0a268;
  param_1[1] = _DAT_142c0a268;
  param_1[2] = _DAT_142c0a268;
  param_1[3] = _DAT_142c0a268;
  plVar1 = (longlong *)param_1[0xb];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1 + 4,param_3,param_4,0xfffffffffffffffe);
    param_1[0xb] = 0;
  }
  param_1[0xd] = param_1[0xc];
  plVar1 = (longlong *)param_1[0x16];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1 + 0xf);
    param_1[0x16] = 0;
  }
  return;
}

