
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b42700(ulonglong param_1)

{
  longlong *plVar1;
  uint *puVar2;
  char cVar3;
  byte bVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  undefined8 uVar11;
  byte bVar12;
  undefined8 unaff_RBX;
  longlong *plVar13;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  undefined4 uStackX_10;
  short asStackX_18 [2];
  uint auStackX_1c [3];
  undefined *apuStack_5508 [2607];
  undefined1 auStack_390 [144];
  undefined1 auStack_300 [144];
  undefined1 auStack_270 [556];
  undefined2 uStack_44;
  ulonglong uStack_28;
  undefined8 uStack_20;
  
  uStack_20 = 0x141b42718;
  lVar8 = FUN_141229490();
  lVar8 = -lVar8;
  *(undefined8 *)(&stack0x00000040 + lVar8) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x000055a0 + lVar8) = unaff_RBX;
  *(undefined8 *)(&stack0x000055a8 + lVar8) = unaff_RSI;
  *(undefined8 *)(&stack0x000055b0 + lVar8) = unaff_RDI;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffe8 + lVar8);
  puVar2 = *(uint **)(_DAT_142ea65b8 + 0x78);
  if (puVar2 == (uint *)0x0) {
    uVar6 = 0;
  }
  else if (*(int *)(_DAT_142ea65b8 + 0xa0) == 0) {
    uVar6 = *puVar2;
  }
  else {
    *(undefined1 *)((longlong)&uStackX_10 + lVar8) = *(undefined1 *)((longlong)puVar2 + 3);
    *(undefined1 *)((longlong)&uStackX_10 + lVar8 + 1) = *(undefined1 *)((longlong)puVar2 + 2);
    *(undefined1 *)((longlong)&uStackX_10 + lVar8 + 2) = *(undefined1 *)((longlong)puVar2 + 1);
    *(char *)((longlong)&uStackX_10 + lVar8 + 3) = (char)*puVar2;
    uVar6 = *(uint *)((longlong)&uStackX_10 + lVar8);
  }
  if ((puVar2 == (uint *)0x0) || (uVar6 < (uint)param_1)) goto LAB_141b42975;
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b427b3;
  lVar9 = func_0x0001417dad60(_DAT_142ea65b8 + 0x70,param_1 & 0xffffffff);
  if (lVar9 == 0) goto LAB_141b42975;
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b427c4;
  lVar10 = FUN_14000f0b0();
  plVar13 = *(longlong **)(lVar10 + 0x20);
  plVar1 = plVar13 + *(longlong *)(lVar10 + 0x10);
  for (; plVar13 != plVar1; plVar13 = plVar13 + 1) {
    lVar10 = *plVar13;
    *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b427f3;
    iVar7 = FUN_141f3ae00(lVar10 + 0x71,&UNK_14209e280);
    if (iVar7 == 0) {
      if ((lVar10 != 0) && (lVar10 != -0x9a0)) {
        *(undefined1 **)((longlong)&uStack_20 + lVar8) = &LAB_141b42818;
        FUN_1416af280();
      }
      break;
    }
  }
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b42821;
  FUN_141b89470(apuStack_5508);
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b4282e;
  FUN_141b89690(apuStack_5508,lVar9);
  if ((_DAT_142e9c960 == 0) || (sVar5 = *(short *)(_DAT_142e9c960 + 0x2c), sVar5 == 0)) {
    sVar5 = *(short *)(_DAT_142ea65b8 + 0x1620);
  }
  *(short *)((longlong)asStackX_18 + lVar8) = sVar5;
  *(uint *)((longlong)auStackX_1c + lVar8) = (uint)param_1;
  *(undefined4 *)((longlong)auStackX_1c + lVar8 + 4) = 3;
  *(undefined8 *)(&stack0x00000028 + lVar8) = 0;
  *(undefined8 *)(&stack0x00000030 + lVar8) = _DAT_1427b1920;
  *(undefined8 *)(&stack0x00000038 + lVar8) = _UNK_1427b1928;
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b4287f;
  lVar9 = FUN_14000f0b0();
  lVar9 = *(longlong *)(lVar9 + 0x48);
  if (lVar9 != 0) {
    *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b4288d;
    cVar3 = FUN_141c67f90();
    if (cVar3 == '\0') {
      *(undefined **)(&stack0x00000048 + lVar8) = &UNK_1426ce358;
      *(longlong *)(&stack0x00000050 + lVar8) = lVar9;
      *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b428b0;
      uVar11 = FUN_14000f0b0();
      *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b428c2;
      FUN_140669200(uVar11);
      *(undefined1 **)((longlong)&uStack_20 + lVar8) = &LAB_141b428ca;
      FUN_141be4fd0(lVar9);
    }
  }
  bVar12 = (byte)uStack_44;
  if (_DAT_142ea65b8 == 0) {
LAB_141b42918:
    bVar4 = 0;
  }
  else {
    if ((_DAT_142ea65b8 != -0x110) && ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) {
      uStack_44._0_1_ = 1;
      uStack_44 = 1;
    }
    bVar12 = (byte)uStack_44;
    if (_DAT_142ea65b8 == -0x110) goto LAB_141b42918;
    bVar4 = (byte)(*(uint *)(_DAT_142ea65b8 + 300) >> 2) & 1;
  }
  if (((bVar4 != bVar12) && (_DAT_142ea65b8 != 0)) && (_DAT_142ea65b8 != -0x110)) {
    if (bVar12 == 0) {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffb;
    }
    else {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) | 4;
    }
  }
  apuStack_5508[0] = &UNK_1426ce430;
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b42954;
  FUN_141ed6d70(auStack_270);
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b42960;
  FUN_141ed6d70(auStack_300);
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b4296c;
  FUN_141ed6d70(auStack_390);
  *(undefined1 **)((longlong)&uStack_20 + lVar8) = &LAB_141b42975;
  FUN_141eddf50(apuStack_5508);
LAB_141b42975:
  *(undefined8 *)((longlong)&uStack_20 + lVar8) = 0x141b42984;
  FUN_1412286e0(uStack_28 ^ (ulonglong)(&stack0xffffffffffffffe8 + lVar8));
  return;
}

