
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416cab00(longlong param_1,char param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  undefined1 *puVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  longlong lVar13;
  undefined4 uVar14;
  code *pcStack_48;
  undefined4 uStack_40;
  undefined1 auStack_38 [16];
  
  FUN_1416cbf30();
  lVar3 = 0x84;
  lVar13 = 0;
  do {
    *(undefined8 *)(param_1 + 0x5acb58 + lVar3 * 8) = 0;
    lVar3 = lVar3 + -1;
  } while (-1 < lVar3);
  lVar3 = 0x1f;
  do {
    *(undefined8 *)(param_1 + 0x5acf80 + lVar3 * 8) = 0;
    lVar3 = lVar3 + -1;
  } while (-1 < lVar3);
  plVar11 = (longlong *)(param_1 + 0x576c88);
  for (plVar4 = plVar11; plVar4 != (longlong *)(param_1 + 0x57a4d0U); plVar4 = plVar4 + 1) {
    FUN_1416c6f30(param_1,*plVar4);
  }
  for (puVar7 = (undefined8 *)(param_1 + 0x546808); puVar7 != (undefined8 *)(param_1 + 0x5469a8);
      puVar7 = puVar7 + 1) {
    FUN_1416c7bc0(param_1,*puVar7);
  }
  puVar7 = (undefined8 *)(param_1 + 0x58f340);
  for (puVar8 = (undefined8 *)(param_1 + 0x58b4c0); puVar8 != puVar7; puVar8 = puVar8 + 1) {
    FUN_1416c7ae0(param_1,*puVar8);
  }
  for (puVar8 = (undefined8 *)(param_1 + 0x554be0); puVar8 != (undefined8 *)(param_1 + 0x554dc0);
      puVar8 = puVar8 + 1) {
    FUN_1416c7a30(param_1,*puVar8);
  }
  for (puVar8 = (undefined8 *)(param_1 + 0x557390); puVar8 != (undefined8 *)(param_1 + 0x557758);
      puVar8 = puVar8 + 1) {
    FUN_1416c7990(param_1,*puVar8);
  }
  puVar8 = (undefined8 *)(param_1 + 0x591280);
  for (; puVar7 != puVar8; puVar7 = puVar7 + 1) {
    FUN_1416c78e0(param_1,*puVar7);
  }
  puVar7 = (undefined8 *)(param_1 + 0x5931c8);
  if (puVar7 != (undefined8 *)(param_1 + 0x5a3b68)) {
    puVar12 = puVar7;
    do {
      FUN_1416c6e50(param_1,*puVar12);
      puVar12 = puVar12 + 1;
    } while (puVar12 != (undefined8 *)(param_1 + 0x5a3b68));
  }
  puVar12 = (undefined8 *)(param_1 + 0x574290);
  if (puVar12 != (undefined8 *)(param_1 + 0x574f18)) {
    do {
      FUN_1416c7830(param_1,*puVar12);
      puVar12 = puVar12 + 1;
    } while (puVar12 != (undefined8 *)(param_1 + 0x574f18));
  }
  for (; puVar8 != puVar7; puVar8 = puVar8 + 1) {
    FUN_1416c71b0(param_1,*puVar8);
  }
  for (puVar7 = (undefined8 *)(param_1 + 0x585810); puVar7 != (undefined8 *)(param_1 + 0x587d98);
      puVar7 = puVar7 + 1) {
    FUN_1416c6de0(param_1,*puVar7);
  }
  pcStack_48 = (code *)&UNK_141705d10;
  uStack_40 = 0;
  FUN_1405866c0(auStack_38,param_1 + 0x547aa0,param_1 + 0x5545c0,&pcStack_48);
  pcStack_48 = (code *)&UNK_141706cb0;
  uStack_40 = 0;
  FUN_1405866c0(auStack_38,param_1 + 0x547460,param_1 + 0x547aa0,&pcStack_48);
  func_0x0001416c70a0(param_1);
  pcStack_48 = FUN_141706cd0;
  uStack_40 = 0;
  FUN_1405866c0(auStack_38,param_1 + 0x58b198,param_1 + 0x58b4c0,&pcStack_48);
  if (param_2 == '\0') {
    FUN_1416c7440(param_1);
  }
  else {
    pcStack_48 = (code *)&UNK_141706d60;
    uStack_40 = 0;
    FUN_1405866c0(auStack_38,param_1 + 0x58b198,param_1 + 0x58b4c0,&pcStack_48);
  }
  FUN_1416c54c0(param_1);
  FUN_1416c4980(param_1);
  FUN_140590c30(param_1 + 0x558a20,param_1 + 0x572068,0x32c9,&UNK_1416c4ad0);
  FUN_140590c30(param_1 + 0x547460,param_1 + 0x547aa0,200,&UNK_1416c4e10);
  if (param_2 != '\0') {
    FUN_1416cbc80(param_1);
  }
  *(uint *)(param_1 + 0x1ed318) = *(uint *)(param_1 + 0x1ed318) | 2;
  FUN_1416c2550(param_1);
  lVar3 = _DAT_142e9a920;
  if (_DAT_142e9a920 != 0) {
    plVar4 = *(longlong **)(_DAT_142e9a920 + 0x10);
    lVar6 = _DAT_142e9a920;
    if (plVar4 != (longlong *)0x0) {
      plVar9 = (longlong *)*plVar4;
      if (plVar9 != (longlong *)plVar4[1]) {
        do {
          if (*plVar9 != 0) {
            FUN_140648920();
          }
          plVar9 = plVar9 + 1;
          plVar4 = *(longlong **)(lVar3 + 0x10);
        } while (plVar9 != (longlong *)plVar4[1]);
        plVar9 = (longlong *)*plVar4;
      }
      lVar6 = _DAT_142e9a920;
      plVar4[1] = (longlong)plVar9;
    }
    plVar4 = *(longlong **)(lVar3 + 0x18);
    if (plVar4 != (longlong *)0x0) {
      plVar9 = (longlong *)*plVar4;
      if (plVar9 != (longlong *)plVar4[1]) {
        do {
          lVar6 = *plVar9;
          if (lVar6 != 0) {
            FUN_141b143f0(lVar6);
            FUN_14001d6f0(lVar6 + 8);
            func_0x000141228704(lVar6,0x20);
          }
          plVar9 = plVar9 + 1;
          plVar4 = *(longlong **)(lVar3 + 0x18);
        } while (plVar9 != (longlong *)plVar4[1]);
        plVar9 = (longlong *)*plVar4;
        lVar6 = _DAT_142e9a920;
      }
      plVar4[1] = (longlong)plVar9;
    }
    FUN_141b16410(lVar6);
    *(undefined4 *)(_DAT_142e9a920 + 0x2c) = 1;
  }
  if (plVar11 <= (longlong *)(param_1 + 0x57a4d0U)) {
    do {
      lVar3 = *plVar11;
      uVar5 = FUN_141712b40(lVar3);
      puVar1 = (undefined1 *)(lVar3 + 0x398);
      puVar10 = puVar1;
      for (lVar3 = 0x34; lVar3 != 0; lVar3 = lVar3 + -1) {
        *puVar10 = 0;
        puVar10 = puVar10 + 1;
      }
      uVar14 = FUN_140014c70();
      FUN_140014510(uVar14,puVar1,0x34,uVar5);
      plVar11 = plVar11 + 1;
      lVar13 = lVar13 + 1;
    } while (lVar13 != 0x709);
  }
  if (*(char *)(param_1 + 0x2169d0) == '\0') {
    uVar2 = FUN_1413a5050(param_1 + 0x1ee2c0);
    *(undefined1 *)(param_1 + 0x2169d0) = uVar2;
  }
  if (param_2 == '\0') {
    FUN_141791370();
  }
  return;
}

