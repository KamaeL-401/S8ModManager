
void FUN_141be50f0(undefined8 param_1,longlong param_2,longlong *param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong alStack_50 [7];
  longlong *plStack_18;
  
  if (param_2 != 0) {
    plStack_18 = (longlong *)0x0;
    puVar1 = (undefined8 *)param_3[7];
    if (puVar1 != (undefined8 *)0x0) {
      plStack_18 = (longlong *)
                   (**(code **)*puVar1)(puVar1,alStack_50,param_3,param_4,0xfffffffffffffffe);
    }
    FUN_140010830(param_2 + 0x10,alStack_50);
    if (plStack_18 != (longlong *)0x0) {
      (**(code **)(*plStack_18 + 0x20))
                (plStack_18,CONCAT71((int7)((ulonglong)alStack_50 >> 8),plStack_18 != alStack_50));
    }
  }
  plVar2 = (longlong *)param_3[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_3);
    param_3[7] = 0;
  }
  return;
}

