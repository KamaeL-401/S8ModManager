
undefined8 f_145BD60(ushort param_1)

{
  bool bVar1;
  
  if (param_1 < 0x39e) {
    if (param_1 == 0x39d) {
      return 1;
    }
    if (param_1 == 0x50) {
      return 1;
    }
    if (param_1 == 0x5a) {
      return 1;
    }
    if (param_1 == 0xef) {
      return 1;
    }
    if (param_1 == 0x155) {
      return 1;
    }
    bVar1 = param_1 == 0x287;
  }
  else {
    if (param_1 == 0x3a2) {
      return 1;
    }
    if (param_1 == 0x3aa) {
      return 1;
    }
    if (param_1 == 0x3b9) {
      return 1;
    }
    if (param_1 == 0x3c1) {
      return 1;
    }
    bVar1 = param_1 == 0x3c3;
  }
  if (bVar1) {
    return 1;
  }
  return 0;
}

