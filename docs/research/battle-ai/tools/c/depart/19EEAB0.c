
void FUN_1419eeab0(longlong param_1)

{
  if (*(longlong **)(param_1 + 0x938) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x938) + 0x50))();
  }
  if (*(longlong **)(param_1 + 0x5a0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x5a0) + 0x50))();
  }
  FUN_141edf9e0(param_1);
  if (*(longlong **)(param_1 + 0x570) != (longlong *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001419eeaf9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(longlong **)(param_1 + 0x570) + 0x50))();
    return;
  }
  return;
}

