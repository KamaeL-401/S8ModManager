
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418fce50(longlong *param_1,undefined4 param_2,undefined8 *param_3,char param_4)

{
  code *pcVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  bool bVar7;
  uint *puVar8;
  char cVar9;
  int iVar10;
  longlong lVar11;
  undefined8 uVar12;
  uint *puVar13;
  longlong *plVar14;
  ulonglong uVar15;
  longlong lVar16;
  undefined4 *puVar17;
  longlong lVar18;
  uint uVar19;
  undefined8 unaff_RBX;
  uint *puVar20;
  undefined1 *puVar21;
  undefined4 uVar22;
  char acStackX_8 [4];
  int iStackX_c;
  longlong alStackX_10 [3];
  undefined4 uStack_21a8;
  undefined1 auStack_2178 [8192];
  undefined1 auStack_178 [8];
  longlong lStack_170;
  longlong lStack_150;
  undefined8 uStack_148;
  ulonglong uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined1 auStack_118 [88];
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_68;
  undefined4 uStack_60;
  undefined2 uStack_5c;
  undefined8 uStack_58;
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x1418fce6e;
  lVar11 = FUN_141229490();
  lVar11 = -lVar11;
  *(undefined8 *)(&stack0x00002200 + lVar11) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar11);
  *(undefined4 *)((longlong)&iStackX_c + lVar11) = param_2;
  *(longlong **)((longlong)alStackX_10 + lVar11 + 0x10) = param_1;
  if (param_1 != (longlong *)0x0) {
    pcVar1 = *(code **)(*param_1 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fceb8;
    cVar9 = (*pcVar1)();
    if (cVar9 != '\0') {
      plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if (param_4 != '\0') {
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcee3;
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719c = 0;
        _DAT_142c671a0 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcf18;
        _DAT_142c6719a = _DAT_142c67198;
        uVar12 = FUN_14171cec0(&DAT_142c64650,0x4288ee);
        *(undefined1 *)((longlong)alStackX_10 + lVar11 + -0x10) = 0;
        *(longlong **)(&stack0xfffffffffffffff0 + lVar11) = param_1;
        *(longlong **)(&stack0xffffffffffffffe8 + lVar11) = param_1;
        lVar16 = param_1[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcf38;
        FUN_1400af530(0,(short)lVar16,uVar12,0x18);
        *param_3 = &UNK_142578a30;
        puVar17 = (undefined4 *)param_3[1];
        if ((puVar17 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcf6d;
            EnterCriticalSection(0x142e9a720);
            puVar17 = (undefined4 *)param_3[1];
          }
          if (puVar17 == (undefined4 *)0x0) {
            uVar22 = 0x14000;
          }
          else {
            uVar22 = *puVar17;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcf8c;
          FUN_140015010(0x1434c8620,uVar22);
          uVar12 = param_3[1];
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fcf9d;
          FUN_140015180(0x1434c8668,uVar12);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fcfb3;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        param_3[1] = 0;
        goto LAB_1418fd6bd;
      }
      if (_DAT_142e9a6ec != 0) {
        *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fcfde;
        EnterCriticalSection(0x142e9a720);
      }
      puVar20 = (uint *)0x0;
      puVar13 = puVar20;
      if (_DAT_1434c86a0 != _DAT_1434c8698) {
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd006;
        puVar13 = (uint *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd023;
        LeaveCriticalSection(0x142e9a720);
      }
      puVar8 = puVar20;
      if (((uint *)param_3[1] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar19 = *(uint *)param_3[1];
        if ((_DAT_1434c8630 != 0) && (uVar19 < _DAT_1434c8660)) {
          puVar8 = *(uint **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
        }
      }
      for (; puVar8 != (uint *)0x0; puVar8 = *(uint **)(puVar8 + 2)) {
        plVar3 = *(longlong **)puVar8;
        if (plVar3 != (longlong *)0x0) {
          pcVar1 = *(code **)(*plVar3 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd085;
          cVar9 = (*pcVar1)(plVar3);
          if ((cVar9 != '\0') && (plVar2 != plVar3)) {
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd0a1;
            iVar10 = FUN_1417a8270(plVar2,plVar3);
            acStackX_8[lVar11] = iVar10 != 0;
            if (plVar2 == (longlong *)0x0) {
LAB_1418fd106:
              bVar7 = false;
            }
            else {
              pcVar1 = *(code **)(*plVar2 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd0b6;
              cVar9 = (*pcVar1)(plVar2);
              if (cVar9 == '\0') goto LAB_1418fd106;
              pcVar1 = *(code **)(*plVar3 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd0c3;
              cVar9 = (*pcVar1)(plVar3);
              if (cVar9 == '\0') goto LAB_1418fd106;
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd0d9;
              plVar14 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar2,plVar3);
              if (plVar14 == (longlong *)0x0) {
LAB_1418fd0fc:
                bVar7 = false;
              }
              else {
                pcVar1 = *(code **)(*plVar14 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd0ea;
                cVar9 = (*pcVar1)(plVar14);
                if (((cVar9 == '\0') || (bVar7 = true, (char)plVar14[3] != '\x01')) ||
                   ((*(byte *)((longlong)plVar14 + 0x19) & 1) != 0)) goto LAB_1418fd0fc;
              }
            }
            if ((acStackX_8[lVar11] != '\0') || (bVar7)) {
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd129;
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar13 == (uint *)0x0) {
                uVar19 = 0x14000;
              }
              else {
                uVar19 = *puVar13;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd145;
              plVar14 = (longlong *)FUN_140011050(0x1434c8620,uVar19,1);
              if (plVar14 != (longlong *)0x0) {
                *plVar14 = (longlong)plVar3;
              }
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd163;
                LeaveCriticalSection(0x142e9a720);
              }
            }
          }
        }
      }
      uVar22 = 0x14000;
      if (puVar13 == (uint *)0x0) {
        uVar15 = 0x14000;
      }
      else {
        uVar15 = (ulonglong)*puVar13;
      }
      if (*(longlong *)(_DAT_1434c8630 + uVar15 * 8) == 0) {
LAB_1418fd2e9:
        if ((*(int *)((longlong)&iStackX_c + lVar11) - 1U & 0xfffffffd) == 0) {
          *(undefined8 *)((longlong)alStackX_10 + lVar11) = 0;
          *(undefined8 *)((longlong)alStackX_10 + lVar11 + 8) = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd30e;
          lVar16 = FUN_1400b4a00(_DAT_1434c8630,0,0);
          *(longlong *)((longlong)alStackX_10 + lVar11) = lVar16;
          uStack_140 = uStack_140 & 0xffffffffffff0000;
          uStack_138 = 0;
          uStack_130 = 0;
          uStack_128 = 0;
          uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
          uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
          uStack_c0 = 0;
          uStack_b8 = 0;
          uStack_b0 = 0;
          uStack_a8 = 0;
          uStack_68 = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd36a;
          FUN_1400b3c30(auStack_118);
          puVar21 = auStack_2178;
          for (lVar18 = 0x2000; lVar18 != 0; lVar18 = lVar18 + -1) {
            *puVar21 = 0;
            puVar21 = puVar21 + 1;
          }
          puVar21 = auStack_178;
          for (lVar18 = 0x28; lVar18 != 0; lVar18 = lVar18 + -1) {
            *puVar21 = 0;
            puVar21 = puVar21 + 1;
          }
          lStack_150 = 0;
          uStack_148 = 0;
          uStack_140 = uStack_140 & 0xffffffffffff0000;
          uStack_138 = 0;
          uStack_130 = 0;
          uStack_128 = 0;
          uStack_120._0_4_ = (uint)uStack_120 & 0xffffff00;
          uStack_120 = CONCAT44(0xffffffff,(uint)uStack_120);
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd3c9;
          FUN_1400b3c30(auStack_118);
          uStack_60 = 0xffffffff;
          uStack_5c = 0;
          uStack_58 = 0;
          lStack_170 = *(longlong *)((longlong)alStackX_10 + lVar11 + 0x10);
          _DAT_142c67198 = *(undefined2 *)(lStack_170 + 8);
          _DAT_142c6719c = 0;
          _DAT_142c671a0 = 0;
          *(undefined2 *)(&stack0x00000028 + lVar11) = 0x89;
          *(longlong *)(&stack0x00000030 + lVar11) = lStack_170;
          *(longlong *)(&stack0x00000038 + lVar11) = lStack_170;
          *(undefined8 *)(&stack0x00000040 + lVar11) = 0;
          uStack_21a8 = CONCAT31(uStack_21a8._1_3_,1);
          uStack_140 = *(ulonglong *)(&stack0x00000028 + lVar11);
          uStack_138 = *(undefined8 *)(&stack0x00000030 + lVar11);
          uStack_130 = CONCAT44(*(undefined4 *)(&stack0x0000003c + lVar11),
                                *(undefined4 *)(&stack0x00000038 + lVar11));
          uStack_128 = CONCAT44(*(undefined4 *)(&stack0x00000044 + lVar11),
                                *(undefined4 *)(&stack0x00000040 + lVar11));
          uStack_120 = CONCAT44(0xffffffff,uStack_21a8);
          puVar4 = *(undefined8 **)(lVar16 + 8);
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd472;
          _DAT_142c6719a = _DAT_142c67198;
          lStack_150 = lStack_170;
          uVar12 = FUN_1400d41e0(lStack_170,lVar16,puVar4,auStack_2178);
          lVar18 = *(longlong *)((longlong)alStackX_10 + lVar11 + 8);
          if (lVar18 == 0x7b4dc992aa063) {
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd6f3;
            FUN_141227b78(&UNK_142575aa0);
            pcVar1 = (code *)swi(3);
            (*pcVar1)();
            return;
          }
          *(longlong *)((longlong)alStackX_10 + lVar11 + 8) = lVar18 + 1;
          *(undefined8 *)(lVar16 + 8) = uVar12;
          *puVar4 = uVar12;
          (&stack0xffffffffffffffe8)[lVar11] = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd4b2;
          FUN_1400b3e80((longlong)alStackX_10 + lVar11,0,1);
          puVar4 = *(undefined8 **)((longlong)alStackX_10 + lVar11);
          puVar5 = (undefined8 *)*puVar4;
          *puVar4 = puVar4;
          puVar4[1] = puVar4;
          *(undefined8 *)((longlong)alStackX_10 + lVar11 + 8) = 0;
          while (puVar5 != puVar4) {
            puVar6 = (undefined8 *)*puVar5;
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd4df;
            FUN_1400b3de0(puVar5 + 0x40e);
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd4e5;
            lVar16 = FUN_140014ed0();
            plVar2 = *(longlong **)(lVar16 + 0x28);
            pcVar1 = *(code **)(*plVar2 + 0x58);
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd4f2;
            (*pcVar1)(plVar2,puVar5);
            puVar5 = puVar6;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd507;
          FUN_1400b3de0(auStack_118);
          puVar5 = (undefined8 *)*puVar4;
          *puVar4 = puVar4;
          puVar4[1] = puVar4;
          while (puVar5 != puVar4) {
            puVar6 = (undefined8 *)*puVar5;
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd52f;
            FUN_1400b3de0(puVar5 + 0x40e);
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd535;
            lVar16 = FUN_140014ed0();
            plVar2 = *(longlong **)(lVar16 + 0x28);
            pcVar1 = *(code **)(*plVar2 + 0x58);
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd542;
            (*pcVar1)(plVar2,puVar5);
            puVar5 = puVar6;
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd550;
          lVar16 = FUN_140014ed0();
          plVar2 = *(longlong **)(lVar16 + 0x28);
          pcVar1 = *(code **)(*plVar2 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd55d;
          (*pcVar1)(plVar2,puVar4);
        }
      }
      else {
        if (puVar13 == (uint *)0x0) {
LAB_1418fd1ea:
          uVar15 = 0x14000;
        }
        else {
          if (_DAT_1434c8628 != 0) {
            if (_DAT_142e9a6ec != 0) {
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd1b4;
              EnterCriticalSection(0x142e9a720);
              if (_DAT_142e9a6ec != 0) {
                *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd1ca;
                LeaveCriticalSection(0x142e9a720);
              }
            }
            uVar19 = *puVar13;
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd1d9;
            FUN_1405a7a10(0x1434c8620,uVar19);
          }
          if (puVar13 == (uint *)0x0) goto LAB_1418fd1ea;
          uVar15 = (ulonglong)*puVar13;
        }
        if ((_DAT_1434c8630 != 0) && ((uint)uVar15 < _DAT_1434c8660)) {
          puVar20 = *(uint **)(_DAT_1434c8630 + uVar15 * 8);
        }
        plVar3 = *(longlong **)puVar20;
        if (plVar3 == (longlong *)0x0) goto LAB_1418fd2e9;
        pcVar1 = *(code **)(*plVar3 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd218;
        cVar9 = (*pcVar1)(plVar3);
        if ((cVar9 != '\0') && (plVar2 != (longlong *)0x0)) {
          pcVar1 = *(code **)(*plVar2 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd232;
          cVar9 = (*pcVar1)(plVar2);
          if (cVar9 != '\0') {
            *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd246;
            FUN_141720240(&DAT_142c64650);
            _DAT_142c6719a = (undefined2)plVar3[1];
            _DAT_142c67198 = (undefined2)plVar2[1];
            _DAT_142c6719c = 0;
            _DAT_142c671a0 = 0;
            if (*(int *)((longlong)&iStackX_c + lVar11) == 1) {
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd285;
              uVar12 = FUN_14171cec0(&DAT_142c64650,0x4e304);
              *(undefined1 *)((longlong)alStackX_10 + lVar11 + -0x10) = 0;
              *(longlong **)(&stack0xfffffffffffffff0 + lVar11) = plVar3;
              *(longlong **)(&stack0xffffffffffffffe8 + lVar11) = plVar2;
              lVar16 = plVar2[1];
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd2a5;
              FUN_1400af530(0,(short)lVar16,uVar12,0x18);
            }
            else if (*(int *)((longlong)&iStackX_c + lVar11) == 3) {
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd2c4;
              uVar12 = FUN_14171cec0(&DAT_142c64650,0x4e305);
              *(undefined1 *)((longlong)alStackX_10 + lVar11 + -0x10) = 0;
              *(longlong **)(&stack0xfffffffffffffff0 + lVar11) = plVar3;
              *(longlong **)(&stack0xffffffffffffffe8 + lVar11) = plVar2;
              lVar16 = plVar2[1];
              *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd2e4;
              FUN_1400af530(0,(short)lVar16,uVar12,0x18);
            }
          }
        }
      }
      if ((puVar13 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd583;
          EnterCriticalSection(0x142e9a720);
        }
        uVar19 = *puVar13;
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd592;
        FUN_140015010(0x1434c8620,uVar19);
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd5a1;
        FUN_140015180(0x1434c8668,puVar13);
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd5b7;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      *param_3 = &UNK_142578a30;
      puVar17 = (undefined4 *)param_3[1];
      if ((puVar17 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd5ed;
          EnterCriticalSection(0x142e9a720);
          puVar17 = (undefined4 *)param_3[1];
        }
        if (puVar17 != (undefined4 *)0x0) {
          uVar22 = *puVar17;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd609;
        FUN_140015010(0x1434c8620,uVar22);
        uVar12 = param_3[1];
        *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd61a;
        FUN_140015180(0x1434c8668,uVar12);
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd630;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      param_3[1] = 0;
      goto LAB_1418fd6bd;
    }
  }
  *param_3 = &UNK_142578a30;
  puVar17 = (undefined4 *)param_3[1];
  if ((puVar17 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd66f;
      EnterCriticalSection(0x142e9a720);
      puVar17 = (undefined4 *)param_3[1];
    }
    if (puVar17 == (undefined4 *)0x0) {
      uVar22 = 0x14000;
    }
    else {
      uVar22 = *puVar17;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd68e;
    FUN_140015010(0x1434c8620,uVar22);
    uVar12 = param_3[1];
    *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd69f;
    FUN_140015180(0x1434c8668,uVar12);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar11) = &LAB_1418fd6b5;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  param_3[1] = 0;
LAB_1418fd6bd:
  *(undefined8 *)((longlong)&uStack_40 + lVar11) = 0x1418fd6cc;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar11));
  return;
}

