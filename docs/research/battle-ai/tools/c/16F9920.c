
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1416f9920(longlong param_1)

{
  code *pcVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  
  uVar3 = (ulonglong)(ushort)(*(byte *)(param_1 + 8) + 0xfa);
  if (399 < (ushort)(*(byte *)(param_1 + 8) + 0xf9)) {
    return 0;
  }
  if (uVar3 < 0x191) {
    return *(undefined8 *)(_DAT_142e98bc8 + 0x574290 + uVar3 * 8);
  }
  FUN_140584f70();
  pcVar1 = (code *)swi(3);
  uVar2 = (*pcVar1)();
  return uVar2;
}

