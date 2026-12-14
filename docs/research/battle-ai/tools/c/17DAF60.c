
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_1417daf60(longlong param_1,undefined8 param_2)

{
  longlong lVar1;
  uint *puVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (((*(char *)(lVar1 + 0xc) == '\x01') && (lVar1 != 0)) && (*(char *)(lVar1 + 0x14) == '\0')) {
    puVar2 = (uint *)FUN_1417d9cd0(param_1,param_2,0);
    return (ulonglong)*puVar2 + (ulonglong)*(uint *)(lVar1 + 0x10) + lVar1;
  }
  return _DAT_142c0a268;
}

