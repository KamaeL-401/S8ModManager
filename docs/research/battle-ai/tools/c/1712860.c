
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141712860(longlong param_1,byte param_2)

{
  code *pcVar1;
  
  if (5 < (byte)(param_2 - 1)) {
    *(undefined8 *)(param_1 + 0x10) = 0;
    return;
  }
  if ((ulonglong)param_2 < 7) {
    *(undefined8 *)(param_1 + 0x10) =
         *(undefined8 *)(_DAT_142e98bc8 + 0x5469a8 + (ulonglong)param_2 * 8);
    return;
  }
  FUN_140584f70();
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

