
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14170a360(ushort param_1)

{
  code *pcVar1;
  undefined8 uVar2;
  
  if (399 < (ushort)(param_1 - 1)) {
    return 0;
  }
  if ((ulonglong)param_1 < 0x191) {
    return *(undefined8 *)(_DAT_142e98bc8 + 0x574290 + (ulonglong)param_1 * 8);
  }
  FUN_140584f70();
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

