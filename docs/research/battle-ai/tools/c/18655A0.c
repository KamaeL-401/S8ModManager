
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418655a0(longlong param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  undefined8 uVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  longlong *plVar8;
  longlong lVar9;
  longlong lVar10;
  ulonglong in_stack_ffffffffffffffe8;
  
  lVar10 = *(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58);
  lVar9 = *(longlong *)(lVar10 + 0x20);
  if (lVar9 != 0) {
    plVar8 = *(longlong **)(lVar9 + 0x1b0);
    if (plVar8 != (longlong *)0x0) {
      (**(code **)(*plVar8 + 0x108))(plVar8,0);
      lVar9 = *(longlong *)(lVar10 + 0x20);
    }
    if (lVar9 != 0) {
      FUN_141895270(lVar9,0);
    }
  }
  lVar10 = _DAT_142e99460;
  if (_DAT_142e99460 != 0) {
    plVar8 = *(longlong **)(_DAT_142e99460 + 0x20);
    if (plVar8 != (longlong *)0x0) {
      (**(code **)(*plVar8 + 0x108))(plVar8,0);
    }
    FUN_141d0bcc0(lVar10,0);
  }
  plVar8 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x78);
  if (plVar8 != (longlong *)0x0) {
    cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
    if (cVar4 != '\0') {
      plVar2 = (longlong *)plVar8[0x18];
      if (plVar2 != (longlong *)0x0) {
        cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2);
        if (cVar4 != '\0') {
          FUN_1417b0ba0(*(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x60),plVar2[4],plVar8,0,0
                        ,0,1,0,in_stack_ffffffffffffffe8 & 0xffffffffffffff00);
        }
      }
      *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x78) = 0;
    }
  }
  uVar3 = *(undefined8 *)(_DAT_142e99c98 + 400);
  plVar8 = (longlong *)0x142efd4e8;
  lVar10 = 4;
  iVar6 = 0;
  do {
    lVar9 = *plVar8;
    if (lVar9 != 0) {
      uVar7 = FUN_14000f410();
      iVar5 = FUN_141ec1f90(uVar7,lVar9);
      if (iVar5 != 0) {
        (**(code **)(*(longlong *)*plVar8 + 0x50))();
      }
      (**(code **)(*(longlong *)*plVar8 + 0x38))((longlong *)*plVar8,uVar3);
      puVar1 = (undefined8 *)*plVar8;
      if (puVar1 != (undefined8 *)0x0) {
        (**(code **)*puVar1)(puVar1,1);
        *plVar8 = 0;
      }
    }
    plVar8 = plVar8 + 1;
    lVar10 = lVar10 + -1;
  } while (lVar10 != 0);
  if (0 < iRam0000000142efd520) {
    plVar8 = (longlong *)0x142efd508;
    do {
      if (*plVar8 != 0) {
        *(undefined8 *)(*plVar8 + 0x2a0) = 0;
      }
      iVar6 = iVar6 + 1;
      plVar8 = plVar8 + 1;
    } while (iVar6 < iRam0000000142efd520);
  }
  uRam0000000142efd534 = 0;
  return;
}

