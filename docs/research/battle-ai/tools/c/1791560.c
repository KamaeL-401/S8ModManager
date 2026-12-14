
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141791560(longlong param_1,longlong param_2)

{
  char cVar1;
  ushort uVar2;
  code *pcVar3;
  longlong lVar4;
  
  cVar1 = *(char *)(param_2 + 10);
  if (cVar1 == '\x01') {
    if ((*(byte *)(param_2 + 0xc) < 0x97) && (*(byte *)(param_2 + 0xe) < 4)) {
      *(byte *)((ulonglong)*(byte *)(param_2 + 0xc) + 0x138 + param_1) = *(byte *)(param_2 + 0xe);
    }
  }
  else if (cVar1 == '\x02') {
    if ((*(byte *)(param_2 + 0xc) < 0x97) && (*(byte *)(param_2 + 0xe) < 4)) {
      *(byte *)((ulonglong)*(byte *)(param_2 + 0xc) + 0x1cf + param_1) = *(byte *)(param_2 + 0xe);
      *(undefined4 *)(param_1 + 0x374) = 0xffffffff;
      return;
    }
  }
  else if (cVar1 == '\x03') {
    uVar2 = *(ushort *)(param_2 + 0xc);
    if ((byte)((char)uVar2 - 1U) < 0x96) {
      if (0x96 < ((ulonglong)uVar2 & 0xff)) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      lVar4 = *(longlong *)(_DAT_142e98bc8 + 0x545990 + ((ulonglong)uVar2 & 0xff) * 8);
    }
    else {
      lVar4 = 0;
    }
    if (*(char *)(lVar4 + 9) == '\x01') {
      FUN_14175cbd0(param_1,*(undefined1 *)(lVar4 + 0x10),(int)*(short *)(lVar4 + 0xe),0,0,0,0,0,0);
      return;
    }
    if (uVar2 < 0x97) {
      *(bool *)((ulonglong)uVar2 + 0x266 + param_1) = *(char *)(param_2 + 0xe) != '\0';
      return;
    }
  }
  return;
}

