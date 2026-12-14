
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1416fb1e0(longlong param_1,longlong *param_2)

{
  uint uVar1;
  char cVar2;
  code *pcVar3;
  ulonglong in_RAX;
  ulonglong uVar4;
  uint uVar5;
  longlong lVar6;
  
  if (param_2 != (longlong *)0x0) {
    in_RAX = (**(code **)(*param_2 + 0x48))(param_2);
    if (((char)in_RAX != '\0') && (*(char *)(param_1 + 0xe) == '\x1a')) {
      uVar5 = *(ushort *)(param_1 + 8) - 0xfa;
      if (((int)uVar5 < 0) ||
         (uVar1 = *(ushort *)(param_1 + 8) - 0xfb, in_RAX = (ulonglong)uVar1, 0x13 < (byte)uVar1)) {
        lVar6 = 0;
      }
      else {
        uVar4 = (ulonglong)(uVar5 & 0xff);
        if (0x14 < uVar4) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          uVar4 = (*pcVar3)();
          return uVar4;
        }
        lVar6 = *(longlong *)(_DAT_142e98bc8 + 0x575918 + uVar4 * 8);
        in_RAX = _DAT_142e98bc8;
      }
      if (param_2 != (longlong *)0x0) {
        in_RAX = (**(code **)(*param_2 + 0x48))(param_2);
        if ((char)in_RAX != '\0') {
          cVar2 = *(char *)(lVar6 + 0xe);
          if (cVar2 == '\x01') {
            return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) & 1);
          }
          if (cVar2 == '\x02') {
            return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 1 & 1);
          }
          if (cVar2 == '\x03') {
            return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 2 & 1);
          }
          if (cVar2 == '\x04') {
            return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 3 & 1);
          }
          if (cVar2 == '\x05') {
            return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 4 & 1);
          }
        }
      }
      return in_RAX & 0xffffffffffffff00;
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

