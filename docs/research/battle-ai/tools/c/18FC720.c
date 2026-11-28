
/* WARNING: Removing unreachable block (ram,0x0001418fce34) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418fc720(longlong *param_1,longlong *param_2,longlong *param_3,undefined1 param_4,
                  int param_5,longlong *param_6,longlong param_7,longlong *param_8)

{
  code *pcVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  bool bVar4;
  int iVar5;
  char cVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 unaff_RBX;
  longlong *plVar10;
  longlong *plVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  int aiStackX_8 [8];
  undefined6 uStack_21a6;
  undefined4 uStack_2198;
  undefined4 uStack_2194;
  uint uStack_2188;
  undefined1 auStack_2178 [8216];
  longlong *plStack_160;
  longlong *plStack_158;
  longlong *plStack_150;
  undefined8 uStack_140;
  longlong *plStack_138;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined8 uStack_120;
  undefined1 auStack_118 [208];
  ulonglong uStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x1418fc73e;
  lVar7 = FUN_141229490();
  plVar11 = param_6;
  lVar7 = -lVar7;
  *(undefined8 *)(&stack0x00002220 + lVar7) = unaff_RBX;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar7);
  *(undefined1 *)((longlong)&param_7 + lVar7) = param_4;
  plVar10 = param_8;
  if (param_1 == (longlong *)0x0) goto LAB_1418fce0a;
  pcVar1 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc791;
  cVar6 = (*pcVar1)();
  if ((cVar6 == '\0') || (param_2 == (longlong *)0x0)) goto LAB_1418fce0a;
  pcVar1 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc7ab;
  cVar6 = (*pcVar1)(param_2);
  iVar5 = param_5;
  if ((cVar6 == '\0') ||
     ((param_5 == 0 || (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar2 == (longlong *)0x0)))
     ) goto LAB_1418fce0a;
  pcVar1 = *(code **)(*plVar2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc7e3;
  cVar6 = (*pcVar1)(plVar2);
  if (cVar6 == '\0') goto LAB_1418fce0a;
  if (param_3 == (longlong *)0x0) {
LAB_1418fc81e:
    bVar4 = false;
  }
  else {
    pcVar1 = *(code **)(*param_3 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc7f9;
    cVar6 = (*pcVar1)(param_3);
    if (cVar6 == '\0') goto LAB_1418fc81e;
    if (((char)param_3[0x3c] == '\0') && ((*(byte *)(param_3 + 0x51) & 4) == 0)) {
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
    if (!bVar4) goto LAB_1418fc81e;
    bVar4 = true;
  }
  uStack_2188 = uStack_2188 & 0xffffff00;
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc84e;
  FUN_1400b3cd0(auStack_2178);
  uStack_140 = CONCAT62(uStack_21a6,0x8c);
  uStack_2198 = SUB84(plVar2,0);
  uStack_2194 = (undefined4)((ulonglong)plVar2 >> 0x20);
  uStack_130 = uStack_2198;
  uStack_12c = uStack_2194;
  uStack_128 = 0;
  uStack_124 = 0;
  uStack_120 = CONCAT44(0xffffffff,uStack_2188);
  *(undefined8 *)((longlong)&param_8 + lVar7) = 0;
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc89c;
  plStack_160 = plVar2;
  plStack_158 = param_1;
  plStack_150 = param_1;
  plStack_138 = param_1;
  uVar8 = FUN_1400b4a00(uStack_2188,0,0);
  *(undefined8 *)((longlong)&param_8 + lVar7) = uVar8;
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc8ad;
  uVar13 = FUN_141720240(&DAT_142c64650);
  DAT_142c671c0 = (undefined1)param_2[1];
  cVar6 = *(char *)((longlong)&param_7 + lVar7);
  if (cVar6 == '\0') {
    if (iVar5 != 1) {
      if (iVar5 == 3) {
        if (plVar10 != (longlong *)0x0) {
          pcVar1 = *(code **)(*plVar10 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc956;
          cVar6 = (*pcVar1)(plVar10);
          if (cVar6 != '\0') {
            _DAT_142c6719c = (undefined2)plVar10[1];
            _DAT_142c6719a = (undefined2)plVar2[1];
            _DAT_142c67198 = (undefined2)param_1[1];
            _DAT_142c6719e = 0;
            _DAT_142c671a0 = 0;
            uVar8 = 0x4287f5;
            goto LAB_1418fcd4f;
          }
        }
        goto LAB_1418fcc72;
      }
      goto LAB_1418fcbe5;
    }
    _DAT_142c6719a = (undefined2)plVar2[1];
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c6719c = 0;
    _DAT_142c6719e = 0;
    _DAT_142c671a0 = 0;
    if (bVar4) {
      DAT_142c671ac = (undefined1)param_3[1];
      uVar8 = 0x4288e4;
    }
    else {
      if ((longlong *)param_2[0x12] != (longlong *)0x0) {
        pcVar1 = *(code **)(*(longlong *)param_2[0x12] + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc922;
        cVar6 = (*pcVar1)();
        if (cVar6 != '\0') {
          uVar8 = 0x4287f4;
          goto LAB_1418fcd4f;
        }
      }
      uVar8 = 0x428844;
    }
LAB_1418fcd4f:
    *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcd5b;
    uVar8 = FUN_14171cec0(&DAT_142c64650,uVar8);
    puVar12 = auStack_2178;
    for (lVar9 = 0x2000; lVar9 != 0; lVar9 = lVar9 + -1) {
      *puVar12 = 0;
      puVar12 = puVar12 + 1;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcd7a;
    uVar13 = FUN_1417204c0(auStack_2178,uVar8,0xfff);
LAB_1418fcbe5:
    lVar9 = *(longlong *)((longlong)&param_8 + lVar7);
    puVar3 = *(undefined8 **)(lVar9 + 8);
    *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcbfd;
    uVar8 = FUN_1400d41e0(uVar13,lVar9,puVar3,auStack_2178);
    *(undefined8 *)(lVar9 + 8) = uVar8;
    *puVar3 = uVar8;
    *(undefined1 *)((longlong)&param_5 + lVar7) = *(undefined1 *)((longlong)&param_7 + lVar7);
    *(undefined4 *)((longlong)aiStackX_8 + lVar7 + 0x10) = 0;
    *(undefined4 *)((longlong)aiStackX_8 + lVar7 + 8) = 0;
    *(int *)((longlong)aiStackX_8 + lVar7) = iVar5;
    *(longlong *)((longlong)aiStackX_8 + lVar7 + -8) = (longlong)&param_8 + lVar7;
    (&stack0xfffffffffffffff8)[lVar7] = 0x12;
    *(undefined8 *)(&stack0xfffffffffffffff0 + lVar7) = 0;
    *(longlong **)(&stack0xffffffffffffffe8 + lVar7) = param_2;
    *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcc6e;
    FUN_141922b40(param_1,plVar2,0,0);
  }
  else {
    if (cVar6 == '\x01') {
      if (iVar5 == 1) {
        _DAT_142c6719a = (undefined2)plVar2[1];
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719c = 0;
        _DAT_142c6719e = 0;
        _DAT_142c671a0 = 0;
        if (bVar4) {
          DAT_142c671ac = (undefined1)param_3[1];
          uVar8 = 0x4288e5;
        }
        else {
          if ((longlong *)param_2[0x12] != (longlong *)0x0) {
            pcVar1 = *(code **)(*(longlong *)param_2[0x12] + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fc9f6;
            cVar6 = (*pcVar1)();
            if (cVar6 != '\0') {
              uVar8 = 0x4287f6;
              goto LAB_1418fcd4f;
            }
          }
          uVar8 = 0x428845;
        }
        goto LAB_1418fcd4f;
      }
      if (iVar5 == 3) {
        if (plVar10 != (longlong *)0x0) {
          pcVar1 = *(code **)(*plVar10 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fca2a;
          cVar6 = (*pcVar1)(plVar10);
          if (cVar6 != '\0') {
            _DAT_142c6719c = (undefined2)plVar10[1];
            _DAT_142c6719a = (undefined2)plVar2[1];
            _DAT_142c67198 = (undefined2)param_1[1];
            _DAT_142c6719e = 0;
            _DAT_142c671a0 = 0;
            uVar8 = 0x4287f7;
            goto LAB_1418fcd4f;
          }
        }
        goto LAB_1418fcc72;
      }
      goto LAB_1418fcbe5;
    }
    if (cVar6 != '\x02') goto LAB_1418fcbe5;
    if (iVar5 == 1) {
      _DAT_142c6719a = (undefined2)plVar2[1];
      _DAT_142c67198 = (undefined2)param_1[1];
      _DAT_142c6719c = 0;
      _DAT_142c6719e = 0;
      _DAT_142c671a0 = 0;
      if (bVar4) {
        DAT_142c671ac = (undefined1)param_3[1];
        uVar8 = 0x4288e6;
      }
      else {
        if ((longlong *)param_2[0x12] != (longlong *)0x0) {
          pcVar1 = *(code **)(*(longlong *)param_2[0x12] + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcaca;
          cVar6 = (*pcVar1)();
          if (cVar6 != '\0') {
            uVar8 = 0x4287f8;
            goto LAB_1418fcd4f;
          }
        }
        uVar8 = 0x428846;
      }
      goto LAB_1418fcd4f;
    }
    if (iVar5 == 3) {
      if (plVar10 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar10 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcafa;
        cVar6 = (*pcVar1)(plVar10);
        if (cVar6 != '\0') {
          _DAT_142c6719c = (undefined2)plVar10[1];
          _DAT_142c6719a = (undefined2)plVar2[1];
          _DAT_142c67198 = (undefined2)param_1[1];
          _DAT_142c6719e = 0;
          _DAT_142c671a0 = 0;
          uVar8 = 0x4287f9;
          goto LAB_1418fcd4f;
        }
      }
    }
    else {
      if (iVar5 != 2) {
        if (iVar5 == 4) {
          *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcd91;
          cVar6 = FUN_1417b9540(plVar11);
          _DAT_142c6719a = (undefined2)plVar2[1];
          if (cVar6 != '\0') {
            _DAT_142c6719c = *(undefined2 *)(param_7 + 8);
            _DAT_142c67198 = (undefined2)param_1[1];
            _DAT_142c6719e = 0;
            _DAT_142c671a0 = 0;
            uVar8 = 0x42884c;
            goto LAB_1418fcd4f;
          }
          _DAT_142c67198 = (undefined2)param_1[1];
          DAT_142c671ac = (undefined1)plVar11[1];
          uVar8 = 0x4287fc;
LAB_1418fcbb7:
          _DAT_142c6719e = 0;
          _DAT_142c6719c = 0;
          _DAT_142c671a0 = 0;
          *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcbc3;
          uVar8 = FUN_14171cec0(&DAT_142c64650,uVar8);
          puVar12 = auStack_2178;
          for (lVar9 = 0x2000; lVar9 != 0; lVar9 = lVar9 + -1) {
            *puVar12 = 0;
            puVar12 = puVar12 + 1;
          }
          *(undefined1 **)((longlong)&uStack_40 + lVar7) = &LAB_1418fcbe2;
          uVar13 = FUN_1417204c0(auStack_2178,uVar8,0xfff);
        }
        goto LAB_1418fcbe5;
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcb4a;
      cVar6 = FUN_1417b9540(plVar11);
      if (cVar6 != '\0') {
        _DAT_142c6719c = *(undefined2 *)(param_7 + 8);
        _DAT_142c6719a = (undefined2)plVar2[1];
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719e = 0;
        _DAT_142c671a0 = 0;
        uVar8 = 0x4287fb;
        if (bVar4) {
          uVar8 = 0x4288e8;
          DAT_142c671ad = (undefined1)param_3[1];
        }
        goto LAB_1418fcd4f;
      }
      if (plVar11 != (longlong *)0x0) {
        pcVar1 = *(code **)(*plVar11 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcb65;
        cVar6 = (*pcVar1)(plVar11);
        if (cVar6 != '\0') {
          _DAT_142c6719a = (undefined2)plVar2[1];
          _DAT_142c67198 = (undefined2)param_1[1];
          DAT_142c671ac = (undefined1)plVar11[1];
          uVar8 = 0x4287fa;
          if (bVar4) {
            uVar8 = 0x4288eb;
            DAT_142c671ad = (undefined1)param_3[1];
          }
          goto LAB_1418fcbb7;
        }
      }
    }
  }
LAB_1418fcc72:
  plVar11 = *(longlong **)((longlong)&param_8 + lVar7);
  plVar10 = (longlong *)*plVar11;
  *plVar11 = (longlong)plVar11;
  *(longlong *)(*(longlong *)((longlong)&param_8 + lVar7) + 8) =
       *(longlong *)((longlong)&param_8 + lVar7);
  plVar11 = *(longlong **)((longlong)&param_8 + lVar7);
  if (plVar10 != plVar11) {
    do {
      plVar2 = (longlong *)*plVar10;
      *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fccaf;
      FUN_1400b3de0(plVar10 + 0x40e);
      *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fccb5;
      lVar9 = FUN_140014ed0();
      plVar11 = *(longlong **)(lVar9 + 0x28);
      pcVar1 = *(code **)(*plVar11 + 0x58);
      *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fccc2;
      (*pcVar1)(plVar11,plVar10);
      plVar11 = *(longlong **)((longlong)&param_8 + lVar7);
      plVar10 = plVar2;
    } while (plVar2 != plVar11);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fccd5;
  lVar9 = FUN_140014ed0();
  plVar10 = *(longlong **)(lVar9 + 0x28);
  pcVar1 = *(code **)(*plVar10 + 0x58);
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fcce2;
  (*pcVar1)(plVar10,plVar11);
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fccef;
  FUN_1400b3de0(auStack_118);
LAB_1418fce0a:
  *(undefined8 *)((longlong)&uStack_40 + lVar7) = 0x1418fce19;
  FUN_1412286e0(uStack_48 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar7));
  return;
}

