
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141764ad0(void)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  uint uVar6;
  
  uVar6 = 0xdb;
  uVar5 = 0xdb;
  do {
    if ((ushort)((short)uVar5 - 1U) < 400) {
      if (400 < (uVar5 & 0xffff)) {
        FUN_140584f70();
        pcVar2 = (code *)swi(3);
        uVar4 = (*pcVar2)();
        return uVar4;
      }
      plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (uVar5 & 0xffff) * 8);
      if (((plVar1 != (longlong *)0x0) &&
          (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) &&
         (*(char *)((longlong)plVar1 + 0x3a) != '\0')) {
        return 1;
      }
    }
    uVar6 = uVar6 + 1;
    uVar5 = (ulonglong)uVar6;
    if (uVar6 == 0xde) {
      return 0;
    }
  } while( true );
}

