
void FUN_14059bea0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 uVar2;
  
  uVar2 = 0xfffffffffffffffe;
  *param_1 = &UNK_14268c9c0;
  FUN_140583420(param_1 + 0x496);
  *param_1 = &UNK_142578988;
  plVar1 = (longlong *)param_1[9];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1 + 2,param_3,param_4,uVar2);
    param_1[9] = 0;
  }
  return;
}

