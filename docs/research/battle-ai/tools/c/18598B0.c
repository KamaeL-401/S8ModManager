
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418598b0(longlong *param_1,longlong *param_2,longlong param_3,int *param_4)

{
  byte bVar1;
  int iVar2;
  code *pcVar3;
  char cVar4;
  undefined1 uVar5;
  char cVar6;
  uint uVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  longlong *plVar11;
  int iVar12;
  int iVar13;
  bool bVar14;
  bool bVar15;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  cVar4 = (**(code **)(*param_1 + 0x48))();
  if (cVar4 == '\0') {
    return;
  }
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar4 == '\0') {
    return;
  }
  if (*(char *)(param_3 + 0xe) == '\x19') {
    return;
  }
  iVar12 = 0;
  if (*(char *)((longlong)param_2 + 0x81) == '\b') {
    if (*(char *)((longlong)param_2 + 0x82) == '\x03') {
      lVar8 = FUN_140685840();
      iVar12 = *(int *)(lVar8 + 0x215c);
    }
    else if (*(char *)((longlong)param_2 + 0x82) == '\x02') {
      lVar8 = FUN_140685840();
      iVar12 = *(int *)(lVar8 + 0x2160);
    }
    cVar4 = FUN_1416fb280(param_3,param_2);
    if (cVar4 != '\0') {
      lVar8 = FUN_140685840();
      iVar12 = iVar12 + *(int *)(lVar8 + 0x2164);
    }
    bVar1 = *(byte *)(param_3 + 0x26);
    lVar8 = FUN_140685840();
    lVar9 = FUN_140685840();
    iVar12 = iVar12 + (int)(*(int *)(lVar8 + 0x2168) * (uint)bVar1) / *(int *)(lVar9 + 0x216c);
    lVar8 = FUN_140685840();
    if (iVar12 < *(int *)(lVar8 + 0x21c0)) {
      *param_4 = 3;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    if ((*(int *)(lVar8 + 0x21c0) <= iVar12) &&
       (lVar8 = FUN_140685840(), iVar12 < *(int *)(lVar8 + 0x21c4))) {
      *param_4 = 2;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    iVar13 = *(int *)(lVar8 + 0x21c4);
    bVar15 = SBORROW4(iVar13,iVar12);
    iVar2 = iVar13 - iVar12;
    bVar14 = iVar13 == iVar12;
  }
  else {
    iVar13 = 0;
    if (((longlong *)param_1[3] != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), iVar13 = iVar12, cVar4 != '\0')) {
      lVar8 = param_1[3];
      lVar9 = param_2[3];
      lVar10 = FUN_140685840();
      if (lVar8 == lVar9) {
        iVar13 = *(int *)(lVar10 + 0x2170);
      }
      else {
        iVar13 = *(int *)(lVar10 + 0x2174);
      }
    }
    if (((param_1 == param_2) || (cVar4 = (**(code **)(*param_1 + 0x48))(param_1), cVar4 == '\0'))
       || (cVar4 = (**(code **)(*param_2 + 0x48))(param_2), cVar4 == '\0')) {
      cVar4 = -100;
    }
    else {
      uVar5 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)param_1[1],(short)param_2[1]);
      cVar4 = FUN_1417b0ab0(uVar5);
    }
    cVar6 = *(char *)((longlong)param_2 + 0x82);
    if (cVar6 == '\x03') {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x2178);
    }
    else if (cVar6 == '\x02') {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x217c);
    }
    else if ((cVar6 == '\x01') && (lVar8 = FUN_140685840(), cVar4 < *(char *)(lVar8 + 0x218c))) {
      bVar1 = *(byte *)((longlong)param_2 + 0x83);
      lVar8 = FUN_140685840();
      if ((bVar1 & 0x1f) == 0) {
        iVar13 = iVar13 + *(int *)(lVar8 + 0x2184);
      }
      else {
        iVar13 = iVar13 + *(int *)(lVar8 + 0x2180);
      }
    }
    else if ((*(char *)((longlong)param_2 + 0x82) == '\x01') &&
            (lVar8 = FUN_140685840(), *(char *)(lVar8 + 0x218c) <= cVar4)) {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x2188);
    }
    cVar4 = FUN_1416fb280(param_3,param_2);
    if (cVar4 != '\0') {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x2190);
    }
    cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
    if (((cVar4 != '\0') && (cVar4 = (**(code **)(*param_2 + 0x48))(param_2), cVar4 != '\0')) &&
       ((cVar4 = (**(code **)(*param_1 + 0x48))(param_1), cVar4 != '\0' &&
        ((cVar4 = (**(code **)(*param_2 + 0x48))(param_2), cVar4 != '\0' &&
         (uVar7 = FUN_1416c7c70(_DAT_142e98bc8,param_1,param_2), uVar7 < 3000)))))) {
      if (2999 < (ulonglong)uVar7) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x57ae38 + (ulonglong)uVar7 * 8);
      if (((plVar11 != (longlong *)0x0) &&
          (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) &&
         ((((longlong *)plVar11[2] == param_1 && ((longlong *)plVar11[3] == param_2)) ||
          (((longlong *)plVar11[2] == param_2 && ((longlong *)plVar11[3] == param_1)))))) {
        lVar8 = plVar11[1];
        (**(code **)(*plVar11 + 0x48))(plVar11);
        if ((char)lVar8 == '\x01') {
          lVar8 = FUN_140685840();
          iVar13 = iVar13 + *(int *)(lVar8 + 0x2194);
        }
        else if ((char)lVar8 == '\x05') {
          lVar8 = FUN_140685840();
          iVar13 = iVar13 + *(int *)(lVar8 + 0x2198);
        }
      }
    }
    cVar4 = '\0';
    cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
    if ((((cVar6 != '\0') && (cVar6 = (**(code **)(*param_2 + 0x48))(param_2), cVar6 != '\0')) &&
        (plVar11 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_1,param_2),
        plVar11 != (longlong *)0x0)) &&
       ((cVar6 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar6 != '\0' &&
        ((*(byte *)((longlong)plVar11 + 0x19) & 1) == 0)))) {
      cVar4 = (char)plVar11[3];
    }
    if (cVar4 == '\x01') {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x21a4);
    }
    else if (cVar4 == '\x02') {
      lVar8 = FUN_140685840();
      iVar13 = iVar13 + *(int *)(lVar8 + 0x21a0);
    }
    bVar1 = *(byte *)(param_3 + 0x26);
    lVar8 = FUN_140685840();
    lVar9 = FUN_140685840();
    iVar13 = iVar13 + (int)(*(int *)(lVar8 + 0x21a8) * (uint)bVar1) / *(int *)(lVar9 + 0x21ac);
    lVar8 = FUN_140685840();
    if (iVar13 < *(int *)(lVar8 + 0x21b0)) {
      *param_4 = 5;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    if ((*(int *)(lVar8 + 0x21b0) <= iVar13) &&
       (lVar8 = FUN_140685840(), iVar13 < *(int *)(lVar8 + 0x21b4))) {
      *param_4 = 4;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    if ((*(int *)(lVar8 + 0x21b4) <= iVar13) &&
       (lVar8 = FUN_140685840(), iVar13 < *(int *)(lVar8 + 0x21b8))) {
      *param_4 = 3;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    if ((*(int *)(lVar8 + 0x21b8) <= iVar13) &&
       (lVar8 = FUN_140685840(), iVar13 < *(int *)(lVar8 + 0x21bc))) {
      *param_4 = 2;
      goto LAB_141859d04;
    }
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21bc);
    bVar15 = SBORROW4(iVar12,iVar13);
    iVar2 = iVar12 - iVar13;
    bVar14 = iVar12 == iVar13;
  }
  if (bVar14 || bVar15 != iVar2 < 0) {
    *param_4 = 1;
  }
LAB_141859d04:
  iVar12 = *param_4;
  if (iVar12 == 1) {
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21d8);
  }
  else if (iVar12 == 2) {
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21d4);
  }
  else if (iVar12 == 3) {
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21d0);
  }
  else if (iVar12 == 4) {
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21cc);
  }
  else {
    if (iVar12 != 5) {
      return;
    }
    lVar8 = FUN_140685840();
    iVar12 = *(int *)(lVar8 + 0x21c8);
  }
  param_4[1] = iVar12;
  return;
}

