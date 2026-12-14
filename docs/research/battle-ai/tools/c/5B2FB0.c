
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_5B2FB0(void)

{
  int iVar1;
  undefined8 uVar2;
  longlong unaff_RDI;
  longlong lVar3;
  undefined8 uStack0000000000000030;
  longlong lStack0000000000000048;
  longlong lStack0000000000000050;
  
  if (unaff_RDI != 0) {
    lStack0000000000000048 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lStack0000000000000048 =
           (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x133 + _DAT_142c643a0 +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    lStack0000000000000050 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lStack0000000000000050 =
           (ulonglong)
           *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x134 + _DAT_142c643a0 +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
    lVar3 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar3 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x991 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    uStack0000000000000030 = 0;
    iVar1 = FUN_1417d8a00(&stack0x00000048,2,lVar3);
    if (iVar1 == 0) {
      if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
        *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) | 4;
      }
      uVar2 = FUN_14000f0b0();
      FUN_14000f150(uVar2);
      return;
    }
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffb;
      return;
    }
  }
  return;
}

