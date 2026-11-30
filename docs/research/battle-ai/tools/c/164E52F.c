
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_164E52F(void)

{
  longlong *plVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar5;
  longlong in_RAX;
  longlong *plVar6;
  undefined8 *puVar7;
  int *piVar8;
  longlong lVar9;
  int unaff_EBX;
  undefined8 unaff_RBP;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  undefined8 unaff_R12;
  longlong *unaff_R13;
  undefined8 unaff_R14;
  int unaff_R15D;
  undefined8 in_stack_00000028;
  undefined3 in_stack_00000030;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000050;
  undefined8 in_stack_00000058;
  undefined8 in_stack_00000060;
  undefined8 in_stack_00000068;
  
  *(undefined8 *)(in_RAX + 8) = unaff_RBP;
  *(undefined8 *)(in_RAX + 0x18) = unaff_RSI;
  *(undefined8 *)(in_RAX + 0x20) = unaff_RDI;
  *(undefined8 *)(in_RAX + -0x20) = unaff_R12;
  *(undefined8 *)(in_RAX + -0x28) = unaff_R14;
  do {
    FUN_141d17320();
    FUN_141d17320();
    FUN_141d17320();
    iVar5 = FUN_1416541f0();
    lVar9 = (longlong)iVar5;
    if ((-1 < iVar5) && (iVar5 < (int)unaff_R13[0x2a])) {
      plVar6 = (longlong *)FUN_141d15440(unaff_R13 + 0x28);
      if (plVar6 == (longlong *)0x0) {
        plVar6 = (longlong *)func_0x000141d15980(unaff_R13 + 0x28);
      }
      plVar1 = *(longlong **)(unaff_R13[0x29] + lVar9 * 8);
      if ((plVar1 != (longlong *)0x0) &&
         ((puVar7 = (undefined8 *)(**(code **)(*plVar1 + 0x88))(plVar1,0,0),
          *(char *)((longlong)plVar1 + 0x112) != '\x01' ||
          (lVar9 = (**(code **)*puVar7)(puVar7), lVar9 != 0)))) {
        *(uint *)((longlong)plVar1 + 0x104) = *(uint *)((longlong)plVar1 + 0x104) | 0x40;
      }
      if (plVar6 != (longlong *)0x0) {
        (**(code **)(*plVar6 + 0x108))(plVar6,0);
      }
    }
    uVar4 = in_stack_00000068;
    uVar3 = in_stack_00000060;
    unaff_EBX = unaff_EBX + 1;
  } while (unaff_EBX != unaff_R15D);
  FUN_141d17320();
  FUN_141d17320();
  in_stack_00000050 = in_stack_00000040;
  uVar2 = _DAT_1421a13e0;
  if (unaff_R13 != (longlong *)0x0) {
    in_stack_00000040 = uVar4;
    in_stack_00000058 = uVar3;
    piVar8 = (int *)FUN_141ef4a70(_DAT_142ea6838,unaff_R13[0x12],0xe00,_DAT_1421a13e0,1);
    if ((piVar8 != (int *)0x0) &&
       (lVar9 = (**(code **)(*unaff_R13 + 400))(), *(longlong *)(lVar9 + 0x10) != 0)) {
      iVar5 = *piVar8;
      if (iVar5 == 0) {
        lVar9 = (**(code **)(*unaff_R13 + 400))();
        in_stack_00000028 = *(undefined8 *)(piVar8 + 2);
        in_stack_00000030 = 0x10000;
        FUN_140aadba0(*(undefined8 *)(lVar9 + 0x10),uVar2,&stack0x00000028,0,1);
      }
      else {
        if (iVar5 == 1) {
          lVar9 = (**(code **)(*unaff_R13 + 400))();
          in_stack_00000028 = *(undefined8 *)(piVar8 + 2);
          in_stack_00000030 = 1;
          FUN_140aadba0(*(undefined8 *)(lVar9 + 0x10),uVar2,&stack0x00000028,0,1);
          return;
        }
        if (iVar5 == 2) {
          lVar9 = (**(code **)(*unaff_R13 + 400))();
          in_stack_00000028 = *(undefined8 *)(piVar8 + 2);
          in_stack_00000030 = 0x100;
          FUN_140aadba0(*(undefined8 *)(lVar9 + 0x10),uVar2,&stack0x00000028,0,1);
          return;
        }
      }
    }
  }
  return;
}

