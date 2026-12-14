
void FUN_141d09410(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x18);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x108))(plVar1,0);
    (**(code **)(*(longlong *)plVar1[0x34] + 0x108))((longlong *)plVar1[0x34],0);
    (**(code **)(*(longlong *)plVar1[0x35] + 0x108))((longlong *)plVar1[0x35],0);
                    /* WARNING: Could not recover jumptable at 0x000141d09462. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(longlong *)plVar1[0x36] + 0x108))((longlong *)plVar1[0x36],0);
    return;
  }
  return;
}

