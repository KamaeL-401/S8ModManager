
int f_17B0858(void)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  int unaff_EBP;
  longlong unaff_RSI;
  int unaff_R12D;
  int unaff_R13D;
  char unaff_R14B;
  int unaff_R15D;
  
  iVar1 = unaff_R13D;
  if (*(char *)(unaff_RSI + 0x309) != (char)unaff_R13D) {
    lVar2 = FUN_140685840();
    iVar1 = *(int *)(lVar2 + 0x2d64);
  }
  if (unaff_R14B == '\x01') {
    lVar2 = FUN_140685840();
    iVar3 = *(int *)(lVar2 + 0x2d68);
  }
  else {
    iVar3 = unaff_R13D;
    if (unaff_R14B == '\x03') {
      lVar2 = FUN_140685840();
      iVar3 = *(int *)(lVar2 + 0x2d6c);
    }
  }
  iVar1 = unaff_R12D + iVar3 + iVar1 + unaff_EBP + unaff_R15D + 1;
  if (iVar1 < 1) {
    iVar1 = unaff_R13D;
  }
  return iVar1;
}

