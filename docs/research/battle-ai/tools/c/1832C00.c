
/* WARNING: Removing unreachable block (ram,0x000141832c2f) */

void FUN_141832c00(longlong param_1)

{
  undefined8 *puVar1;
  longlong lVar2;
  char cVar3;
  uint uVar4;
  longlong lVar5;
  undefined4 uVar6;
  uint5 uStack_15;
  
  if ((*(longlong **)(param_1 + 0x30) != (longlong *)0x0) &&
     (cVar3 = (**(code **)(**(longlong **)(param_1 + 0x30) + 0x48))(), cVar3 != '\0')) {
    uVar4 = 0;
    lVar5 = 0;
    do {
      if (*(longlong *)(*(longlong *)(param_1 + 0x28) + 0x178 + lVar5) ==
          *(longlong *)(param_1 + 0x30)) {
        if (uVar4 < 5) {
          lVar2 = *(longlong *)(param_1 + 0x28);
          lVar5 = (ulonglong)uVar4 * 0x28;
          FUN_141762d70(*(longlong *)(param_1 + 0x30),*(undefined8 *)(lVar5 + 0x180 + lVar2),
                        *(undefined8 *)(lVar5 + 0x188 + lVar2),
                        *(undefined8 *)(lVar2 + 400 + (ulonglong)uVar4 * 0x28),
                        *(undefined2 *)(lVar5 + 0x198 + lVar2),0);
          lVar2 = *(longlong *)(param_1 + 0x28);
          puVar1 = (undefined8 *)(lVar2 + 0x178 + lVar5);
          *puVar1 = 0;
          puVar1[1] = 0;
          puVar1 = (undefined8 *)(lVar2 + 0x188 + lVar5);
          *puVar1 = 0;
          puVar1[1] = 0;
          *(ulonglong *)(lVar2 + 0x198 + lVar5) = (ulonglong)uStack_15 << 0x18;
          lVar5 = *(longlong *)
                   (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) +
                   0x10);
          if (((lVar5 != 0) && (lVar5 = *(longlong *)(lVar5 + 0x1f8), lVar5 != 0)) &&
             (*(longlong *)(lVar5 + 0x1b0) != 0)) {
            FUN_14157c3b0();
            (**(code **)(**(longlong **)(lVar5 + 0x1b0) + 0x108))(*(longlong **)(lVar5 + 0x1b0),1);
            FUN_14157a7b0(lVar5);
          }
          uVar6 = FUN_1400b1bc0();
          FUN_14150fd70(uVar6,0x26,0x43);
          *(undefined4 *)(param_1 + 0x38) = 4;
          return;
        }
        break;
      }
      uVar4 = uVar4 + 1;
      lVar5 = lVar5 + 0x28;
    } while (uVar4 < 5);
  }
  *(undefined4 *)(param_1 + 0x38) = 4;
  return;
}

