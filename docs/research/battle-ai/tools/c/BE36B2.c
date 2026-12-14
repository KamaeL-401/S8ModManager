
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_BE36B2(void)

{
  undefined8 *puVar1;
  float fVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  char cVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  ulonglong uVar12;
  longlong *plVar13;
  uint uVar14;
  ulonglong uVar15;
  undefined8 uVar16;
  float *pfVar17;
  undefined4 *puVar18;
  undefined4 *unaff_RBX;
  float *pfVar19;
  undefined4 *unaff_RBP;
  longlong lVar20;
  uint unaff_EDI;
  uint uVar21;
  uint *puVar22;
  undefined8 uVar23;
  longlong lVar24;
  longlong lVar25;
  undefined2 *unaff_R12;
  undefined4 *unaff_R13;
  uint unaff_R14D;
  uint uVar26;
  uint uVar27;
  longlong unaff_R15;
  longlong lVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  undefined4 extraout_XMM0_Dc;
  undefined4 extraout_XMM0_Dc_00;
  undefined4 extraout_XMM0_Dc_01;
  undefined4 extraout_XMM0_Dc_02;
  undefined4 extraout_XMM0_Dd;
  undefined4 extraout_XMM0_Dd_00;
  undefined4 extraout_XMM0_Dd_01;
  undefined4 extraout_XMM0_Dd_02;
  undefined4 uVar32;
  undefined4 uVar33;
  undefined4 uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined4 uVar38;
  undefined4 uVar39;
  undefined4 uVar40;
  undefined4 uVar41;
  undefined4 uVar42;
  undefined4 uVar43;
  undefined4 uVar44;
  undefined4 uVar45;
  undefined4 uVar46;
  undefined4 uVar47;
  undefined4 uVar48;
  undefined4 uVar49;
  undefined4 uVar50;
  undefined4 uVar51;
  undefined4 uVar52;
  undefined4 uVar53;
  undefined4 uVar54;
  undefined4 uVar55;
  float unaff_XMM6_Da;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  uint unaff_XMM14_Da;
  float unaff_XMM15_Da;
  uint7 uVar61;
  undefined4 *in_stack_00000020;
  
code_r0x000140be36b2:
  cVar6 = func_0x000140bb0650(unaff_RBP + 0xd0);
  if (cVar6 == '\0') goto LAB_140be35b2;
  iVar8 = unaff_EDI * 2;
  uVar15 = (ulonglong)in_stack_00000020 & 0xffffffff00000000;
  *unaff_RBP = 0;
  cVar6 = FUN_140cca520(unaff_RBP + 0xd0,0,0);
  uVar40 = (undefined4)(uVar15 >> 0x20);
  if (cVar6 != '\0') {
    unaff_RBP[-0x1d] = 0;
    unaff_RBP[-0x1e] = 0;
    uVar15 = uVar15 & 0xffffffff00000000;
    *(undefined8 *)(unaff_RBP + -0x1c) = 0;
    cVar6 = FUN_140cc9e20(unaff_RBP + 0xd0,2,0,0,uVar15);
    uVar40 = (undefined4)(uVar15 >> 0x20);
    if (cVar6 != '\0') {
      puVar11 = *(undefined4 **)(unaff_RBP + -0x1c);
      uVar7 = 0;
      if (3 < unaff_EDI) {
        uVar7 = (unaff_EDI - 4 >> 2) + 1;
        uVar15 = (ulonglong)uVar7;
        uVar7 = uVar7 * 4;
        do {
          *puVar11 = *unaff_RBX;
          puVar11[1] = unaff_RBX[1];
          puVar11[2] = unaff_RBX[2];
          puVar11[3] = unaff_RBX[3];
          puVar11[4] = unaff_RBX[4];
          puVar11[5] = unaff_RBX[5];
          puVar11[6] = unaff_RBX[6];
          puVar11[7] = unaff_RBX[7];
          puVar11[8] = unaff_RBX[8];
          puVar11[9] = unaff_RBX[9];
          puVar11[10] = unaff_RBX[10];
          puVar11[0xb] = unaff_RBX[0xb];
          puVar11[0xc] = unaff_RBX[0xc];
          puVar11[0xd] = unaff_RBX[0xd];
          puVar11[0xe] = unaff_RBX[0xe];
          puVar11[0xf] = unaff_RBX[0xf];
          puVar11[0x10] = unaff_RBX[0x10];
          puVar11[0x11] = unaff_RBX[0x11];
          puVar11[0x12] = unaff_RBX[0x12];
          puVar11[0x13] = unaff_RBX[0x13];
          puVar11[0x14] = unaff_RBX[0x14];
          puVar11[0x15] = unaff_RBX[0x15];
          puVar11[0x16] = unaff_RBX[0x16];
          puVar18 = unaff_RBX + 0x17;
          unaff_RBX = unaff_RBX + 0x18;
          puVar11[0x17] = *puVar18;
          puVar11 = puVar11 + 0x18;
          uVar15 = uVar15 - 1;
        } while (uVar15 != 0);
      }
      if (uVar7 < unaff_EDI) {
        uVar15 = (ulonglong)(unaff_EDI - uVar7);
        do {
          *puVar11 = *unaff_RBX;
          puVar11[1] = unaff_RBX[1];
          puVar11[2] = unaff_RBX[2];
          puVar11[3] = unaff_RBX[3];
          puVar11[4] = unaff_RBX[4];
          puVar11[5] = unaff_RBX[5];
          uVar15 = uVar15 - 1;
          puVar11 = puVar11 + 6;
          unaff_RBX = unaff_RBX + 6;
        } while (uVar15 != 0);
      }
    }
  }
  unaff_RBP[-0x1d] = 0;
  uVar16 = CONCAT44(uVar40,0x12);
  FUN_140bb8f90(unaff_RBP + 0xd0,0,0,5,uVar16);
  uVar40 = (undefined4)((ulonglong)uVar16 >> 0x20);
  *(undefined8 *)(unaff_RBP + 0x8f) = 0x3f800000;
  *(undefined8 *)(unaff_RBP + 0x91) = 0;
  unaff_RBP[0x93] = 1;
  unaff_RBP[0x8c] = (float)(unaff_R14D & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8d] = (float)(unaff_R14D >> 8 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8e] = (float)(unaff_R14D >> 0x10 & 0xff) / unaff_XMM6_Da;
  uVar16 = _UNK_1427208b8;
  *(undefined8 *)(unaff_RBP + 0x98) = _DAT_1427208b0;
  *(undefined8 *)(unaff_RBP + 0x9a) = uVar16;
  *(undefined8 *)(unaff_RBP + 0x94) = 0;
  *(undefined8 *)(unaff_RBP + 0x96) = 0;
  *(undefined1 *)((longlong)unaff_RBP + 0x26e) = 0;
  if (*(longlong *)(unaff_RBP + 0x44) != 0) {
    FUN_1405208c0(*(longlong *)(unaff_RBP + 0x44),unaff_RBP + 0x8c,
                  *(undefined1 *)(*(longlong *)(unaff_RBP + 0x46) + 0x40),
                  *(byte *)(*(longlong *)(unaff_RBP + 0x46) + 0x41) & 0x7f);
  }
  unaff_RBP[-0x1d] = 0;
  in_stack_00000020 = (undefined4 *)CONCAT44(uVar40,0x16);
  cVar6 = FUN_140bb8f90(unaff_RBP + 0xd0,0,0,0xb,in_stack_00000020);
  if (cVar6 == '\0') goto LAB_140be3a2f;
  lVar20 = *(longlong *)(unaff_RBP + 0x48);
  if (lVar20 == 0) goto LAB_140be3a2f;
  uVar16 = 1;
code_r0x000140be39ba:
  in_stack_00000020 = (undefined4 *)CONCAT44((int)((ulonglong)in_stack_00000020 >> 0x20),1);
  FUN_140bc2560(lVar20,uVar16,0,iVar8,in_stack_00000020);
LAB_140be3a2f:
  _guard_check_icall((longlong)unaff_RBP + 0x1b92);
  _guard_check_icall(unaff_RBP + 0x6e4);
  _guard_check_icall(unaff_RBP + 0xd4);
  unaff_R13 = *(undefined4 **)(unaff_RBP + -0xc);
LAB_140be5c53:
  FUN_140b1fe50(unaff_R15,0,unaff_R13);
code_r0x000140be5c5d:
  uVar7 = unaff_RBP[-0x1f];
  uVar14 = unaff_RBP[-0x20];
code_r0x000140be5c63:
  unaff_R12 = (undefined2 *)((longlong)unaff_R12 + (ulonglong)*(uint *)(unaff_R12 + 2));
LAB_140be35e3:
  unaff_XMM6_Da = _UNK_1427aad54;
  lVar20 = 0;
  uVar16 = *(undefined8 *)(unaff_RBP + -0xe);
  uVar14 = uVar14 + 1;
  unaff_RBP[-0x20] = uVar14;
  if (uVar7 <= uVar14) {
    func_0x000140be5d10(*(undefined8 *)(unaff_RBP + 0x42));
    FUN_1412286e0(*(ulonglong *)(unaff_RBP + 0x6e8) ^ (ulonglong)&stack0x00000000);
    return;
  }
  uVar61 = (uint7)((ulonglong)in_stack_00000020 >> 8);
  switch(*unaff_R12) {
  case 1:
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffffffffff00);
    uVar16 = 0xc09c84bd;
    if ((*(byte *)(unaff_R12 + 1) & 1) != 0) {
      uVar16 = 0xa98fb097;
    }
    unaff_R15 = FUN_140b18030(unaff_R13,0,uVar16,8,in_stack_00000020);
    if (unaff_R15 == 0) goto code_r0x000140be5c5d;
    if (*(longlong *)(unaff_R15 + 0x20) == 0) {
      lVar20 = 0;
    }
    else {
      lVar20 = *(longlong *)(unaff_R15 + 8);
    }
    if (lVar20 == 0) goto LAB_140be5c53;
    unaff_EDI = *(uint *)(unaff_R12 + 6);
    unaff_RBX = (undefined4 *)(unaff_R12 + 8);
    unaff_R14D = *(uint *)(unaff_R12 + 4);
    if (unaff_EDI != 0) {
      func_0x000140bb0760();
      in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
      iVar8 = FUN_140be9a40(*(undefined8 *)(unaff_RBP + -0xe),unaff_R13,unaff_RBP[0x72e],0,
                            in_stack_00000020);
      if (iVar8 == 0) goto LAB_140be35b2;
      goto code_r0x000140be36b2;
    }
    break;
  case 2:
    goto code_r0x000140be3a5f;
  case 3:
    func_0x00014074d050(unaff_RBP + 0x8c);
    uVar40 = *(undefined4 *)(unaff_R12 + 8);
    uVar44 = *(undefined4 *)(unaff_R12 + 4);
    unaff_RBP[0x8c] = *(undefined4 *)(unaff_R12 + 6);
    unaff_RBP[0x8e] = *(undefined4 *)(unaff_R12 + 10);
    uVar42 = *(undefined4 *)(unaff_R12 + 0xc);
    unaff_RBP[0x8d] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0xe);
    unaff_RBP[0x90] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x10);
    unaff_RBP[0x91] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x12);
    unaff_RBP[1] = uVar44;
    unaff_RBP[0x92] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x14);
    unaff_RBP[0x94] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x16);
    unaff_RBP[0x95] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x18);
    unaff_RBP[0x96] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x1a);
    unaff_RBP[0x98] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x1c);
    unaff_RBP[0x99] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x1e);
    unaff_RBP[0x9a] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x20);
    unaff_RBP[0x9c] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x22);
    unaff_RBP[0x9d] = uVar42;
    unaff_RBP[0x9e] = uVar40;
    unaff_RBP[0x8f] = 0;
    unaff_RBP[0x93] = 0;
    unaff_RBP[0x97] = 0;
    unaff_RBP[0x9b] = 0;
    unaff_RBP[0x9f] = 0;
    unaff_RBP[-8] = 0x7fffffff;
    unaff_RBP[-7] = 2;
    in_stack_00000020 = unaff_R13;
    FUN_140ba97c0(unaff_RBP + -8,unaff_RBP + 0x8c,unaff_RBP + 1,uVar16,unaff_R13);
    _guard_check_icall(unaff_RBP + -7);
    _guard_check_icall(unaff_RBP + -8);
    goto code_r0x000140be5c5d;
  case 4:
    FUN_1408b4580(unaff_RBP + 0xa0);
    uVar40 = *(undefined4 *)(unaff_R12 + 8);
    unaff_RBP[0x1c] = *(undefined4 *)(unaff_R12 + 6);
    uVar42 = *(undefined4 *)(unaff_R12 + 10);
    unaff_RBP[0x1d] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0xc);
    unaff_RBP[0x1e] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0xe);
    unaff_RBP[0x20] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x10);
    unaff_RBP[0x21] = uVar42;
    unaff_RBP[0x22] = uVar40;
    unaff_RBP[0x1f] = 0x3f800000;
    unaff_RBP[0x23] = 0x3f800000;
    puVar11 = (undefined4 *)FUN_140162600(unaff_RBP + 0x20,unaff_RBP + 0x88,unaff_RBP + 0x1c);
    unaff_RBP[0x7f] = 0;
    uVar40 = puVar11[1];
    uVar42 = puVar11[2];
    uVar44 = puVar11[3];
    unaff_RBP[0xa4] = *puVar11;
    unaff_RBP[0xa5] = uVar40;
    unaff_RBP[0xa6] = uVar42;
    unaff_RBP[0xa7] = uVar44;
    puVar11 = (undefined4 *)func_0x00014000d3e0(unaff_RBP + 0x7c,unaff_RBP + 0xa4);
    unaff_RBP[0x5f] = 0x3f800000;
    uVar40 = puVar11[1];
    uVar42 = puVar11[2];
    uVar44 = puVar11[3];
    unaff_RBP[0x80] = *puVar11;
    unaff_RBP[0x81] = uVar40;
    unaff_RBP[0x82] = uVar42;
    unaff_RBP[0x83] = uVar44;
    func_0x00014000c550(unaff_RBP + 0x5c,unaff_RBP + 0x1c,unaff_RBP + 0x80);
    unaff_RBP[-0x14] = unaff_RBP[0x5c];
    unaff_RBP[-0x13] = unaff_RBP[0x5d];
    unaff_RBP[-0x12] = unaff_RBP[0x5e];
    unaff_RBP[-0x11] = unaff_RBP[0x5f];
    unaff_RBP[-0x11] = 0;
    unaff_RBP[0xa0] = unaff_RBP[-0x14];
    unaff_RBP[0xa1] = unaff_RBP[-0x13];
    unaff_RBP[0xa2] = unaff_RBP[-0x12];
    unaff_RBP[0xa3] = unaff_RBP[-0x11];
    fVar29 = (float)func_0x00014000e850(unaff_RBP + 0xa4);
    unaff_RBP[0xa8] = fVar29 * unaff_XMM15_Da;
    FUN_14000c0f0(unaff_RBP + 0xa4,unaff_RBP + 0xa4);
    uVar40 = *(undefined4 *)(unaff_R12 + 0x12);
    unaff_RBP[2] = *(undefined4 *)(unaff_R12 + 4);
    unaff_RBP[0xa9] = uVar40;
    unaff_RBP[-6] = 0x7fffffff;
    unaff_RBP[-5] = 2;
    in_stack_00000020 = unaff_R13;
    FUN_140be9ca0(unaff_RBP + -6,unaff_RBP + 0xa0,unaff_RBP + 2,uVar16,unaff_R13);
    _guard_check_icall(unaff_RBP + -5);
    _guard_check_icall(unaff_RBP + -6);
    goto code_r0x000140be5c5d;
  case 5:
    uVar40 = *(undefined4 *)(unaff_R12 + 6);
    uVar42 = *(undefined4 *)(unaff_R12 + 8);
    unaff_RBP[-0x1d] = *(undefined4 *)(unaff_R12 + 4);
    unaff_RBP[0xa0] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 10);
    unaff_RBP[0xa1] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0xc);
    unaff_RBP[0xa2] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0xe);
    unaff_RBP[0xa4] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x10);
    unaff_RBP[0xa5] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 0x12);
    unaff_RBP[0xa6] = uVar42;
    uVar42 = *(undefined4 *)(unaff_R12 + 0x14);
    unaff_RBP[0xa8] = uVar40;
    unaff_RBP[0xa9] = uVar42;
    unaff_RBP[0xa3] = 0;
    unaff_RBP[0xa7] = 0;
    unaff_RBP[-2] = 0x7fffffff;
    unaff_RBP[-1] = 2;
    in_stack_00000020 = unaff_R13;
    FUN_140bea410(unaff_RBP + -2,unaff_RBP + 0xa0,unaff_RBP + -0x1d,uVar16,unaff_R13);
    _guard_check_icall(unaff_RBP + -1);
    _guard_check_icall(unaff_RBP + -2);
    goto code_r0x000140be5c5d;
  case 6:
    uVar23 = *(undefined8 *)(unaff_R12 + 0xc);
    uVar3 = *(undefined8 *)(unaff_R12 + 0x10);
    uVar40 = *(undefined4 *)(unaff_R12 + 10);
    uVar42 = *(undefined4 *)(unaff_R12 + 8);
    unaff_RBP[-0x1d] = *(undefined4 *)(unaff_R12 + 4);
    *(undefined8 *)(unaff_RBP + 0x28) = uVar23;
    *(undefined8 *)(unaff_RBP + 0x2a) = uVar3;
    uVar44 = *(undefined4 *)(unaff_R12 + 6);
    unaff_RBP[0x27] = 0x3f800000;
    uVar48 = unaff_RBP[0x27];
    *(undefined8 *)(unaff_RBP + 0xa4) = *(undefined8 *)(unaff_RBP + 0x28);
    *(undefined8 *)(unaff_RBP + 0xa6) = *(undefined8 *)(unaff_RBP + 0x2a);
    unaff_RBP[0xa9] = *(undefined4 *)(unaff_R12 + 0x16);
    uVar46 = *(undefined4 *)(unaff_R12 + 0x14);
    unaff_RBP[0x24] = uVar44;
    unaff_RBP[0x25] = uVar42;
    unaff_RBP[0x26] = uVar40;
    unaff_RBP[0x27] = uVar48;
    unaff_RBP[0xa0] = uVar44;
    unaff_RBP[0xa1] = uVar42;
    unaff_RBP[0xa2] = uVar40;
    unaff_RBP[0xa3] = uVar48;
    unaff_RBP[0xa8] = uVar46;
    unaff_RBP[-4] = 0x7fffffff;
    unaff_RBP[-3] = 2;
    in_stack_00000020 = unaff_R13;
    FUN_140bea0e0(unaff_RBP + -4,unaff_RBP + 0xa0,unaff_RBP + -0x1d,uVar16,unaff_R13);
    _guard_check_icall(unaff_RBP + -3);
    _guard_check_icall(unaff_RBP + -4);
    goto code_r0x000140be5c5d;
  case 7:
    in_stack_00000020 = (undefined4 *)((ulonglong)uVar61 << 8);
    uVar23 = 0x4d763383;
    if ((*(byte *)(unaff_R12 + 1) & 1) != 0) {
      uVar23 = 0x456cde69;
    }
    unaff_R15 = FUN_140b18030(unaff_R13,0,uVar23,8,in_stack_00000020);
    *(longlong *)(unaff_RBP + -0x14) = unaff_R15;
    if (unaff_R15 == 0) goto code_r0x000140be5c5d;
    if (*(longlong *)(unaff_R15 + 0x20) != 0) {
      lVar20 = *(longlong *)(unaff_R15 + 8);
    }
    if (lVar20 == 0) goto LAB_140be5c53;
    uVar40 = *(undefined4 *)(unaff_R12 + 6);
    uVar42 = *(undefined4 *)(unaff_R12 + 4);
    fVar29 = *(float *)(unaff_R12 + 0x16);
    fVar2 = *(float *)(unaff_R12 + 0x14);
    fVar58 = *(float *)(unaff_R12 + 0x18);
    uVar7 = *(uint *)(unaff_R12 + 0x1a);
    uVar14 = *(uint *)(unaff_R12 + 0x1c);
    unaff_RBP[0x2d] = *(undefined4 *)(unaff_R12 + 8);
    uVar44 = *(undefined4 *)(unaff_R12 + 0xc);
    uVar46 = *(undefined4 *)(unaff_R12 + 0xe);
    uVar48 = *(undefined4 *)(unaff_R12 + 0x10);
    uVar50 = *(undefined4 *)(unaff_R12 + 0x12);
    unaff_RBP[-0x1c] = uVar42;
    unaff_RBP[0x2c] = uVar40;
    uVar40 = *(undefined4 *)(unaff_R12 + 10);
    unaff_RBP[0x30] = uVar44;
    unaff_RBP[0x31] = uVar46;
    unaff_RBP[0x32] = uVar48;
    unaff_RBP[0x33] = uVar50;
    unaff_RBP[0x2e] = uVar40;
    unaff_RBP[0x2f] = 0;
    func_0x000140bb0760();
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    iVar8 = FUN_140be9a40(uVar16,*(undefined8 *)(unaff_RBP + -0xc),0,unaff_RBP[0x730],
                          in_stack_00000020);
    if ((iVar8 == 0) || (cVar6 = func_0x000140bb0650(unaff_RBP + 0xd0,1), cVar6 == '\0')) {
      _guard_check_icall((longlong)unaff_RBP + 0x1b92);
      _guard_check_icall(unaff_RBP + 0x6e4);
      _guard_check_icall(unaff_RBP + 0xd4);
      unaff_R13 = *(undefined4 **)(unaff_RBP + -0xc);
      break;
    }
    uVar26 = 0;
    unaff_RBP[5] = 0;
    iVar8 = ((uVar14 + 1) * uVar7 + 2) * 6;
    unaff_RBP[-0x1e] = iVar8;
    uVar15 = (ulonglong)in_stack_00000020 & 0xffffffff00000000;
    cVar6 = FUN_140cca520(unaff_RBP + 0xd0,1,0,unaff_RBP + 5,uVar15);
    uVar40 = (undefined4)(uVar15 >> 0x20);
    if (cVar6 != '\0') {
      unaff_RBP[-0x1a] = 0;
      unaff_RBP[-0x1d] = 0;
      *(undefined8 *)(unaff_RBP + -0x16) = 0;
      uVar15 = uVar15 & 0xffffffff00000000;
      cVar6 = FUN_140cc9e20(unaff_RBP + 0xd0,2,1,0,uVar15);
      uVar40 = (undefined4)(uVar15 >> 0x20);
      if (cVar6 != '\0') {
        pfVar19 = *(float **)(unaff_RBP + -0x16);
        unaff_RBP[0x8c] = 0;
        unaff_RBP[0x8e] = 0;
        *(undefined8 *)(unaff_RBP + 0x8f) = 0x3f800000;
        unaff_RBP[0x92] = 0;
        unaff_RBP[0x94] = fVar29;
        unaff_RBP[0x98] = fVar29;
        unaff_RBP[0x93] = 0x3f800000;
        unaff_RBP[0x96] = 0;
        unaff_RBP[0x97] = 0x3f800000;
        unaff_RBP[0x9a] = 0;
        unaff_RBP[0x9b] = 0x3f800000;
        unaff_RBP[0xa0] = 0;
        unaff_RBP[0xa1] = 3;
        *(undefined8 *)(unaff_RBP + 0xa2) = 1;
        unaff_RBP[0xa4] = 2;
        unaff_RBP[0xa5] = 3;
        fVar60 = fVar2 * unaff_XMM15_Da;
        fVar59 = fVar58 / (float)uVar7;
        unaff_RBP[0x8d] = fVar60;
        fVar30 = fVar2 * _UNK_1427ab1ac;
        unaff_RBP[0x95] = fVar60;
        unaff_RBP[0x91] = fVar30;
        unaff_RBP[0x99] = fVar30;
        do {
          puVar22 = unaff_RBP + 0xa0;
          lVar20 = 6;
          do {
            pfVar17 = (float *)(unaff_RBP + (ulonglong)*puVar22 * 4 + 0x8c);
            if (uVar26 == 0) {
              *pfVar19 = *pfVar17;
              pfVar19[1] = pfVar17[1];
              pfVar19[2] = pfVar17[2];
            }
            else {
              FUN_1400b2f60(unaff_RBP + 0x50,pfVar17,(uint)fVar58 ^ unaff_XMM14_Da);
              fVar30 = (float)unaff_RBP[0x51];
              *pfVar19 = (float)unaff_RBP[0x50];
              pfVar19[2] = (float)unaff_RBP[0x52];
              pfVar19[1] = fVar30;
            }
            pfVar19 = pfVar19 + 3;
            puVar22 = puVar22 + 1;
            lVar20 = lVar20 + -1;
          } while (lVar20 != 0);
          uVar26 = uVar26 + 1;
        } while (uVar26 < 2);
        uVar27 = 0;
        uVar26 = uVar27;
        do {
          fVar58 = _DAT_1427ab1e8;
          if (uVar26 == 0) {
            fVar58 = _DAT_142756574;
          }
          fVar58 = fVar58 * fVar2 * unaff_XMM15_Da;
          uVar21 = uVar27;
          if (uVar7 != 0) {
            do {
              uVar12 = (ulonglong)uVar21;
              uVar21 = uVar21 + 1;
              fVar30 = (float)func_0x00014000eb50((float)uVar12 * fVar59);
              pfVar19[1] = fVar58;
              *pfVar19 = fVar30 * fVar29;
              fVar30 = (float)func_0x00014000e8d0((float)uVar12 * fVar59);
              pfVar19[2] = fVar30 * fVar29;
              fVar30 = (float)func_0x00014000eb50((float)uVar21 * fVar59);
              pfVar19[4] = fVar58;
              pfVar19[3] = fVar30 * fVar29;
              fVar30 = (float)func_0x00014000e8d0((float)uVar21 * fVar59);
              pfVar19[5] = fVar30 * fVar29;
              pfVar19[7] = fVar58;
              pfVar19[6] = 0.0;
              pfVar19[8] = 0.0;
              pfVar19 = pfVar19 + 9;
            } while (uVar21 < uVar7);
          }
          uVar40 = (undefined4)(uVar15 >> 0x20);
          uVar26 = uVar26 + 1;
        } while (uVar26 < 2);
        uVar26 = 0;
        if (uVar14 != 0) {
          do {
            fVar58 = (float)(uVar14 - uVar26) * (fVar2 / (float)uVar14) - fVar60;
            fVar30 = (float)((uVar14 - uVar26) - 1) * (fVar2 / (float)uVar14) - fVar60;
            uVar21 = uVar27;
            if (uVar7 != 0) {
              do {
                uVar12 = (ulonglong)uVar21;
                uVar21 = uVar21 + 1;
                fVar56 = (float)uVar12 * fVar59;
                fVar57 = (float)uVar21 * fVar59;
                fVar31 = (float)func_0x00014000eb50(fVar56);
                pfVar19[1] = fVar58;
                *pfVar19 = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar56);
                pfVar19[2] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000eb50(fVar57);
                pfVar19[4] = fVar30;
                pfVar19[3] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar57);
                pfVar19[5] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000eb50(fVar56);
                pfVar19[7] = fVar30;
                pfVar19[6] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar56);
                pfVar19[8] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000eb50(fVar56);
                pfVar19[10] = fVar58;
                pfVar19[9] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar56);
                pfVar19[0xb] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000eb50(fVar57);
                pfVar19[0xd] = fVar58;
                pfVar19[0xc] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar57);
                pfVar19[0xe] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000eb50(fVar57);
                pfVar19[0x10] = fVar30;
                pfVar19[0xf] = fVar31 * fVar29;
                fVar31 = (float)func_0x00014000e8d0(fVar57);
                pfVar19[0x11] = fVar31 * fVar29;
                pfVar19 = pfVar19 + 0x12;
              } while (uVar21 < uVar7);
            }
            uVar40 = (undefined4)(uVar15 >> 0x20);
            uVar26 = uVar26 + 1;
          } while (uVar26 < uVar14);
        }
        iVar8 = unaff_RBP[-0x1e];
        unaff_R15 = *(longlong *)(unaff_RBP + -0x14);
      }
    }
    iVar10 = 0;
    unaff_RBP[-0x1a] = 0;
    uVar16 = CONCAT44(uVar40,0x12);
    FUN_140bb8f90(unaff_RBP + 0xd0,1,0,5,uVar16);
    fVar29 = _UNK_1427aad54;
    uVar40 = (undefined4)((ulonglong)uVar16 >> 0x20);
    uVar7 = unaff_RBP[-0x1c];
    *(undefined8 *)(unaff_RBP + 0x90) = 0;
    unaff_RBP[0x92] = 0;
    unaff_RBP[0x93] = 1;
    unaff_RBP[0x8c] = (float)(uVar7 & 0xff) / fVar29;
    unaff_RBP[0x8d] = (float)(uVar7 >> 8 & 0xff) / fVar29;
    unaff_RBP[0x8e] = (float)(uVar7 >> 0x10 & 0xff) / fVar29;
    unaff_RBP[0x8f] = (float)(uVar7 >> 0x18) / fVar29;
    uVar16 = _UNK_1427208b8;
    *(undefined8 *)(unaff_RBP + 0x98) = _DAT_1427208b0;
    *(undefined8 *)(unaff_RBP + 0x9a) = uVar16;
    *(undefined8 *)(unaff_RBP + 0x94) = 0;
    *(undefined8 *)(unaff_RBP + 0x96) = 0;
    *(undefined1 *)((longlong)unaff_RBP + 0x26e) = 0;
    if (*(longlong *)(unaff_RBP + 0x4a) != 0) {
      FUN_1405208c0(*(longlong *)(unaff_RBP + 0x4a),unaff_RBP + 0x8c,
                    *(undefined1 *)(*(longlong *)(unaff_RBP + 0x4c) + 0x40),
                    *(byte *)(*(longlong *)(unaff_RBP + 0x4c) + 0x41) & 0x7f);
    }
    uVar3 = _UNK_1421a36e8;
    uVar16 = CONCAT44(_UNK_1421a36f4,_UNK_1421a36f0);
    uVar23 = CONCAT44(_UNK_1421a36fc,_UNK_1421a36f8);
    *(ulonglong *)(unaff_RBP + 0x60) = CONCAT44(_UNK_1421a36e4,_UNK_1421a36e0);
    *(undefined8 *)(unaff_RBP + 0x62) = uVar3;
    uVar48 = _UNK_1421a370c;
    uVar46 = _UNK_1421a3708;
    uVar44 = _UNK_1421a3704;
    uVar42 = _UNK_1421a3700;
    *(undefined8 *)(unaff_RBP + 100) = uVar16;
    *(undefined8 *)(unaff_RBP + 0x66) = uVar23;
    uVar32 = _UNK_1421a371c;
    uVar54 = _UNK_1421a3718;
    uVar52 = _UNK_1421a3714;
    uVar50 = _UNK_1421a3710;
    unaff_RBP[0x68] = uVar42;
    unaff_RBP[0x69] = uVar44;
    unaff_RBP[0x6a] = uVar46;
    unaff_RBP[0x6b] = uVar48;
    unaff_RBP[0x6c] = uVar50;
    unaff_RBP[0x6d] = uVar52;
    unaff_RBP[0x6e] = uVar54;
    unaff_RBP[0x6f] = uVar32;
    FUN_14000e6b0(unaff_RBP + 0x60,unaff_RBP + 0x30,unaff_RBP + 0x2c);
    func_0x0001400b30f0(unaff_RBP + 0x60,unaff_RBP + 0x60);
    *(undefined8 *)(unaff_RBP + 10) = 0;
    *(undefined8 *)(unaff_RBP + 8) = 0;
    uVar16 = CONCAT44(uVar40,4);
    unaff_RBP[-0x10] = 0;
    cVar6 = FUN_140bb8f90(unaff_RBP + 0xd0,1,0,9,uVar16);
    uVar40 = (undefined4)((ulonglong)uVar16 >> 0x20);
    iVar9 = unaff_RBP[-0x10];
    iVar9 = iVar9 / 3 + (iVar9 >> 0x1f) +
            (int)(((longlong)iVar9 / 3 + ((longlong)iVar9 >> 0x3f) & 0xffffffffU) >> 0x1f);
    unaff_RBP[-0x10] = iVar9;
    if ((cVar6 != '\0') && (0 < iVar9)) {
      lVar20 = 0;
      do {
        lVar28 = *(longlong *)(unaff_RBP + 8);
        uVar40 = unaff_RBP[0x68];
        uVar42 = unaff_RBP[0x69];
        uVar44 = unaff_RBP[0x6a];
        uVar46 = unaff_RBP[0x6b];
        uVar48 = unaff_RBP[0x6c];
        uVar50 = unaff_RBP[0x6d];
        uVar52 = unaff_RBP[0x6e];
        uVar54 = unaff_RBP[0x6f];
        uVar23 = ((undefined8 *)(lVar28 + lVar20))[1];
        *(undefined8 *)(unaff_RBP + 0x8c) = *(undefined8 *)(lVar28 + lVar20);
        *(undefined8 *)(unaff_RBP + 0x8e) = uVar23;
        puVar1 = (undefined8 *)(lVar28 + 0x10 + lVar20);
        uVar23 = puVar1[1];
        *(undefined8 *)(unaff_RBP + 0x90) = *puVar1;
        *(undefined8 *)(unaff_RBP + 0x92) = uVar23;
        uVar5 = _UNK_1427208b8;
        uVar3 = _DAT_1427208b0;
        puVar1 = (undefined8 *)(lVar28 + 0x20 + lVar20);
        uVar23 = puVar1[1];
        *(undefined8 *)(unaff_RBP + 0x94) = *puVar1;
        *(undefined8 *)(unaff_RBP + 0x96) = uVar23;
        *(undefined8 *)(unaff_RBP + 0x98) = uVar3;
        *(undefined8 *)(unaff_RBP + 0x9a) = uVar5;
        uVar32 = unaff_RBP[100];
        uVar34 = unaff_RBP[0x65];
        uVar36 = unaff_RBP[0x66];
        uVar38 = unaff_RBP[0x67];
        uVar23 = FUN_14000e510(unaff_RBP[0x60],unaff_RBP + 0x8c);
        unaff_RBP[0xac] = uVar48;
        unaff_RBP[0xad] = uVar50;
        unaff_RBP[0xae] = uVar52;
        unaff_RBP[0xaf] = uVar54;
        unaff_RBP[0xa8] = uVar40;
        unaff_RBP[0xa9] = uVar42;
        unaff_RBP[0xaa] = uVar44;
        unaff_RBP[0xab] = uVar46;
        unaff_RBP[0xa4] = uVar32;
        unaff_RBP[0xa5] = uVar34;
        unaff_RBP[0xa6] = uVar36;
        unaff_RBP[0xa7] = uVar38;
        *(undefined8 *)(unaff_RBP + 0xa0) = uVar23;
        unaff_RBP[0xa2] = extraout_XMM0_Dc;
        unaff_RBP[0xa3] = extraout_XMM0_Dd;
        func_0x00014000e4e0(unaff_RBP + 0x8c,unaff_RBP + 0xa0);
        uVar40 = (undefined4)((ulonglong)uVar16 >> 0x20);
        uVar23 = *(undefined8 *)(unaff_RBP + 0x8e);
        lVar20 = lVar20 + 0x30;
        lVar28 = *(longlong *)(unaff_RBP + 10);
        iVar10 = iVar10 + 1;
        puVar1 = (undefined8 *)(lVar28 + -0x30 + lVar20);
        *puVar1 = *(undefined8 *)(unaff_RBP + 0x8c);
        puVar1[1] = uVar23;
        uVar23 = *(undefined8 *)(unaff_RBP + 0x92);
        puVar1 = (undefined8 *)(lVar28 + -0x20 + lVar20);
        *puVar1 = *(undefined8 *)(unaff_RBP + 0x90);
        puVar1[1] = uVar23;
        uVar42 = unaff_RBP[0x95];
        uVar44 = unaff_RBP[0x96];
        uVar46 = unaff_RBP[0x97];
        puVar11 = (undefined4 *)(lVar28 + -0x10 + lVar20);
        *puVar11 = unaff_RBP[0x94];
        puVar11[1] = uVar42;
        puVar11[2] = uVar44;
        puVar11[3] = uVar46;
      } while (iVar10 < (int)unaff_RBP[-0x10]);
    }
    unaff_RBP[-0x1c] = 0;
    in_stack_00000020 = (undefined4 *)CONCAT44(uVar40,0x16);
    cVar6 = FUN_140bb8f90(unaff_RBP + 0xd0,1,0,0xb,in_stack_00000020);
    if ((cVar6 != '\0') && (*(longlong *)(unaff_RBP + 0x4e) != 0)) {
      in_stack_00000020 = (undefined4 *)CONCAT44((int)((ulonglong)in_stack_00000020 >> 0x20),1);
      FUN_140bc2560(*(longlong *)(unaff_RBP + 0x4e),3,0,iVar8,in_stack_00000020);
    }
    _guard_check_icall((longlong)unaff_RBP + 0x1b92);
    _guard_check_icall(unaff_RBP + 0x6e4);
    _guard_check_icall(unaff_RBP + 0xd4);
    unaff_R13 = *(undefined4 **)(unaff_RBP + -0xc);
    goto LAB_140be5c53;
  case 8:
    in_stack_00000020 = (undefined4 *)((ulonglong)uVar61 << 8);
    uVar16 = 0x4d763383;
    if ((*(byte *)(unaff_R12 + 1) & 1) != 0) {
      uVar16 = 0x456cde69;
    }
    unaff_R15 = FUN_140b18030(unaff_R13,0,uVar16,8,in_stack_00000020);
    if (unaff_R15 == 0) goto code_r0x000140be5c5d;
    if (*(longlong *)(unaff_R15 + 0x20) == 0) {
      lVar20 = 0;
    }
    else {
      lVar20 = *(longlong *)(unaff_R15 + 8);
    }
    if (lVar20 == 0) goto LAB_140be5c53;
    iVar8 = *(int *)(unaff_R12 + 6);
    uVar7 = *(uint *)(unaff_R12 + 4);
    iVar10 = *(int *)(unaff_R12 + 8);
    func_0x000140bb0760();
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    iVar9 = FUN_140be9a40(*(undefined8 *)(unaff_RBP + -0xe),unaff_R13,0,unaff_RBP[0x730],
                          in_stack_00000020);
    if ((iVar9 != 0) && (cVar6 = func_0x000140bb0650(unaff_RBP + 0xd0,1), cVar6 != '\0'))
    goto code_r0x000140be4b95;
LAB_140be35b2:
    _guard_check_icall((longlong)unaff_RBP + 0x1b92);
    _guard_check_icall(unaff_RBP + 0x6e4);
    _guard_check_icall(unaff_RBP + 0xd4);
    break;
  case 9:
    in_stack_00000020 = (undefined4 *)((ulonglong)uVar61 << 8);
    uVar16 = 0x4d763383;
    if ((*(byte *)(unaff_R12 + 1) & 1) != 0) {
      uVar16 = 0x456cde69;
    }
    unaff_R15 = FUN_140b18030(unaff_R13,0,uVar16,8,in_stack_00000020);
    if (unaff_R15 == 0) goto code_r0x000140be5c5d;
    lVar28 = lVar20;
    if (*(longlong *)(unaff_R15 + 0x20) != 0) {
      lVar28 = *(longlong *)(unaff_R15 + 8);
    }
    if (lVar28 == 0) goto LAB_140be5c53;
    iVar8 = *(int *)(unaff_R12 + 6);
    lVar28 = (longlong)iVar8;
    uVar7 = *(uint *)(unaff_R12 + 4);
    func_0x000140bb0760(unaff_RBP + 0xd0);
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    iVar10 = FUN_140be9a40(*(undefined8 *)(unaff_RBP + -0xe),unaff_R13,0,unaff_RBP[0x730],
                           in_stack_00000020);
    if ((iVar10 != 0) && (cVar6 = func_0x000140bb0650(unaff_RBP + 0xd0,1), cVar6 != '\0'))
    goto code_r0x000140be513c;
    _guard_check_icall((longlong)unaff_RBP + 0x1b92);
    _guard_check_icall(unaff_RBP + 0x6e4);
    _guard_check_icall(unaff_RBP + 0xd4);
    break;
  case 10:
    goto code_r0x000140be55ff;
  default:
    goto code_r0x000140be5c63;
  }
  goto code_r0x000140be35dd;
code_r0x000140be55ff:
  in_stack_00000020 = (undefined4 *)((ulonglong)uVar61 << 8);
  uVar16 = 0x653d89cf;
  if ((*(byte *)(unaff_R12 + 0xe) & 1) != 0) {
    uVar16 = 0x95ad4913;
  }
  unaff_R15 = FUN_140b18030(unaff_R13,0,uVar16,8,in_stack_00000020);
  if (unaff_R15 == 0) goto code_r0x000140be5c5d;
  if (*(longlong *)(unaff_R15 + 0x20) != 0) {
    lVar20 = *(longlong *)(unaff_R15 + 8);
  }
  if (lVar20 == 0) goto LAB_140be5c53;
  lVar20 = *(longlong *)(unaff_R12 + 8);
  iVar8 = *(int *)(unaff_R12 + 0xc);
  lVar28 = (longlong)iVar8;
  uVar7 = *(uint *)(unaff_R12 + 4);
  if (lVar20 != 0) {
    func_0x000140bb0760();
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    iVar10 = FUN_140be9a40(*(undefined8 *)(unaff_RBP + -0xe),unaff_R13,0,unaff_RBP[0x730],
                           in_stack_00000020);
    if ((iVar10 == 0) || (cVar6 = func_0x000140bb0650(unaff_RBP + 0xd0), cVar6 == '\0'))
    goto LAB_140be35b2;
    unaff_RBP[6] = 0;
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    cVar6 = FUN_140cca520(unaff_RBP + 0xd0,1,0,unaff_RBP + 6,in_stack_00000020);
    if (cVar6 != '\0') {
      unaff_RBP[-0x1a] = 0;
      unaff_RBP[-0x1c] = 0;
      in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
      *(undefined8 *)(unaff_RBP + -0x14) = 0;
      cVar6 = FUN_140cc9e20(unaff_RBP + 0xd0,2,1,0,in_stack_00000020);
      if (cVar6 != '\0') {
        puVar11 = *(undefined4 **)(unaff_RBP + -0x14);
        lVar24 = 0;
        if (3 < lVar28) {
          lVar25 = (lVar28 - 4U >> 2) + 1;
          lVar24 = lVar25 * 4;
          puVar18 = (undefined4 *)(unaff_R12 + 0x12);
          do {
            *puVar11 = puVar18[-1];
            puVar11[1] = *puVar18;
            puVar11[2] = puVar18[1];
            puVar11[3] = puVar18[2];
            puVar11[4] = puVar18[3];
            puVar11[5] = puVar18[4];
            puVar11[6] = puVar18[5];
            puVar11[7] = puVar18[6];
            puVar11[8] = puVar18[7];
            puVar11[9] = puVar18[8];
            puVar11[10] = puVar18[9];
            puVar11[0xb] = puVar18[10];
            puVar11[0xc] = puVar18[0xb];
            puVar11[0xd] = puVar18[0xc];
            puVar11[0xe] = puVar18[0xd];
            puVar11[0xf] = puVar18[0xe];
            puVar11[0x10] = puVar18[0xf];
            puVar11[0x11] = puVar18[0x10];
            puVar11[0x12] = puVar18[0x11];
            puVar11[0x13] = puVar18[0x12];
            puVar11 = puVar11 + 0x14;
            lVar25 = lVar25 + -1;
            puVar18 = puVar18 + 0x14;
          } while (lVar25 != 0);
        }
        if (lVar24 < lVar28) {
          lVar28 = lVar28 - lVar24;
          puVar11 = puVar11 + 2;
          puVar18 = (undefined4 *)(unaff_R12 + (lVar24 * 5 + 9) * 2);
          do {
            puVar11[-2] = puVar18[-1];
            puVar11[-1] = *puVar18;
            *puVar11 = puVar18[1];
            puVar11[1] = puVar18[2];
            puVar11[2] = puVar18[3];
            lVar28 = lVar28 + -1;
            puVar11 = puVar11 + 5;
            puVar18 = puVar18 + 5;
          } while (lVar28 != 0);
        }
      }
    }
    lVar28 = 0;
    unaff_RBP[-0x1c] = 0;
    if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) == 0) {
      *(undefined8 *)(unaff_RBP + 0x16) = 0;
      *(undefined8 *)(unaff_RBP + 0x14) = 0;
      lVar24 = lVar28;
    }
    else {
      in_stack_00000020 = unaff_RBP + -0x1c;
      FUN_140cca440(unaff_RBP + 0xd0,*(undefined8 *)(*(longlong *)(unaff_RBP + 0xe0) + 8),5,0x12,
                    in_stack_00000020);
      lVar28 = *(longlong *)(unaff_RBP + 0x14);
      lVar24 = *(longlong *)(unaff_RBP + 0x16);
    }
    *(undefined8 *)(unaff_RBP + 0x90) = 0;
    unaff_RBP[0x92] = 0;
    unaff_RBP[0x93] = 1;
    unaff_RBP[0x8c] = (float)(uVar7 & 0xff) / unaff_XMM6_Da;
    unaff_RBP[0x8d] = (float)(uVar7 >> 8 & 0xff) / unaff_XMM6_Da;
    unaff_RBP[0x8e] = (float)(uVar7 >> 0x10 & 0xff) / unaff_XMM6_Da;
    unaff_RBP[0x8f] = (float)(uVar7 >> 0x18) / unaff_XMM6_Da;
    *(undefined8 *)(unaff_RBP + 0x98) = 0;
    *(undefined8 *)(unaff_RBP + 0x9a) = 0;
    *(undefined1 *)((longlong)unaff_RBP + 0x26e) = 0;
    *(undefined8 *)(unaff_RBP + 0x94) = 0;
    *(undefined8 *)(unaff_RBP + 0x96) = 0;
    if (lVar24 != 0) {
      FUN_1405208c0(lVar24,unaff_RBP + 0x8c,*(undefined1 *)(lVar28 + 0x40),
                    *(byte *)(lVar28 + 0x41) & 0x7f);
    }
    uVar4 = _UNK_1421a371c;
    uVar38 = _UNK_1421a3718;
    uVar36 = _UNK_1421a3714;
    uVar34 = _UNK_1421a3710;
    uVar32 = _UNK_1421a370c;
    uVar54 = _UNK_1421a3708;
    uVar52 = _UNK_1421a3704;
    uVar50 = _UNK_1421a3700;
    uVar48 = _UNK_1421a36fc;
    uVar46 = _UNK_1421a36f8;
    uVar44 = _UNK_1421a36f4;
    uVar42 = _UNK_1421a36f0;
    uVar40 = _UNK_1421a36e0;
    iVar10 = 0;
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    unaff_RBP[-0x1e] = 0;
    *(undefined8 *)(unaff_RBP + -0x16) = 0;
    *(undefined8 *)(unaff_RBP + -0x14) = 0;
    cVar6 = FUN_140bb0210(unaff_RBP + 0xd0,1,0,unaff_RBP + -0x1e,in_stack_00000020);
    if ((cVar6 != '\0') && (0 < (int)unaff_RBP[-0x1e])) {
      lVar28 = 0;
      do {
        lVar24 = *(longlong *)(unaff_RBP + -0x14);
        uVar16 = ((undefined8 *)(lVar28 + lVar24))[1];
        *(undefined8 *)(unaff_RBP + 0x8c) = *(undefined8 *)(lVar28 + lVar24);
        *(undefined8 *)(unaff_RBP + 0x8e) = uVar16;
        puVar1 = (undefined8 *)(lVar28 + 0x10 + lVar24);
        uVar16 = puVar1[1];
        *(undefined8 *)(unaff_RBP + 0x90) = *puVar1;
        *(undefined8 *)(unaff_RBP + 0x92) = uVar16;
        uVar3 = _UNK_1427208b8;
        uVar23 = _DAT_1427208b0;
        puVar1 = (undefined8 *)(lVar28 + 0x20 + lVar24);
        uVar16 = puVar1[1];
        *(undefined8 *)(unaff_RBP + 0x94) = *puVar1;
        *(undefined8 *)(unaff_RBP + 0x96) = uVar16;
        *(undefined8 *)(unaff_RBP + 0x98) = uVar23;
        *(undefined8 *)(unaff_RBP + 0x9a) = uVar3;
        uVar33 = uVar42;
        uVar35 = uVar44;
        uVar37 = uVar46;
        uVar39 = uVar48;
        uVar41 = uVar50;
        uVar43 = uVar52;
        uVar45 = uVar54;
        uVar47 = uVar32;
        uVar49 = uVar34;
        uVar51 = uVar36;
        uVar53 = uVar38;
        uVar55 = uVar4;
        uVar16 = FUN_14000e510(uVar40,unaff_RBP + 0x8c);
        unaff_RBP[0xac] = uVar49;
        unaff_RBP[0xad] = uVar51;
        unaff_RBP[0xae] = uVar53;
        unaff_RBP[0xaf] = uVar55;
        unaff_RBP[0xa8] = uVar41;
        unaff_RBP[0xa9] = uVar43;
        unaff_RBP[0xaa] = uVar45;
        unaff_RBP[0xab] = uVar47;
        unaff_RBP[0xa4] = uVar33;
        unaff_RBP[0xa5] = uVar35;
        unaff_RBP[0xa6] = uVar37;
        unaff_RBP[0xa7] = uVar39;
        *(undefined8 *)(unaff_RBP + 0xa0) = uVar16;
        unaff_RBP[0xa2] = extraout_XMM0_Dc_02;
        unaff_RBP[0xa3] = extraout_XMM0_Dd_02;
        func_0x00014000e4e0(unaff_RBP + 0x8c,unaff_RBP + 0xa0);
        uVar16 = *(undefined8 *)(unaff_RBP + 0x8e);
        lVar24 = *(longlong *)(unaff_RBP + -0x16);
        iVar10 = iVar10 + 1;
        *(undefined8 *)(lVar28 + lVar24) = *(undefined8 *)(unaff_RBP + 0x8c);
        ((undefined8 *)(lVar28 + lVar24))[1] = uVar16;
        uVar16 = *(undefined8 *)(unaff_RBP + 0x92);
        puVar1 = (undefined8 *)(lVar28 + 0x10 + lVar24);
        *puVar1 = *(undefined8 *)(unaff_RBP + 0x90);
        puVar1[1] = uVar16;
        uVar33 = unaff_RBP[0x95];
        uVar35 = unaff_RBP[0x96];
        uVar37 = unaff_RBP[0x97];
        puVar11 = (undefined4 *)(lVar28 + 0x20 + lVar24);
        *puVar11 = unaff_RBP[0x94];
        puVar11[1] = uVar33;
        puVar11[2] = uVar35;
        puVar11[3] = uVar37;
        lVar28 = lVar28 + 0x30;
      } while (iVar10 < (int)unaff_RBP[-0x1e]);
    }
    lVar28 = *(longlong *)(*(longlong *)(lVar20 + 0x20) + 8);
    if (lVar28 != 0) {
      if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) != 0) {
        *(longlong *)(*(longlong *)(*(longlong *)(unaff_RBP + 0xe0) + 8) + 0x38) = lVar28;
      }
      lVar28 = *(longlong *)(*(longlong *)(unaff_RBP + -0xe) + 0x17220);
      func_0x00014012c670(lVar20);
      plVar13 = (longlong *)func_0x000140d24650(lVar28 + 0x90,8);
      *plVar13 = lVar20;
    }
    unaff_RBP[-0x1c] = 0;
    if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) == 0) {
      *(undefined8 *)(unaff_RBP + 0x40) = 0;
      *(undefined8 *)(unaff_RBP + 0x18) = 0;
    }
    else {
      in_stack_00000020 = unaff_RBP + -0x1c;
      cVar6 = FUN_140cca440(unaff_RBP + 0xd0,*(undefined8 *)(*(longlong *)(unaff_RBP + 0xe0) + 8),
                            0xb,0x16,in_stack_00000020);
      if ((cVar6 != '\0') && (*(longlong *)(unaff_RBP + 0x18) != 0)) {
        in_stack_00000020 = (undefined4 *)CONCAT44((int)((ulonglong)in_stack_00000020 >> 0x20),1);
        FUN_140bc2560(*(longlong *)(unaff_RBP + 0x18),4,0,iVar8,in_stack_00000020);
      }
    }
    _guard_check_icall((longlong)unaff_RBP + 0x1b92);
    _guard_check_icall(unaff_RBP + 0x6e4);
    _guard_check_icall(unaff_RBP + 0xd4);
    goto LAB_140be5c53;
  }
code_r0x000140be35dd:
  uVar7 = unaff_RBP[-0x1f];
  uVar14 = unaff_RBP[-0x20];
  goto LAB_140be35e3;
code_r0x000140be513c:
  unaff_RBP[4] = 0;
  in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
  cVar6 = FUN_140cca520(unaff_RBP + 0xd0,1,0,unaff_RBP + 4,in_stack_00000020);
  if (cVar6 != '\0') {
    unaff_RBP[-0x1a] = 0;
    unaff_RBP[-0x1c] = 0;
    *(undefined8 *)(unaff_RBP + -0x14) = 0;
    in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
    cVar6 = FUN_140cc9e20(unaff_RBP + 0xd0,2,1,0,in_stack_00000020);
    if (cVar6 != '\0') {
      puVar11 = *(undefined4 **)(unaff_RBP + -0x14);
      lVar24 = lVar20;
      if (3 < lVar28) {
        lVar25 = (lVar28 - 4U >> 2) + 1;
        lVar24 = lVar25 * 4;
        puVar18 = (undefined4 *)(unaff_R12 + 10);
        do {
          *puVar11 = puVar18[-1];
          puVar11[1] = *puVar18;
          puVar11[2] = puVar18[1];
          puVar11[3] = puVar18[2];
          puVar11[4] = puVar18[3];
          puVar11[5] = puVar18[4];
          puVar11[6] = puVar18[5];
          puVar11[7] = puVar18[6];
          puVar11[8] = puVar18[7];
          puVar11[9] = puVar18[8];
          puVar11[10] = puVar18[9];
          puVar11[0xb] = puVar18[10];
          puVar11 = puVar11 + 0xc;
          lVar25 = lVar25 + -1;
          puVar18 = puVar18 + 0xc;
        } while (lVar25 != 0);
      }
      if (lVar24 < lVar28) {
        lVar28 = lVar28 - lVar24;
        puVar11 = puVar11 + 2;
        puVar18 = (undefined4 *)(unaff_R12 + (lVar24 * 3 + 5) * 2);
        do {
          puVar11[-2] = puVar18[-1];
          puVar11[-1] = *puVar18;
          *puVar11 = puVar18[1];
          lVar28 = lVar28 + -1;
          puVar11 = puVar11 + 3;
          puVar18 = puVar18 + 3;
        } while (lVar28 != 0);
      }
    }
  }
  unaff_RBP[-0x1c] = 0;
  if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) == 0) {
    *(undefined8 *)(unaff_RBP + 0x10) = 0;
    *(undefined8 *)(unaff_RBP + 0xe) = 0;
    lVar28 = lVar20;
  }
  else {
    in_stack_00000020 = unaff_RBP + -0x1c;
    FUN_140cca440(unaff_RBP + 0xd0,*(undefined8 *)(*(longlong *)(unaff_RBP + 0xe0) + 8),5,0x12,
                  in_stack_00000020);
    lVar20 = *(longlong *)(unaff_RBP + 0xe);
    lVar28 = *(longlong *)(unaff_RBP + 0x10);
  }
  *(undefined8 *)(unaff_RBP + 0x90) = 0;
  unaff_RBP[0x92] = 0;
  unaff_RBP[0x93] = 1;
  unaff_RBP[0x8c] = (float)(uVar7 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8d] = (float)(uVar7 >> 8 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8e] = (float)(uVar7 >> 0x10 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8f] = (float)(uVar7 >> 0x18) / unaff_XMM6_Da;
  uVar16 = _UNK_1427208b8;
  *(undefined8 *)(unaff_RBP + 0x98) = _DAT_1427208b0;
  *(undefined8 *)(unaff_RBP + 0x9a) = uVar16;
  *(undefined8 *)(unaff_RBP + 0x94) = 0;
  *(undefined8 *)(unaff_RBP + 0x96) = 0;
  *(undefined1 *)((longlong)unaff_RBP + 0x26e) = 0;
  if (lVar28 != 0) {
    FUN_1405208c0(lVar28,unaff_RBP + 0x8c,*(undefined1 *)(lVar20 + 0x40),
                  *(byte *)(lVar20 + 0x41) & 0x7f);
  }
  uVar4 = _UNK_1421a371c;
  uVar38 = _UNK_1421a3718;
  uVar36 = _UNK_1421a3714;
  uVar34 = _UNK_1421a3710;
  uVar32 = _UNK_1421a370c;
  uVar54 = _UNK_1421a3708;
  uVar52 = _UNK_1421a3704;
  uVar50 = _UNK_1421a3700;
  uVar48 = _UNK_1421a36fc;
  uVar46 = _UNK_1421a36f8;
  uVar44 = _UNK_1421a36f4;
  uVar42 = _UNK_1421a36f0;
  uVar40 = _UNK_1421a36e0;
  iVar10 = 0;
  in_stack_00000020 = (undefined4 *)((ulonglong)in_stack_00000020 & 0xffffffff00000000);
  unaff_RBP[-0x1e] = 0;
  *(undefined8 *)(unaff_RBP + -0x16) = 0;
  *(undefined8 *)(unaff_RBP + -0x14) = 0;
  cVar6 = FUN_140bb0210(unaff_RBP + 0xd0,1,0,unaff_RBP + -0x1e,in_stack_00000020);
  if ((cVar6 != '\0') && (0 < (int)unaff_RBP[-0x1e])) {
    lVar20 = 0;
    do {
      lVar28 = *(longlong *)(unaff_RBP + -0x14);
      uVar16 = ((undefined8 *)(lVar28 + lVar20))[1];
      *(undefined8 *)(unaff_RBP + 0x8c) = *(undefined8 *)(lVar28 + lVar20);
      *(undefined8 *)(unaff_RBP + 0x8e) = uVar16;
      puVar1 = (undefined8 *)(lVar28 + 0x10 + lVar20);
      uVar16 = puVar1[1];
      *(undefined8 *)(unaff_RBP + 0x90) = *puVar1;
      *(undefined8 *)(unaff_RBP + 0x92) = uVar16;
      uVar3 = _UNK_1427208b8;
      uVar23 = _DAT_1427208b0;
      puVar1 = (undefined8 *)(lVar28 + 0x20 + lVar20);
      uVar16 = puVar1[1];
      *(undefined8 *)(unaff_RBP + 0x94) = *puVar1;
      *(undefined8 *)(unaff_RBP + 0x96) = uVar16;
      *(undefined8 *)(unaff_RBP + 0x98) = uVar23;
      *(undefined8 *)(unaff_RBP + 0x9a) = uVar3;
      uVar33 = uVar42;
      uVar35 = uVar44;
      uVar37 = uVar46;
      uVar39 = uVar48;
      uVar41 = uVar50;
      uVar43 = uVar52;
      uVar45 = uVar54;
      uVar47 = uVar32;
      uVar49 = uVar34;
      uVar51 = uVar36;
      uVar53 = uVar38;
      uVar55 = uVar4;
      uVar16 = FUN_14000e510(uVar40,unaff_RBP + 0x8c);
      unaff_RBP[0xac] = uVar49;
      unaff_RBP[0xad] = uVar51;
      unaff_RBP[0xae] = uVar53;
      unaff_RBP[0xaf] = uVar55;
      unaff_RBP[0xa8] = uVar41;
      unaff_RBP[0xa9] = uVar43;
      unaff_RBP[0xaa] = uVar45;
      unaff_RBP[0xab] = uVar47;
      unaff_RBP[0xa4] = uVar33;
      unaff_RBP[0xa5] = uVar35;
      unaff_RBP[0xa6] = uVar37;
      unaff_RBP[0xa7] = uVar39;
      *(undefined8 *)(unaff_RBP + 0xa0) = uVar16;
      unaff_RBP[0xa2] = extraout_XMM0_Dc_01;
      unaff_RBP[0xa3] = extraout_XMM0_Dd_01;
      func_0x00014000e4e0(unaff_RBP + 0x8c,unaff_RBP + 0xa0);
      uVar16 = *(undefined8 *)(unaff_RBP + 0x8e);
      lVar20 = lVar20 + 0x30;
      lVar28 = *(longlong *)(unaff_RBP + -0x16);
      iVar10 = iVar10 + 1;
      puVar1 = (undefined8 *)(lVar28 + -0x30 + lVar20);
      *puVar1 = *(undefined8 *)(unaff_RBP + 0x8c);
      puVar1[1] = uVar16;
      uVar16 = *(undefined8 *)(unaff_RBP + 0x92);
      puVar1 = (undefined8 *)(lVar28 + -0x20 + lVar20);
      *puVar1 = *(undefined8 *)(unaff_RBP + 0x90);
      puVar1[1] = uVar16;
      uVar33 = unaff_RBP[0x95];
      uVar35 = unaff_RBP[0x96];
      uVar37 = unaff_RBP[0x97];
      puVar11 = (undefined4 *)(lVar28 + -0x10 + lVar20);
      *puVar11 = unaff_RBP[0x94];
      puVar11[1] = uVar33;
      puVar11[2] = uVar35;
      puVar11[3] = uVar37;
    } while (iVar10 < (int)unaff_RBP[-0x1e]);
  }
  unaff_RBP[-0x1c] = 0;
  if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) == 0) {
    *(undefined8 *)(unaff_RBP + 0x3e) = 0;
    *(undefined8 *)(unaff_RBP + 0x12) = 0;
  }
  else {
    in_stack_00000020 = unaff_RBP + -0x1c;
    cVar6 = FUN_140cca440(unaff_RBP + 0xd0,*(undefined8 *)(*(longlong *)(unaff_RBP + 0xe0) + 8),0xb,
                          0x16,in_stack_00000020);
    if ((cVar6 != '\0') && (*(longlong *)(unaff_RBP + 0x12) != 0)) {
      in_stack_00000020 = (undefined4 *)CONCAT44((int)((ulonglong)in_stack_00000020 >> 0x20),1);
      FUN_140bc2560(*(longlong *)(unaff_RBP + 0x12),4,0,iVar8,in_stack_00000020);
    }
  }
  _guard_check_icall((longlong)unaff_RBP + 0x1b92);
  _guard_check_icall(unaff_RBP + 0x6e4);
  _guard_check_icall(unaff_RBP + 0xd4);
  goto LAB_140be5c53;
code_r0x000140be4b95:
  iVar8 = iVar8 * 3;
  iVar9 = 0;
  unaff_RBP[3] = 0;
  uVar15 = (ulonglong)in_stack_00000020 & 0xffffffff00000000;
  cVar6 = FUN_140cca520(unaff_RBP + 0xd0,1,0,unaff_RBP + 3,uVar15);
  uVar40 = (undefined4)(uVar15 >> 0x20);
  if (cVar6 != '\0') {
    unaff_RBP[-0x1a] = 0;
    unaff_RBP[-0x1c] = 0;
    *(undefined8 *)(unaff_RBP + -0x14) = 0;
    uVar15 = uVar15 & 0xffffffff00000000;
    cVar6 = FUN_140cc9e20(unaff_RBP + 0xd0,2,1,0,uVar15);
    uVar40 = (undefined4)(uVar15 >> 0x20);
    if (cVar6 != '\0') {
      puVar11 = *(undefined4 **)(unaff_RBP + -0x14);
      lVar20 = 0;
      lVar28 = (longlong)iVar8;
      if (3 < lVar28) {
        lVar24 = (lVar28 - 4U >> 2) + 1;
        lVar20 = lVar24 * 4;
        puVar18 = (undefined4 *)(unaff_R12 + 0xc);
        do {
          *puVar11 = puVar18[-1];
          puVar11[1] = *puVar18;
          puVar11[2] = puVar18[1];
          puVar11[3] = puVar18[2];
          puVar11[4] = puVar18[3];
          puVar11[5] = puVar18[4];
          puVar11[6] = puVar18[5];
          puVar11[7] = puVar18[6];
          puVar11[8] = puVar18[7];
          puVar11[9] = puVar18[8];
          puVar11[10] = puVar18[9];
          puVar11[0xb] = puVar18[10];
          puVar11 = puVar11 + 0xc;
          lVar24 = lVar24 + -1;
          puVar18 = puVar18 + 0xc;
        } while (lVar24 != 0);
      }
      if (lVar20 < lVar28) {
        lVar28 = lVar28 - lVar20;
        puVar11 = puVar11 + 2;
        puVar18 = (undefined4 *)(unaff_R12 + (lVar20 + 2) * 6);
        do {
          puVar11[-2] = puVar18[-1];
          puVar11[-1] = *puVar18;
          *puVar11 = puVar18[1];
          lVar28 = lVar28 + -1;
          puVar11 = puVar11 + 3;
          puVar18 = puVar18 + 3;
        } while (lVar28 != 0);
      }
    }
  }
  if (iVar10 == 2) {
    unaff_RBP[-0x1c] = 0;
    uVar16 = CONCAT44(uVar40,10);
    FUN_140bb8f90(unaff_RBP + 0xd0,1,0,0xc,uVar16);
    uVar40 = (undefined4)((ulonglong)uVar16 >> 0x20);
    if (*(longlong *)(unaff_RBP + 0x34) != 0) {
      func_0x00014051b2f0(*(longlong *)(unaff_RBP + 0x34),2);
    }
  }
  unaff_RBP[-0x1c] = 0;
  uVar15 = CONCAT44(uVar40,0x12);
  FUN_140bb8f90(unaff_RBP + 0xd0,1,0,5,uVar15);
  *(undefined8 *)(unaff_RBP + 0x90) = 0;
  unaff_RBP[0x92] = 0;
  unaff_RBP[0x93] = 1;
  unaff_RBP[0x8c] = (float)(uVar7 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8d] = (float)(uVar7 >> 8 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8e] = (float)(uVar7 >> 0x10 & 0xff) / unaff_XMM6_Da;
  unaff_RBP[0x8f] = (float)(uVar7 >> 0x18) / unaff_XMM6_Da;
  uVar16 = _UNK_1427208b8;
  *(undefined8 *)(unaff_RBP + 0x98) = _DAT_1427208b0;
  *(undefined8 *)(unaff_RBP + 0x9a) = uVar16;
  *(undefined8 *)(unaff_RBP + 0x94) = 0;
  *(undefined8 *)(unaff_RBP + 0x96) = 0;
  *(undefined1 *)((longlong)unaff_RBP + 0x26e) = 0;
  if (*(longlong *)(unaff_RBP + 0x38) != 0) {
    FUN_1405208c0(*(longlong *)(unaff_RBP + 0x38),unaff_RBP + 0x8c,
                  *(undefined1 *)(*(longlong *)(unaff_RBP + 0x3a) + 0x40),
                  *(byte *)(*(longlong *)(unaff_RBP + 0x3a) + 0x41) & 0x7f);
  }
  uVar4 = _UNK_1421a371c;
  uVar38 = _UNK_1421a3718;
  uVar36 = _UNK_1421a3714;
  uVar34 = _UNK_1421a3710;
  uVar32 = _UNK_1421a370c;
  uVar54 = _UNK_1421a3708;
  uVar52 = _UNK_1421a3704;
  uVar50 = _UNK_1421a3700;
  uVar48 = _UNK_1421a36fc;
  uVar46 = _UNK_1421a36f8;
  uVar44 = _UNK_1421a36f4;
  uVar42 = _UNK_1421a36f0;
  uVar40 = _UNK_1421a36e0;
  in_stack_00000020 = (undefined4 *)(uVar15 & 0xffffffff00000000);
  unaff_RBP[-0x1e] = 0;
  *(undefined8 *)(unaff_RBP + -0x16) = 0;
  *(undefined8 *)(unaff_RBP + -0x14) = 0;
  cVar6 = FUN_140bb0210(unaff_RBP + 0xd0,1,0,unaff_RBP + -0x1e,in_stack_00000020);
  if ((cVar6 != '\0') && (0 < (int)unaff_RBP[-0x1e])) {
    lVar20 = 0;
    do {
      lVar28 = *(longlong *)(unaff_RBP + -0x14);
      uVar16 = ((undefined8 *)(lVar28 + lVar20))[1];
      *(undefined8 *)(unaff_RBP + 0x8c) = *(undefined8 *)(lVar28 + lVar20);
      *(undefined8 *)(unaff_RBP + 0x8e) = uVar16;
      puVar1 = (undefined8 *)(lVar28 + 0x10 + lVar20);
      uVar16 = puVar1[1];
      *(undefined8 *)(unaff_RBP + 0x90) = *puVar1;
      *(undefined8 *)(unaff_RBP + 0x92) = uVar16;
      uVar3 = _UNK_1427208b8;
      uVar23 = _DAT_1427208b0;
      puVar1 = (undefined8 *)(lVar28 + 0x20 + lVar20);
      uVar16 = puVar1[1];
      *(undefined8 *)(unaff_RBP + 0x94) = *puVar1;
      *(undefined8 *)(unaff_RBP + 0x96) = uVar16;
      *(undefined8 *)(unaff_RBP + 0x98) = uVar23;
      *(undefined8 *)(unaff_RBP + 0x9a) = uVar3;
      uVar33 = uVar42;
      uVar35 = uVar44;
      uVar37 = uVar46;
      uVar39 = uVar48;
      uVar41 = uVar50;
      uVar43 = uVar52;
      uVar45 = uVar54;
      uVar47 = uVar32;
      uVar49 = uVar34;
      uVar51 = uVar36;
      uVar53 = uVar38;
      uVar55 = uVar4;
      uVar16 = FUN_14000e510(uVar40,unaff_RBP + 0x8c);
      unaff_RBP[0xac] = uVar49;
      unaff_RBP[0xad] = uVar51;
      unaff_RBP[0xae] = uVar53;
      unaff_RBP[0xaf] = uVar55;
      unaff_RBP[0xa8] = uVar41;
      unaff_RBP[0xa9] = uVar43;
      unaff_RBP[0xaa] = uVar45;
      unaff_RBP[0xab] = uVar47;
      unaff_RBP[0xa4] = uVar33;
      unaff_RBP[0xa5] = uVar35;
      unaff_RBP[0xa6] = uVar37;
      unaff_RBP[0xa7] = uVar39;
      *(undefined8 *)(unaff_RBP + 0xa0) = uVar16;
      unaff_RBP[0xa2] = extraout_XMM0_Dc_00;
      unaff_RBP[0xa3] = extraout_XMM0_Dd_00;
      func_0x00014000e4e0(unaff_RBP + 0x8c,unaff_RBP + 0xa0);
      uVar16 = *(undefined8 *)(unaff_RBP + 0x8e);
      lVar20 = lVar20 + 0x30;
      lVar28 = *(longlong *)(unaff_RBP + -0x16);
      iVar9 = iVar9 + 1;
      puVar1 = (undefined8 *)(lVar28 + -0x30 + lVar20);
      *puVar1 = *(undefined8 *)(unaff_RBP + 0x8c);
      puVar1[1] = uVar16;
      uVar16 = *(undefined8 *)(unaff_RBP + 0x92);
      puVar1 = (undefined8 *)(lVar28 + -0x20 + lVar20);
      *puVar1 = *(undefined8 *)(unaff_RBP + 0x90);
      puVar1[1] = uVar16;
      uVar33 = unaff_RBP[0x95];
      uVar35 = unaff_RBP[0x96];
      uVar37 = unaff_RBP[0x97];
      puVar11 = (undefined4 *)(lVar28 + -0x10 + lVar20);
      *puVar11 = unaff_RBP[0x94];
      puVar11[1] = uVar33;
      puVar11[2] = uVar35;
      puVar11[3] = uVar37;
    } while (iVar9 < (int)unaff_RBP[-0x1e]);
  }
  unaff_RBP[-0x1c] = 0;
  if (*(int *)(*(longlong *)(unaff_RBP + 0xe0) + 4) == 0) {
    *(undefined8 *)(unaff_RBP + 0x3c) = 0;
    *(undefined8 *)(unaff_RBP + 0xc) = 0;
    goto LAB_140be3a2f;
  }
  in_stack_00000020 = unaff_RBP + -0x1c;
  cVar6 = FUN_140cca440(unaff_RBP + 0xd0,*(undefined8 *)(*(longlong *)(unaff_RBP + 0xe0) + 8),0xb,
                        0x16,in_stack_00000020);
  if ((cVar6 == '\0') || (lVar20 = *(longlong *)(unaff_RBP + 0xc), lVar20 == 0)) goto LAB_140be3a2f;
  uVar16 = 3;
  goto code_r0x000140be39ba;
code_r0x000140be3a5f:
  uVar40 = *(undefined4 *)(unaff_R12 + 6);
  uVar42 = *(undefined4 *)(unaff_R12 + 8);
  unaff_RBP[-0x1d] = *(undefined4 *)(unaff_R12 + 4);
  unaff_RBP[0xa0] = uVar40;
  uVar40 = *(undefined4 *)(unaff_R12 + 10);
  unaff_RBP[0xa1] = uVar42;
  uVar42 = *(undefined4 *)(unaff_R12 + 0xc);
  unaff_RBP[0xa2] = uVar40;
  unaff_RBP[0xa4] = uVar42;
  unaff_RBP[0xa3] = 0;
  unaff_RBP[-10] = 0x7fffffff;
  unaff_RBP[-9] = 2;
  in_stack_00000020 = unaff_R13;
  FUN_140ba9090(unaff_RBP + -10,unaff_RBP + 0xa0,unaff_RBP + -0x1d,uVar16,unaff_R13);
  _guard_check_icall(unaff_RBP + -9);
  _guard_check_icall(unaff_RBP + -10);
  goto code_r0x000140be5c5d;
}

