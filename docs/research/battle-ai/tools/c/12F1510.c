
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412f1510(longlong param_1)

{
  undefined2 uVar1;
  code *pcVar2;
  char cVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  longlong *plVar9;
  undefined4 *puVar10;
  uint *puVar11;
  undefined4 uVar12;
  longlong lVar13;
  uint uVar14;
  undefined8 unaff_RBX;
  uint uVar15;
  undefined8 unaff_RSI;
  undefined8 unaff_RDI;
  longlong *plVar16;
  undefined4 uVar17;
  undefined8 auStackX_8 [2];
  undefined8 auStackX_18 [2];
  longlong lStack_25b8;
  longlong lStack_25b0;
  undefined8 uStack_25a0;
  undefined4 uStack_2598;
  undefined4 uStack_2594;
  undefined4 uStack_2590;
  undefined1 *puStack_2588;
  longlong lStack_2578;
  undefined1 *puStack_2528;
  undefined4 uStack_2520;
  undefined4 uStack_24d0;
  undefined4 uStack_24c8;
  undefined4 uStack_24a0;
  undefined4 uStack_2498;
  undefined4 uStack_2494;
  undefined4 uStack_2490;
  undefined1 *puStack_2488;
  undefined1 auStack_2478 [9280];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x1412f152c;
  lVar4 = FUN_141229490();
  lVar4 = -lVar4;
  *(undefined8 *)(&stack0x00002630 + lVar4) = unaff_RBX;
  *(undefined8 *)(&stack0x00002638 + lVar4) = unaff_RSI;
  *(undefined8 *)(&stack0x00002640 + lVar4) = unaff_RDI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar4);
  *(undefined **)((longlong)auStackX_8 + lVar4) = &UNK_14258c038;
  plVar16 = (longlong *)0x0;
  *(undefined8 *)((longlong)auStackX_8 + lVar4 + 8) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f158d;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)auStackX_8 + lVar4 + 8) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f15b0;
    uVar6 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)auStackX_8 + lVar4 + 8) = uVar6;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f15cb;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined **)(&stack0xfffffffffffffff8 + lVar4) = &UNK_14258c038;
  *(undefined8 *)((longlong)auStackX_18 + lVar4 + -0x18) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f15ec;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)((longlong)auStackX_18 + lVar4 + -0x18) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f160f;
    uVar6 = FUN_140011170(0x1434c8668);
    *(undefined8 *)((longlong)auStackX_18 + lVar4 + -0x18) = uVar6;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f162a;
    LeaveCriticalSection(0x142e9a720);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1630;
  FUN_1412f25a0();
  uVar14 = 0x12d;
  *(undefined4 *)(&stack0x00000050 + lVar4) = 0x12d;
  *(undefined4 *)(&stack0x00000054 + lVar4) = 0x191;
  uVar17 = 0x14000;
  uVar15 = (uint)((ulonglong)*(undefined8 *)(&stack0x00000050 + lVar4) >> 0x20);
  if (uVar15 != 0x12d) {
    uVar8 = 0x12d;
    do {
      if ((ushort)((short)uVar8 - 1U) < 400) {
        if (400 < (uVar8 & 0xffff)) {
          *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1b30;
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          (*pcVar2)();
          return;
        }
        plVar9 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (uVar8 & 0xffff) * 8);
        if (plVar9 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar9 + 0x48);
          *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f16a6;
          cVar3 = (*pcVar2)(plVar9);
          if (cVar3 != '\0') {
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f16c0;
              EnterCriticalSection(0x142e9a720);
            }
            puVar10 = *(undefined4 **)((longlong)auStackX_8 + lVar4 + 8);
            if (puVar10 == (undefined4 *)0x0) {
              uVar12 = 0x14000;
            }
            else {
              uVar12 = *puVar10;
            }
            *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f16e0;
            plVar5 = (longlong *)FUN_140011050(0x1434c8620,uVar12,1);
            if (plVar5 != (longlong *)0x0) {
              *plVar5 = (longlong)plVar9;
            }
            if (_DAT_142e9a6ec != 0) {
              *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f16fe;
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
      }
      uVar14 = uVar14 + 1;
      uVar8 = (ulonglong)uVar14;
    } while (uVar14 != uVar15);
  }
  *(undefined **)((longlong)auStackX_18 + lVar4) = &UNK_14258c038;
  *(undefined8 *)((longlong)auStackX_18 + lVar4 + 8) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1725;
  FUN_140010d10((longlong)auStackX_18 + lVar4);
  *(undefined **)(&stack0x00000028 + lVar4) = &UNK_14258c038;
  *(undefined8 *)(&stack0x00000030 + lVar4) = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f173a;
  FUN_140010d10(&stack0x00000028 + lVar4);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1745;
  FUN_140010a20((longlong)auStackX_18 + lVar4);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f174f;
  FUN_140010a20(&stack0x00000028 + lVar4);
  *(undefined4 *)(&stack0x00000038 + lVar4) = 0;
  *(undefined8 *)(&stack0x0000003c + lVar4) = 0;
  *(undefined4 *)(&stack0x00000044 + lVar4) = 0xffffffff;
  (&stack0x00000048)[lVar4] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1771;
  uVar6 = func_0x0001400163c0(0);
  while( true ) {
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f177d;
    FUN_14001a2a0(&lStack_25b8);
    lVar13 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar13 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xc40 + lVar13) +
               lVar13;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f17bb;
    lVar7 = FUN_140186360();
    lStack_25b8 = (longlong)auStackX_8 + lVar4;
    lStack_25b0 = lVar7 + 0x1190c8;
    uStack_25a0 = uVar6;
    uStack_2598 = 1;
    uStack_2594 = 1;
    uStack_2590 = 1;
    puStack_2528 = &stack0xfffffffffffffff8 + lVar4;
    uStack_2520 = 1;
    puStack_2588 = &stack0x00000028 + lVar4;
    uStack_2498 = *(undefined4 *)(&stack0x00000040 + lVar4);
    uStack_24d0 = *(undefined4 *)(&stack0x0000003c + lVar4);
    uStack_2494 = *(undefined4 *)(&stack0x00000044 + lVar4);
    uStack_2490 = *(undefined4 *)(&stack0x00000038 + lVar4);
    lStack_2578 = (longlong)auStackX_18 + lVar4;
    uStack_24c8 = 0;
    if (lVar13 == 0) {
      puStack_2488 = (undefined1 *)0x0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f184d;
      FUN_141720190(auStack_2478,lVar13);
      puStack_2488 = auStack_2478;
    }
    uStack_24a0 = 0x5a3;
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f187c;
    FUN_140031e60(&lStack_25b8,1);
    puVar11 = *(uint **)((longlong)auStackX_18 + lVar4 + -0x18);
    if (puVar11 == (uint *)0x0) {
      uVar8 = 0x14000;
    }
    else {
      uVar8 = (ulonglong)*puVar11;
    }
    if (*(longlong *)(_DAT_1434c8648 + uVar8 * 8) == 0) break;
    if (puVar11 == (uint *)0x0) {
      uVar8 = 0x14000;
    }
    else {
      uVar8 = (ulonglong)*puVar11;
    }
    if (*(longlong *)(_DAT_1434c8648 + uVar8 * 8) != 0) {
      puVar10 = *(undefined4 **)(&stack0x00000030 + lVar4);
      if ((puVar10 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f18e0;
          EnterCriticalSection(0x142e9a720);
          puVar11 = *(uint **)((longlong)auStackX_18 + lVar4 + -0x18);
          puVar10 = *(undefined4 **)(&stack0x00000030 + lVar4);
        }
        if ((puVar10 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar12 = *puVar10;
          *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1907;
          FUN_140015010(0x1434c8620,uVar12);
          puVar11 = *(uint **)((longlong)auStackX_18 + lVar4 + -0x18);
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1922;
          LeaveCriticalSection(0x142e9a720);
          puVar11 = *(uint **)((longlong)auStackX_18 + lVar4 + -0x18);
        }
      }
      plVar9 = plVar16;
      if ((puVar11 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar11 < _DAT_1434c8660)) {
          plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar11 * 8);
        }
      }
      uVar1 = *(undefined2 *)(*plVar9 + 8);
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1967;
      FUN_1412f1b40(param_1,uVar1,0);
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f196c;
      FUN_1412f25a0();
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1976;
    FUN_1400179f0(&lStack_25b8);
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1980;
  FUN_1412f25a0();
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f198a;
  FUN_1400179f0(&lStack_25b8);
  uVar6 = *(undefined8 *)
           (*(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x10) + 0x1d0);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f19a5;
  FUN_1412ecc30(uVar6);
  plVar16 = *(longlong **)
             (*(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x10) + 0x1d0);
  pcVar2 = *(code **)(*plVar16 + 0x238);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f19c6;
  (*pcVar2)(plVar16,0);
  lVar13 = *(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x10);
  if (lVar13 != 0) {
    plVar16 = *(longlong **)(lVar13 + 0x1b8);
    pcVar2 = *(code **)(*plVar16 + 0x108);
    *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f19ef;
    (*pcVar2)(plVar16,1);
  }
  plVar16 = *(longlong **)(lVar13 + 0x1d0);
  pcVar2 = *(code **)(*plVar16 + 0x108);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1a04;
  (*pcVar2)(plVar16,1);
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1a0f;
  FUN_1400180b0((longlong)auStackX_18 + lVar4);
  *(undefined **)(&stack0xfffffffffffffff8 + lVar4) = &UNK_14258c038;
  puVar10 = *(undefined4 **)((longlong)auStackX_18 + lVar4 + -0x18);
  if ((puVar10 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1a3f;
      EnterCriticalSection(0x142e9a720);
      puVar10 = *(undefined4 **)((longlong)auStackX_18 + lVar4 + -0x18);
    }
    if (puVar10 == (undefined4 *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puVar10;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1a5c;
    FUN_140015010(0x1434c8620,uVar12);
    uVar6 = *(undefined8 *)((longlong)auStackX_18 + lVar4 + -0x18);
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1a6d;
    FUN_140015180(0x1434c8668,uVar6);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar4) = &LAB_1412f1a83;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  *(undefined8 *)((longlong)auStackX_18 + lVar4 + -0x18) = 0;
  *(undefined **)((longlong)auStackX_8 + lVar4) = &UNK_14258c038;
  puVar10 = *(undefined4 **)((longlong)auStackX_8 + lVar4 + 8);
  if ((puVar10 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1ab7;
      EnterCriticalSection(0x142e9a720);
      puVar10 = *(undefined4 **)((longlong)auStackX_8 + lVar4 + 8);
    }
    if (puVar10 != (undefined4 *)0x0) {
      uVar17 = *puVar10;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1ad3;
    FUN_140015010(0x1434c8620,uVar17);
    uVar6 = *(undefined8 *)((longlong)auStackX_8 + lVar4 + 8);
    *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1ae4;
    FUN_140015180(0x1434c8668,uVar6);
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1afa;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar4) = 0x1412f1b0a;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar4));
  return;
}

