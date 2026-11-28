
/* WARNING: Removing unreachable block (ram,0x0001419e30d6) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419e2e90(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  bool bVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 uVar10;
  uint uVar11;
  uint uVar13;
  ulonglong uVar14;
  undefined1 auStack_278 [32];
  uint uStack_258;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 *puStack_238;
  undefined8 uStack_230;
  undefined1 auStack_228 [512];
  ulonglong uStack_28;
  longlong *plVar12;
  longlong *plVar15;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_278;
  plVar12 = (longlong *)0x0;
  iVar7 = *(int *)(*(longlong *)(param_1 + 0x238) + 0x20);
  if (iVar7 == 3) {
    uVar5 = FUN_141e88c00(*(undefined8 *)(param_1 + 0x598),*(undefined8 *)(param_1 + 0x5a8));
    uVar8 = FUN_1417f4470();
    lVar9 = FUN_140014490(uVar8);
    uVar8 = FUN_140014c70();
    uStack_258 = uVar5;
    FUN_140014c50(uVar8,lVar9,0x2000,&UNK_1420a6e3c);
  }
  else {
    lVar9 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar9 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
  }
  uVar14 = (ulonglong)(1 < iVar7 - 1U);
  lVar1 = param_1 + 0x140;
  FUN_141d17190(lVar1,0x4a,lVar9);
  uVar5 = FUN_141e88dc0(*(undefined8 *)(param_1 + 0x590 + uVar14 * 8),
                        *(undefined8 *)(param_1 + 0x5a0 + uVar14 * 8));
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar10 = FUN_140014c70();
  uStack_258 = uVar5;
  FUN_140014c50(uVar10,uVar8,0x2000,&UNK_1420a6e3c);
  FUN_141d17190(lVar1,0x4b,uVar8);
  lVar9 = *(longlong *)(param_1 + 0x238);
  iVar7 = *(int *)(lVar9 + 0x20);
  if ((iVar7 - 1U & 0xfffffffd) == 0) {
    bVar3 = true;
LAB_1419e3016:
    if (bVar3) goto LAB_1419e30ca;
  }
  else if ((iVar7 - 2U & 0xfffffffd) != 0) {
    bVar3 = false;
    goto LAB_1419e3016;
  }
  if (iVar7 == 2) {
    plVar15 = plVar12;
    if ((*(uint **)(param_1 + 0x560) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar11 = **(uint **)(param_1 + 0x560);
      if ((_DAT_1434c8630 != 0) && (uVar11 < _DAT_1434c8660)) {
        plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar11 * 8);
      }
    }
    for (; plVar15 != (longlong *)0x0; plVar15 = (longlong *)plVar15[1]) {
      lVar9 = *plVar15;
      if (*(int *)(lVar9 + 0x20) == 1) goto LAB_1419e30ca;
    }
  }
  else if (2 < iVar7 - 1U) {
    plVar15 = plVar12;
    if ((*(uint **)(param_1 + 0x560) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar11 = **(uint **)(param_1 + 0x560);
      if ((_DAT_1434c8630 != 0) && (uVar11 < _DAT_1434c8660)) {
        plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar11 * 8);
      }
    }
    for (; plVar15 != (longlong *)0x0; plVar15 = (longlong *)plVar15[1]) {
      lVar9 = *plVar15;
      if (*(int *)(lVar9 + 0x20) == 3) goto LAB_1419e30ca;
    }
  }
  lVar9 = 0;
LAB_1419e30ca:
  iVar7 = 0;
  plVar15 = plVar12;
  do {
    lVar2 = lVar9 + (longlong)plVar15 * 0x48;
    iVar6 = iVar7;
    if ((((*(longlong **)(lVar2 + 0x30) != (longlong *)0x0) &&
         (cVar4 = (**(code **)(**(longlong **)(lVar2 + 0x30) + 0x48))(), cVar4 != '\0')) &&
        (*(longlong **)(lVar2 + 0x48) != (longlong *)0x0)) &&
       ((cVar4 = (**(code **)(**(longlong **)(lVar2 + 0x48) + 0x48))(), cVar4 != '\0' &&
        (0 < *(int *)(lVar2 + 0x58))))) {
      uStack_248 = *(undefined8 *)(lVar2 + 0x38);
      uStack_240 = *(undefined8 *)(lVar2 + 0x40);
      puStack_238 = &uStack_248;
      uStack_230 = 2;
      iVar6 = FUN_141e2daf0(3,*(undefined8 *)(lVar2 + 0x30),&puStack_238);
    }
    uVar11 = (int)plVar12 + iVar6;
    plVar12 = (longlong *)(ulonglong)uVar11;
    uVar13 = (int)plVar15 + 1;
    plVar15 = (longlong *)(ulonglong)uVar13;
  } while (uVar13 < 10);
  uVar8 = FUN_1417f4470();
  uVar8 = FUN_140014490(uVar8);
  uVar10 = FUN_140014c70();
  uStack_258 = uVar11;
  FUN_140014c50(uVar10,uVar8,0x2000,&UNK_1420a6e3c);
  FUN_141d17190(lVar1,0x4c,uVar8);
  iVar7 = FUN_141d900b0(1);
  lVar9 = _DAT_142c0a268;
  if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
     (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
    lVar9 = (ulonglong)
            *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 899 +
                      (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
            (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
  }
  uVar8 = FUN_140014c70();
  uStack_258 = (uint)(((int)(iVar7 * uVar11) / 100) * 100) / 10000;
  FUN_140014c50(uVar8,auStack_228,0x2000,lVar9);
  FUN_141d17190(lVar1,0x4d,auStack_228);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_278);
  return;
}

