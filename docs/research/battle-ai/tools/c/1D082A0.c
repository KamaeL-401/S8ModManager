
void FUN_141d082a0(longlong param_1)

{
  longlong *plVar1;
  int iVar2;
  longlong lVar3;
  uint uVar4;
  ulonglong uVar5;
  longlong *plVar6;
  
  lVar3 = *(longlong *)(param_1 + 0x10);
  if ((lVar3 == 0) ||
     (plVar1 = *(longlong **)(lVar3 + 0x1a0 + (longlong)*(int *)(lVar3 + 0x21c) * 8),
     plVar1 == (longlong *)0x0)) {
    return;
  }
  lVar3 = FUN_14000f410();
  if (*(int *)(lVar3 + 0x550) != 1) {
    uVar5 = 0;
    plVar6 = plVar1 + 0x42;
    do {
      lVar3 = *plVar6;
      if ((lVar3 != 0) && (((byte)*(undefined4 *)(lVar3 + 0x40) & 3) == 3)) {
        if (*(longlong *)(lVar3 + 8) == 0) {
LAB_141d08340:
                    /* WARNING: Could not recover jumptable at 0x000141d08352. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (**(code **)(*(longlong *)plVar1[uVar5 + 0x42] + 0x238))
                    ((longlong *)plVar1[uVar5 + 0x42],1);
          return;
        }
        uVar4 = *(uint *)(lVar3 + 0x10);
        if (uVar4 == 0xffffffff) {
          iVar2 = FUN_141ede760();
          uVar4 = (uint)(iVar2 != 0);
          *(uint *)(lVar3 + 0x10) = (uint)(iVar2 != 0);
        }
        if (uVar4 != 0) goto LAB_141d08340;
      }
      uVar4 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar4;
      plVar6 = plVar6 + 1;
    } while (uVar4 < 7);
  }
                    /* WARNING: Could not recover jumptable at 0x000141d08333. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar1 + 0x238))(plVar1,1);
  return;
}

