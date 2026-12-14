
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141c67f90(void)

{
  longlong *plVar1;
  ulonglong in_RAX;
  longlong lVar2;
  longlong *plVar3;
  
  if (_DAT_142e99c98 != 0) {
    lVar2 = FUN_14000f0b0();
    plVar3 = *(longlong **)(lVar2 + 0x20);
    in_RAX = *(ulonglong *)(lVar2 + 0x10);
    plVar1 = plVar3 + in_RAX;
    for (; plVar3 != plVar1; plVar3 = plVar3 + 1) {
      lVar2 = *plVar3;
      in_RAX = FUN_141f3ae00(lVar2 + 0x71,&UNK_1420a15a8);
      if ((int)in_RAX == 0) {
        if (lVar2 != 0) {
          return (ulonglong)*(byte *)(_DAT_142e99c98 + 0x1ec);
        }
        break;
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}

