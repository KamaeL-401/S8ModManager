
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141845880(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong lVar8;
  byte bVar9;
  longlong *plVar10;
  longlong lVar11;
  longlong lVar12;
  
  lVar6 = FUN_14000f0b0();
  plVar10 = *(longlong **)(lVar6 + 0x20);
  plVar1 = plVar10 + *(longlong *)(lVar6 + 0x10);
  while( true ) {
    if (plVar10 == plVar1) {
      return 0;
    }
    lVar6 = *plVar10;
    iVar4 = FUN_141f3ae00(lVar6 + 0x71,&UNK_14208a0e0);
    if (iVar4 == 0) break;
    plVar10 = plVar10 + 1;
  }
  if (lVar6 == 0) {
    return 0;
  }
  if (lVar6 == -0x9a0) {
    return 0;
  }
  if (*(int *)(lVar6 + 0xae0) != 0) {
    *(undefined4 *)(_DAT_142e99c98 + 0x1c8) = 0x3dcccccd;
  }
  lVar12 = 0;
  plVar1 = *(longlong **)
            (*(longlong *)
              (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 0x10) +
            0x230);
  if (plVar1 != (longlong *)0x0) {
    lVar8 = *(longlong *)(lVar6 + 0xaf8);
    if (((lVar8 == 0) || (*(longlong *)(lVar8 + 0x10) == 0)) ||
       (lVar11 = 1, 0x10d < *(uint *)(lVar8 + 0x1c))) {
      lVar11 = lVar12;
    }
    (**(code **)(*plVar1 + 0x108))(plVar1,lVar11);
  }
  if ((*(int *)(lVar6 + 0xae8) != 0) && (*(float *)(lVar6 + 0xa44) != *(float *)(lVar6 + 0xa40))) {
    lVar8 = *(longlong *)(param_1 + 0x20);
    if (((lVar8 != 0) &&
        ((*(longlong *)(lVar8 + 0x208) == 0 || (*(uint *)(*(longlong *)(lVar8 + 0x208) + 0x1a8) < 2)
         ))) && (bVar9 = *(byte *)(*(longlong *)
                                    (*(longlong *)
                                      (*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60)
                                    + 0x10) + 0x24d), (byte)(bVar9 - 1) < 10)) {
      uVar5 = bVar9 - 1;
      if (((uVar5 < 10) && (lVar8 = *(longlong *)(lVar8 + 0x210 + (ulonglong)uVar5 * 8), lVar8 != 0)
          ) && (*(uint *)(lVar8 + 0x290) < 10)) {
        lVar12 = *(longlong *)(lVar8 + 0x1e0);
      }
      uVar7 = FUN_14000f410();
      FUN_141ed8770(uVar7,lVar12);
    }
    *(undefined1 *)
     (*(longlong *)
       (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 0x10) + 0x24e)
         = 0;
    goto LAB_141845b1e;
  }
  lVar8 = *(longlong *)
           (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 0x10);
  lVar11 = lVar12;
  if (*(char *)(lVar8 + 0x24e) == '\0') {
    if ((byte)(*(byte *)(lVar8 + 0x24d) - 1) < 10) {
      uVar5 = *(byte *)(lVar8 + 0x24d) - 1;
      if (((uVar5 < 10) &&
          (lVar11 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x210 + (ulonglong)uVar5 * 8),
          lVar11 != 0)) && (*(uint *)(lVar11 + 0x290) < 10)) {
        lVar11 = *(longlong *)(lVar11 + 0x1e0);
      }
      else {
        lVar11 = 0;
      }
    }
    *(undefined1 *)(lVar8 + 0x24d) = 0;
    if (lVar11 == 0) goto LAB_141845a89;
  }
  else {
LAB_141845a89:
    lVar8 = FUN_14000f410();
    if (((*(int *)(lVar8 + 0x550) != 1) || (lVar8 = FUN_14000f410(), *(int *)(lVar8 + 0x578) != 0))
       || (lVar8 = *(longlong *)(lVar8 + 0x558), lVar8 == 0)) goto LAB_141845b1e;
    bVar9 = 1;
    lVar3 = lVar11;
    while (lVar11 = lVar3, (byte)(bVar9 - 1) < 10) {
      if (((bVar9 - 1 < 10) &&
          (lVar2 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x210 + (ulonglong)(bVar9 - 1) * 8)
          , lVar2 != 0)) && (*(uint *)(lVar2 + 0x290) < 10)) {
        bVar9 = bVar9 + 1;
        lVar3 = *(longlong *)(lVar2 + 0x1e0);
        if (*(longlong *)(lVar2 + 0x1e0) != lVar8) {
          lVar3 = lVar11;
        }
      }
      else {
        bVar9 = bVar9 + 1;
        lVar3 = lVar12;
        if (lVar8 != 0) {
          lVar3 = lVar11;
        }
      }
    }
    if (lVar11 == 0) goto LAB_141845b1e;
  }
  uVar7 = FUN_14000f410();
  FUN_141ed8770(uVar7,lVar11);
LAB_141845b1e:
  if (*(int *)(lVar6 + 0xae8) == 0) {
    return 0;
  }
  if (*(float *)(lVar6 + 0xa44) == *(float *)(lVar6 + 0xa40)) {
    return 0;
  }
  return 1;
}

