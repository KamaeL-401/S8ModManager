
void FUN_1419ef330(longlong param_1)

{
  FUN_141edfbc0();
  if (*(longlong **)(param_1 + 0x1f8) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419ef352. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x1f8) + 8))();
    return;
  }
  return;
}

