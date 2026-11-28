
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141600e60(longlong *param_1)

{
  uint uVar1;
  double dVar2;
  int iVar3;
  longlong lVar4;
  undefined1 uVar5;
  undefined8 uVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  longlong *plVar10;
  double dVar11;
  double dVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  undefined8 uStackX_8;
  undefined4 uVar18;
  float fStack_1d8;
  float fStack_1d4;
  float fStack_1d0;
  float fStack_1cc;
  undefined1 auStack_1c8 [240];
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  
  FUN_141edf340();
  if (9 < *(uint *)(param_1 + 0x52)) {
                    /* WARNING: Could not recover jumptable at 0x000141600e94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x108))(param_1,0);
    return;
  }
  if (param_1[0x3c] != 0) {
    *(undefined1 *)(param_1[0x3c] + 0x2b3) = 0;
  }
  lVar4 = FUN_14000f0b0();
  plVar10 = *(longlong **)(lVar4 + 0x20);
  plVar7 = plVar10 + *(longlong *)(lVar4 + 0x10);
  while( true ) {
    if (plVar10 == plVar7) {
      return;
    }
    lVar4 = *plVar10;
    iVar3 = FUN_141f3ae00(lVar4 + 0x71,&UNK_142001d00);
    if (iVar3 == 0) break;
    plVar10 = plVar10 + 1;
  }
  if (lVar4 == 0) {
    return;
  }
  lVar9 = lVar4 + 0xb10;
  plVar7 = (longlong *)0x0;
  plVar10 = plVar7;
  if (*(longlong *)(_DAT_142e9a748 + 0x30) != 0) {
    if (*(longlong *)(_DAT_142e99c98 + 400) == 0) {
      plVar10 = (longlong *)0x0;
    }
    else {
      plVar10 = *(longlong **)(*(longlong *)(_DAT_142e9a748 + 0x30) + 0x20);
    }
  }
  if ((lVar9 != 0) && (plVar10 != (longlong *)0x0)) {
    iVar3 = *(int *)(lVar4 + 0xb74);
    if (iVar3 == -1) {
      if (*(int *)(lVar4 + 0xae8) == 0) {
        iVar3 = FUN_141ede760(param_1);
        uVar18 = 1;
        *(bool *)((longlong)param_1 + 0x29d) = iVar3 == 0;
        FUN_1416b04b0(lVar9,(int)param_1[0x52],&fStack_1d8);
        (**(code **)(*plVar10 + 0x450))(plVar10,auStack_1c8);
        fVar13 = fStack_bc * fStack_1d4 + fStack_cc * fStack_1d8 + fStack_ac * fStack_1d0 +
                 fStack_9c * fStack_1cc;
        fVar17 = _DAT_142756574 / fVar13;
        fVar16 = (fStack_d8 * fStack_1d8 + fStack_c8 * fStack_1d4 + fStack_b8 * fStack_1d0 +
                 fStack_a8 * fStack_1cc) * fVar17;
        fVar14 = (fStack_d4 * fStack_1d8 + fStack_c4 * fStack_1d4 + fStack_b4 * fStack_1d0 +
                 fStack_a4 * fStack_1cc) * fVar17;
        fVar15 = (fStack_d0 * fStack_1d8 + fStack_c0 * fStack_1d4 + fStack_b0 * fStack_1d0 +
                 fStack_a0 * fStack_1cc) * fVar17;
        fVar17 = fVar17 * fVar13;
        if (((((fVar16 <= _DAT_1427ab1e8) || (_DAT_142756574 <= fVar16)) ||
             (fVar14 <= _DAT_1427ab1e8)) || ((_DAT_142756574 <= fVar14 || (fVar15 <= 0.0)))) ||
           (_DAT_142756574 <= fVar15)) {
          FUN_141ede560(param_1,0,fStack_1d8,fStack_1cc,uVar18);
          return;
        }
        fVar13 = fVar14 * _DAT_142e99cb0 + fVar16 * _DAT_142e99ca0 + fVar15 * _DAT_142e99cc0 +
                 fVar17 * _DAT_142e99cd0;
        fVar14 = fVar14 * _DAT_142e99cb4 + fVar16 * _DAT_142e99ca4 + fVar15 * _DAT_142e99cc4 +
                 fVar17 * _DAT_142e99cd4;
        if ((_DAT_142ea6880 != 0) && (lVar4 = *(longlong *)(_DAT_142ea6880 + 0x30e8), lVar4 != 0)) {
          fVar13 = (fVar13 * _DAT_1427aae18) / (float)*(int *)(lVar4 + 0x50);
          fVar14 = (fVar14 * _DAT_1427aadec) / (float)*(int *)(lVar4 + 0x54);
        }
        if (*(char *)((longlong)param_1 + 0x294) == '\n') {
          fVar13 = fVar13 - (float)(int)param_1[5];
        }
        (**(code **)(*param_1 + 0x88))
                  (param_1,fVar13 - (float)((int)param_1[5] / 2),
                   fVar14 - (float)(int)((ulonglong)param_1[5] >> 0x20));
      }
      else if ((int)param_1[0x52] == -1) goto LAB_14160100b;
      uVar6 = 1;
    }
    else {
      if ((*(uint *)(param_1[0x3c] + 0x40) & 0x180) == 0) {
        iVar3 = -1;
      }
      if (iVar3 == (int)param_1[0x52]) {
        FUN_141ede560(param_1,(int)param_1[0x53]);
        if (param_1[0x3c] != 0) {
          FUN_1416045f0();
          FUN_1415fff80(param_1);
          *(undefined1 *)(param_1[0x3c] + 0x2b3) = 1;
        }
        goto LAB_14160100b;
      }
      uVar6 = 0;
    }
    FUN_141600700(param_1,uVar6);
  }
LAB_14160100b:
  if ((int)param_1[0x51] == 1) {
    iVar3 = FUN_141ed1040(param_1 + 0x15,_DAT_142115ab0);
    if (iVar3 == 0) {
      *(undefined4 *)(param_1 + 0x51) = 0;
    }
  }
  else if (((int)param_1[0x51] == 3) &&
          (iVar3 = FUN_141ed1040(param_1 + 0x15,_DAT_142115ab8), iVar3 == 0)) {
    if (-1 < *(int *)((longlong)param_1 + 0x28c)) {
      FUN_141d174b0(param_1 + 0x28,*(int *)((longlong)param_1 + 0x28c),0);
    }
    *(undefined4 *)(param_1 + 0x51) = 2;
  }
  if (*(char *)((longlong)param_1 + 0x2a9) != '\0') {
    uStackX_8 = 0;
    dVar11 = (double)FUN_141efd770(param_1[0x54],&uStackX_8);
    dVar2 = _DAT_1427aa930;
    if ((char)param_1[0x55] == '\0') {
      if (dVar11 < _DAT_1427aa930) {
        dVar12 = _DAT_1427aab18 - (dVar11 * _DAT_1427aab18) / _DAT_1427aa930;
LAB_1416013aa:
        uVar5 = (undefined1)(int)dVar12;
      }
      else {
        uVar5 = 0;
      }
LAB_1416013ae:
      (**(code **)(*param_1 + 0xd8))(param_1,uVar5);
      if (dVar2 <= dVar11) {
        *(undefined1 *)((longlong)param_1 + 0x2a9) = 0;
      }
    }
    else if (_DAT_1427aa968 < dVar11) {
      dVar11 = dVar11 + _DAT_1427ab220;
      if (dVar11 < _DAT_1427aa930) {
        dVar12 = (dVar11 * _DAT_1427aab18) / _DAT_1427aa930;
        goto LAB_1416013aa;
      }
      uVar5 = 0xff;
      goto LAB_1416013ae;
    }
    if (*(char *)((longlong)param_1 + 0x2a9) != '\0') {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xfffeffff;
      if (((uint *)param_1[0xd] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar1 = *(uint *)param_1[0xd];
        if ((_DAT_1434c8630 != 0) && (plVar7 = (longlong *)0x0, uVar1 < _DAT_1434c8660)) {
          plVar7 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
        }
      }
      for (; plVar7 != (longlong *)0x0; plVar7 = (longlong *)plVar7[1]) {
        (**(code **)(*(longlong *)*plVar7 + 0x128))((longlong *)*plVar7,0,1);
      }
      goto LAB_1416014e5;
    }
  }
  lVar4 = FUN_14000f0b0();
  plVar8 = *(longlong **)(lVar4 + 0x20);
  plVar10 = plVar8 + *(longlong *)(lVar4 + 0x10);
  for (; plVar8 != plVar10; plVar8 = plVar8 + 1) {
    lVar4 = *plVar8;
    iVar3 = FUN_141f3ae00(lVar4 + 0x71,&UNK_142001ce0);
    if (iVar3 == 0) {
      if ((lVar4 != 0) && (*(char *)(*(longlong *)(lVar4 + 0x478) + 0x10b) != '\0')) {
        *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x10000;
        if (((uint *)param_1[0xd] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar1 = *(uint *)param_1[0xd];
          if ((_DAT_1434c8630 != 0) && (plVar7 = (longlong *)0x0, uVar1 < _DAT_1434c8660)) {
            plVar7 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
        }
        for (; plVar7 != (longlong *)0x0; plVar7 = (longlong *)plVar7[1]) {
          (**(code **)(*(longlong *)*plVar7 + 0x128))((longlong *)*plVar7,1,1);
        }
      }
      break;
    }
  }
LAB_1416014e5:
  lVar4 = param_1[0x3b];
  iVar3 = FUN_141ed1040(lVar4 + 0xa8,_DAT_142115b10);
  if (iVar3 != 0) {
    return;
  }
  iVar3 = FUN_141ed1040(lVar4 + 0xa8,_DAT_142115b08);
  if (iVar3 != 0) {
    return;
  }
  (**(code **)(*(longlong *)param_1[0x3c] + 0x110))((longlong *)param_1[0x3c],1);
  return;
}

