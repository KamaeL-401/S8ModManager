
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_18618F0(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  char cVar4;
  undefined1 uVar5;
  int iVar6;
  longlong lVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  undefined8 in_stack_ffffffffffffffe8;
  ulonglong in_stack_fffffffffffffff0;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffffe8 >> 0x20);
  if (*(int *)(param_1 + 0x20) != 1) {
    if (*(int *)(param_1 + 0x20) != 2) {
      return;
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
    plVar3 = *(longlong **)(param_1 + 0x10);
    cVar4 = (**(code **)(*plVar3 + 0x18))();
    if (cVar4 != '\0') {
      *(undefined1 *)(plVar3 + 7) = 1;
      if (plVar3[6] != 0) {
        *(undefined4 *)((longlong)plVar3 + 0x3c) = 5;
        plVar1 = (longlong *)plVar3[6];
        plVar3[6] = 0;
        (**(code **)(*plVar1 + 0x18))(plVar1);
        FUN_1400ecd10(plVar3 + 1,plVar1);
        *(undefined4 *)((longlong)plVar3 + 0x3c) = 0;
      }
      lVar7 = (**(code **)(*plVar3 + 0x10))(plVar3,5);
      lVar2 = plVar3[6];
      plVar3[6] = lVar7;
      if (lVar2 != 0) {
        FUN_1400ecd10();
      }
      if ((longlong *)plVar3[6] != (longlong *)0x0) {
        (**(code **)(*(longlong *)plVar3[6] + 8))();
      }
      *(undefined1 *)(plVar3 + 7) = 0;
    }
    return;
  }
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((((plVar3 != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')) &&
      (*(longlong **)(param_1 + 0x28) != (longlong *)0x0)) &&
     (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x28) + 0x48))(), cVar4 != '\0')) {
    iVar6 = FUN_141796470(plVar3,0x61,0,0);
    if (*(char *)(**(longlong **)(param_1 + 0x18) + 0x72) == '\0') {
      plVar1 = *(longlong **)(param_1 + 0x28);
      if (((plVar3 == plVar1) || (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 == '\0')) ||
         ((plVar1 == (longlong *)0x0 ||
          (cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar4 == '\0')))) {
        cVar4 = -100;
      }
      else {
        uVar5 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)plVar3[1],(short)plVar1[1]);
        cVar4 = FUN_1417b0ab0(uVar5);
      }
      FUN_141720240(&DAT_142c64650);
      _DAT_142c65d70 = (uint)*(byte *)((longlong)plVar3 + 0xee);
      _DAT_142c65d74 = _DAT_142c65d70 - iVar6;
      _DAT_142c65d78 = 0;
      _DAT_142c65d80 = 0;
      if (cVar4 == '\0') {
        uVar8 = FUN_14171cec0(&DAT_142c64650,0x27147);
        iVar6 = FUN_140016710(uVar8,0x4d0,0x4ac,0,CONCAT44(uVar9,0x7fffffff),
                              in_stack_fffffffffffffff0 & 0xffffffffffffff00);
      }
      else {
        uVar8 = FUN_14171cec0(&DAT_142c64650,0x2712c);
        iVar6 = FUN_140016710(uVar8,0x4d0,0x4ac,0,CONCAT44(uVar9,0x7fffffff),
                              in_stack_fffffffffffffff0 & 0xffffffffffffff00);
      }
      if (iVar6 == 0) goto code_r0x000141861876;
    }
    FUN_141851a60(*(undefined8 *)(param_1 + 0x28));
    *(undefined4 *)(param_1 + 0x20) = 2;
    *(undefined1 *)(**(longlong **)(param_1 + 0x18) + 0x71) = 1;
    return;
  }
code_r0x000141861876:
  *(undefined4 *)(param_1 + 0x20) = 2;
  return;
}

