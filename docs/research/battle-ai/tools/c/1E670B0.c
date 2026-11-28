
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e670b0(char param_1)

{
  byte bVar1;
  longlong *plVar2;
  longlong lVar3;
  uint *puVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  int iVar8;
  longlong lVar9;
  undefined8 uVar10;
  longlong lVar11;
  int iVar12;
  longlong *plVar13;
  int *piVar14;
  byte bVar15;
  longlong lVar16;
  uint uVar17;
  undefined8 uStackX_10;
  longlong *plStackX_18;
  ulonglong in_stack_ffffffffffffff88;
  undefined *puStack_50;
  undefined8 uStack_48;
  undefined *puStack_40;
  uint *puStack_38;
  longlong *plVar18;
  
  lVar3 = _DAT_142e98bc8;
  lVar16 = _DAT_142e98bc8 + 0x1edea0;
  FUN_141388c90(0x142edbb60);
  FUN_141389140(0x142edbb60);
  FUN_141333210(*(undefined8 *)(_DAT_142e98bc8 + 0x1ebe00),lVar16);
  lVar11 = *(longlong *)
            ((ulonglong)*(byte *)(_DAT_142e98bc8 + 0x1ee030) * 0xa8 + 0x1edf10 + _DAT_142e98bc8);
  lVar9 = 0x70;
  if (*(byte *)(_DAT_142e98bc8 + 0x1ee030) == 0) {
    lVar9 = 0x118;
  }
  lVar9 = *(longlong *)(lVar9 + 0x1edea0 + _DAT_142e98bc8);
  plVar18 = (longlong *)0x0;
  plVar13 = plVar18;
  if (lVar9 != 0) {
    plVar13 = *(longlong **)(lVar9 + 0xc0);
  }
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (((((plVar2 != (longlong *)0x0) &&
        (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) && (plVar2[3] == lVar11)) &&
      ((plVar13 != (longlong *)0x0 &&
       (cVar5 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar5 != '\0')))) &&
     ((uVar7 = (short)plVar13[1] - 0x25f, uVar7 < 0x3a &&
      ((0x210000000000001U >> ((ulonglong)uVar7 & 0x3f) & 1) != 0)))) {
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed590) = 1;
  }
  FUN_141e4b0b0(lVar16,param_1);
  FUN_141e58890(param_1);
  puStack_40 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_38 = (uint *)0x0;
  }
  else {
    puStack_38 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar4 = puStack_38;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  uVar10 = FUN_141e57250(&puStack_40);
  FUN_141e51fe0();
  puStack_50 = &UNK_142578a30;
  uStack_48 = 0;
  FUN_140010d10(&puStack_50);
  uStackX_10 = 0;
  plStackX_18 = plVar18;
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar4 < _DAT_1434c8660)) {
      plStackX_18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar4 * 8);
    }
  }
  FUN_140030340(&puStack_50,&plStackX_18,&uStackX_10);
  FUN_141e52ab0(uVar10,&puStack_50);
  cVar5 = FUN_141c67f90();
  if (cVar5 == '\0') {
    FUN_141e50440(param_1);
    FUN_14130c860(lVar16);
    if (param_1 != '\0') {
      lVar9 = (ulonglong)*(byte *)(_DAT_142e98bc8 + 0x1ee030) * 0xa8;
      for (lVar11 = *(longlong *)(lVar9 + 0x1edec0 + _DAT_142e98bc8); plVar13 = plVar18,
          lVar11 != *(longlong *)(lVar9 + 0x1edec8 + _DAT_142e98bc8); lVar11 = lVar11 + 0x70) {
        if (*(char *)(lVar11 + 0x2a) == '\x02') {
          plVar13 = *(longlong **)(lVar11 + 8);
          break;
        }
      }
      plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      if ((plVar2 != (longlong *)0x0) && (plVar13 == plVar2)) {
        lVar11 = FUN_140685840();
        FUN_14179e360(plVar2,0xb,*(undefined4 *)(lVar11 + 0x3424),1,
                      in_stack_ffffffffffffff88 & 0xffffffffffffff00,0,0);
      }
    }
    FUN_141e4f690();
    FUN_141e4ef60(param_1);
    FUN_141e4e6d0(param_1);
    FUN_141e48630(lVar16);
    FUN_141e4c450(uVar10);
    if (*(char *)(lVar3 + 0x2169d9) == '\0') {
      FUN_141e4bea0();
      FUN_141e4bc40();
    }
    else if (*(char *)(_DAT_142e98bc8 + 0x2169d9) != '\0') {
      if (*(char *)(_DAT_142e98bc8 + 0x1ee030) == '\0') {
        FUN_141e46730();
      }
      else {
        for (lVar11 = *(longlong *)(_DAT_142e98bc8 + 0x1edec0); plVar13 = plVar18,
            lVar11 != *(longlong *)(_DAT_142e98bc8 + 0x1edec8); lVar11 = lVar11 + 0x70) {
          if (*(char *)(lVar11 + 0x2a) == '\x02') {
            plVar13 = *(longlong **)(lVar11 + 8);
            break;
          }
        }
        if ((plVar13 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar5 != '\0')) {
          FUN_141720240(&DAT_142c64650);
          _DAT_142c67198 = (undefined2)plVar13[1];
          _DAT_142c6719a = 0;
          uVar10 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x4288f0);
          FUN_1400af530(0,(short)plVar13[1],uVar10,0x45,plVar13,0);
        }
      }
    }
    FUN_141389340(0x142edbb60);
    lVar11 = _DAT_142e98bc8 + 0x1ee118;
    if (*(longlong *)(_DAT_142e98bc8 + 0x1ee120) != 0) {
      FUN_1400b3e80(lVar11,0,1);
      FUN_1400b4980(lVar11);
    }
    if (param_1 == '\0') {
      lVar11 = *(longlong *)
                ((ulonglong)*(byte *)(_DAT_142e98bc8 + 0x1ee030) * 0xa8 + 0x1edf10 + _DAT_142e98bc8)
      ;
      cVar5 = FUN_14147bd10(*(undefined1 *)(lVar11 + 8));
      if (cVar5 != '\0') {
        FUN_141389140(0x142edbb60);
        FUN_14147be40(*(undefined1 *)(lVar11 + 8),0);
      }
    }
    FUN_141e4b870();
    FUN_141e4b570();
    plVar13 = *(longlong **)(_DAT_142e98bc8 + 0x1edfb8);
    if ((plVar13 == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar5 == '\0')) {
      bVar15 = 0;
    }
    else {
      bVar15 = *(byte *)(plVar13 + 0x51) >> 2 & 1;
    }
    bVar6 = FUN_141e488c0(lVar16);
    if (bVar6 < 2) {
      bVar1 = *(byte *)(lVar3 + 0x1ee030);
      plVar13 = *(longlong **)(lVar3 + 0x1edfb0);
      if ((plVar13 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar5 != '\0')) {
        lVar16 = lVar16 + (ulonglong)bVar6 * 0xa8;
        FUN_1417ab740(*(undefined8 *)(lVar16 + 0x70));
        if (bVar1 == bVar6) {
          piVar14 = *(int **)(lVar16 + 0x20);
          if (piVar14 != *(int **)(lVar16 + 0x28)) {
            do {
              iVar12 = *piVar14 - *(int *)(*(longlong *)(piVar14 + 0xc) + 8);
              iVar8 = 0;
              if (-1 < iVar12) {
                iVar8 = iVar12;
              }
              uVar17 = (int)plVar18 + iVar8;
              plVar18 = (longlong *)(ulonglong)uVar17;
              piVar14 = piVar14 + 0x1c;
            } while (piVar14 != *(int **)(lVar16 + 0x28));
            if (0 < (int)uVar17) {
              uVar17 = (int)plVar13[0x1f] - uVar17;
              if (999999 < uVar17) {
                uVar17 = 999999;
              }
              *(uint *)(plVar13 + 0x1f) = uVar17;
            }
          }
        }
        else {
          FUN_1417a56a0(plVar13,1);
        }
      }
    }
    FUN_141e591b0(bVar15);
  }
  else {
    FUN_141389340(0x142edbb60);
  }
  if ((puVar4 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar4);
    FUN_140015180(0x1434c8668,puVar4);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

