
ushort f_16FBA50(longlong param_1)

{
  ushort uVar1;
  
  uVar1 = *(short *)(param_1 + 8) - 1;
  if ((uVar1 < 400) && (uVar1 = 0, (byte)(*(char *)(param_1 + 0xe) - 1U) < 0x1a)) {
    return 1;
  }
  return uVar1 & 0xff00;
}

