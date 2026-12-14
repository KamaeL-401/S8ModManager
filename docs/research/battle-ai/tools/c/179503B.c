
void f_179503B(undefined8 param_1,undefined8 param_2,longlong param_3)

{
  ushort in_AX;
  short *psVar1;
  ulonglong uVar2;
  longlong lVar3;
  short *unaff_RBX;
  longlong unaff_RBP;
  ulonglong uVar4;
  ulonglong unaff_RDI;
  ulonglong in_stack_00003050;
  
  if (((*(char *)(param_3 + 0xc) == '\x01') && (param_3 != 0)) &&
     (*(char *)(param_3 + 0x14) == (char)unaff_RDI)) {
    unaff_RBX = (short *)((ulonglong)
                          *(uint *)((ulonglong)*(ushort *)(param_3 + 10) * (ulonglong)in_AX +
                                    (ulonglong)*(uint *)(param_3 + 0x10) + param_3) +
                          (ulonglong)*(uint *)(param_3 + 0x10) + param_3);
  }
  FUN_140014c70();
  uVar2 = unaff_RDI & 0xffffffff;
  if ((unaff_RBX != (short *)0x0) && (psVar1 = unaff_RBX, *unaff_RBX != (short)uVar2)) {
    do {
      psVar1 = psVar1 + 1;
      uVar2 = (ulonglong)((int)uVar2 + 1);
    } while (*psVar1 != (short)unaff_RDI);
  }
  uVar4 = 0xfff;
  if (uVar2 < 0xfff) {
    uVar4 = uVar2;
  }
  FUN_140014c70();
  uVar2 = unaff_RDI & 0xffffffff;
  if ((unaff_RBX != (short *)0x0) && (psVar1 = unaff_RBX, *unaff_RBX != (short)uVar2)) {
    do {
      psVar1 = psVar1 + 1;
      uVar2 = (ulonglong)((int)uVar2 + 1);
    } while (*psVar1 != (short)unaff_RDI);
  }
  if (uVar2 + 1 <= uVar4) {
    uVar4 = uVar2 + 1;
  }
  if (uVar4 != 0) {
    lVar3 = unaff_RBP - (longlong)unaff_RBX;
    do {
      unaff_RDI = (ulonglong)((int)unaff_RDI + 1);
      *(short *)(lVar3 + 0x18 + (longlong)unaff_RBX) = *unaff_RBX;
      unaff_RBX = unaff_RBX + 1;
    } while (unaff_RDI < uVar4);
  }
  FUN_140596db0(&stack0x00000030);
  FUN_1412286e0(in_stack_00003050 ^ (ulonglong)&stack0x00000000);
  return;
}

