
void FUN_1419eeb10(longlong param_1)

{
  if (*(longlong **)(param_1 + 0x570) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x570) + 0x48))();
  }
  FUN_141edf240(param_1);
  if (*(longlong **)(param_1 + 0x5a0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x5a0) + 0x48))();
  }
  if (*(longlong **)(param_1 + 0x938) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419eeb59. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x938) + 0x48))();
    return;
  }
  return;
}

