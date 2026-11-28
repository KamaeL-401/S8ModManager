
void FUN_1419ef430(longlong param_1)

{
  FUN_141edf240();
  if (*(longlong **)(param_1 + 0x1f0) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419ef452. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x48))();
    return;
  }
  return;
}

