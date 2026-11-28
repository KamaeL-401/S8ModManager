
void FUN_1419f31a0(longlong param_1)

{
  FUN_141edfbc0();
  if (*(longlong **)(param_1 + 0x1a8) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419f31c2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x1a8) + 8))();
    return;
  }
  return;
}

