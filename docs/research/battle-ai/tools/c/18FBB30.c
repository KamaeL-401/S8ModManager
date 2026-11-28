
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418fbb30(longlong *param_1,undefined8 *param_2,int param_3)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined **ppuVar4;
  char cVar5;
  char cVar6;
  uint uVar7;
  int iVar8;
  undefined **ppuVar9;
  longlong *plVar10;
  undefined **ppuVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  longlong lVar14;
  longlong lVar15;
  undefined **ppuVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  longlong *plVar19;
  longlong *plVar20;
  longlong *plVar21;
  undefined8 *puVar22;
  undefined1 uVar23;
  int iVar24;
  longlong *plVar25;
  bool bVar26;
  bool bVar27;
  longlong *plStackX_8;
  undefined8 *puStackX_10;
  int iStackX_18;
  longlong *plStackX_20;
  undefined **ppuVar28;
  undefined **ppuVar29;
  undefined *puVar30;
  undefined **ppuStack_190;
  undefined *puStack_188;
  undefined4 *puStack_180;
  longlong lStack_178;
  undefined **ppuStack_170;
  undefined *puStack_168;
  undefined4 *puStack_160;
  undefined **ppuStack_158;
  undefined **ppuStack_150;
  undefined8 uStack_148;
  ulonglong uStack_140;
  longlong *plStack_128;
  longlong alStack_120 [4];
  undefined8 uStack_100;
  undefined4 uStack_f8;
  undefined2 uStack_f4;
  undefined1 uStack_f2;
  undefined4 uStack_f0;
  undefined1 uStack_ec;
  undefined *apuStack_d8 [2];
  undefined1 auStack_c8 [8];
  undefined4 *puStack_c0;
  undefined8 uStack_b8;
  undefined1 auStack_b0 [24];
  undefined1 auStack_98 [88];
  
  uStack_b8 = 0xfffffffffffffffe;
  if ((longlong *)param_1[2] == (longlong *)0x0) {
    return;
  }
  puStackX_10 = param_2;
  iStackX_18 = param_3;
  cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((longlong *)param_1[7] == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*(longlong *)param_1[7] + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if ((int)param_1[6] == 0) {
    return;
  }
  if ((longlong *)param_1[4] == (longlong *)0x0) {
    bVar27 = false;
  }
  else {
    cVar5 = (**(code **)(*(longlong *)param_1[4] + 0x48))();
    bVar27 = cVar5 != '\0';
  }
  if ((longlong *)param_1[5] == (longlong *)0x0) {
    bVar26 = false;
  }
  else {
    cVar5 = (**(code **)(*(longlong *)param_1[5] + 0x48))();
    bVar26 = cVar5 != '\0';
  }
  if (bVar27 == bVar26) {
    return;
  }
  if (((((longlong *)*param_1 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*(longlong *)*param_1 + 0x48))(), cVar5 != '\0')) &&
      ((longlong *)param_1[1] != (longlong *)0x0)) &&
     (cVar5 = (**(code **)(*(longlong *)param_1[1] + 0x48))(), cVar5 != '\0')) {
    return;
  }
  if (((longlong *)*param_1 == (longlong *)0x0) ||
     (cVar5 = (**(code **)(*(longlong *)*param_1 + 0x48))(), cVar5 == '\0')) {
    if ((longlong *)param_1[1] == (longlong *)0x0) {
      return;
    }
    cVar5 = (**(code **)(*(longlong *)param_1[1] + 0x48))();
    if (cVar5 == '\0') {
      return;
    }
  }
  if ((((longlong *)param_1[1] != (longlong *)0x0) &&
      (cVar5 = (**(code **)(*(longlong *)param_1[1] + 0x48))(), cVar5 != '\0')) &&
     ((*(char *)(param_1[1] + 0x1e0) == '\0' && ((*(byte *)(param_1[1] + 0x288) & 4) == 0)))) {
    return;
  }
  FUN_14189bce0(param_2);
  uVar1 = *(uint *)(param_1 + 6);
  plStackX_20 = (longlong *)param_1[4];
  plVar20 = (longlong *)param_1[5];
  plVar2 = (longlong *)param_1[2];
  plVar3 = (longlong *)param_1[3];
  plStack_128 = plVar3;
  if (((plVar3 == (longlong *)0x0) || (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 == '\0')
      ) || (((char)plVar3[0x3c] == '\0' && ((*(byte *)(plVar3 + 0x51) & 4) == 0)))) {
    cVar5 = '\0';
  }
  else {
    cVar5 = '\x01';
  }
  plStackX_8 = (longlong *)CONCAT71(plStackX_8._1_7_,cVar5);
  if (((plVar20 == (longlong *)0x0) ||
      (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 == '\0')) ||
     (((char)plVar20[0x3c] == '\0' && ((*(byte *)(plVar20 + 0x51) & 4) == 0)))) {
    bVar27 = false;
  }
  else {
    bVar27 = true;
  }
  plVar3 = (longlong *)param_1[7];
  ppuVar29 = (undefined **)*param_1;
  ppuVar9 = (undefined **)param_1[1];
  ppuStack_170 = ppuVar29;
  if (ppuVar29 == (undefined **)0x0) {
LAB_1418fbd37:
    plVar10 = (longlong *)0x0;
    if ((ppuVar9 != (undefined **)0x0) &&
       (cVar6 = (**(code **)(*ppuVar9 + 0x48))(ppuVar9), cVar6 != '\0')) {
      plVar10 = (longlong *)ppuVar9[0x18];
    }
  }
  else {
    cVar6 = (**(code **)(*ppuVar29 + 0x48))(ppuVar29);
    if (cVar6 != '\0') {
      ppuVar9 = (undefined **)FUN_1417121d0(ppuVar29);
    }
    cVar6 = (**(code **)(*ppuVar29 + 0x48))(ppuVar29);
    if (cVar6 == '\0') goto LAB_1418fbd37;
    plVar10 = (longlong *)ppuVar29[0x13];
  }
  FUN_1400e5620(auStack_c8);
  plVar25 = plStackX_20;
  lStack_178 = param_1[8];
  apuStack_d8[0] = (undefined *)param_1[9];
  ppuStack_190 = (undefined **)0x0;
  ppuStack_158 = (undefined **)0x0;
  ppuStack_150 = (undefined **)0x0;
  uStack_148 = 0;
  uStack_140 = 0;
  if (uVar1 == 2) {
    if (bVar27) goto LAB_1418fc69c;
    ppuStack_190 = (undefined **)FUN_1417121d0(plStackX_20);
    plVar19 = plVar2;
    if (cVar5 != '\0') {
      plVar19 = (longlong *)0x0;
    }
    plVar21 = (longlong *)0x0;
    if ((char)plStackX_8 != '\0') {
      plVar21 = plStack_128;
    }
  }
  else if (uVar1 == 4) {
    if (cVar5 != '\0') goto LAB_1418fc69c;
    ppuStack_190 = (undefined **)FUN_1417121d0(plVar2);
    plVar19 = plStackX_20;
    if (bVar27) {
      plVar19 = (longlong *)0x0;
    }
    plVar21 = (longlong *)0x0;
    plVar25 = plVar2;
    if (bVar27) {
      plVar21 = plVar20;
    }
  }
  else {
    plVar19 = (longlong *)0x0;
    plVar21 = (longlong *)0x0;
    plVar25 = (longlong *)0x0;
  }
  if (ppuStack_190 == ppuVar9) {
    uVar7 = 0;
  }
  else {
    uVar7 = FUN_14194cce0(ppuStack_190);
  }
  ppuVar4 = ppuStack_170;
  ppuVar28 = ppuStack_170;
  ppuVar29 = ppuVar9;
  lVar14 = lStack_178;
  puVar30 = apuStack_d8[0];
  cVar5 = FUN_1418f6760(plVar2,plStack_128,plVar3,plVar10,ppuStack_170,ppuVar9,ppuStack_190,
                        lStack_178,apuStack_d8[0],uVar1,uVar7);
  uVar18 = (undefined4)((ulonglong)lVar14 >> 0x20);
  plStackX_8 = (longlong *)CONCAT71(plStackX_8._1_7_,cVar5);
  puVar22 = puStackX_10;
  if (cVar5 != '\0') {
    if ((((ppuVar4 == (undefined **)0x0) ||
         (cVar5 = (**(code **)(*ppuVar4 + 0x48))(ppuVar4), ppuVar11 = ppuVar4,
         ppuVar16 = ppuStack_150, cVar5 == '\0')) &&
        (ppuVar11 = ppuStack_158, ppuVar16 = ppuStack_150, ppuVar9 != (undefined **)0x0)) &&
       (cVar5 = (**(code **)(*ppuVar9 + 0x48))(ppuVar9), ppuVar11 = ppuStack_158,
       ppuVar16 = ppuStack_150, cVar5 != '\0')) {
      ppuVar16 = ppuVar9;
    }
    puVar22 = puStackX_10;
    *puStackX_10 = ppuVar11;
    puStackX_10[1] = ppuVar16;
    puStackX_10[2] = plVar19;
    puStackX_10[3] = plVar21;
    func_0x000141899d10(puStackX_10,uVar1);
    puVar22[5] = plVar25;
    FUN_141899e30();
    FUN_14189b9d0(puVar22);
    uVar12 = FUN_1400e5620(auStack_b0,auStack_c8);
    iVar8 = iStackX_18;
    FUN_141462cc0(uVar12,puVar22,0,iStackX_18);
    if (plVar10 == (longlong *)0x0) {
      cVar5 = (char)plStackX_8;
LAB_1418fc366:
      cVar6 = FUN_141899380(puVar22);
      lVar14 = lStack_178;
      if (cVar6 != '\0') {
        ppuVar28 = (undefined **)(ulonglong)uVar1;
        ppuVar29 = ppuStack_190;
        cVar6 = FUN_1418fc720(plVar10,plVar2,plStack_128,2,ppuVar28,ppuStack_190,lStack_178,0);
        if (cVar6 == '\0') {
          FUN_141899670(puVar22);
        }
      }
    }
    else {
      cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10);
      if ((cVar5 == '\0') || (plVar10 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        cVar5 = (char)plStackX_8;
      }
      else {
        iVar24 = 5;
        if (iVar8 != -1) {
          iVar24 = iVar8;
        }
        puStack_168 = &UNK_14258bfe8;
        puStack_160 = (undefined4 *)0x0;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_160 = (undefined4 *)0x0;
        }
        else {
          puStack_160 = (undefined4 *)FUN_140011170(0x1434c8668);
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        puStack_188 = &UNK_14258bfa8;
        puStack_180 = (undefined4 *)0x0;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_180 = (undefined4 *)0x0;
        }
        else {
          puStack_180 = (undefined4 *)FUN_140011170(0x1434c8668);
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        plStackX_20 = (longlong *)((ulonglong)plStackX_20 & 0xffffffffffffff00);
        ppuStack_170 = apuStack_d8;
        uVar12 = FUN_14001c6e0(apuStack_d8,&puStack_188);
        uVar13 = FUN_1400e5620(&ppuStack_158,auStack_c8);
        ppuVar29 = &puStack_188;
        ppuVar28 = &puStack_168;
        FUN_1405e8f40(auStack_98,puVar22,uVar13,uVar12,ppuVar28,ppuVar29,&plStackX_20,
                      CONCAT44(uVar18,iVar24),(ulonglong)puVar30 & 0xffffffffffffff00,1,1);
        do {
          while( true ) {
            while( true ) {
              uVar12 = FUN_1405ea270(alStack_120,auStack_98);
              iVar8 = FUN_141431570(uVar12);
              if (iVar8 != 0) {
                cVar5 = (char)plStackX_8;
                goto LAB_1418fc1e9;
              }
              FUN_141720240(&DAT_142c64650);
              uVar18 = (undefined4)((ulonglong)ppuVar28 >> 0x20);
              cVar5 = FUN_141339a40(1);
              if (cVar5 == '\0') break;
              uVar12 = FUN_14171cec0(&DAT_142c64650,0xeb46);
              ppuVar29 = (undefined **)((ulonglong)ppuVar29 & 0xffffffffffffff00);
              ppuVar28 = (undefined **)CONCAT44(uVar18,0x7fffffff);
              iVar8 = FUN_140016710(uVar12,0x4d0,0x4ac,0,ppuVar28,ppuVar29);
              if (iVar8 != 0) {
                FUN_1418f5170(plVar2,plVar3);
                goto LAB_1418fc113;
              }
            }
            if (((plVar3 != (longlong *)0x0) &&
                (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
               ((plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0) &&
                ((cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0' &&
                 (plVar10 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))))) break;
            uVar12 = FUN_14171cec0(&DAT_142c64650,0xeb17);
            ppuVar29 = (undefined **)((ulonglong)ppuVar29 & 0xffffffffffffff00);
            ppuVar28 = (undefined **)CONCAT44(uVar18,0x7fffffff);
            iVar8 = FUN_140016710(uVar12,0x4d0,0x4ac,0,ppuVar28,ppuVar29);
            if (iVar8 != 0) {
              FUN_1418f5170(plVar2,plVar3);
              cVar5 = '\0';
              goto LAB_1418fc1e9;
            }
          }
          uVar12 = FUN_14171cec0(&DAT_142c64650,0xeb46);
          ppuVar29 = (undefined **)((ulonglong)ppuVar29 & 0xffffffffffffff00);
          ppuVar28 = (undefined **)CONCAT44(uVar18,0x7fffffff);
          iVar8 = FUN_140016710(uVar12,0x4d0,0x4ac,0,ppuVar28,ppuVar29);
        } while (iVar8 == 0);
LAB_1418fc113:
        cVar5 = '\0';
LAB_1418fc1e9:
        FUN_1400eb200(auStack_98);
        puStack_188 = &UNK_14258bfa8;
        uVar18 = 0x14000;
        if ((puStack_180 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_180 == (undefined4 *)0x0) {
            uVar17 = 0x14000;
          }
          else {
            uVar17 = *puStack_180;
          }
          FUN_140015010(0x1434c8620,uVar17);
          FUN_140015180(0x1434c8668,puStack_180);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puStack_180 = (undefined4 *)0x0;
        puStack_168 = &UNK_14258bfe8;
        if ((puStack_160 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_160 != (undefined4 *)0x0) {
            uVar18 = *puStack_160;
          }
          FUN_140015010(0x1434c8620,uVar18);
          FUN_140015180(0x1434c8668,puStack_160);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puStack_160 = (undefined4 *)0x0;
      }
      cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10);
      if ((cVar6 == '\0') || (lVar14 = lStack_178, plVar10 != *(longlong **)(_DAT_142e98bc8 + 0xe0))
         ) goto LAB_1418fc366;
    }
    if (cVar5 != '\0') {
      if ((byte)(*(char *)(plVar10[2] + 8) - 8U) < 2) {
        func_0x0001416fce90(ppuVar9);
      }
      else {
        ppuStack_158 = (undefined **)(ulonglong)uVar7;
        ppuStack_150 = (undefined **)((ulonglong)ppuStack_150 & 0xffffffffffffff00);
        uStack_148 = 0;
        uStack_140 = uStack_140 & 0xffffffffffffff00;
        FUN_141785b60(ppuVar4,&ppuStack_158);
      }
      ppuStack_158 = (undefined **)(ulonglong)-uVar7;
      ppuStack_150 = (undefined **)((ulonglong)ppuStack_150 & 0xffffffffffffff00);
      uStack_148 = 0;
      uStack_140 = uStack_140 & 0xffffffffffffff00;
      FUN_141785b60(*(undefined8 *)(lVar14 + 0x20),&ppuStack_158);
      goto LAB_1418fc69c;
    }
  }
  if (*(char *)(ppuVar9 + 0x3c) == '\0') {
    if ((((((ulonglong)ppuVar9[0x51] & 4) == 0) && (plVar3 != (longlong *)0x0)) &&
        (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
       ((plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0) && (plVar10 != plVar3)))) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c6719a = (undefined2)plVar3[1];
      _DAT_142c67198 = (undefined2)plVar10[1];
      _DAT_142c6719c = 0;
      _DAT_142c671a0 = 0;
      uVar12 = FUN_14171cec0(&DAT_142c64650,0xeaf3);
      FUN_14000fd60(uVar12,0,0);
    }
    else if ((*(char *)(ppuVar9 + 0x3c) != '\0') || (((ulonglong)ppuVar9[0x51] & 4) != 0))
    goto LAB_1418fc4a3;
  }
  else {
LAB_1418fc4a3:
    if ((((plVar3 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
        (plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) && (plVar10 != plVar3)) {
      FUN_141720240(&DAT_142c64650);
      DAT_142c671ac = *(undefined1 *)(ppuVar9 + 1);
      _DAT_142c67198 = (undefined2)plVar3[1];
      uVar12 = FUN_14171cec0(&DAT_142c64650,0xeaf4);
      FUN_14000fd60(uVar12,0,0);
    }
  }
  cVar5 = FUN_141339a40(1);
  if (cVar5 == '\0') {
    uVar23 = 0;
    if ((((plVar3 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) &&
        (plVar3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
       (((plVar10 != (longlong *)0x0 &&
         (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0')) &&
        (plVar10 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
      uVar23 = 1;
    }
    if (*(char *)(ppuStack_190 + 1) != *(char *)(ppuVar9 + 1)) {
      lVar14 = FUN_140685840();
      FUN_141773630(ppuStack_190,ppuVar9,*(undefined4 *)(lVar14 + 0x3fc),uVar23,ppuVar28,
                    (ulonglong)ppuVar29 & 0xffffffffffffff00);
    }
    if (plVar3 != plVar10) {
      if ((plVar10 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 == '\0')) {
        bVar27 = false;
      }
      else {
        bVar27 = plVar10 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
      }
      plVar20 = plVar3;
      if (bVar27) {
        plVar20 = plVar10;
      }
      plStackX_8 = plVar3;
      if (plVar20 == plVar3) {
        plStackX_8 = plVar10;
      }
      alStack_120[0] = 0;
      alStack_120[2] = 0;
      alStack_120[3] = _DAT_1427b2810;
      uStack_100 = _UNK_1427b2818;
      uStack_f8 = 0x10000;
      uStack_f4 = 0;
      uStack_f2 = 0;
      uStack_f0 = 0;
      uStack_ec = 0;
      alStack_120[1] = 0;
      FUN_140033f50(alStack_120,0,&plStackX_8);
      alStack_120[3] = _DAT_1427b2330;
      uStack_100 = _UNK_1427b2338;
      uStack_f8._0_2_ = CONCAT11(uVar23,1);
      ppuStack_158 = (undefined **)0x0;
      ppuStack_150 = (undefined **)0x0;
      uStack_148 = 0;
      FUN_1417ace20(alStack_120,plVar20,&ppuStack_158,0,0);
      ppuVar29 = ppuStack_158;
      if (ppuStack_158 != (undefined **)0x0) {
        lVar14 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),ppuVar29)
        ;
      }
      lVar14 = alStack_120[0];
      if (alStack_120[0] != 0) {
        lVar15 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar15 + 0x28) + 0x58))(*(longlong **)(lVar15 + 0x28),lVar14);
      }
    }
  }
  FUN_14189d4c0(puVar22);
LAB_1418fc69c:
  if ((puStack_c0 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puStack_c0);
    FUN_140015180(0x1434c8668,puStack_c0);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

