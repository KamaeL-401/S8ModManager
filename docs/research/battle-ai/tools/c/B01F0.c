
void FUN_1400b01f0(undefined8 param_1,longlong *param_2,longlong *param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 uVar3;
  undefined4 auStack_20 [2];
  undefined8 uStack_18;
  
  uVar3 = 0xfffffffffffffffe;
  lVar1 = FUN_140014ed0();
  auStack_20[0] = 0x37;
  uStack_18 = 0;
  plVar2 = (longlong *)
           (**(code **)(**(longlong **)(lVar1 + 0x28) + 0x28))
                     (*(longlong **)(lVar1 + 0x28),0x2298,auStack_20,param_4,uVar3);
  if (param_2 == (longlong *)0x0) {
    param_2 = plVar2;
    param_3 = plVar2;
  }
  *plVar2 = (longlong)param_2;
  plVar2[1] = (longlong)param_3;
  return;
}

