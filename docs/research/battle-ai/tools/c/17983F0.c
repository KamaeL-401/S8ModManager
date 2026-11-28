
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_1417983f0(char param_1)

{
  longlong lVar1;
  
  if (4 < (byte)(param_1 - 1U)) {
    return _DAT_142c0a268;
  }
  FUN_141720240(&DAT_142c64650);
  if (param_1 == '\x01') {
    if (*(char *)(_DAT_142c643a0 + 0xc) != '\x01') {
      return _DAT_142c0a268;
    }
    if (_DAT_142c643a0 == 0) {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0x14) != '\0') {
      return _DAT_142c0a268;
    }
    lVar1 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x802;
  }
  else if (param_1 == '\x02') {
    if (*(char *)(_DAT_142c643a0 + 0xc) != '\x01') {
      return _DAT_142c0a268;
    }
    if (_DAT_142c643a0 == 0) {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0x14) != '\0') {
      return _DAT_142c0a268;
    }
    lVar1 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x803;
  }
  else if (param_1 == '\x03') {
    if (*(char *)(_DAT_142c643a0 + 0xc) != '\x01') {
      return _DAT_142c0a268;
    }
    if (_DAT_142c643a0 == 0) {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0x14) != '\0') {
      return _DAT_142c0a268;
    }
    lVar1 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x7e2;
  }
  else if (param_1 == '\x04') {
    if (*(char *)(_DAT_142c643a0 + 0xc) != '\x01') {
      return _DAT_142c0a268;
    }
    if (_DAT_142c643a0 == 0) {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0x14) != '\0') {
      return _DAT_142c0a268;
    }
    lVar1 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x804;
  }
  else {
    if (param_1 != '\x05') {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0xc) != '\x01') {
      return _DAT_142c0a268;
    }
    if (_DAT_142c643a0 == 0) {
      return _DAT_142c0a268;
    }
    if (*(char *)(_DAT_142c643a0 + 0x14) != '\0') {
      return _DAT_142c0a268;
    }
    lVar1 = (ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x805;
  }
  return (ulonglong)*(uint *)(lVar1 + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0)
         + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
}

