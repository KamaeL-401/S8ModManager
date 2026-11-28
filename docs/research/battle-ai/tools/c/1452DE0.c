
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141452de0(longlong param_1,uint param_2,uint param_3)

{
  int *piVar1;
  byte bVar2;
  char cVar3;
  uint *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  code *pcVar8;
  undefined4 *puVar9;
  float fVar10;
  float fVar11;
  byte bVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  longlong lVar17;
  longlong lVar18;
  longlong lVar19;
  longlong *plVar20;
  byte bVar21;
  undefined1 uVar22;
  undefined4 uVar23;
  undefined8 unaff_RBX;
  longlong *plVar24;
  ulonglong uVar25;
  char cVar26;
  int iVar27;
  uint uVar28;
  longlong *plVar29;
  undefined8 extraout_XMM0_Qa;
  undefined8 uVar30;
  undefined4 unaff_XMM6_Da;
  undefined4 unaff_XMM6_Db;
  undefined4 unaff_XMM6_Dc;
  undefined4 unaff_XMM6_Dd;
  undefined4 unaff_XMM7_Da;
  undefined4 unaff_XMM7_Db;
  undefined4 unaff_XMM7_Dc;
  undefined4 unaff_XMM7_Dd;
  longlong lStackX_8;
  longlong alStackX_10 [2];
  undefined8 uStackX_20;
  undefined8 uStack_40;
  
  uStack_40 = 0x141452df6;
  lVar17 = FUN_141229490();
  lVar17 = -lVar17;
  *(undefined8 *)(&stack0x00000048 + lVar17) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00005218 + lVar17) = unaff_RBX;
  *(undefined4 *)(&stack0x000051b8 + lVar17) = unaff_XMM6_Da;
  *(undefined4 *)(&stack0x000051bc + lVar17) = unaff_XMM6_Db;
  *(undefined4 *)(&stack0x000051c0 + lVar17) = unaff_XMM6_Dc;
  *(undefined4 *)(&stack0x000051c4 + lVar17) = unaff_XMM6_Dd;
  *(undefined4 *)(&stack0x000051a8 + lVar17) = unaff_XMM7_Da;
  *(undefined4 *)(&stack0x000051ac + lVar17) = unaff_XMM7_Db;
  *(undefined4 *)(&stack0x000051b0 + lVar17) = unaff_XMM7_Dc;
  *(undefined4 *)(&stack0x000051b4 + lVar17) = unaff_XMM7_Dd;
  *(ulonglong *)(&stack0x00005198 + lVar17) =
       _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar17);
  *(longlong *)(&stack0x00000030 + lVar17) = param_1;
  param_2 = param_2 & 0xff;
  uVar25 = (ulonglong)(param_2 - 1);
  *(ulonglong *)(&stack0x00000038 + lVar17) = uVar25;
  if (param_3 <= *(uint *)(param_1 + (ulonglong)(param_2 - 1) * 4)) goto LAB_1414533f1;
  cVar26 = '\0';
  (&stack0xfffffffffffffff8)[lVar17] = 0;
  if (param_2 == 1) {
    cVar26 = '\x01';
LAB_141452e8d:
    (&stack0xfffffffffffffff8)[lVar17] = cVar26;
  }
  else {
    if (param_2 == 2) {
      cVar26 = '\x02';
      goto LAB_141452e8d;
    }
    if (param_2 == 3) {
      cVar26 = '\x05';
      goto LAB_141452e8d;
    }
    if (param_2 == 4) {
      cVar26 = '\x04';
      goto LAB_141452e8d;
    }
    if (param_2 == 5) {
      cVar26 = '\x03';
      goto LAB_141452e8d;
    }
  }
  plVar29 = (longlong *)0x0;
  if (cVar26 == '\x01') {
    bVar21 = 1;
LAB_141452f10:
    plVar20 = plVar29;
    if (bVar21 != 0) {
      plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x5469e0 + (ulonglong)bVar21 * 8);
    }
  }
  else if (cVar26 == '\x02') {
    bVar21 = 0xb;
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x546a38);
  }
  else if (cVar26 == '\x03') {
    bVar21 = 0x29;
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x546b28);
  }
  else if (cVar26 == '\x04') {
    bVar21 = 0x15;
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x546a88);
  }
  else {
    if (cVar26 != '\x05') {
      bVar21 = 0;
      goto LAB_141452f10;
    }
    bVar21 = 0x1f;
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x546ad8);
  }
  *(longlong **)((longlong)alStackX_10 + lVar17 + 8) = plVar20;
  if (bVar21 == 0x1f) {
    if (*(char *)(*(longlong *)(param_1 + 0x90) + 0x105) == '\x03') goto LAB_1414533f1;
  }
  else if ((bVar21 == 0x15) && ((*(ushort *)(*(longlong *)(param_1 + 0x90) + 0x120) & 0x4000) != 0))
  goto LAB_1414533f1;
  *(undefined2 *)(&stack0xfffffffffffffffc + lVar17) = 0;
  if (bVar21 == 1) {
    *(undefined2 *)(&stack0xfffffffffffffffc + lVar17) = 1;
  }
  else if (bVar21 == 0xb) {
    *(undefined2 *)(&stack0xfffffffffffffffc + lVar17) = 2;
  }
  else if (bVar21 == 0x15) {
    *(undefined2 *)(&stack0xfffffffffffffffc + lVar17) = 3;
  }
  else if (bVar21 == 0x1f) {
    *(undefined2 *)(&stack0xfffffffffffffffc + lVar17) = 4;
  }
  else if (bVar21 == 0x29) {
    *(undefined4 *)(&stack0xfffffffffffffffc + lVar17) = 5;
  }
  uVar28 = 0;
  if (*(int *)(param_1 + 0x68 + uVar25 * 4) == 0) {
    *(undefined4 *)(param_1 + 0x68 + uVar25 * 4) = 1;
    fVar11 = _DAT_1427aace8;
    fVar10 = _DAT_1427aa48c;
    lVar18 = uVar25 * 0x10 + 0x18 + param_1;
    *(longlong *)(&stack0x00000040 + lVar17) = lVar18;
    puVar4 = *(uint **)(lVar18 + 8);
    plVar24 = plVar29;
    if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar16 = *puVar4;
      if ((_DAT_1434c8630 != 0) && (uVar16 < _DAT_1434c8660)) {
        plVar24 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar16 * 8);
      }
    }
    if (plVar24 != (longlong *)0x0) {
      do {
        lVar18 = *plVar24;
        bVar21 = *(byte *)((longlong)plVar20 + 0x16);
        bVar2 = *(byte *)(lVar18 + 0x119);
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453054;
        lVar19 = FUN_140685840();
        iVar27 = *(int *)(lVar19 + 0x2d90);
        if ((byte)(bVar21 - 1) < 5) {
          bVar12 = *(byte *)((ulonglong)bVar21 + 0xa9 + lVar18);
        }
        else {
          bVar12 = 0;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414530b3;
        iVar13 = FUN_141795f20(lVar18,bVar21,0,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414530c4;
        iVar14 = FUN_14175c360(lVar18,bVar21,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414530d3;
        iVar15 = FUN_14175c6a0(lVar18,bVar21);
        uVar16 = uVar28;
        if (bVar21 == 1) {
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414530e4;
          uVar16 = FUN_14175c1b0(lVar18);
        }
        iVar27 = iVar15 + uVar16 + iVar14 + iVar13 +
                 (int)((float)bVar12 * (fVar11 - (float)iVar27 * (float)bVar2) * fVar10);
        if (iVar27 < 2) {
          iVar27 = 1;
        }
        *(undefined **)((longlong)&uStackX_20 + lVar17) = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar17) = &LAB_141453127;
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          *(undefined8 *)(&stack0x00000028 + lVar17) = 0;
          plVar20 = plVar29;
        }
        else {
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x14145314d;
          plVar20 = (longlong *)FUN_140011170(0x1434c8668);
          *(longlong **)(&stack0x00000028 + lVar17) = plVar20;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x14145316a;
          LeaveCriticalSection(0x142e9a720);
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar17) = &LAB_141453181;
          EnterCriticalSection(0x142e9a720);
        }
        if (plVar20 == (longlong *)0x0) {
          uVar23 = 0x14000;
        }
        else {
          uVar23 = (undefined4)*plVar20;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x14145319e;
        plVar20 = (longlong *)FUN_140011050(0x1434c8620,uVar23,1);
        if (plVar20 != (longlong *)0x0) {
          *plVar20 = lVar18;
        }
        uVar30 = extraout_XMM0_Qa;
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar17) = &LAB_1414531bc;
          uVar30 = LeaveCriticalSection(0x142e9a720);
        }
        *(undefined8 *)((longlong)&lStackX_8 + lVar17) = 0;
        *(undefined8 *)((longlong)alStackX_10 + lVar17) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414531d0;
        uVar30 = FUN_140123cc0(uVar30,0,0);
        *(undefined8 *)((longlong)&lStackX_8 + lVar17) = uVar30;
        (&stack0xffffffffffffffe8)[lVar17] = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414531ee;
        FUN_1417a78a0(*(undefined2 *)(&stack0xfffffffffffffffc + lVar17),
                      (longlong)&uStackX_20 + lVar17,(longlong)&lStackX_8 + lVar17);
        puVar5 = *(undefined8 **)((longlong)&lStackX_8 + lVar17);
        puVar6 = (undefined8 *)*puVar5;
        uVar16 = uVar28;
        plVar20 = plVar29;
        for (puVar7 = puVar6; puVar7 != puVar5; puVar7 = (undefined8 *)*puVar7) {
          uVar16 = (int)plVar20 + (int)((ulonglong)puVar7[2] >> 0x20);
          plVar20 = (longlong *)(ulonglong)uVar16;
        }
        *puVar5 = puVar5;
        puVar5[1] = puVar5;
        *(undefined8 *)((longlong)alStackX_10 + lVar17) = 0;
        while (puVar6 != puVar5) {
          puVar7 = (undefined8 *)*puVar6;
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x14145322b;
          lVar19 = FUN_140014ed0();
          plVar20 = *(longlong **)(lVar19 + 0x28);
          pcVar8 = *(code **)(*plVar20 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453238;
          (*pcVar8)(plVar20,puVar6);
          puVar6 = puVar7;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453246;
        lVar19 = FUN_140014ed0();
        plVar20 = *(longlong **)(lVar19 + 0x28);
        pcVar8 = *(code **)(*plVar20 + 0x58);
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453253;
        (*pcVar8)(plVar20,puVar5);
        *(undefined **)((longlong)&uStackX_20 + lVar17) = &UNK_142578a30;
        puVar9 = *(undefined4 **)(&stack0x00000028 + lVar17);
        if ((puVar9 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar17) = &LAB_14145328a;
            EnterCriticalSection(0x142e9a720);
          }
          uVar23 = *puVar9;
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453298;
          FUN_140015010(0x1434c8620,uVar23);
          *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414532a7;
          FUN_140015180(0x1434c8668,puVar9);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar17) = &LAB_1414532bd;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        *(undefined8 *)(&stack0x00000028 + lVar17) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414532c7;
        lVar19 = FUN_140685840();
        uVar16 = *(int *)(lVar19 + 0x3b60) - (int)((uVar16 + 100) * iVar27) / 100;
        *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414532f8;
        iVar13 = FUN_141453430(lVar18,(&stack0xfffffffffffffff8)[lVar17]);
        if ((int)uVar16 < 1) {
          uVar16 = uVar28;
        }
        iVar13 = iVar13 - uVar16;
        if (iVar13 < 1) {
          iVar13 = 0;
        }
        *(int *)(&stack0x00000054 + (ulonglong)*(ushort *)(lVar18 + 8) * 4 + lVar17) =
             iVar13 * 1000 + iVar27;
        plVar24 = (longlong *)plVar24[1];
        plVar20 = *(longlong **)((longlong)alStackX_10 + lVar17 + 8);
      } while (plVar24 != (longlong *)0x0);
      param_1 = *(longlong *)(&stack0x00000030 + lVar17);
      uVar25 = *(ulonglong *)(&stack0x00000038 + lVar17);
    }
    *(undefined1 **)((longlong)&lStackX_8 + lVar17) = &stack0x00000058 + lVar17;
    *(undefined4 *)((longlong)alStackX_10 + lVar17) = 0;
    *(undefined8 *)((longlong)&lStackX_8 + lVar17) = *(undefined8 *)((longlong)&lStackX_8 + lVar17);
    *(undefined8 *)((longlong)alStackX_10 + lVar17) =
         *(undefined8 *)((longlong)alStackX_10 + lVar17);
    *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453363;
    FUN_1400b4c50(*(undefined8 *)(&stack0x00000040 + lVar17));
    cVar26 = (&stack0xfffffffffffffff8)[lVar17];
  }
  puVar4 = *(uint **)(param_1 + (uVar25 + 2) * 0x10);
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar28 = *puVar4;
    if ((_DAT_1434c8630 != 0) && (plVar29 = (longlong *)0x0, uVar28 < _DAT_1434c8660)) {
      plVar29 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar28 * 8);
    }
  }
  lVar18 = *plVar29;
  uVar22 = 0;
  cVar3 = *(char *)(*(longlong *)((longlong)alStackX_10 + lVar17 + 8) + 8);
  if (cVar3 == '\x01') {
    uVar22 = 1;
  }
  else if (cVar3 == '\v') {
    uVar22 = 2;
  }
  else if (cVar3 == '\x15') {
    uVar22 = 4;
  }
  else if (cVar3 == '\x1f') {
    uVar22 = 5;
  }
  else if (cVar3 == ')') {
    uVar22 = 3;
  }
  *(undefined1 *)(lVar18 + 0x351) = uVar22;
  *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x1414533e8;
  iVar27 = FUN_1417a7d30(lVar18,cVar26);
  piVar1 = (int *)(param_1 + uVar25 * 4);
  *piVar1 = *piVar1 + iVar27 * 3;
LAB_1414533f1:
  *(undefined8 *)((longlong)&uStack_40 + lVar17) = 0x141453401;
  FUN_1412286e0(*(ulonglong *)(&stack0x00005198 + lVar17) ^
                (ulonglong)(&stack0xffffffffffffffc8 + lVar17));
  return;
}

