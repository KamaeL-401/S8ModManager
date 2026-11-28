
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418fe490(longlong param_1,longlong param_2,undefined8 *param_3)

{
  bool bVar1;
  undefined4 *puVar2;
  uint *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  undefined4 uVar10;
  longlong *plVar11;
  undefined8 uVar12;
  longlong lVar13;
  undefined8 *puVar14;
  longlong *plVar15;
  longlong *plVar16;
  longlong *plVar17;
  longlong lVar18;
  undefined1 auStack_868 [32];
  undefined *puStack_848;
  undefined *puStack_838;
  undefined8 uStack_830;
  undefined8 uStack_828;
  undefined1 uStack_820;
  undefined1 uStack_81f;
  undefined **ppuStack_818;
  int iStack_810;
  longlong *plStack_808;
  undefined *puStack_800;
  undefined8 uStack_7f8;
  undefined8 uStack_7f0;
  undefined1 uStack_7e8;
  undefined1 uStack_7e7;
  undefined *puStack_7e0;
  undefined8 uStack_7d8;
  undefined8 uStack_7d0;
  undefined1 uStack_7c8;
  undefined1 uStack_7c7;
  undefined **ppuStack_7c0;
  longlong lStack_7b8;
  undefined8 *puStack_7b0;
  undefined1 auStack_7a8 [32];
  longlong *plStack_788;
  longlong *plStack_780;
  undefined8 uStack_778;
  undefined8 uStack_770;
  undefined8 uStack_768;
  undefined8 uStack_760;
  undefined4 uStack_758;
  undefined8 uStack_750;
  undefined8 uStack_748;
  undefined8 uStack_740;
  undefined *puStack_738;
  undefined4 *puStack_730;
  undefined *puStack_728;
  uint *puStack_720;
  undefined8 uStack_718;
  undefined *apuStack_710 [4];
  undefined *puStack_6f0;
  undefined *apuStack_6d0 [4];
  undefined *puStack_6b0;
  undefined1 auStack_688 [48];
  longlong alStack_658 [90];
  longlong alStack_388 [4];
  undefined1 auStack_368 [48];
  longlong alStack_338 [90];
  longlong alStack_68 [4];
  ulonglong uStack_48;
  
  uStack_718 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_868;
  puStack_738 = &UNK_1425af5d8;
  plVar15 = (longlong *)0x0;
  puStack_730 = (undefined4 *)0x0;
  lStack_7b8 = param_1;
  puStack_7b0 = param_3;
  FUN_140010d10(&puStack_738);
  plStack_788 = (longlong *)0x0;
  plStack_780 = (longlong *)0x0;
  uStack_778 = 0;
  uStack_770 = 0;
  uStack_768 = 0;
  uStack_760 = 0;
  uStack_758 = 0;
  uStack_750 = 0;
  uStack_748 = 0;
  uStack_740 = 0;
  FUN_140010a20(&puStack_738);
  uStack_778 = *(undefined8 *)(param_2 + 8);
  uStack_770 = *(undefined8 *)(param_2 + 0x10);
  uStack_768 = *param_3;
  uStack_760 = param_3[1];
  uStack_758 = 2;
  uStack_750 = param_3[4];
  uStack_748 = *(undefined8 *)(param_3[7] + 0x300);
  lVar13 = param_3[8];
  if ((puStack_730 == (undefined4 *)0x0) || (_DAT_1434c8628 == 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_730 = (undefined4 *)0x0;
    }
    else {
      puStack_730 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  ppuStack_818 = (undefined **)0x0;
  plStack_808 = plVar15;
  if ((*(uint **)(lVar13 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar9 = **(uint **)(lVar13 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
      plStack_808 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
    }
  }
  FUN_140030340(&puStack_738,&plStack_808,&ppuStack_818);
  iVar5 = FUN_14189e660(param_3[7]);
  ppuStack_818 = (undefined **)CONCAT44(ppuStack_818._4_4_,iVar5);
  plStack_808 = (longlong *)((ulonglong)plStack_808 & 0xffffffff00000000);
  iStack_810 = 0;
  iVar6 = FUN_1418ff140(param_3,1);
  puStack_728 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_720 = (uint *)0x0;
  }
  else {
    puStack_720 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar3 = puStack_720;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  plVar17 = plVar15;
  if ((*(uint **)(param_3[9] + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar9 = **(uint **)(param_3[9] + 8);
    if ((_DAT_1434c8630 != 0) && (uVar9 < _DAT_1434c8660)) {
      plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar9 * 8);
    }
  }
  iVar8 = 0;
  if (plVar17 != (longlong *)0x0) {
    do {
      lVar13 = *plVar17;
      if (iVar6 == 0) {
        plVar11 = plVar15;
        if ((*(longlong **)(lVar13 + 0x90) != (longlong *)0x0) &&
           (cVar4 = (**(code **)(**(longlong **)(lVar13 + 0x90) + 0x48))(), cVar4 != '\0')) {
          plVar11 = *(longlong **)(*(longlong *)(lVar13 + 0x90) + 0x10);
        }
        lVar18 = _DAT_142e98bc8;
        if (plVar11 == (longlong *)0x0) goto LAB_1418fe75b;
        plVar16 = plVar15;
        if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
           (cVar4 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar4 != '\0'))
        {
          plVar16 = *(longlong **)(*(longlong *)(lVar18 + 0xe0) + 0x18);
        }
        if (plVar11 != plVar16) goto LAB_1418fe75b;
      }
      else {
LAB_1418fe75b:
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar3 == (uint *)0x0) {
          uVar9 = 0x14000;
        }
        else {
          uVar9 = *puVar3;
        }
        plVar11 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
        if (plVar11 != (longlong *)0x0) {
          *plVar11 = lVar13;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      plVar17 = (longlong *)plVar17[1];
    } while (plVar17 != (longlong *)0x0);
    iVar5 = (int)ppuStack_818;
    iVar8 = iStack_810;
  }
  plVar17 = plVar15;
  if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar3 < _DAT_1434c8660)) {
      plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
    }
  }
  for (; plVar17 != (longlong *)0x0; plVar17 = (longlong *)plVar17[1]) {
    plVar11 = (longlong *)*plVar17;
    if (((plVar11 != (longlong *)0x0) &&
        (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) &&
       (cVar4 = FUN_1417a55c0(plVar11), cVar4 != '\0')) {
      uVar9 = *(uint *)((longlong)plVar11 + 0xc4);
      lVar13 = FUN_140685840();
      if (*(uint *)(lVar13 + 0x404) <= uVar9) {
        ppuStack_818 = &puStack_838;
        uStack_820 = (undefined1)plVar11[1];
        uStack_830 = 0;
        uStack_828 = 0;
        puStack_838 = &UNK_142595610;
        uStack_81f = 0;
        puVar14 = (undefined8 *)FUN_141710900(plVar11,auStack_7a8,0);
        puStack_800 = &UNK_142595610;
        puStack_7e0 = &UNK_142595610;
        uStack_7f8 = puVar14[1];
        uStack_7f0 = puVar14[2];
        uStack_7e8 = *(undefined1 *)(puVar14 + 3);
        uStack_7e7 = *(undefined1 *)((longlong)puVar14 + 0x19);
        uStack_7d8 = uStack_830;
        uStack_7d0 = uStack_828;
        uStack_7c8 = uStack_820;
        uStack_7c7 = uStack_81f;
        *puVar14 = &UNK_142595628;
        puStack_838 = &UNK_142595628;
        iVar7 = FUN_140123a00(&puStack_800);
        iVar8 = 0x14 - iVar5;
        iVar6 = iVar8;
        iStack_810 = iVar8;
        if (iVar7 < iVar8) {
          uVar12 = FUN_14170fb20(plVar11,apuStack_710,0);
          iVar6 = FUN_140123a00(uVar12);
        }
        lVar13 = FUN_140685840();
        if (iVar6 < *(int *)(lVar13 + 0x408)) {
          uVar12 = FUN_14170fb20(plVar11,apuStack_6d0,0);
          iVar6 = FUN_140123a00(uVar12);
          puStack_6b0 = &UNK_142595628;
          apuStack_6d0[0] = &UNK_142595628;
          if (iVar6 < iVar8) {
            uVar12 = FUN_14170fb20(plVar11,apuStack_710,0);
            iVar8 = FUN_140123a00(uVar12);
            puStack_6f0 = &UNK_142595628;
            apuStack_710[0] = &UNK_142595628;
            iStack_810 = iVar8;
          }
        }
        else {
          lVar13 = FUN_140685840();
          iVar8 = *(int *)(lVar13 + 0x408);
          iStack_810 = iVar8;
        }
        iVar5 = iVar5 + iVar8;
      }
      break;
    }
  }
  plVar17 = plVar15;
  if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar3 < _DAT_1434c8660)) {
      plVar17 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar3 * 8);
    }
  }
  for (; plVar17 != (longlong *)0x0; plVar17 = (longlong *)plVar17[1]) {
    plVar11 = (longlong *)*plVar17;
    if (((plVar11 != (longlong *)0x0) &&
        (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) &&
       (uVar9 = *(uint *)((longlong)plVar11 + 0xc4), lVar13 = FUN_140685840(),
       *(uint *)(lVar13 + 0x404) <= uVar9)) {
      ppuStack_818 = &puStack_838;
      uStack_820 = (undefined1)plVar11[1];
      uStack_830 = 0;
      uStack_828 = 0;
      puStack_838 = &UNK_142595610;
      uStack_81f = 0;
      puVar14 = (undefined8 *)FUN_141710900(plVar11,auStack_7a8,0);
      puStack_800 = &UNK_142595610;
      puStack_7e0 = &UNK_142595610;
      uStack_7f8 = puVar14[1];
      uStack_7f0 = puVar14[2];
      uStack_7e8 = *(undefined1 *)(puVar14 + 3);
      uStack_7e7 = *(undefined1 *)((longlong)puVar14 + 0x19);
      uStack_7d8 = uStack_830;
      uStack_7d0 = uStack_828;
      uStack_7c8 = uStack_820;
      uStack_7c7 = uStack_81f;
      *puVar14 = &UNK_142595628;
      puStack_838 = &UNK_142595628;
      iVar7 = FUN_140123a00(&puStack_800);
      iVar6 = 0x14 - iVar5;
      iVar8 = iVar6;
      if (iVar7 < iVar6) {
        ppuStack_7c0 = &puStack_838;
        uStack_820 = (undefined1)plVar11[1];
        uStack_830 = 0;
        uStack_828 = 0;
        puStack_838 = &UNK_142595610;
        uStack_81f = 0;
        puVar14 = (undefined8 *)FUN_141710900(plVar11,auStack_7a8,0);
        puStack_800 = &UNK_142595610;
        puStack_7e0 = &UNK_142595610;
        uStack_7f8 = puVar14[1];
        uStack_7f0 = puVar14[2];
        uStack_7e8 = *(undefined1 *)(puVar14 + 3);
        uStack_7e7 = *(undefined1 *)((longlong)puVar14 + 0x19);
        uStack_7d8 = uStack_830;
        uStack_7d0 = uStack_828;
        uStack_7c8 = uStack_820;
        uStack_7c7 = uStack_81f;
        *puVar14 = &UNK_142595628;
        puStack_838 = &UNK_142595628;
        iVar8 = FUN_140123a00(&puStack_800);
      }
      lVar13 = FUN_140685840();
      if (iVar8 < *(int *)(lVar13 + 0x408)) {
        ppuStack_7c0 = &puStack_838;
        uStack_820 = (undefined1)plVar11[1];
        uStack_830 = 0;
        uStack_828 = 0;
        puStack_838 = &UNK_142595610;
        uStack_81f = 0;
        puVar14 = (undefined8 *)FUN_141710900(plVar11,auStack_7a8,0);
        puStack_800 = &UNK_142595610;
        puStack_7e0 = &UNK_142595610;
        uStack_7f8 = puVar14[1];
        uStack_7f0 = puVar14[2];
        uStack_7e8 = *(undefined1 *)(puVar14 + 3);
        uStack_7e7 = *(undefined1 *)((longlong)puVar14 + 0x19);
        uStack_7d8 = uStack_830;
        uStack_7d0 = uStack_828;
        uStack_7c8 = uStack_820;
        uStack_7c7 = uStack_81f;
        *puVar14 = &UNK_142595628;
        puStack_838 = &UNK_142595628;
        iVar8 = FUN_140123a00(&puStack_800);
        if (iVar8 < iVar6) {
          ppuStack_7c0 = &puStack_838;
          uStack_820 = (undefined1)plVar11[1];
          uStack_830 = 0;
          uStack_828 = 0;
          puStack_838 = &UNK_142595610;
          uStack_81f = 0;
          puVar14 = (undefined8 *)FUN_141710900(plVar11,auStack_7a8,0);
          puStack_800 = &UNK_142595610;
          puStack_7e0 = &UNK_142595610;
          uStack_7f8 = puVar14[1];
          uStack_7f0 = puVar14[2];
          uStack_7e8 = *(undefined1 *)(puVar14 + 3);
          uStack_7e7 = *(undefined1 *)((longlong)puVar14 + 0x19);
          uStack_7d8 = uStack_830;
          uStack_7d0 = uStack_828;
          uStack_7c8 = uStack_820;
          uStack_7c7 = uStack_81f;
          *puVar14 = &UNK_142595628;
          puStack_838 = &UNK_142595628;
          iVar6 = FUN_140123a00(&puStack_800);
        }
      }
      else {
        lVar13 = FUN_140685840();
        iVar6 = *(int *)(lVar13 + 0x408);
      }
      cVar4 = FUN_1417abb60(plVar11);
      if (cVar4 == '\0') {
        plStack_780 = (longlong *)0x0;
        puStack_848 = &UNK_14189e780;
        plStack_788 = plVar11;
        FUN_141228d34(alStack_658,0x48,10,&UNK_14189e750);
        FUN_14189bce0(auStack_688);
        FUN_1418fbb30(&plStack_788,auStack_688,iVar6);
        plVar11 = alStack_658;
LAB_1418fed30:
        if (((((longlong *)*plVar11 == (longlong *)0x0) ||
             (cVar4 = (**(code **)(*(longlong *)*plVar11 + 0x48))(), cVar4 == '\0')) ||
            ((longlong *)plVar11[3] == (longlong *)0x0)) ||
           ((cVar4 = (**(code **)(*(longlong *)plVar11[3] + 0x48))(), cVar4 == '\0' ||
            ((int)plVar11[5] < 1)))) goto LAB_1418fed5b;
        lVar13 = (longlong)(int)plStack_808 * 0x318 + lStack_7b8;
        FUN_141899a90(auStack_688,lVar13);
        plVar11 = alStack_658;
        plVar16 = plVar15;
        do {
          if ((((longlong *)*plVar11 == (longlong *)0x0) ||
              (cVar4 = (**(code **)(*(longlong *)*plVar11 + 0x48))(), cVar4 == '\0')) ||
             (((longlong *)plVar11[3] == (longlong *)0x0 ||
              (cVar4 = (**(code **)(*(longlong *)plVar11[3] + 0x48))(), cVar4 == '\0')))) {
            bVar1 = false;
          }
          else {
            bVar1 = 0 < (int)plVar11[5];
          }
          uVar9 = (uint)plVar16 + 1;
          if (!bVar1) {
            uVar9 = (uint)plVar16;
          }
          plVar16 = (longlong *)(ulonglong)uVar9;
          plVar11 = plVar11 + 9;
        } while (plVar11 != alStack_388);
        lVar18 = puStack_7b0[8];
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (*(undefined4 **)(lVar18 + 8) == (undefined4 *)0x0) {
          uVar10 = 0x14000;
        }
        else {
          uVar10 = **(undefined4 **)(lVar18 + 8);
        }
        plVar11 = (longlong *)FUN_140011050(0x1434c8620,uVar10,1);
        if (plVar11 != (longlong *)0x0) {
          *plVar11 = lVar13;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        plStack_808 = (longlong *)CONCAT44(plStack_808._4_4_,(int)plStack_808 + 1);
        iVar5 = iVar5 + uVar9;
LAB_1418fee55:
        if (iVar5 < 0x14) {
          FUN_141228da4(alStack_658,0x48,10,&UNK_14189e780);
          goto LAB_1418fee7b;
        }
        FUN_141228da4(alStack_658,0x48,10,&UNK_14189e780);
        iVar8 = iStack_810;
        break;
      }
    }
LAB_1418fee7b:
    iVar8 = iStack_810;
  }
  lVar13 = _DAT_142e98bc8;
  if (0 < iVar8) {
    plVar17 = plVar15;
    if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
       (cVar4 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar4 != '\0')) {
      plVar17 = *(longlong **)(*(longlong *)(lVar13 + 0xe0) + 0x18);
    }
    plVar11 = plStack_788;
    if (((((char)plVar17[0x3c] == '\0') && ((*(byte *)(plVar17 + 0x51) & 4) == 0)) &&
        (plVar16 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar11 = plVar15, plVar17 = plStack_780,
        plVar16 != (longlong *)0x0)) &&
       (cVar4 = (**(code **)(*plVar16 + 0x48))(plVar16), plVar17 = plStack_780, cVar4 != '\0')) {
      plVar11 = (longlong *)plVar16[4];
    }
    plStack_780 = plVar17;
    plStack_788 = plVar11;
    puStack_848 = &UNK_14189e780;
    FUN_141228d34(alStack_338,0x48,10,&UNK_14189e750);
    FUN_14189bce0(auStack_368);
    FUN_1418fbb30(&plStack_788,auStack_368,iVar8);
    plVar15 = alStack_338;
    do {
      if ((((longlong *)*plVar15 != (longlong *)0x0) &&
          (cVar4 = (**(code **)(*(longlong *)*plVar15 + 0x48))(), cVar4 != '\0')) &&
         (((longlong *)plVar15[3] != (longlong *)0x0 &&
          ((cVar4 = (**(code **)(*(longlong *)plVar15[3] + 0x48))(), cVar4 != '\0' &&
           (0 < (int)plVar15[5])))))) {
        lVar18 = (longlong)(int)plStack_808 * 0x318 + lStack_7b8;
        FUN_141899a90(auStack_368,lVar18);
        lVar13 = puStack_7b0[8];
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (*(undefined4 **)(lVar13 + 8) == (undefined4 *)0x0) {
          uVar10 = 0x14000;
        }
        else {
          uVar10 = **(undefined4 **)(lVar13 + 8);
        }
        plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar10,1);
        if (plVar15 != (longlong *)0x0) {
          *plVar15 = lVar18;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        break;
      }
      plVar15 = plVar15 + 9;
    } while (plVar15 != alStack_68);
    FUN_141228da4(alStack_338,0x48,10,&UNK_14189e780);
  }
  if ((puVar3 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar3);
    FUN_140015180(0x1434c8668,puVar3);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puVar2 = puStack_730;
  if ((puStack_730 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar2);
    FUN_140015180(0x1434c8668,puVar2);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_868);
  return;
LAB_1418fed5b:
  plVar11 = plVar11 + 9;
  if (plVar11 == alStack_388) goto LAB_1418fee55;
  goto LAB_1418fed30;
}

