
void FUN_1419ee230(longlong *param_1)

{
  char cVar1;
  
  if (param_1[0x127] != 0) {
    cVar1 = FUN_141698930();
    if (cVar1 == '\0') {
      cVar1 = FUN_1416989b0(param_1[0x127]);
      if (cVar1 == '\0') goto LAB_1419ee25e;
    }
    return;
  }
LAB_1419ee25e:
                    /* WARNING: Could not recover jumptable at 0x0001419ee26b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x108))(param_1,0);
  return;
}

