
undefined1 f_17859D0(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  switch(param_1) {
  case 1:
  case 2:
  case 3:
  case 7:
    return 3;
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0x11:
    return 4;
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    return 7;
  case 0x1f:
  case 0x20:
  case 0x22:
  case 0x26:
    return 5;
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2e:
    return 6;
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x3c:
    uVar1 = 2;
    break;
  case 0x3f:
  case 0x41:
  case 0x43:
    return 8;
  case 0x47:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
    return 9;
  }
  return uVar1;
}

