
/* WARNING: Removing unreachable block (ram,0x00014171e1f4) */
/* WARNING: Removing unreachable block (ram,0x00014171e200) */
/* WARNING: Removing unreachable block (ram,0x00014171e20c) */
/* WARNING: Removing unreachable block (ram,0x00014171e21b) */
/* WARNING: Removing unreachable block (ram,0x00014171e220) */
/* WARNING: Removing unreachable block (ram,0x00014171e225) */
/* WARNING: Removing unreachable block (ram,0x00014171e231) */
/* WARNING: Removing unreachable block (ram,0x00014171e240) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141712a80(longlong param_1)

{
  ushort uVar1;
  longlong lVar2;
  code *pcVar3;
  char cVar4;
  longlong lVar5;
  int *piVar6;
  uint uVar7;
  byte bVar8;
  
  lVar5 = _DAT_142e9a690;
  uVar1 = *(ushort *)(param_1 + 8);
  uVar7 = (uint)uVar1;
  if ((ushort)(uVar1 - 0xbb9) < 300) {
    if (299 < (ulonglong)(uVar7 - 0xbb9)) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      lVar5 = (*pcVar3)();
      return lVar5;
    }
    return _DAT_142e98bc8 + 0x192fa4 + (ulonglong)(uVar7 - 0xbb9) * 0x3e2;
  }
  if ((ushort)(uVar1 - 0xfa1) < 0x14) {
    if (0x13 < (ushort)(uVar1 - 0xfa1)) {
      return _DAT_142c0a268;
    }
    if (0x13 < (ulonglong)(uVar7 - 0xfa1)) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      lVar5 = (*pcVar3)();
      return lVar5;
    }
    return (ulonglong)(uVar7 - 0xfa1) * 0x3e2 + _DAT_142e98bc8 + 0x1dbc7c;
  }
  if (99 < (ushort)(uVar1 + 0xec13)) {
    if ((((*(ushort *)(param_1 + 0x2c) < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
        (_DAT_142c64390 != 0)) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
      return (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) *
                       (ulonglong)*(ushort *)(param_1 + 0x2c) +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
             (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
    }
    return _DAT_142c0a268;
  }
  bVar8 = 4;
  if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
    cVar4 = FUN_1416ac280();
  }
  if (cVar4 != '\x01') {
    if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
      cVar4 = FUN_1416ac280();
    }
    if (cVar4 != '\x04') goto code_r0x00014171e2b2;
  }
  bVar8 = 2;
code_r0x00014171e2b2:
  piVar6 = *(int **)(lVar5 + 0x18);
  while( true ) {
    if (piVar6 == *(int **)(lVar5 + 0x20)) {
      return 0;
    }
    lVar2 = *(longlong *)(piVar6 + 4);
    if (*piVar6 == uVar7 - 0x13ed) break;
    piVar6 = piVar6 + 8;
  }
  if (lVar2 == 0) {
    return 0;
  }
  if ((*(char *)(lVar2 + 0xc) == '\x01') && (*(char *)(lVar2 + 0x14) == '\0')) {
    return (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(lVar2 + 10) * (ulonglong)bVar8 +
                     (ulonglong)*(uint *)(lVar2 + 0x10) + lVar2) +
           (ulonglong)*(uint *)(lVar2 + 0x10) + lVar2;
  }
  return _DAT_142c0a268;
}

