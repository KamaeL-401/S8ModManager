
void FUN_1419f0ce0(longlong param_1)

{
  FUN_141edf240();
  if (*(longlong **)(param_1 + 0x1a0) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419f0d02. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x1a0) + 0x48))();
    return;
  }
  return;
}

