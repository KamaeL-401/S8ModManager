
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1416fb590(longlong param_1)

{
  code *pcVar1;
  undefined8 uVar2;
  int iVar3;
  ulonglong uVar4;
  
  if (*(char *)(param_1 + 0xe) == '\x1a') {
    iVar3 = *(ushort *)(param_1 + 8) - 0xfa;
    if ((-1 < iVar3) && ((byte)((char)*(ushort *)(param_1 + 8) + 5U) < 0x14)) {
      uVar4 = (ulonglong)(byte)iVar3;
      if (uVar4 < 0x15) {
        return *(undefined8 *)(_DAT_142e98bc8 + 0x575918 + uVar4 * 8);
      }
      FUN_140584f70();
      pcVar1 = (code *)swi(3);
      uVar2 = (*pcVar1)();
      return uVar2;
    }
  }
  return 0;
}

