
undefined8 *
FUN_1405b3640(undefined8 *param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  *param_1 = &UNK_14268ef98;
  FUN_140583420(param_1 + 0x496);
  *param_1 = &UNK_142578988;
  plVar1 = (longlong *)param_1[9];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1 + 2,param_3,param_4,uVar2);
    param_1[9] = 0;
  }
  if ((param_2 & 1) != 0) {
    func_0x000141228704(param_1,0x2520);
  }
  return param_1;
}

