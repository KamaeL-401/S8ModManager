
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1826540(void)

{
  char cVar1;
  undefined2 uVar2;
  uint uVar3;
  longlong unaff_R12;
  longlong *unaff_R14;
  
  LeaveCriticalSection();
  func_0x0001416fcdf0();
  *(ushort *)(unaff_R12 + 0x120) = *(ushort *)(unaff_R12 + 0x120) | 0x400;
  func_0x0001417037c0();
  FUN_14175bac0();
  (**(code **)(*unaff_R14 + 0x48))();
  FUN_140685840();
  FUN_14179e1b0();
  cVar1 = FUN_1417b0580();
  if (cVar1 != '\0') {
    uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x5bde) + 1;
    uVar2 = (undefined2)uVar3;
    if (0xffff < uVar3) {
      uVar2 = 0xffff;
    }
    *(undefined2 *)(_DAT_142e98bc8 + 0x5bde) = uVar2;
  }
  cVar1 = (**(code **)(*unaff_R14 + 0x48))();
  if ((cVar1 != '\0') && (unaff_R14 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      FUN_141bcc0a0();
    }
    FUN_141b8b120(4,0x41,0);
    if ((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) {
      FUN_141bcc0a0();
    }
  }
  return;
}

