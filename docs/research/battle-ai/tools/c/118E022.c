
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_118E022(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  float fVar5;
  undefined4 uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  int iVar20;
  longlong lVar21;
  float *pfVar22;
  uint uVar23;
  ulonglong uVar24;
  int *piVar25;
  undefined8 unaff_RBX;
  longlong unaff_RSI;
  undefined8 unaff_RDI;
  undefined8 *puVar26;
  ulonglong uVar27;
  float *pfVar28;
  longlong in_R11;
  float fVar29;
  float fVar30;
  float fVar31;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM7_Da;
  undefined4 unaff_XMM7_Dc;
  undefined4 unaff_XMM8_Da;
  undefined4 unaff_XMM8_Dc;
  undefined4 unaff_XMM9_Da;
  undefined4 unaff_XMM9_Dc;
  undefined4 unaff_XMM10_Da;
  undefined4 unaff_XMM10_Dc;
  undefined4 unaff_XMM11_Da;
  undefined4 unaff_XMM11_Dc;
  float fStack0000000000000030;
  float fStack0000000000000034;
  float fStack0000000000000038;
  float fStack000000000000003c;
  undefined4 in_stack_00000040;
  undefined4 in_stack_00000048;
  undefined4 in_stack_00000050;
  undefined4 in_stack_00000058;
  undefined4 in_stack_00000060;
  undefined4 in_stack_00000068;
  undefined4 in_stack_00000070;
  undefined4 in_stack_00000078;
  undefined4 in_stack_00000080;
  undefined4 in_stack_00000088;
  undefined4 in_stack_00000090;
  undefined4 in_stack_00000098;
  longlong in_stack_000000b0;
  
  *(undefined8 *)(in_R11 + 0x10) = unaff_RBX;
  *(undefined8 *)(in_R11 + 0x18) = unaff_RDI;
  if ((unaff_RSI != 0) && ((*(byte *)(unaff_RSI + 0x34) & 10) == 0)) {
    puVar26 = (undefined8 *)
              ((ulonglong)*(uint *)(unaff_RSI + 0x28) * 0x10 + *(longlong *)(unaff_RSI + 0x138));
    *(uint *)(unaff_RSI + 0x28) = *(uint *)(unaff_RSI + 0x28) + 1;
    lVar21 = _DAT_142ea6858;
    *puVar26 = 0x680;
    if (*(char *)(lVar21 + 0x12) == '\0') {
      iVar20 = FUN_14125eb40();
      lVar21 = (longlong)iVar20;
    }
    else {
      QueryPerformanceCounter();
      lVar21 = in_stack_000000b0;
    }
    puVar26[1] = lVar21;
  }
  fVar9 = _DAT_1427ab1e8;
  fVar8 = _DAT_1427aac34;
  fVar7 = _DAT_1427aa9f0;
  uVar6 = _DAT_1427aa5ac;
  fVar5 = _DAT_142756574;
  if ((*(char *)(param_1 + 0x309) != '\0') && (*(int *)(param_1 + 0x1b4) != 0)) {
    lVar21 = *(longlong *)(param_1 + 0x428);
    uVar24 = 0;
    uVar10 = unaff_XMM11_Da;
    uVar11 = unaff_XMM11_Dc;
    uVar12 = unaff_XMM10_Da;
    uVar13 = unaff_XMM10_Dc;
    uVar14 = unaff_XMM9_Da;
    uVar15 = unaff_XMM9_Dc;
    uVar16 = unaff_XMM8_Da;
    uVar17 = unaff_XMM8_Dc;
    in_stack_00000080 = unaff_XMM7_Da;
    in_stack_00000088 = unaff_XMM7_Dc;
    uVar18 = unaff_XMM6_Da;
    uVar19 = unaff_XMM6_Dc;
    if (*(int *)(param_1 + 0x1b4) != 0) {
      do {
        in_stack_00000098 = uVar19;
        in_stack_00000090 = uVar18;
        in_stack_00000078 = uVar17;
        in_stack_00000070 = uVar16;
        in_stack_00000068 = uVar15;
        in_stack_00000060 = uVar14;
        in_stack_00000058 = uVar13;
        in_stack_00000050 = uVar12;
        in_stack_00000048 = uVar11;
        in_stack_00000040 = uVar10;
        lVar1 = *(longlong *)(param_1 + 0x4b0);
        if ((*(byte *)(lVar1 + uVar24 * 6) & 1) != 0) {
          uVar27 = (ulonglong)*(ushort *)(lVar1 + 4 + uVar24 * 6);
          pfVar28 = (float *)((ulonglong)*(ushort *)(lVar1 + 2 + uVar24 * 6) * 0x10 + lVar21);
          lVar1 = lVar21 + uVar27 * 0x10;
          fVar31 = *(float *)(lVar1 + 4) - pfVar28[1];
          fVar30 = *(float *)(lVar21 + uVar27 * 0x10) - *pfVar28;
          fVar29 = *(float *)(lVar1 + 8) - pfVar28[2];
          if (fVar31 * fVar31 + fVar30 * fVar30 + fVar29 * fVar29 <= fVar8) {
            lVar2 = *(longlong *)(param_1 + 0x440);
            puVar26 = (undefined8 *)(lVar2 + uVar27 * 0x10);
            uVar3 = *puVar26;
            uVar4 = puVar26[1];
            fStack0000000000000030 = (float)uVar3;
            fStack0000000000000034 = (float)((ulonglong)uVar3 >> 0x20);
            fStack0000000000000038 = (float)uVar4;
            piVar25 = (int *)(uVar27 * 0x38 + *(longlong *)(param_1 + 0x4c8));
            fStack000000000000003c = (float)((ulonglong)uVar4 >> 0x20);
            iVar20 = *piVar25;
            fVar29 = fVar5;
            if (iVar20 != -1) {
              pfVar22 = (float *)((longlong)iVar20 * 0x10 + lVar2);
              fStack0000000000000030 = fStack0000000000000030 + *pfVar22;
              fStack0000000000000034 = fStack0000000000000034 + pfVar22[1];
              fStack0000000000000038 = fStack0000000000000038 + pfVar22[2];
              fStack000000000000003c = fStack000000000000003c + pfVar22[3];
              fVar29 = fVar7;
            }
            iVar20 = piVar25[1];
            if (iVar20 != -1) {
              fVar29 = fVar29 + fVar5;
              pfVar22 = (float *)((longlong)iVar20 * 0x10 + lVar2);
              fStack0000000000000030 = fStack0000000000000030 + *pfVar22;
              fStack0000000000000034 = fStack0000000000000034 + pfVar22[1];
              fStack0000000000000038 = fStack0000000000000038 + pfVar22[2];
              fStack000000000000003c = fStack000000000000003c + pfVar22[3];
            }
            fVar29 = fVar9 / fVar29;
            _fStack0000000000000030 =
                 CONCAT44(fStack0000000000000034 * fVar29,fStack0000000000000030 * fVar29);
            _fStack0000000000000038 =
                 CONCAT44(fStack000000000000003c * fVar29,fStack0000000000000038 * fVar29);
            FUN_14119f990(fVar29,pfVar28,lVar1,&stack0x00000030,uVar6);
          }
        }
        uVar23 = (int)uVar24 + 1;
        uVar24 = (ulonglong)uVar23;
        uVar10 = in_stack_00000040;
        uVar11 = in_stack_00000048;
        uVar12 = in_stack_00000050;
        uVar13 = in_stack_00000058;
        uVar14 = in_stack_00000060;
        uVar15 = in_stack_00000068;
        uVar16 = in_stack_00000070;
        uVar17 = in_stack_00000078;
        uVar18 = in_stack_00000090;
        uVar19 = in_stack_00000098;
      } while (uVar23 < *(uint *)(param_1 + 0x1b4));
    }
  }
  if (unaff_RSI != 0) {
    if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
      iVar20 = FUN_14125eb40();
      in_stack_000000b0 = (longlong)iVar20;
    }
    else {
      QueryPerformanceCounter(&stack0x000000b0);
    }
    if ((*(byte *)(unaff_RSI + 0x34) & 10) == 0) {
      puVar26 = (undefined8 *)
                ((ulonglong)*(uint *)(unaff_RSI + 0x28) * 0x10 + *(longlong *)(unaff_RSI + 0x138));
      *(uint *)(unaff_RSI + 0x28) = *(uint *)(unaff_RSI + 0x28) + 1;
      *puVar26 = 0x681;
      puVar26[1] = in_stack_000000b0;
    }
  }
  return;
}

