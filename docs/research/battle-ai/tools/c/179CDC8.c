
undefined1 f_179CDC8(void)

{
  uint uVar1;
  char cVar2;
  longlong lVar3;
  undefined8 uVar4;
  uint uVar5;
  longlong *unaff_RSI;
  byte bVar6;
  undefined8 *unaff_R12;
  undefined1 unaff_R15B;
  undefined4 uStack0000000000000058;
  undefined4 uStack000000000000005c;
  
  uStack0000000000000058 = 1;
  uStack000000000000005c = 6;
  uVar5 = 1;
  while( true ) {
    cVar2 = (**(code **)(*unaff_RSI + 0x48))();
    if (cVar2 == '\0') {
      return unaff_R15B;
    }
    if ((byte)((char)uVar5 - 1U) < 5) {
      bVar6 = *(byte *)((ulonglong)(uVar5 & 0xff) + 0xa9 + (longlong)unaff_RSI);
    }
    else {
      bVar6 = 0;
    }
    lVar3 = FUN_140685840();
    uVar1 = *(uint *)(lVar3 + 0x2c9c);
    lVar3 = FUN_140685840();
    if ((int)(uint)bVar6 < (int)uVar1) break;
    if ((bVar6 != uVar1) && ((int)(uint)bVar6 < *(int *)(lVar3 + 0x2c98))) {
      return unaff_R15B;
    }
    uVar5 = uVar5 + 1;
    if (uVar5 == 6) {
      FUN_141720240(&DAT_142c64650);
      uVar4 = FUN_14171cec0(&DAT_142c64650,0x445c1);
      *unaff_R12 = uVar4;
      return 0;
    }
  }
  return unaff_R15B;
}

