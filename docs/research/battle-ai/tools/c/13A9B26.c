
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_13A9B26(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  longlong unaff_RBP;
  longlong unaff_RDI;
  int unaff_R13D;
  longlong unaff_R15;
  undefined8 uStackX_20;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  
  if ((((*(longlong *)(unaff_RBP + 0x6f) != 0) || (unaff_RDI != 0)) &&
      (*(longlong *)(unaff_RBP + 0x77) != 0)) && ((unaff_R15 != 0 || (unaff_R13D != 0)))) {
    uVar1 = *(undefined8 *)(unaff_RBP + -0x79);
    uVar2 = *(undefined8 *)(unaff_RBP + -0x71);
    uVar3 = *(undefined4 *)(unaff_RBP + -0x69);
    uVar4 = *(undefined4 *)(unaff_RBP + -0x65);
    uVar5 = *(undefined4 *)(unaff_RBP + -0x61);
    uVar6 = *(undefined4 *)(unaff_RBP + -0x5d);
    uVar7 = *(undefined8 *)(unaff_RBP + -0x59);
    uVar8 = *(undefined8 *)(unaff_RBP + -0x51);
    uVar9 = *(undefined8 *)(unaff_RBP + -0x49);
    uVar10 = *(undefined8 *)(unaff_RBP + -0x41);
    *(undefined8 *)(unaff_RBP + -0x39) = uStackX_20;
    *(undefined8 *)(unaff_RBP + -0x31) = in_stack_00000028;
    *(undefined8 *)(unaff_RBP + -0x29) = in_stack_00000030;
    *(undefined8 *)(unaff_RBP + -0x21) = in_stack_00000038;
    *(undefined8 *)(unaff_RBP + -0x19) = uVar1;
    *(undefined8 *)(unaff_RBP + -0x11) = uVar2;
    *(undefined4 *)(unaff_RBP + -9) = uVar3;
    *(undefined4 *)(unaff_RBP + -5) = uVar4;
    *(undefined4 *)(unaff_RBP + -1) = uVar5;
    *(undefined4 *)(unaff_RBP + 3) = uVar6;
    *(undefined8 *)(unaff_RBP + 7) = uVar7;
    *(undefined8 *)(unaff_RBP + 0xf) = uVar8;
    *(undefined8 *)(unaff_RBP + 0x17) = uVar9;
    *(undefined8 *)(unaff_RBP + 0x1f) = uVar10;
    puVar11 = _DAT_1434c8750;
    if (((*(longlong *)(unaff_RBP + 0x6f) != 0) || (unaff_RDI != 0)) &&
       ((unaff_R15 != 0 || (unaff_R13D != 0)))) {
      if (_DAT_1434c8758 == _DAT_1434c8750) {
        FUN_140683f10(uStackX_20,_DAT_1434c8750,unaff_RBP + -0x39);
      }
      else {
        *_DAT_1434c8750 = uStackX_20;
        puVar11[1] = in_stack_00000028;
        puVar11[2] = in_stack_00000030;
        puVar11[3] = in_stack_00000038;
        puVar11[4] = uVar1;
        puVar11[5] = uVar2;
        *(undefined4 *)(puVar11 + 6) = uVar3;
        *(undefined4 *)((longlong)puVar11 + 0x34) = uVar4;
        *(undefined4 *)(puVar11 + 7) = uVar5;
        *(undefined4 *)((longlong)puVar11 + 0x3c) = uVar6;
        puVar11[8] = uVar7;
        puVar11[9] = uVar8;
        puVar11[10] = uVar9;
        puVar11[0xb] = uVar10;
        _DAT_1434c8750 = _DAT_1434c8750 + 0xc;
      }
    }
    FUN_1400e2700();
  }
  return;
}

