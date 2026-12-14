
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b8aad0(ushort param_1,char param_2)

{
  short *psVar1;
  short sVar2;
  uint *puVar3;
  code *pcVar4;
  char cVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  longlong lVar8;
  longlong *plVar9;
  longlong lVar10;
  undefined8 uVar11;
  short *psVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  uint uVar15;
  undefined2 uVar16;
  ulonglong uVar17;
  undefined8 *puVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  longlong *plVar22;
  uint *puVar23;
  int iStack_84;
  int iStack_80;
  int iStack_7c;
  int aiStack_78 [2];
  uint *puStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined8 uStack_60;
  ulonglong uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  undefined4 uStack_44;
  uint uStack_40;
  ulonglong uStack_38;
  undefined8 uStack_30;
  
  uStack_30 = 0xfffffffffffffffe;
  lVar8 = FUN_1417ea330();
  cVar5 = func_0x0001417ea420(lVar8 + 8,0x31);
  uVar17 = 0;
  uStack_38 = uVar17;
  if ((ushort)(param_1 - 1) < 0x4b0) {
    if (0x4b0 < (ulonglong)param_1) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    uStack_38 = *(ulonglong *)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)param_1 * 8);
  }
  if ((((param_1 < 0x1f5) && (cVar5 == '\0')) && (uStack_38 != 0)) &&
     ((*(char *)(uStack_38 + 0x1c) != '\0' && (param_2 == '\0')))) {
    DAT_142e99c86 = '\x01';
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed59f) = 1;
  }
  plVar9 = _DAT_142e9c960;
  uStack_40 = (uint)param_1;
  uVar19 = 0x1f5;
  if (uStack_40 < 0x1f5) {
    uVar19 = 1;
  }
  lVar8 = 0x50;
  if (param_1 < 0x1f5) {
    lVar8 = 0x68;
  }
  plVar22 = (longlong *)**(longlong **)(lVar8 + (longlong)_DAT_142e9c960);
  uVar20 = *(uint *)(plVar22[2] + 8);
  while( true ) {
    if (plVar22 == *(longlong **)(lVar8 + (longlong)_DAT_142e9c960)) {
      return;
    }
    puVar23 = (uint *)plVar22[2];
    uVar21 = puVar23[2];
    uVar15 = uVar19 - 1;
    if (uVar21 == uVar20) {
      uVar15 = uVar19;
    }
    if (uVar15 == param_1) break;
    uVar19 = uVar15 + 1;
    plVar22 = (longlong *)*plVar22;
    uVar20 = uVar20 + 1;
  }
  if (_DAT_142e9c960 + (ulonglong)*puVar23 * 0xb + 0x44 != (longlong *)0x0) {
    FUN_141b47a60();
    uVar21 = puVar23[2];
  }
  lVar8 = _DAT_142ea65b8;
  puStack_70 = (uint *)0x0;
  uStack_68 = 0xffffffff;
  uStack_60 = 0;
  uStack_58 = 0;
  uStack_50 = 0;
  uVar16 = 0;
  uStack_44 = (uint)uStack_44._2_2_ << 0x10;
  if (((_DAT_142ea6684 == 0) && (_DAT_142ea65b8 != 0)) && (_DAT_142ea65b8 != -0x110)) {
    if ((*(uint *)(_DAT_142ea65b8 + 300) & 8) == 0) {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffd;
    }
    if (lVar8 != -0x110) {
      *(uint *)(lVar8 + 300) = *(uint *)(lVar8 + 300) & 0xfffffffb;
    }
  }
  _DAT_142ea6684 = _DAT_142ea6684 + 1;
  uVar13 = uVar17;
  if ((uint *)_DAT_142e9c960[0x75] != (uint *)0x0) {
    uVar13 = (ulonglong)*(uint *)_DAT_142e9c960[0x75];
  }
  plVar22 = _DAT_142e9c960 + uVar13 * 0xb + 0x44;
  if (plVar22 != (longlong *)0x0) {
    FUN_140010c50(plVar22 + 2);
    *(undefined4 *)(plVar22 + 1) = 0xffffffff;
    lVar8 = _DAT_142ea65b8;
  }
  if (uVar21 == puVar23[2]) {
    puVar23 = puVar23 + 0xc;
    do {
      plVar9[0x75] = (longlong)(puVar23 + -0xc);
      *(ushort *)(plVar9 + 0x76) = param_1;
      plVar9[0x90] = plVar9[0x8f];
      *(undefined4 *)((longlong)plVar9 + (ulonglong)puVar23[-9] * 4 + 0x3d0) = 0;
      puVar3 = (uint *)_DAT_142e9c960[0x75];
      uVar13 = uVar17;
      if (puVar3 != (uint *)0x0) {
        uVar13 = (ulonglong)*puVar3;
      }
      if (_DAT_142e9c960 + uVar13 * 0xb + 0x44 != (longlong *)0x0) {
        uVar13 = uVar17;
        if (puVar3 != (uint *)0x0) {
          uVar13 = (ulonglong)*puVar3;
        }
        *(uint *)(_DAT_142e9c960 + uVar13 * 0xb + 0x45) = puVar23[-10] + puVar23[-9];
      }
      lVar8 = *(longlong *)(puVar23 + -2);
      iStack_7c = 0;
      if (lVar8 != 0) {
        iStack_80 = 0;
        puVar18 = (undefined8 *)&UNK_14209e6c0;
        uVar13 = uVar17;
        do {
          lVar8 = (*(code *)*puVar18)(lVar8,&iStack_7c,&iStack_80,1);
          if (iStack_80 != 0) break;
          uVar19 = (int)uVar13 + 1;
          uVar13 = (ulonglong)uVar19;
          puVar18 = puVar18 + 1;
        } while (uVar19 < 0xe6);
        if (iStack_7c != 0) {
          lVar8 = *(longlong *)puVar23;
          if (lVar8 == 0) {
            iStack_84 = 1;
LAB_141b8adf6:
            uVar19 = puVar23[2];
            uVar11 = *(undefined8 *)(puVar23 + 4);
            uStack_68 = 0;
          }
          else {
            iStack_84 = 0;
            aiStack_78[0] = 0;
            puVar18 = (undefined8 *)&UNK_14209e6c0;
            uVar13 = uVar17;
            do {
              lVar8 = (*(code *)*puVar18)(lVar8,&iStack_84,aiStack_78,1);
              if (aiStack_78[0] != 0) break;
              uVar19 = (int)uVar13 + 1;
              uVar13 = (ulonglong)uVar19;
              puVar18 = puVar18 + 1;
            } while (uVar19 < 0xe6);
            if (iStack_84 != 0) goto LAB_141b8adf6;
            uVar19 = puVar23[6];
            uVar11 = *(undefined8 *)(puVar23 + 8);
            uStack_68 = 1;
          }
          uStack_58 = (ulonglong)uVar19;
          puStack_70 = puVar23 + -0xc;
          uStack_60 = 0;
          uStack_44 = CONCAT22(uStack_44._2_2_,param_1);
          *plVar9 = (longlong)puStack_70;
          plVar9[1] = CONCAT44(uStack_64,uStack_68);
          *(undefined4 *)(plVar9 + 2) = 0;
          *(undefined4 *)((longlong)plVar9 + 0x14) = 0;
          *(uint *)(plVar9 + 3) = uVar19;
          *(undefined4 *)((longlong)plVar9 + 0x1c) = 0;
          uStack_50._0_4_ = (undefined4)uVar11;
          uStack_50._4_4_ = (undefined4)((ulonglong)uVar11 >> 0x20);
          *(undefined4 *)(plVar9 + 4) = (undefined4)uStack_50;
          *(undefined4 *)((longlong)plVar9 + 0x24) = uStack_50._4_4_;
          *(undefined4 *)(plVar9 + 5) = uStack_48;
          *(uint *)((longlong)plVar9 + 0x2c) = uStack_44;
          uStack_50 = uVar11;
          FUN_141b47c30(&puStack_70);
          *(undefined4 *)((longlong)plVar9 + (ulonglong)puVar23[-9] * 4 + 0x3d0) = 1;
          puStack_70 = (uint *)0x0;
          uStack_68 = 0xffffffff;
          uStack_60 = 0;
          uStack_58 = 0;
          uStack_50 = 0;
          uStack_44 = uStack_44 & 0xffff0000;
          *plVar9 = 0;
          plVar9[1] = CONCAT44(uStack_64,0xffffffff);
          plVar9[2] = 0;
          plVar9[3] = 0;
          *(undefined4 *)(plVar9 + 4) = 0;
          *(undefined4 *)((longlong)plVar9 + 0x24) = 0;
          *(undefined4 *)(plVar9 + 5) = uStack_48;
          *(uint *)((longlong)plVar9 + 0x2c) = uStack_44;
        }
      }
      if (plVar22 != (longlong *)0x0) {
        FUN_140010c50(plVar22 + 2);
        *(undefined4 *)(plVar22 + 1) = 0xffffffff;
      }
      plVar9[0x75] = 0;
      *(undefined2 *)(plVar9 + 0x76) = 0;
      plVar9[0x90] = plVar9[0x8f];
      puVar3 = puVar23 + 0xc;
      lVar8 = _DAT_142ea65b8;
      puVar23 = puVar23 + 0x16;
    } while (uVar21 == *puVar3);
  }
  uVar13 = uStack_38;
  _DAT_142ea6684 = 0;
  if ((lVar8 != 0) && (lVar8 != -0x110)) {
    if ((*(uint *)(lVar8 + 300) & 8) == 0) {
      *(uint *)(lVar8 + 300) = *(uint *)(lVar8 + 300) & 0xfffffffd;
    }
    if (lVar8 != -0x110) {
      *(uint *)(lVar8 + 300) = *(uint *)(lVar8 + 300) & 0xfffffffb;
    }
  }
  if ((param_1 < 0x1f5) && (DAT_142e99c86 != '\0')) {
    if (uStack_38 != 0) {
      FUN_141720240(&DAT_142c64650);
      uVar7 = uVar16;
      if (lVar8 != 0) {
        uVar7 = *(undefined2 *)(lVar8 + 0x110);
      }
      plVar9 = (longlong *)FUN_141b45af0(uVar7);
      uVar7 = uVar16;
      if (_DAT_142ea65b8 != 0) {
        uVar7 = *(undefined2 *)(_DAT_142ea65b8 + 0x112);
      }
      lVar8 = FUN_141b45af0(uVar7);
      if (_DAT_142ea65b8 != 0) {
        uVar16 = *(undefined2 *)(_DAT_142ea65b8 + 0x114);
      }
      lVar10 = FUN_141b45af0(uVar16);
      if ((plVar9 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0')) {
        plVar9 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      }
      if (plVar9 != (longlong *)0x0) {
        _DAT_142c67198 = (undefined2)plVar9[1];
        if (lVar8 != 0) {
          _DAT_142c6719a = *(undefined2 *)(lVar8 + 8);
        }
        if (lVar10 != 0) {
          _DAT_142c6719c = *(undefined2 *)(lVar10 + 8);
        }
      }
      uVar6 = 0;
      if (_DAT_142ea65b8 != 0) {
        uVar6 = *(undefined1 *)(_DAT_142ea65b8 + 0x124);
      }
      lVar8 = FUN_141b45930(uVar6);
      if (lVar8 != 0) {
        DAT_142c671c0 = *(undefined1 *)(lVar8 + 8);
      }
      uVar11 = FUN_1417f4470();
      psVar12 = (short *)FUN_140014490(uVar11);
      uVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uStack_40 + 0x46cd01);
      uVar11 = FUN_14171fd20(uVar11);
      FUN_1417204c0(psVar12,uVar11,0x100);
      _DAT_142e9a958 = uVar13;
      _DAT_142e9a950 = plVar9;
      FUN_140014c70();
      uVar13 = uVar17;
      if (psVar12 != (short *)0x0) {
        sVar2 = *psVar12;
        uVar13 = 0;
        psVar1 = psVar12;
        while (sVar2 != 0) {
          psVar1 = psVar1 + 1;
          uVar13 = (ulonglong)((int)uVar13 + 1);
          sVar2 = *psVar1;
        }
      }
      uVar13 = uVar13 + 1;
      uVar14 = 0x1000;
      if ((0x1000 < uVar13) || (uVar14 = uVar13, uVar13 != 0)) {
        lVar8 = 0x142e9a960 - (longlong)psVar12;
        do {
          *(short *)((longlong)psVar12 + lVar8) = *psVar12;
          psVar12 = psVar12 + 1;
          uVar17 = (ulonglong)((int)uVar17 + 1);
        } while (uVar17 < uVar14);
      }
    }
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed59f) = 0;
  }
  FUN_1417dca10(0x142c67260,param_1);
  return;
}

