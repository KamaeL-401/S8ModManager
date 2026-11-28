
undefined8 f_18463DB(void)

{
  ulonglong uVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined7 uVar5;
  longlong lVar6;
  longlong unaff_RBX;
  undefined4 uVar7;
  undefined8 unaff_RSI;
  longlong unaff_RDI;
  
  uVar7 = (undefined4)unaff_RSI;
  *(undefined4 *)(unaff_RBX + 0x144) = uVar7;
  *(undefined8 *)(unaff_RBX + 0xa0) = unaff_RSI;
  *(undefined8 *)(unaff_RBX + 0x60) = unaff_RSI;
  *(undefined8 *)(unaff_RBX + 0xd8) = unaff_RSI;
  *(undefined8 *)(unaff_RBX + 0x118) = unaff_RSI;
  *(undefined8 *)(unaff_RBX + 0xf8) = unaff_RSI;
  *(undefined4 *)(unaff_RBX + 0x160) = uVar7;
  uVar3 = *(ulonglong *)(*(longlong *)(*(longlong *)(unaff_RDI + 0x18) + 0x130) + 0x60);
  lVar6 = *(longlong *)(unaff_RDI + 0x20);
  if (lVar6 != 0) {
    uVar2 = *(byte *)(*(longlong *)(uVar3 + 0x10) + 0x24d) - 1;
    uVar3 = (ulonglong)uVar2;
    if ((byte)uVar2 < 10) {
      uVar3 = FUN_1416109b0();
      lVar6 = *(longlong *)(unaff_RDI + 0x20);
    }
    if (((lVar6 != 0) && (lVar6 = *(longlong *)(lVar6 + 0x208), lVar6 != 0)) &&
       (uVar1 = CONCAT71((int7)((ulonglong)unaff_RSI >> 8),1 < *(uint *)(lVar6 + 0x1a8)),
       uVar3 = uVar1 & 0xffffffff, (int)uVar1 != 0)) {
      FUN_14160cbe0(lVar6,1);
      FUN_141847e50();
      FUN_1416af280();
      *(undefined4 *)(unaff_RBX + 0x154) = 1;
      *(undefined4 *)(unaff_RBX + 0x150) = uVar7;
      uVar4 = FUN_1417ee130();
      uVar5 = (undefined7)((ulonglong)uVar4 >> 8);
      goto LAB_141845ba2;
    }
  }
  uVar5 = (undefined7)(uVar3 >> 8);
LAB_141845ba2:
  return CONCAT71(uVar5,1);
}

