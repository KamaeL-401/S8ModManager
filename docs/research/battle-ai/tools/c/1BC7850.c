
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc7850(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  code *pcVar3;
  bool bVar4;
  char cVar5;
  ushort uVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong *plVar10;
  longlong *plVar11;
  int aiStackX_10 [2];
  undefined8 *puStack_50;
  longlong lStack_48;
  undefined8 *puStack_40;
  longlong lStack_38;
  
  uVar6 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
  if ((ushort)(uVar6 - 1) < 0x4b0) {
    if ((ulonglong)uVar6 < 0x4b1) {
      plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar6 * 8);
      if (((plVar11 == (longlong *)0x0) ||
          (cVar5 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar5 == '\0')) ||
         (*(char *)((longlong)plVar11 + 0xc) != '\x01')) goto LAB_141bc78d0;
      bVar4 = true;
      goto LAB_141bc78d3;
    }
  }
  else {
LAB_141bc78d0:
    bVar4 = false;
LAB_141bc78d3:
    uVar6 = FUN_141b45c10(*(undefined4 *)(param_1 + 4),0);
    plVar11 = (longlong *)0x0;
    plVar10 = plVar11;
    if ((ushort)(uVar6 - 1) < 0x1450) {
      plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar6 * 8);
    }
    uVar6 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
    if ((ushort)(uVar6 - 1) < 0x1450) {
      plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar6 * 8);
    }
    if (plVar10 == (longlong *)0x0) {
      return;
    }
    cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10);
    if (cVar5 == '\0') {
      return;
    }
    puStack_40 = (undefined8 *)0x0;
    lStack_38 = 0;
    puVar7 = (undefined8 *)FUN_140010f60();
    puStack_40 = puVar7;
    if (0 < *(int *)(param_1 + 0xc)) {
      aiStackX_10[0] = CONCAT31(aiStackX_10[0]._1_3_,(char)*(int *)(param_1 + 0xc));
      puVar1 = (undefined8 *)puVar7[1];
      uVar8 = FUN_14066a3b0();
      if (lStack_38 == 0xaaaaaaaaaaaaaa9) goto LAB_141bc7b58;
      lStack_38 = lStack_38 + 1;
      puVar7[1] = uVar8;
      *puVar1 = uVar8;
    }
    puStack_50 = (undefined8 *)0x0;
    lStack_48 = 0;
    puVar7 = (undefined8 *)FUN_140010f60();
    puStack_50 = puVar7;
    if (*(int *)(param_1 + 0x10) < 1) {
LAB_141bc7a1a:
      aiStackX_10[0] = 0;
      FUN_141b3f6f0(plVar10,plVar11,&puStack_40,&puStack_50,*(int *)(param_1 + 0x14) != 0,
                    *(int *)(param_1 + 0x18) != 0,aiStackX_10);
      puVar7 = puStack_50;
      if (((bVar4) && (aiStackX_10[0] == 0)) &&
         ((_DAT_142ea65b8 != 0 &&
          ((*(int *)(_DAT_142ea65b8 + 0x15fc) == 0 &&
           (*(longlong *)(_DAT_142ea65b8 + 0x2050) != *(longlong *)(_DAT_142ea65b8 + 0x2058))))))) {
        *(longlong *)(_DAT_142ea65b8 + 0x2058) = *(longlong *)(_DAT_142ea65b8 + 0x2058) + -0x232;
      }
      puVar1 = (undefined8 *)*puStack_50;
      *puStack_50 = puStack_50;
      puStack_50[1] = puStack_50;
      while (puVar1 != puVar7) {
        puVar2 = (undefined8 *)*puVar1;
        lVar9 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))(*(longlong **)(lVar9 + 0x28),puVar1);
        puVar1 = puVar2;
      }
      lVar9 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))(*(longlong **)(lVar9 + 0x28),puVar7);
      puVar1 = puStack_40;
      puVar7 = (undefined8 *)*puStack_40;
      *puStack_40 = puStack_40;
      puStack_40[1] = puStack_40;
      while (puVar7 != puVar1) {
        puVar2 = (undefined8 *)*puVar7;
        lVar9 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))(*(longlong **)(lVar9 + 0x28),puVar7);
        puVar7 = puVar2;
      }
      lVar9 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))(*(longlong **)(lVar9 + 0x28),puVar1);
      return;
    }
    aiStackX_10[0] = CONCAT31(aiStackX_10[0]._1_3_,(char)*(int *)(param_1 + 0x10));
    puVar1 = (undefined8 *)puVar7[1];
    uVar8 = FUN_14066a3b0();
    if (lStack_48 != 0xaaaaaaaaaaaaaa9) {
      lStack_48 = lStack_48 + 1;
      puVar7[1] = uVar8;
      *puVar1 = uVar8;
      goto LAB_141bc7a1a;
    }
    FUN_141227b78(&UNK_142575aa0);
  }
  FUN_140584f70();
LAB_141bc7b58:
  FUN_141227b78(&UNK_142575aa0);
  pcVar3 = (code *)swi(3);
  (*pcVar3)();
  return;
}

