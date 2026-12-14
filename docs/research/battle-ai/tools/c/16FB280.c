
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1416fb280(longlong param_1,longlong *param_2)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  code *pcVar4;
  ulonglong in_RAX;
  ulonglong uVar5;
  uint uVar6;
  longlong lVar7;
  
  if ((param_2 != (longlong *)0x0) &&
     (in_RAX = (**(code **)(*param_2 + 0x48))(param_2), (char)in_RAX != '\0')) {
    bVar3 = *(byte *)(param_1 + 0xe);
    in_RAX = 0;
    if (bVar3 != 0x19) {
      if (bVar3 == 0x1a) {
        in_RAX = (**(code **)(*param_2 + 0x48))(param_2);
        if (((char)in_RAX != '\0') && (*(char *)(param_1 + 0xe) == '\x1a')) {
          uVar6 = *(ushort *)(param_1 + 8) - 0xfa;
          if (((int)uVar6 < 0) ||
             (uVar1 = *(ushort *)(param_1 + 8) - 0xfb, in_RAX = (ulonglong)uVar1, 0x13 < (byte)uVar1
             )) {
            lVar7 = 0;
          }
          else {
            uVar5 = (ulonglong)(uVar6 & 0xff);
            if (0x14 < uVar5) {
              FUN_140584f70();
              pcVar4 = (code *)swi(3);
              uVar5 = (*pcVar4)();
              return uVar5;
            }
            lVar7 = *(longlong *)(_DAT_142e98bc8 + 0x575918 + uVar5 * 8);
            in_RAX = _DAT_142e98bc8;
          }
          if ((param_2 != (longlong *)0x0) &&
             (in_RAX = (**(code **)(*param_2 + 0x48))(param_2), (char)in_RAX != '\0')) {
            cVar2 = *(char *)(lVar7 + 0xe);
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
          return in_RAX & 0xffffffffffffff00;
        }
      }
      else {
        in_RAX = 0;
        switch(bVar3 - 1) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
          return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 1 & 1);
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
          return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 2 & 1);
        case 0x13:
        case 0x14:
        case 0x17:
          return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) >> 3 & 1);
        case 0x16:
          return (ulonglong)(*(byte *)((longlong)param_2 + 0x83) & 1);
        }
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

