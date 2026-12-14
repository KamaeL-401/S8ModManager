
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415684e0(longlong *param_1,float param_2)

{
  uint uVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  int iVar4;
  bool bVar5;
  float fVar6;
  float fVar7;
  
  *(undefined4 *)((longlong)param_1 + 0x14) = 0xffffffff;
  if ((int)param_1[0x16] == 0) {
    uVar1 = *(uint *)((longlong)param_1 + 0xc);
    if (uVar1 < 0x23) {
      fVar6 = (float)FUN_141567470();
      if (uVar1 < 0x23) {
        fVar7 = 0.0;
        if (0.0 <= fVar6) {
          fVar7 = fVar6;
        }
        *(float *)((longlong)param_1 + (longlong)(int)uVar1 * 4 + 0x24) = fVar7;
      }
    }
    if (*param_1 != 0) {
      puVar2 = *(undefined8 **)(*param_1 + 0x38);
      bVar5 = false;
      if (puVar2 != (undefined8 *)0x0) {
        iVar4 = (**(code **)*puVar2)();
        bVar5 = iVar4 == 0;
      }
      if ((bVar5) && (plVar3 = *(longlong **)(*param_1 + 0x38), plVar3 != (longlong *)0x0)) {
        (**(code **)(*plVar3 + 0x6d0))
                  (plVar3,*(undefined4 *)((longlong)param_1 + 0xbc),7,param_2 / _DAT_1427aade4);
      }
    }
    *(undefined4 *)(param_1 + 0x16) = 1;
  }
  return;
}

