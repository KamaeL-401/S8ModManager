
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418f5570(longlong *param_1,longlong param_2,undefined8 param_3,undefined8 param_4,
                  longlong *param_5,longlong param_6,undefined8 param_7,undefined8 *param_8,
                  undefined1 *param_9)

{
  byte bVar1;
  code *pcVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  char cVar8;
  int iVar9;
  longlong lVar10;
  longlong *plVar11;
  longlong lVar12;
  longlong *plVar13;
  undefined4 *puVar14;
  longlong lVar15;
  ulonglong uVar16;
  undefined8 uVar17;
  undefined1 *puVar18;
  undefined8 *puVar19;
  undefined4 extraout_XMM0_Da;
  undefined4 extraout_XMM0_Da_00;
  undefined4 extraout_XMM0_Da_01;
  undefined4 uVar20;
  longlong lStackX_8;
  longlong alStackX_10 [3];
  longlong *plStack_22e0;
  longlong lStack_22d8;
  longlong *plStack_22d0;
  undefined1 *puStack_22c8;
  undefined2 uStack_22c0;
  undefined6 uStack_22be;
  longlong lStack_22b8;
  longlong *plStack_22b0;
  undefined8 uStack_22a8;
  uint uStack_22a0;
  undefined4 uStack_229c;
  undefined8 uStack_2298;
  undefined8 *puStack_2290;
  undefined *puStack_2288;
  undefined4 uStack_2280;
  undefined4 uStack_227c;
  undefined4 uStack_2278;
  undefined4 uStack_2274;
  undefined8 uStack_2270;
  undefined **ppuStack_2250;
  undefined *puStack_2248;
  undefined4 uStack_2240;
  undefined4 uStack_223c;
  undefined4 uStack_2238;
  undefined4 uStack_2234;
  undefined4 uStack_2230;
  undefined4 uStack_222c;
  undefined4 uStack_2228;
  undefined4 uStack_2224;
  undefined **ppuStack_2210;
  undefined *puStack_2208;
  undefined4 uStack_2200;
  undefined4 uStack_21fc;
  undefined4 uStack_21f8;
  undefined4 uStack_21f4;
  undefined8 uStack_21f0;
  undefined **ppuStack_21d0;
  undefined *puStack_21c8;
  undefined4 uStack_21c0;
  undefined4 uStack_21bc;
  undefined4 uStack_21b8;
  undefined4 uStack_21b4;
  undefined **ppuStack_2190;
  undefined1 auStack_2188 [8192];
  undefined1 auStack_188 [8];
  longlong lStack_180;
  longlong lStack_160;
  undefined8 uStack_158;
  ulonglong uStack_150;
  longlong lStack_148;
  longlong *plStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined1 auStack_128 [88];
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined2 uStack_6c;
  undefined8 uStack_68;
  ulonglong uStack_58;
  undefined8 uStack_48;
  
  uStack_48 = 0x1418f5598;
  alStackX_10[0] = param_2;
  alStackX_10[1] = param_3;
  lVar10 = FUN_141229490();
  lVar10 = -lVar10;
  uStack_2298 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar10);
  *(undefined8 *)((longlong)&lStackX_8 + lVar10) = param_4;
  puVar7 = param_8;
  plVar6 = param_5;
  puStack_2290 = param_8;
  puStack_22c8 = param_9;
  plVar13 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x225aa0);
  *(longlong **)((longlong)&param_5 + lVar10) = plVar11;
  plStack_22d0 = param_1;
  if (plVar11 != (longlong *)0x0) {
    pcVar2 = *(code **)(*plVar11 + 0x48);
    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5606;
    cVar8 = (*pcVar2)();
    if (cVar8 != '\0') {
      if ((*(char *)(alStackX_10[0] + 0x1e0) != '\0') ||
         (bVar1 = *(byte *)(alStackX_10[0] + 0x288),
         *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff1U) = 0, (bVar1 & 4) != 0
         )) {
        *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff1U) = 1;
      }
      uVar20 = extraout_XMM0_Da;
      if (plVar6 == (longlong *)0x0) {
LAB_1418f565e:
        *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) = 0;
      }
      else {
        pcVar2 = *(code **)(*plVar6 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f563f;
        cVar8 = (*pcVar2)(plVar6);
        uVar20 = extraout_XMM0_Da_00;
        if ((cVar8 == '\0') ||
           (((char)plVar6[0x3c] == '\0' && ((*(byte *)(plVar6 + 0x51) & 4) == 0))))
        goto LAB_1418f565e;
        *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) = 1;
      }
      if (plVar6 == (longlong *)0x0) {
LAB_1418f5684:
        *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff2U) = 0;
      }
      else {
        pcVar2 = *(code **)(*plVar6 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5671;
        cVar8 = (*pcVar2)(plVar6);
        uVar20 = extraout_XMM0_Da_01;
        if ((cVar8 == '\0') ||
           (bVar1 = *(byte *)(plVar6 + 0x51),
           *(undefined1 *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff2U) = 1,
           (bVar1 & 4) == 0)) goto LAB_1418f5684;
      }
      plStack_22e0 = (longlong *)0x0;
      lStack_22d8 = 0;
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f569e;
      plVar11 = (longlong *)FUN_1400b4a00(uVar20,0,0);
      uStack_150 = uStack_150 & 0xffffffffffff0000;
      lStack_148 = 0;
      plStack_140 = (longlong *)0x0;
      uStack_138 = 0;
      uStack_130._0_4_ = (uint)uStack_130 & 0xffffff00;
      uStack_130 = CONCAT44(0xffffffff,(uint)uStack_130);
      uStack_d0 = 0;
      uStack_c8 = 0;
      uStack_c0 = 0;
      uStack_b8 = 0;
      uStack_78 = 0;
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f56f9;
      plStack_22e0 = plVar11;
      FUN_1400b3c30(auStack_128);
      puVar18 = auStack_2188;
      for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
        *puVar18 = 0;
        puVar18 = puVar18 + 1;
      }
      puVar18 = auStack_188;
      for (lVar15 = 0x28; lVar15 != 0; lVar15 = lVar15 + -1) {
        *puVar18 = 0;
        puVar18 = puVar18 + 1;
      }
      lStack_160 = 0;
      uStack_158 = 0;
      uStack_150 = uStack_150 & 0xffffffffffff0000;
      lStack_148 = 0;
      plStack_140 = (longlong *)0x0;
      uStack_138 = 0;
      uStack_130._0_4_ = (uint)uStack_130 & 0xffffff00;
      uStack_130 = CONCAT44(0xffffffff,(uint)uStack_130);
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f575b;
      FUN_1400b3c30(auStack_128);
      uStack_70 = 0xffffffff;
      uStack_6c = 0;
      uStack_68 = 0;
      uStack_22c0 = 0;
      lStack_22b8 = 0;
      plStack_22b0 = (longlong *)0x0;
      uStack_22a8 = 0;
      uStack_22a0 = uStack_22a0 & 0xffffff00;
      uStack_229c = 0xffffffff;
      if (param_1 == (longlong *)0x0) {
LAB_1418f59c8:
        if (plVar13 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar13 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f59d7;
          cVar8 = (*pcVar2)(plVar13);
          if ((cVar8 != '\0') && ((longlong *)plVar13[3] == plVar6)) {
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f59ed;
            FUN_141720240(&DAT_142c64650);
            DAT_142c671ac = *(undefined1 *)(alStackX_10[0] + 8);
            _DAT_142c67198 = *(undefined2 *)(param_6 + 8);
            DAT_142c671c0 = *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
            uVar17 = 0xeaf8;
            if (*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) != '\0') {
              DAT_142c671ad = (undefined1)plVar6[1];
              uVar17 = 0xebd1;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5a47;
            uVar17 = FUN_14171cec0(&DAT_142c64650,uVar17);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5a54;
            FUN_14000fd60(uVar17,0,0);
          }
        }
      }
      else {
        pcVar2 = *(code **)(*param_1 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f57a3;
        cVar8 = (*pcVar2)(param_1);
        if ((cVar8 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          pcVar2 = *(code **)(*param_1 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f59b4;
          cVar8 = (*pcVar2)(param_1);
          if ((cVar8 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0)))
          goto LAB_1418f59c8;
        }
        else {
          uStack_22c0 = 0xb9;
          lVar15 = *(longlong *)((longlong)&param_5 + lVar10);
          uStack_150 = CONCAT62(uStack_22be,0xb9);
          uStack_138 = uStack_22a8;
          uStack_130 = CONCAT44(uStack_229c,uStack_22a0);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5812;
          lStack_22b8 = lVar15;
          plStack_22b0 = plVar13;
          lStack_180 = lVar15;
          lStack_160 = lVar15;
          lStack_148 = lVar15;
          plStack_140 = plVar13;
          FUN_141720240(&DAT_142c64650);
          _DAT_142c6719a = (undefined2)plVar13[1];
          _DAT_142c67198 = *(undefined2 *)(lVar15 + 8);
          _DAT_142c6719c = 0;
          _DAT_142c671a0 = 0;
          DAT_142c671ac = *(undefined1 *)(alStackX_10[0] + 8);
          if (*(longlong **)((longlong)&lStackX_8 + lVar10) == (longlong *)0x0) {
LAB_1418f5868:
            DAT_142c671c0 = 0;
          }
          else {
            pcVar2 = *(code **)(**(longlong **)((longlong)&lStackX_8 + lVar10) + 0x48);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5859;
            cVar8 = (*pcVar2)();
            if (cVar8 == '\0') goto LAB_1418f5868;
            DAT_142c671c0 = *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
          }
          uVar17 = 0x428809;
          if (*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) != '\0') {
            DAT_142c671ad = (undefined1)plVar6[1];
            uVar17 = 0x4288e9;
          }
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5898;
          uVar17 = FUN_14171cec0(&DAT_142c64650,uVar17);
          puVar18 = auStack_2188;
          for (lVar15 = 0x2000; lVar15 != 0; lVar15 = lVar15 + -1) {
            *puVar18 = 0;
            puVar18 = puVar18 + 1;
          }
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f58bd;
          uVar20 = FUN_1417204c0(auStack_2188,uVar17,0xfff);
          plVar3 = (longlong *)plVar11[1];
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f58d3;
          lVar15 = FUN_1400d41e0(uVar20,plVar11,plVar3,auStack_2188);
          if (lStack_22d8 == 0x7b4dc992aa063) {
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6754;
            FUN_141227b78(&UNK_142575aa0);
            pcVar2 = (code *)swi(3);
            (*pcVar2)();
            return;
          }
          lStack_22d8 = lStack_22d8 + 1;
          plVar11[1] = lVar15;
          *plVar3 = lVar15;
          (&stack0xffffffffffffffe0)[lVar10] = 0;
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5910;
          FUN_1400b3e80(&plStack_22e0,0,1);
          plVar11 = plStack_22e0;
          plVar3 = (longlong *)*plStack_22e0;
          *plStack_22e0 = (longlong)plStack_22e0;
          plStack_22e0[1] = (longlong)plStack_22e0;
          lStack_22d8 = 0;
          param_1 = plStack_22d0;
          while (plStack_22d0 = param_1, plVar3 != plVar11) {
            plVar4 = (longlong *)*plVar3;
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5941;
            FUN_1400b3de0(plVar3 + 0x40e);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5947;
            lVar15 = FUN_140014ed0();
            plVar5 = *(longlong **)(lVar15 + 0x28);
            pcVar2 = *(code **)(*plVar5 + 0x58);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5954;
            (*pcVar2)(plVar5,plVar3);
            plVar3 = plVar4;
            param_1 = plStack_22d0;
          }
        }
      }
      if ((*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) != '\0') ||
         (*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff2U) != '\0')) {
        iVar9 = *(int *)((longlong)plVar6 + 0x1fc);
LAB_1418f5bba:
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5bbf;
        lVar15 = FUN_140685840();
        if (*(int *)(lVar15 + 0x468) <= iVar9) {
          uVar20 = 0x14000;
          if ((uint *)puVar7[1] == (uint *)0x0) {
            uVar16 = 0x14000;
          }
          else {
            uVar16 = (ulonglong)*(uint *)puVar7[1];
          }
          if (*(longlong *)(_DAT_1434c8630 + uVar16 * 8) == 0) {
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5d91;
            FUN_1400b3de0(auStack_128);
            plVar13 = (longlong *)*plVar11;
            *plVar11 = (longlong)plVar11;
            plVar11[1] = (longlong)plVar11;
            while (plVar13 != plVar11) {
              plVar6 = (longlong *)*plVar13;
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5db2;
              FUN_1400b3de0(plVar13 + 0x40e);
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5db8;
              lVar15 = FUN_140014ed0();
              plVar3 = *(longlong **)(lVar15 + 0x28);
              pcVar2 = *(code **)(*plVar3 + 0x58);
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5dc5;
              (*pcVar2)(plVar3,plVar13);
              plVar13 = plVar6;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5dd3;
            lVar15 = FUN_140014ed0();
            plVar13 = *(longlong **)(lVar15 + 0x28);
            pcVar2 = *(code **)(*plVar13 + 0x58);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5de0;
            (*pcVar2)(plVar13,plVar11);
            *puVar7 = &UNK_14258bfe8;
            puVar14 = (undefined4 *)puVar7[1];
            if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5e14;
                EnterCriticalSection(0x142e9a720);
                puVar14 = (undefined4 *)puVar7[1];
              }
              if (puVar14 != (undefined4 *)0x0) {
                uVar20 = *puVar14;
              }
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5e2f;
              FUN_140015010(0x1434c8620,uVar20);
              uVar17 = puVar7[1];
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5e3f;
              FUN_140015180(0x1434c8668,uVar17);
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f5e55;
                LeaveCriticalSection(0x142e9a720);
              }
            }
            puVar7[1] = 0;
          }
          else {
            if (param_1 != (longlong *)0x0) {
              pcVar2 = *(code **)(*param_1 + 0x48);
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5e73;
              cVar8 = (*pcVar2)(param_1);
              if ((cVar8 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5e9b;
                FUN_141720240(&DAT_142c64650);
                *(undefined8 *)((longlong)alStackX_10 + lVar10) = 0;
                *(undefined8 *)((longlong)alStackX_10 + lVar10 + 8U) = 0;
                *(undefined8 *)((longlong)alStackX_10 + lVar10 + 0x10U) = 0;
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5eba;
                uVar17 = FUN_1417daf60(0x142c64398,0x4a);
                *(undefined8 *)((longlong)&param_5 + lVar10) = uVar17;
                *(undefined4 *)((longlong)&param_6 + lVar10) = 0;
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5ed5;
                FUN_140033dd0((longlong)alStackX_10 + lVar10,0,(longlong)&param_5 + lVar10);
                *(longlong *)((longlong)&param_5 + lVar10) =
                     (longlong)alStackX_10 + lVar10 + 0xfffffffffffffff1U;
                *(longlong **)((longlong)&param_6 + lVar10) = alStackX_10;
                puStack_21c8 = &UNK_1426a0380;
                uStack_21c0 = *(undefined4 *)((longlong)&param_5 + lVar10);
                uStack_21bc = *(undefined4 *)((longlong)&param_5 + lVar10 + 4);
                uStack_21b8 = *(undefined4 *)((longlong)&param_6 + lVar10);
                uStack_21b4 = *(undefined4 *)((longlong)&param_6 + lVar10 + 4);
                ppuStack_2190 = &puStack_21c8;
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5f24;
                uVar17 = FUN_1417daf60(0x142c64398,0x52);
                *(undefined8 *)((longlong)&param_5 + lVar10) = uVar17;
                *(undefined4 *)((longlong)&param_6 + lVar10) = 0;
                puVar19 = *(undefined8 **)((longlong)alStackX_10 + lVar10 + 8U);
                if (*(undefined8 **)((longlong)alStackX_10 + lVar10 + 0x10U) == puVar19) {
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5f61;
                  FUN_140033dd0((longlong)alStackX_10 + lVar10,puVar19,(longlong)&param_5 + lVar10);
                  puVar19 = *(undefined8 **)((longlong)alStackX_10 + lVar10 + 8U);
                }
                else {
                  uVar17 = *(undefined8 *)((longlong)&param_6 + lVar10);
                  *puVar19 = *(undefined8 *)((longlong)&param_5 + lVar10);
                  puVar19[1] = uVar17;
                  puVar19 = (undefined8 *)
                            (*(longlong *)((longlong)alStackX_10 + lVar10 + 8U) + 0x10);
                  *(undefined8 **)((longlong)alStackX_10 + lVar10 + 8U) = puVar19;
                }
                *(longlong *)((longlong)&param_5 + lVar10) =
                     (longlong)alStackX_10 + lVar10 + 0xfffffffffffffff1U;
                *(longlong **)((longlong)&param_6 + lVar10) = alStackX_10 + 1;
                *(longlong *)((longlong)&param_7 + lVar10) = (longlong)&lStackX_8 + lVar10;
                puStack_2208 = &UNK_1426a0428;
                uStack_2200 = *(undefined4 *)((longlong)&param_5 + lVar10);
                uStack_21fc = *(undefined4 *)((longlong)&param_5 + lVar10 + 4);
                uStack_21f8 = *(undefined4 *)((longlong)&param_6 + lVar10);
                uStack_21f4 = *(undefined4 *)((longlong)&param_6 + lVar10 + 4);
                uStack_21f0 = *(undefined8 *)((longlong)&param_7 + lVar10);
                ppuStack_21d0 = &puStack_2208;
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5fc1;
                uVar17 = FUN_1417daf60(0x142c64398,0x4b);
                *(undefined8 *)((longlong)&param_5 + lVar10) = uVar17;
                *(undefined4 *)((longlong)&param_6 + lVar10) = 0;
                if (*(undefined8 **)((longlong)alStackX_10 + lVar10 + 0x10U) == puVar19) {
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5ffc;
                  FUN_140033dd0((longlong)alStackX_10 + lVar10,puVar19,(longlong)&param_5 + lVar10);
                  puVar19 = *(undefined8 **)((longlong)alStackX_10 + lVar10 + 8U);
                }
                else {
                  uVar17 = *(undefined8 *)((longlong)&param_6 + lVar10);
                  *puVar19 = *(undefined8 *)((longlong)&param_5 + lVar10);
                  puVar19[1] = uVar17;
                  puVar19 = (undefined8 *)
                            (*(longlong *)((longlong)alStackX_10 + lVar10 + 8U) + 0x10);
                  *(undefined8 **)((longlong)alStackX_10 + lVar10 + 8U) = puVar19;
                }
                *(longlong *)((longlong)&param_5 + lVar10) = (longlong)&lStackX_8 + lVar10;
                *(longlong *)((longlong)&param_6 + lVar10) =
                     (longlong)alStackX_10 + lVar10 + 0xfffffffffffffff1U;
                *(longlong **)((longlong)&param_7 + lVar10) = alStackX_10 + 1;
                puStack_2248 = &UNK_1426a03f0;
                uStack_2240 = *(undefined4 *)((longlong)&param_5 + lVar10);
                uStack_223c = *(undefined4 *)((longlong)&param_5 + lVar10 + 4);
                uStack_2238 = *(undefined4 *)((longlong)&param_6 + lVar10);
                uStack_2234 = *(undefined4 *)((longlong)&param_6 + lVar10 + 4);
                uStack_2230 = *(undefined4 *)((longlong)&param_7 + lVar10);
                uStack_222c = *(undefined4 *)
                               ((undefined1 *)((longlong)register0x00000020 + 0x3c) + lVar10);
                uStack_2228 = *(undefined4 *)((longlong)&param_8 + lVar10);
                uStack_2224 = *(undefined4 *)((longlong)&param_8 + lVar10 + 4);
                ppuStack_2210 = &puStack_2248;
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6062;
                uVar17 = FUN_1417daf60(0x142c64398,0x4c);
                *(undefined8 *)((longlong)&param_5 + lVar10) = uVar17;
                *(undefined4 *)((longlong)&param_6 + lVar10) = 0;
                if (*(undefined8 **)((longlong)alStackX_10 + lVar10 + 0x10U) == puVar19) {
                  *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f6095;
                  FUN_140033dd0((longlong)alStackX_10 + lVar10,puVar19,(longlong)&param_5 + lVar10);
                }
                else {
                  uVar17 = *(undefined8 *)((longlong)&param_6 + lVar10);
                  *puVar19 = *(undefined8 *)((longlong)&param_5 + lVar10);
                  puVar19[1] = uVar17;
                  plVar13 = (longlong *)((longlong)alStackX_10 + lVar10 + 8U);
                  *plVar13 = *plVar13 + 0x10;
                }
                *(undefined ***)((longlong)&param_5 + lVar10) = &puStack_21c8;
                *(undefined ***)((longlong)&param_6 + lVar10) = &puStack_2208;
                *(undefined ***)((longlong)&param_7 + lVar10) = &puStack_2248;
                puStack_2288 = &UNK_1426a0498;
                uStack_2280 = *(undefined4 *)((longlong)&param_5 + lVar10);
                uStack_227c = *(undefined4 *)((longlong)&param_5 + lVar10 + 4);
                uStack_2278 = *(undefined4 *)((longlong)&param_6 + lVar10);
                uStack_2274 = *(undefined4 *)((longlong)&param_6 + lVar10 + 4);
                uStack_2270 = *(undefined8 *)((longlong)&param_7 + lVar10);
                ppuStack_2250 = &puStack_2288;
                do {
                  while( true ) {
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f60ec;
                    FUN_141720240(&DAT_142c64650);
                    DAT_142c671ac = *(undefined1 *)(alStackX_10[0] + 8);
                    _DAT_142c6719a =
                         *(undefined2 *)
                          (*(longlong *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 0x98) + 8);
                    _DAT_142c67198 = *(undefined2 *)(param_6 + 8);
                    _DAT_142c6719c = 0;
                    _DAT_142c671a0 = 0;
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6146;
                    uVar17 = FUN_14171cec0(&DAT_142c64650,0xeaf5);
                    *(undefined8 *)(&stack0xfffffffffffffff0 + lVar10) = 0;
                    *(undefined4 *)(&stack0xffffffffffffffe0 + lVar10) = 0x4ac;
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f616a;
                    iVar9 = FUN_1400e6d70(uVar17,(longlong)alStackX_10 + lVar10,&puStack_2288,0x4d0)
                    ;
                    if (iVar9 != 0) {
                      if (ppuStack_2250 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2250 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6488;
                        (*pcVar2)(ppuStack_2250,
                                  CONCAT71((int7)((ulonglong)&puStack_2288 >> 8),
                                           ppuStack_2250 != &puStack_2288));
                        ppuStack_2250 = (undefined **)0x0;
                      }
                      if (ppuStack_2210 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2210 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f64a5;
                        (*pcVar2)(ppuStack_2210,
                                  CONCAT71((int7)((ulonglong)&puStack_2248 >> 8),
                                           ppuStack_2210 != &puStack_2248));
                        ppuStack_2210 = (undefined **)0x0;
                      }
                      if (ppuStack_21d0 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_21d0 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f64c5;
                        (*pcVar2)(ppuStack_21d0,
                                  CONCAT71((int7)((ulonglong)&puStack_2208 >> 8),
                                           ppuStack_21d0 != &puStack_2208));
                        ppuStack_21d0 = (undefined **)0x0;
                      }
                      if (ppuStack_2190 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2190 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f64eb;
                        (*pcVar2)(ppuStack_2190,
                                  CONCAT71((int7)((ulonglong)&puStack_21c8 >> 8),
                                           ppuStack_2190 != &puStack_21c8));
                        ppuStack_2190 = (undefined **)0x0;
                      }
                      lVar15 = *(longlong *)((longlong)alStackX_10 + lVar10);
                      if (lVar15 != 0) {
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6501;
                        lVar12 = FUN_140014ed0();
                        plVar13 = *(longlong **)(lVar12 + 0x28);
                        pcVar2 = *(code **)(*plVar13 + 0x58);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f650e;
                        (*pcVar2)(plVar13,lVar15);
                        *(undefined8 *)((longlong)alStackX_10 + lVar10) = 0;
                        *(undefined8 *)((longlong)alStackX_10 + lVar10 + 8U) = 0;
                        *(undefined8 *)((longlong)alStackX_10 + lVar10 + 0x10U) = 0;
                      }
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6529;
                      FUN_1400b3de0(auStack_128);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6533;
                      FUN_1400b4980(&plStack_22e0);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6539;
                      lVar15 = FUN_140014ed0();
                      plVar13 = *(longlong **)(lVar15 + 0x28);
                      pcVar2 = *(code **)(*plVar13 + 0x58);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6547;
                      (*pcVar2)(plVar13,plStack_22e0);
                      *puVar7 = &UNK_14258bfe8;
                      puVar14 = (undefined4 *)puVar7[1];
                      if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                        if (_DAT_142e9a6ec != 0) {
                          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f657b;
                          EnterCriticalSection(0x142e9a720);
                          puVar14 = (undefined4 *)puVar7[1];
                        }
                        if (puVar14 != (undefined4 *)0x0) {
                          uVar20 = *puVar14;
                        }
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6596;
                        FUN_140015010(0x1434c8620,uVar20);
                        uVar17 = puVar7[1];
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f65a6;
                        FUN_140015180(0x1434c8668,uVar17);
                        if (_DAT_142e9a6ec != 0) {
                          *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f65bc;
                          LeaveCriticalSection(0x142e9a720);
                        }
                      }
                      puVar7[1] = 0;
                      goto LAB_1418f6725;
                    }
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f617e;
                    FUN_141720240(&DAT_142c64650);
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6186;
                    lVar15 = func_0x00014001c520(puVar7);
                    if (lVar15 != 1) break;
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6198;
                    plVar13 = (longlong *)func_0x0001400b1d30(puVar7);
                    DAT_142c671c1 = *(undefined1 *)(*plVar13 + 8);
                    DAT_142c671c0 =
                         *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
                    _DAT_142c671c2 = 0;
                    DAT_142c671c4 = 0;
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f61d5;
                    uVar17 = FUN_14171cec0(&DAT_142c64650,0xeba6);
                    (&stack0xffffffffffffffe8)[lVar10] = 0;
                    *(undefined4 *)(&stack0xffffffffffffffe0 + lVar10) = 0x7fffffff;
                    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f61f6;
                    iVar9 = FUN_140016710(uVar17,0x4d0,0x4ac,0);
                    if (iVar9 != 0) {
                      if (ppuStack_2250 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2250 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6217;
                        (*pcVar2)(ppuStack_2250,
                                  CONCAT71((int7)((ulonglong)&puStack_2288 >> 8),
                                           ppuStack_2250 != &puStack_2288));
                        ppuStack_2250 = (undefined **)0x0;
                      }
                      if (ppuStack_2210 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2210 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6234;
                        (*pcVar2)(ppuStack_2210,
                                  CONCAT71((int7)((ulonglong)&puStack_2248 >> 8),
                                           ppuStack_2210 != &puStack_2248));
                        ppuStack_2210 = (undefined **)0x0;
                      }
                      if (ppuStack_21d0 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_21d0 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6254;
                        (*pcVar2)(ppuStack_21d0,
                                  CONCAT71((int7)((ulonglong)&puStack_2208 >> 8),
                                           ppuStack_21d0 != &puStack_2208));
                        ppuStack_21d0 = (undefined **)0x0;
                      }
                      if (ppuStack_2190 != (undefined **)0x0) {
                        pcVar2 = *(code **)(*ppuStack_2190 + 0x20);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f627a;
                        (*pcVar2)(ppuStack_2190,
                                  CONCAT71((int7)((ulonglong)&puStack_21c8 >> 8),
                                           ppuStack_2190 != &puStack_21c8));
                        ppuStack_2190 = (undefined **)0x0;
                      }
                      lVar15 = *(longlong *)((longlong)alStackX_10 + lVar10);
                      if (lVar15 != 0) {
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6290;
                        lVar12 = FUN_140014ed0();
                        plVar13 = *(longlong **)(lVar12 + 0x28);
                        pcVar2 = *(code **)(*plVar13 + 0x58);
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f629d;
                        (*pcVar2)(plVar13,lVar15);
                        *(undefined8 *)((longlong)alStackX_10 + lVar10) = 0;
                        *(undefined8 *)((longlong)alStackX_10 + lVar10 + 8U) = 0;
                        *(undefined8 *)((longlong)alStackX_10 + lVar10 + 0x10U) = 0;
                      }
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f62b8;
                      FUN_1400b3de0(auStack_128);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f62c2;
                      FUN_1400b4980(&plStack_22e0);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f62c8;
                      lVar15 = FUN_140014ed0();
                      plVar13 = *(longlong **)(lVar15 + 0x28);
                      pcVar2 = *(code **)(*plVar13 + 0x58);
                      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f62d6;
                      (*pcVar2)(plVar13,plStack_22e0);
                      *puVar7 = &UNK_14258bfe8;
                      puVar14 = (undefined4 *)puVar7[1];
                      if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
                        if (_DAT_142e9a6ec != 0) {
                          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f630a;
                          EnterCriticalSection(0x142e9a720);
                          puVar14 = (undefined4 *)puVar7[1];
                        }
                        if (puVar14 != (undefined4 *)0x0) {
                          uVar20 = *puVar14;
                        }
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6325;
                        FUN_140015010(0x1434c8620,uVar20);
                        uVar17 = puVar7[1];
                        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6335;
                        FUN_140015180(0x1434c8668,uVar17);
                        if (_DAT_142e9a6ec != 0) {
                          *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f634b;
                          LeaveCriticalSection(0x142e9a720);
                        }
                      }
                      puVar7[1] = 0;
                      goto LAB_1418f6725;
                    }
                  }
                  DAT_142c671c0 = *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6374;
                  uVar17 = FUN_14171cec0(&DAT_142c64650,0xeaf6);
                  (&stack0xffffffffffffffe8)[lVar10] = 0;
                  *(undefined4 *)(&stack0xffffffffffffffe0 + lVar10) = 0x7fffffff;
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6395;
                  iVar9 = FUN_140016710(uVar17,0x4d0,0x4ac,0);
                } while (iVar9 == 0);
                if (ppuStack_2250 != (undefined **)0x0) {
                  pcVar2 = *(code **)(*ppuStack_2250 + 0x20);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f63b6;
                  (*pcVar2)(ppuStack_2250,
                            CONCAT71((int7)((ulonglong)&puStack_2288 >> 8),
                                     ppuStack_2250 != &puStack_2288));
                  ppuStack_2250 = (undefined **)0x0;
                }
                if (ppuStack_2210 != (undefined **)0x0) {
                  pcVar2 = *(code **)(*ppuStack_2210 + 0x20);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f63d3;
                  (*pcVar2)(ppuStack_2210,
                            CONCAT71((int7)((ulonglong)&puStack_2248 >> 8),
                                     ppuStack_2210 != &puStack_2248));
                  ppuStack_2210 = (undefined **)0x0;
                }
                if (ppuStack_21d0 != (undefined **)0x0) {
                  pcVar2 = *(code **)(*ppuStack_21d0 + 0x20);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f63f3;
                  (*pcVar2)(ppuStack_21d0,
                            CONCAT71((int7)((ulonglong)&puStack_2208 >> 8),
                                     ppuStack_21d0 != &puStack_2208));
                  ppuStack_21d0 = (undefined **)0x0;
                }
                if (ppuStack_2190 != (undefined **)0x0) {
                  pcVar2 = *(code **)(*ppuStack_2190 + 0x20);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6419;
                  (*pcVar2)(ppuStack_2190,
                            CONCAT71((int7)((ulonglong)&puStack_21c8 >> 8),
                                     ppuStack_2190 != &puStack_21c8));
                  ppuStack_2190 = (undefined **)0x0;
                }
                lVar15 = *(longlong *)((longlong)alStackX_10 + lVar10);
                if (lVar15 != 0) {
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f642f;
                  lVar12 = FUN_140014ed0();
                  plVar13 = *(longlong **)(lVar12 + 0x28);
                  pcVar2 = *(code **)(*plVar13 + 0x58);
                  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f643c;
                  (*pcVar2)(plVar13,lVar15);
                  *(undefined8 *)((longlong)alStackX_10 + lVar10) = 0;
                  *(undefined8 *)((longlong)alStackX_10 + lVar10 + 8U) = 0;
                  *(undefined8 *)((longlong)alStackX_10 + lVar10 + 0x10U) = 0;
                }
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6457;
                FUN_1400b3de0(auStack_128);
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6461;
                FUN_1400b4510(&plStack_22e0);
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f646a;
                FUN_14009f3c0(puVar7);
                goto LAB_1418f6725;
              }
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f65d3;
            FUN_1400b3de0(auStack_128);
            plVar13 = (longlong *)*plVar11;
            *plVar11 = (longlong)plVar11;
            plVar11[1] = (longlong)plVar11;
            while (plVar13 != plVar11) {
              plVar6 = (longlong *)*plVar13;
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f65f4;
              FUN_1400b3de0(plVar13 + 0x40e);
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f65fa;
              lVar15 = FUN_140014ed0();
              plVar3 = *(longlong **)(lVar15 + 0x28);
              pcVar2 = *(code **)(*plVar3 + 0x58);
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6607;
              (*pcVar2)(plVar3,plVar13);
              plVar13 = plVar6;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6615;
            lVar15 = FUN_140014ed0();
            plVar13 = *(longlong **)(lVar15 + 0x28);
            pcVar2 = *(code **)(*plVar13 + 0x58);
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6622;
            (*pcVar2)(plVar13,plVar11);
            *puVar7 = &UNK_14258bfe8;
            puVar14 = (undefined4 *)puVar7[1];
            if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6656;
                EnterCriticalSection(0x142e9a720);
                puVar14 = (undefined4 *)puVar7[1];
              }
              if (puVar14 != (undefined4 *)0x0) {
                uVar20 = *puVar14;
              }
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6671;
              FUN_140015010(0x1434c8620,uVar20);
              uVar17 = puVar7[1];
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6681;
              FUN_140015180(0x1434c8668,uVar17);
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f6697;
                LeaveCriticalSection(0x142e9a720);
              }
            }
            puVar7[1] = 0;
          }
          goto LAB_1418f6725;
        }
        if (plVar13 != (longlong *)0x0) {
          pcVar2 = *(code **)(*plVar13 + 0x48);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5bde;
          cVar8 = (*pcVar2)(plVar13);
          if (cVar8 != '\0') {
            lVar15 = plVar13[3];
            if (lVar15 != alStackX_10[0]) {
              *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5bf9;
              lVar12 = FUN_1417121d0(*(undefined8 *)((longlong)&lStackX_8 + lVar10));
              if (lVar15 != lVar12) goto LAB_1418f5c55;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5c0a;
            FUN_141720240(&DAT_142c64650);
            DAT_142c671c0 = *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
            uVar17 = 0xeb60;
            if ((*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff0U) != '\0') ||
               (*(char *)((longlong)alStackX_10 + lVar10 + 0xfffffffffffffff2U) != '\0')) {
              DAT_142c671ac = (undefined1)plVar6[1];
              uVar17 = 0xebd7;
            }
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5c48;
            uVar17 = FUN_14171cec0(&DAT_142c64650,uVar17);
            *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f5c55;
            FUN_14000fd60(uVar17,0,0);
          }
        }
LAB_1418f5c55:
        uVar20 = 0x14000;
        if ((uint *)puVar7[1] == (uint *)0x0) {
          uVar16 = 0x14000;
        }
        else {
          uVar16 = (ulonglong)*(uint *)puVar7[1];
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar16 * 8) == 0) {
          *puStack_22c8 = 1;
        }
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5c8c;
        FUN_1400b3de0(auStack_128);
        plVar13 = (longlong *)*plVar11;
        *plVar11 = (longlong)plVar11;
        plVar11[1] = (longlong)plVar11;
        while (plVar13 != plVar11) {
          plVar6 = (longlong *)*plVar13;
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5cb1;
          FUN_1400b3de0(plVar13 + 0x40e);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5cb7;
          lVar15 = FUN_140014ed0();
          plVar3 = *(longlong **)(lVar15 + 0x28);
          pcVar2 = *(code **)(*plVar3 + 0x58);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5cc4;
          (*pcVar2)(plVar3,plVar13);
          plVar13 = plVar6;
        }
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5cd2;
        lVar15 = FUN_140014ed0();
        plVar13 = *(longlong **)(lVar15 + 0x28);
        pcVar2 = *(code **)(*plVar13 + 0x58);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5cdf;
        (*pcVar2)(plVar13,plVar11);
        *puVar7 = &UNK_14258bfe8;
        puVar14 = (undefined4 *)puVar7[1];
        if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5d13;
            EnterCriticalSection(0x142e9a720);
            puVar14 = (undefined4 *)puVar7[1];
          }
          if (puVar14 != (undefined4 *)0x0) {
            uVar20 = *puVar14;
          }
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5d2e;
          FUN_140015010(0x1434c8620,uVar20);
          uVar17 = puVar7[1];
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5d3e;
          FUN_140015180(0x1434c8668,uVar17);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f5d54;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puVar7[1] = 0;
        goto LAB_1418f6725;
      }
      plVar3 = *(longlong **)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 0x98);
      if (plVar3 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar3 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5992;
        cVar8 = (*pcVar2)();
        if (cVar8 != '\0') {
          iVar9 = *(int *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 0xc4);
          goto LAB_1418f5bba;
        }
      }
      if (plVar13 != (longlong *)0x0) {
        pcVar2 = *(code **)(*plVar13 + 0x48);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5a68;
        cVar8 = (*pcVar2)(plVar13);
        if (cVar8 != '\0') {
          lVar15 = plVar13[3];
          if (lVar15 != alStackX_10[0]) {
            *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5a83;
            lVar12 = FUN_1417121d0(*(undefined8 *)((longlong)&lStackX_8 + lVar10));
            if (lVar15 != lVar12) goto LAB_1418f5ac1;
          }
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5a94;
          FUN_141720240(&DAT_142c64650);
          DAT_142c671c0 = *(undefined1 *)(*(longlong *)((longlong)&lStackX_8 + lVar10) + 8);
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5ab4;
          uVar17 = FUN_14171cec0(&DAT_142c64650,0xeb5f);
          *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f5ac1;
          FUN_14000fd60(uVar17,0,0);
        }
      }
LAB_1418f5ac1:
      *puStack_22c8 = 1;
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5ad4;
      FUN_1400b3de0(auStack_128);
      plVar13 = (longlong *)*plVar11;
      *plVar11 = (longlong)plVar11;
      plVar11[1] = (longlong)plVar11;
      while (plVar13 != plVar11) {
        plVar6 = (longlong *)*plVar13;
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5aff;
        FUN_1400b3de0(plVar13 + 0x40e);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b05;
        lVar15 = FUN_140014ed0();
        plVar3 = *(longlong **)(lVar15 + 0x28);
        pcVar2 = *(code **)(*plVar3 + 0x58);
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b12;
        (*pcVar2)(plVar3,plVar13);
        plVar13 = plVar6;
      }
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b20;
      lVar15 = FUN_140014ed0();
      plVar13 = *(longlong **)(lVar15 + 0x28);
      pcVar2 = *(code **)(*plVar13 + 0x58);
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b2d;
      (*pcVar2)(plVar13,plVar11);
      *puVar7 = &UNK_14258bfe8;
      puVar14 = (undefined4 *)puVar7[1];
      if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b61;
          EnterCriticalSection(0x142e9a720);
          puVar14 = (undefined4 *)puVar7[1];
        }
        if (puVar14 == (undefined4 *)0x0) {
          uVar20 = 0x14000;
        }
        else {
          uVar20 = *puVar14;
        }
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b84;
        FUN_140015010(0x1434c8620,uVar20);
        uVar17 = puVar7[1];
        *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f5b94;
        FUN_140015180(0x1434c8668,uVar17);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f5baa;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puVar7[1] = 0;
      goto LAB_1418f6725;
    }
  }
  *puVar7 = &UNK_14258bfe8;
  puVar14 = (undefined4 *)puVar7[1];
  if ((puVar14 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f66d3;
      EnterCriticalSection(0x142e9a720);
      puVar14 = (undefined4 *)puVar7[1];
    }
    if (puVar14 == (undefined4 *)0x0) {
      uVar20 = 0x14000;
    }
    else {
      uVar20 = *puVar14;
    }
    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f66f6;
    FUN_140015010(0x1434c8620,uVar20);
    uVar17 = puVar7[1];
    *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6706;
    FUN_140015180(0x1434c8668,uVar17);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_48 + lVar10) = &LAB_1418f671c;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puVar7[1] = 0;
LAB_1418f6725:
  *(undefined8 *)((longlong)&uStack_48 + lVar10) = 0x1418f6734;
  FUN_1412286e0(uStack_58 ^ (ulonglong)(&stack0xffffffffffffffc0 + lVar10));
  return;
}

