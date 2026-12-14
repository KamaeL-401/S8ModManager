
/* WARNING: Removing unreachable block (ram,0x00014171e25c) */
/* WARNING: Removing unreachable block (ram,0x00014171e2ac) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141712bc0(longlong param_1)

{
  longlong lVar1;
  code *pcVar2;
  char cVar3;
  ushort uVar4;
  longlong lVar5;
  int *piVar6;
  uint uVar7;
  
  lVar5 = _DAT_142e9a690;
  uVar4 = *(ushort *)(param_1 + 8);
  uVar7 = (uint)uVar4;
  if ((ushort)(uVar4 - 0xbb9) < 300) {
    if (299 < (ulonglong)(uVar7 - 0xbb9)) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      lVar5 = (*pcVar2)();
      return lVar5;
    }
    return _DAT_142e98bc8 + 0x192fc6 + (ulonglong)(uVar7 - 0xbb9) * 0x3e2;
  }
  if ((ushort)(uVar4 - 0xfa1) < 0x14) {
    if (0x13 < (ushort)(uVar4 - 0xfa1)) {
      return _DAT_142c0a268;
    }
    if (0x13 < (ulonglong)(uVar7 - 0xfa1)) {
      FUN_140584f70();
      pcVar2 = (code *)swi(3);
      lVar5 = (*pcVar2)();
      return lVar5;
    }
    return (ulonglong)(uVar7 - 0xfa1) * 0x3e2 + _DAT_142e98bc8 + 0x1dbc9e;
  }
  if (99 < (ushort)(uVar4 + 0xec13)) {
    uVar4 = *(short *)(param_1 + 0x2c) + 0x1195;
    if ((((uVar4 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) && (_DAT_142c64390 != 0))
       && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
      return (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar4 +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
    }
    return _DAT_142c0a268;
  }
  if ((_DAT_142e99c98 == 0) || (cVar3 = *(char *)(_DAT_142e99c98 + 0x188), cVar3 == -1)) {
    cVar3 = FUN_1416ac280();
  }
  if (cVar3 != '\x01') {
    if ((_DAT_142e99c98 == 0) || (cVar3 = *(char *)(_DAT_142e99c98 + 0x188), cVar3 == -1)) {
      cVar3 = FUN_1416ac280();
    }
    if (cVar3 != '\x04') {
      if ((_DAT_142e99c98 == 0) || (cVar3 = *(char *)(_DAT_142e99c98 + 0x188), cVar3 == -1)) {
        cVar3 = FUN_1416ac280();
      }
      if ((cVar3 != '\x01') && ((_DAT_142e99c98 == 0 || (*(char *)(_DAT_142e99c98 + 0x188) == -1))))
      {
        FUN_1416ac280();
      }
      piVar6 = *(int **)(lVar5 + 0x18);
      while( true ) {
        if (piVar6 == *(int **)(lVar5 + 0x20)) {
          return 0;
        }
        lVar1 = *(longlong *)(piVar6 + 4);
        if (*piVar6 == uVar7 - 0x13ed) break;
        piVar6 = piVar6 + 8;
      }
      if (lVar1 == 0) {
        return 0;
      }
      if (*(char *)(lVar1 + 0xc) != '\x01') {
        return _DAT_142c0a268;
      }
      if (*(char *)(lVar1 + 0x14) != '\0') {
        return _DAT_142c0a268;
      }
      return (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(lVar1 + 10) * 5 + (ulonglong)*(uint *)(lVar1 + 0x10) +
                      lVar1) + (ulonglong)*(uint *)(lVar1 + 0x10) + lVar1;
    }
  }
  return _DAT_142c0a268;
}

