
void FUN_140583420(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  
  plVar1 = (longlong *)param_1[10];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1 + 3,param_3,param_4,0xfffffffffffffffe);
    param_1[10] = 0;
  }
  lVar2 = *param_1;
  if (lVar2 != 0) {
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),lVar2);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

