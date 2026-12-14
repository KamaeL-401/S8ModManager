
/* WARNING: Removing unreachable block (ram,0x000141832ea1) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141832df0(longlong param_1)

{
  undefined8 *puVar1;
  int iVar2;
  longlong lVar3;
  char cVar4;
  uint uVar5;
  longlong lVar6;
  undefined4 uVar7;
  uint5 uStack_15;
  
  iVar2 = *(int *)(param_1 + 0x38);
  if (iVar2 == 1) {
    *(undefined4 *)(param_1 + 0x38) = 3;
    return;
  }
  if (iVar2 == 2) {
    *(undefined4 *)(param_1 + 0x38) = 4;
    return;
  }
  if (iVar2 != 3) {
    if (iVar2 == 4) {
      if (1 < *(uint *)(_DAT_14350a4b8 + 0x14)) {
        if (*(int *)(param_1 + 0x3c) < 0x1a) {
          FUN_14168b7f0(_DAT_14350a4b8,1);
        }
        FUN_140168a00(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x10,3);
        *(undefined4 *)(param_1 + 0x38) = 0;
        return;
      }
    }
    else if (iVar2 == 5) {
      FUN_1418326c0(param_1);
    }
    return;
  }
  if ((*(longlong **)(param_1 + 0x30) != (longlong *)0x0) &&
     (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x30) + 0x48))(), cVar4 != '\0')) {
    uVar5 = 0;
    lVar6 = 0;
    do {
      if (*(longlong *)(*(longlong *)(param_1 + 0x28) + 0x178 + lVar6) ==
          *(longlong *)(param_1 + 0x30)) {
        if (uVar5 < 5) {
          lVar3 = *(longlong *)(param_1 + 0x28);
          lVar6 = (ulonglong)uVar5 * 0x28;
          FUN_141762d70(*(longlong *)(param_1 + 0x30),*(undefined8 *)(lVar6 + 0x180 + lVar3),
                        *(undefined8 *)(lVar6 + 0x188 + lVar3),
                        *(undefined8 *)(lVar3 + 400 + (ulonglong)uVar5 * 0x28),
                        *(undefined2 *)(lVar6 + 0x198 + lVar3),0);
          lVar3 = *(longlong *)(param_1 + 0x28);
          puVar1 = (undefined8 *)(lVar3 + 0x178 + lVar6);
          *puVar1 = 0;
          puVar1[1] = 0;
          puVar1 = (undefined8 *)(lVar3 + 0x188 + lVar6);
          *puVar1 = 0;
          puVar1[1] = 0;
          *(ulonglong *)(lVar3 + 0x198 + lVar6) = (ulonglong)uStack_15 << 0x18;
          lVar6 = *(longlong *)
                   (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) +
                   0x10);
          if (((lVar6 != 0) && (lVar6 = *(longlong *)(lVar6 + 0x1f8), lVar6 != 0)) &&
             (*(longlong *)(lVar6 + 0x1b0) != 0)) {
            FUN_14157c3b0();
            (**(code **)(**(longlong **)(lVar6 + 0x1b0) + 0x108))(*(longlong **)(lVar6 + 0x1b0),1);
            FUN_14157a7b0(lVar6);
          }
          uVar7 = FUN_1400b1bc0();
          FUN_14150fd70(uVar7,0x26,0x43);
          *(undefined4 *)(param_1 + 0x38) = 4;
          return;
        }
        break;
      }
      uVar5 = uVar5 + 1;
      lVar6 = lVar6 + 0x28;
    } while (uVar5 < 5);
  }
  *(undefined4 *)(param_1 + 0x38) = 4;
  return;
}

