
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141798e70(longlong *param_1)

{
  undefined1 uVar1;
  char cVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  if ((param_1 == (longlong *)0x0) ||
     (cVar2 = (**(code **)(*param_1 + 0x48))(), lVar6 = _DAT_142c0a268, cVar2 == '\0')) {
    return _DAT_142c0a268;
  }
  cVar2 = *(char *)((longlong)param_1 + 0x24);
  if (cVar2 == '\x01') {
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar6 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x201 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  else if (cVar2 == '\x02') {
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      return (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x202 + _DAT_142c643a0 +
                      (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    if (cVar2 == '\x03') {
      uVar3 = FUN_1417f4470();
      lVar4 = FUN_140014490(uVar3);
      lVar6 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar6 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x46d +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
      uVar1 = *(undefined1 *)((longlong)param_1 + 0x23);
      uVar3 = FUN_1417987d0(*(undefined1 *)((longlong)param_1 + 0x22));
      uVar5 = FUN_140014c70();
      FUN_140014c50(uVar5,lVar4,0x2000,lVar6,uVar3,uVar1);
      return lVar4;
    }
    if ((4 < (byte)(*(char *)((longlong)param_1 + 0x22) - 1U)) &&
       ((((longlong *)param_1[3] == (longlong *)0x0 ||
         (cVar2 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar2 == '\0')) &&
        (*(char *)((longlong)param_1 + 0x29) != '\0')))) {
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        return (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x3c7 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
      }
      return _DAT_142c0a268;
    }
  }
  return lVar6;
}

