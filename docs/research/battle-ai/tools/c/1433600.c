
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141433600(longlong param_1)

{
  int *piVar1;
  code *pcVar2;
  longlong *plVar3;
  char cVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  undefined4 uVar12;
  longlong lVar13;
  uint *puVar14;
  undefined8 unaff_RBX;
  undefined8 unaff_RSI;
  uint uVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  uint uVar18;
  undefined8 uStackX_8;
  int aiStackX_10 [2];
  undefined8 auStackX_18 [2];
  undefined1 auStack_2478 [9280];
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0x14143361b;
  lVar5 = FUN_141229490();
  lVar5 = -lVar5;
  *(undefined8 *)(&stack0x00000040 + lVar5) = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00002610 + lVar5) = unaff_RBX;
  *(undefined8 *)(&stack0x00002618 + lVar5) = unaff_RSI;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar5);
  if (*(longlong *)(param_1 + 0x42f8) != 0) {
    uVar6 = *(undefined8 *)(param_1 + 0x478);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433665;
    uVar6 = FUN_14189de40(uVar6);
    *(undefined **)((longlong)auStackX_18 + lVar5 + -0x18) = &UNK_1425bfcb8;
    puVar17 = (undefined8 *)0x0;
    *(undefined8 *)((longlong)&uStackX_8 + lVar5) = 0;
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_30 + lVar5) = &LAB_141433692;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      *(undefined8 *)((longlong)&uStackX_8 + lVar5) = 0;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414336b5;
      uVar7 = FUN_140011170(0x1434c8668);
      *(undefined8 *)((longlong)&uStackX_8 + lVar5) = uVar7;
    }
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414336d0;
      LeaveCriticalSection(0x142e9a720);
    }
    *(undefined8 *)(&stack0x00000028 + lVar5) = 0;
    *(undefined8 *)(&stack0x00000030 + lVar5) = 0;
    *(undefined8 *)(&stack0x00000038 + lVar5) = 0;
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414336ec;
    FUN_141465870(&stack0x00000028 + lVar5,uVar6);
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433700;
    FUN_1400f3450((longlong)auStackX_18 + lVar5 + -0x18,*(undefined8 *)(&stack0x00000028 + lVar5),
                  *(undefined8 *)(&stack0x00000030 + lVar5));
    *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14143370f;
    FUN_1400f3520((longlong)auStackX_18 + lVar5 + -0x18,(&stack0xfffffffffffffff8)[lVar5]);
    uVar18 = 0x14000;
    puVar14 = *(uint **)((longlong)&uStackX_8 + lVar5);
    if (puVar14 == (uint *)0x0) {
      uVar15 = 0x14000;
    }
    else {
      uVar15 = *puVar14;
    }
    if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar15 * 8) != 0) {
      if (((*(longlong *)(param_1 + 0x42f8) != 0) &&
          (lVar13 = *(longlong *)(*(longlong *)(param_1 + 0x42f8) + 0x230), lVar13 != 0)) &&
         (*(int *)(lVar13 + 0x1c8) != 0)) {
        *(undefined1 **)((longlong)&uStack_30 + lVar5) = &LAB_141433762;
        FUN_141697d10(lVar13,0);
      }
      *(undefined **)((longlong)auStackX_18 + lVar5) = &UNK_1425bfcb8;
      *(undefined8 *)((longlong)auStackX_18 + lVar5 + 8) = 0;
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_30 + lVar5) = &LAB_141433782;
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        *(undefined8 *)((longlong)auStackX_18 + lVar5 + 8) = 0;
      }
      else {
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414337a5;
        uVar6 = FUN_140011170(0x1434c8668);
        *(undefined8 *)((longlong)auStackX_18 + lVar5 + 8) = uVar6;
      }
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414337c0;
        LeaveCriticalSection(0x142e9a720);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414337cb;
      FUN_1400ebf00(&stack0x00000048 + lVar5);
      lVar13 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar13 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar13 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xba3 + lVar13)
                 + lVar13;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433809;
      lVar8 = FUN_140186360();
      *(longlong *)(&stack0x00000048 + lVar5) = (longlong)auStackX_18 + lVar5 + -0x18;
      *(longlong *)(&stack0x00000050 + lVar5) = lVar8 + 0x10d9f8;
      if (lVar13 != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433878;
        FUN_141720190(auStack_2478,lVar13);
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433899;
      FUN_1400f3670(&stack0x00000048 + lVar5);
      puVar14 = *(uint **)((longlong)auStackX_18 + lVar5 + 8);
      if (puVar14 == (uint *)0x0) {
        uVar11 = 0x14000;
      }
      else {
        uVar11 = (ulonglong)*puVar14;
      }
      puVar16 = puVar17;
      if (*(longlong *)(_DAT_1434c8630 + uVar11 * 8) != 0) {
        do {
          lVar13 = *(longlong *)(param_1 + 0x478);
          if ((uint)puVar16 < 10) {
            lVar13 = lVar13 + (longlong)puVar16 * 0x48;
          }
          if (*(longlong **)(lVar13 + 0x30) == (longlong *)0x0) {
LAB_1414338e9:
            if (*(longlong **)(lVar13 + 0x38) != (longlong *)0x0) {
              pcVar2 = *(code **)(**(longlong **)(lVar13 + 0x38) + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414338f8;
              cVar4 = (*pcVar2)();
              if (cVar4 != '\0') goto LAB_14143390f;
            }
            if (*(longlong **)(lVar13 + 0x40) != (longlong *)0x0) {
              pcVar2 = *(code **)(**(longlong **)(lVar13 + 0x40) + 0x48);
              *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x14143390b;
              cVar4 = (*pcVar2)();
              if (cVar4 != '\0') goto LAB_14143390f;
            }
          }
          else {
            pcVar2 = *(code **)(**(longlong **)(lVar13 + 0x30) + 0x48);
            *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414338e5;
            cVar4 = (*pcVar2)();
            if (cVar4 == '\0') goto LAB_1414338e9;
LAB_14143390f:
            puVar14 = *(uint **)((longlong)auStackX_18 + lVar5 + 8);
            puVar9 = puVar17;
            if ((puVar14 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              uVar15 = *puVar14;
              if ((_DAT_1434c8630 != 0) && (uVar15 < _DAT_1434c8660)) {
                puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar15 * 8);
              }
            }
            *(undefined8 *)(lVar13 + 0x48) = *puVar9;
          }
          uVar15 = (uint)puVar16 + 1;
          puVar16 = (undefined8 *)(ulonglong)uVar15;
        } while (uVar15 < 10);
        uVar6 = *(undefined8 *)(param_1 + 0x42f8);
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433960;
        FUN_141a09190(uVar6);
        plVar3 = *(longlong **)(*(longlong *)(param_1 + 0x42f8) + 0x268);
        if (plVar3[0xb9] != 0) {
          pcVar2 = *(code **)(*plVar3 + 0x238);
          *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433986;
          (*pcVar2)(plVar3,1);
          lVar13 = plVar3[0xb9];
          *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433992;
          lVar8 = FUN_14000f410();
          if (lVar13 != 0) {
            *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414339a7;
            func_0x000141edeca0(lVar13,(longlong)aiStackX_10 + lVar5);
            uVar6 = *(undefined8 *)(lVar13 + 0x28);
            *(int *)((longlong)aiStackX_10 + lVar5) =
                 *(int *)((longlong)aiStackX_10 + lVar5) + (int)uVar6 / 2;
            piVar1 = (int *)((longlong)aiStackX_10 + lVar5 + 4);
            *piVar1 = *piVar1 + (int)((ulonglong)uVar6 >> 0x20) / 2;
            *(undefined8 *)(lVar8 + 0x588) = *(undefined8 *)((longlong)aiStackX_10 + lVar5);
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x1414339dd;
      FUN_1400179f0(&stack0x00000048 + lVar5);
      *(undefined **)((longlong)auStackX_18 + lVar5) = &UNK_1425bfcb8;
      puVar10 = *(undefined4 **)((longlong)auStackX_18 + lVar5 + 8);
      if ((puVar10 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433a0d;
          EnterCriticalSection(0x142e9a720);
          puVar10 = *(undefined4 **)((longlong)auStackX_18 + lVar5 + 8);
        }
        if (puVar10 == (undefined4 *)0x0) {
          uVar12 = 0x14000;
        }
        else {
          uVar12 = *puVar10;
        }
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433a2a;
        FUN_140015010(0x1434c8620,uVar12);
        uVar6 = *(undefined8 *)((longlong)auStackX_18 + lVar5 + 8);
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433a3b;
        FUN_140015180(0x1434c8668,uVar6);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_30 + lVar5) = &LAB_141433a51;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *(undefined8 *)((longlong)auStackX_18 + lVar5 + 8) = 0;
      puVar14 = *(uint **)((longlong)&uStackX_8 + lVar5);
    }
    if (*(longlong *)(&stack0x00000028 + lVar5) != 0) {
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433a68;
      lVar13 = FUN_140014ed0();
      plVar3 = *(longlong **)(lVar13 + 0x28);
      pcVar2 = *(code **)(*plVar3 + 0x58);
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433a77;
      (*pcVar2)(plVar3,*(undefined8 *)(&stack0x00000028 + lVar5));
      puVar14 = *(uint **)((longlong)&uStackX_8 + lVar5);
    }
    *(undefined **)((longlong)auStackX_18 + lVar5 + -0x18) = &UNK_1425bfcb8;
    if ((puVar14 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433aa7;
        EnterCriticalSection(0x142e9a720);
        puVar14 = *(uint **)((longlong)&uStackX_8 + lVar5);
      }
      if (puVar14 != (uint *)0x0) {
        uVar18 = *puVar14;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433ac3;
      FUN_140015010(0x1434c8620,uVar18);
      *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433ad4;
      FUN_140015180(0x1434c8668,*(undefined8 *)((longlong)&uStackX_8 + lVar5));
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433aea;
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  *(undefined8 *)((longlong)&uStack_30 + lVar5) = 0x141433afa;
  FUN_1412286e0(uStack_38 ^ (ulonglong)(&stack0xffffffffffffffd8 + lVar5));
  return;
}

