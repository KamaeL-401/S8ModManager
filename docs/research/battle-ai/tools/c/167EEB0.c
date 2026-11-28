
/* WARNING: Removing unreachable block (ram,0x00014167f07a) */
/* WARNING: Removing unreachable block (ram,0x00014167f1e2) */
/* WARNING: Removing unreachable block (ram,0x00014167f840) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14167eeb0(longlong param_1,uint param_2,ulonglong param_3)

{
  uint *puVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  byte bVar5;
  undefined1 uVar6;
  int iVar7;
  longlong *plVar8;
  longlong lVar9;
  longlong lVar10;
  ulonglong uVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  longlong lVar15;
  longlong lVar16;
  uint **ppuVar17;
  longlong *plVar18;
  uint uVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  undefined1 auStack_168 [32];
  undefined4 uStack_148;
  uint auStack_138 [2];
  uint auStack_130 [2];
  uint auStack_128 [2];
  longlong *plStack_120;
  uint auStack_118 [2];
  longlong lStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  int iStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  int iStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined4 uStack_78;
  uint *puStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined2 uStack_50;
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_168;
  auStack_130[0] = param_2;
  lStack_110 = param_1;
  plVar8 = (longlong *)FUN_1400b1bc0();
  lVar15 = *plVar8;
  lVar9 = FUN_1417ea330();
  cVar4 = func_0x0001417ea420(lVar9 + 8,10);
  if (cVar4 == '\x01') {
    iVar14 = 0;
  }
  else {
    iVar14 = *(int *)(lVar15 + 8);
  }
  if ((_DAT_142e99c98 == 0) || (cVar4 = *(char *)(_DAT_142e99c98 + 0x188), cVar4 == -1)) {
    cVar4 = FUN_1416ac280();
  }
  plVar8 = (longlong *)(param_1 + 0x210);
  uVar19 = 0;
  puVar20 = &uStack_108;
  plStack_120 = plVar8;
  if (cVar4 == '\x01') {
    uStack_f8 = _DAT_142c52630;
    uStack_f0 = uRam0000000142c52638;
    uStack_108 = _DAT_142c52620;
    uStack_100 = uRam0000000142c52628;
    uStack_d8 = _DAT_142c52650;
    uStack_d0 = uRam0000000142c52658;
    uStack_e8 = _DAT_142c52640;
    uStack_e0 = uRam0000000142c52648;
    uStack_a4 = uRam0000000142c52674;
    uStack_a0 = uRam0000000142c52678;
    uStack_9c = uRam0000000142c5267c;
    uStack_c8 = _DAT_142c52660;
    uStack_c0 = uRam0000000142c52668;
    iStack_b8 = _DAT_142c52670;
    uStack_b4 = uRam0000000142c52674;
    uStack_b0 = uRam0000000142c52678;
    uStack_ac = uRam0000000142c5267c;
    auStack_128[0] = CONCAT31(auStack_128[0]._1_3_,iVar14 == 0);
    iStack_a8 = _DAT_142c52670 + 0xb4;
    do {
      lVar15 = *plVar8;
      uVar12 = *(uint *)(lVar15 + 0x40);
      *(uint *)(lVar15 + 0x40) = uVar12 & 0xfffffffe;
      if (((byte)uVar12 & 3) == 3) {
        *(undefined4 *)(lVar15 + 0x10) = 0xffffffff;
        if ((*(uint **)(lVar15 + 0x68) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14167efff:
          plVar18 = (longlong *)0x0;
        }
        else {
          uVar12 = **(uint **)(lVar15 + 0x68);
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar12)) goto LAB_14167efff;
          plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          lVar9 = *plVar18;
          *(undefined4 *)(lVar9 + 0x10) = 0xffffffff;
          FUN_141ed47f0(lVar9,1);
        }
      }
      if (((*(uint *)(lVar15 + 0x40) & 0x2000) != 0) && (*(longlong *)(lVar15 + 0xa0) != 0)) {
        puVar1 = (uint *)(*(longlong *)(lVar15 + 0xa0) + 0x104);
        *puVar1 = *puVar1 | 0x40;
      }
      (**(code **)(*(longlong *)*plVar8 + 0x90))
                ((longlong *)*plVar8,*(undefined4 *)puVar20,*(undefined4 *)((longlong)puVar20 + 4));
      FUN_141679580();
      uVar12 = 0;
      lVar15 = 0x1d0;
      do {
        (**(code **)(**(longlong **)(lVar15 + *plVar8) + 0x108))(*(longlong **)(lVar15 + *plVar8),0)
        ;
        FUN_141679370(*plVar8);
        uVar12 = uVar12 + 1;
        lVar15 = lVar15 + 8;
      } while (uVar12 < 9);
      uVar19 = uVar19 + 1;
      plVar8 = plVar8 + 1;
      puVar20 = puVar20 + 2;
    } while (uVar19 < 7);
  }
  else {
    uStack_f8 = _DAT_142c5c4d0;
    uStack_f0 = uRam0000000142c5c4d8;
    uStack_108 = _DAT_142c5c4c0;
    uStack_100 = uRam0000000142c5c4c8;
    uStack_d8 = _DAT_142c5c4f0;
    uStack_d0 = uRam0000000142c5c4f8;
    uStack_e8 = _DAT_142c5c4e0;
    uStack_e0 = uRam0000000142c5c4e8;
    uStack_a4 = uRam0000000142c5c514;
    uStack_a0 = uRam0000000142c5c518;
    uStack_9c = uRam0000000142c5c51c;
    uStack_c8 = _DAT_142c5c500;
    uStack_c0 = uRam0000000142c5c508;
    iStack_b8 = _DAT_142c5c510;
    uStack_b4 = uRam0000000142c5c514;
    uStack_b0 = uRam0000000142c5c518;
    uStack_ac = uRam0000000142c5c51c;
    auStack_128[0] = CONCAT31(auStack_128[0]._1_3_,iVar14 == 0);
    iStack_a8 = _DAT_142c5c510 + 0xb4;
    do {
      lVar15 = *plVar8;
      uVar12 = *(uint *)(lVar15 + 0x40);
      *(uint *)(lVar15 + 0x40) = uVar12 & 0xfffffffe;
      if (((byte)uVar12 & 3) == 3) {
        *(undefined4 *)(lVar15 + 0x10) = 0xffffffff;
        if ((*(uint **)(lVar15 + 0x68) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_14167f16f:
          plVar18 = (longlong *)0x0;
        }
        else {
          uVar12 = **(uint **)(lVar15 + 0x68);
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar12)) goto LAB_14167f16f;
          plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          lVar9 = *plVar18;
          *(undefined4 *)(lVar9 + 0x10) = 0xffffffff;
          FUN_141ed47f0(lVar9,1);
        }
      }
      if (((*(uint *)(lVar15 + 0x40) & 0x2000) != 0) && (*(longlong *)(lVar15 + 0xa0) != 0)) {
        puVar1 = (uint *)(*(longlong *)(lVar15 + 0xa0) + 0x104);
        *puVar1 = *puVar1 | 0x40;
      }
      (**(code **)(*(longlong *)*plVar8 + 0x90))
                ((longlong *)*plVar8,*(undefined4 *)puVar20,*(undefined4 *)((longlong)puVar20 + 4));
      uVar12 = 0;
      lVar15 = 0x1d0;
      do {
        (**(code **)(**(longlong **)(lVar15 + *plVar8) + 0x108))(*(longlong **)(lVar15 + *plVar8),0)
        ;
        FUN_141679370(*plVar8);
        uVar12 = uVar12 + 1;
        lVar15 = lVar15 + 8;
      } while (uVar12 < 9);
      uVar19 = uVar19 + 1;
      plVar8 = plVar8 + 1;
      puVar20 = puVar20 + 2;
    } while (uVar19 < 7);
  }
  lVar15 = lStack_110;
  lVar9 = 7;
  uVar6 = (undefined1)auStack_128[0];
  *(undefined4 *)(lStack_110 + 0x3c1) = 0;
  *(undefined2 *)(lStack_110 + 0x3c5) = 0;
  *(undefined1 *)(lStack_110 + 0x3c7) = 0;
  plVar8 = plStack_120;
  do {
    uVar19 = 0;
    lVar16 = 0x1d0;
    do {
      if ((param_3 != 0) && (*(longlong *)(param_3 + 0x1f8) != 0)) {
        FUN_141679370(*plVar8,uVar6,uVar19);
      }
      if (uVar19 < 9) {
        lVar10 = *plVar8;
        if (*(longlong *)(lVar10 + lVar16) != 0) {
          FUN_1416663a0(*(longlong *)(lVar10 + lVar16),0);
          lVar10 = *plVar8;
        }
        if (*(longlong *)(lVar16 + lVar10) != 0) {
          FUN_141666240();
        }
      }
      lVar10 = lStack_110;
      plVar18 = plStack_120;
      uVar19 = uVar19 + 1;
      lVar16 = lVar16 + 8;
    } while (uVar19 < 9);
    plVar8 = plVar8 + 1;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  switch(auStack_130[0]) {
  case 1:
    FUN_14167f990(lVar15);
    uVar19 = 0;
    plVar8 = plVar18;
    do {
      uVar12 = 0;
      do {
        if ((param_3 != 0) && (plVar2 = *(longlong **)(param_3 + 0x1f8), plVar2 != (longlong *)0x0))
        {
          auStack_130[0] = (uint)(*(int *)(lVar15 + 0x3d4) != 0);
          auStack_138[0] = uVar12;
          auStack_128[0] = uVar19;
          uVar6 = (**(code **)(*plVar2 + 0x10))(plVar2,auStack_128,auStack_138,auStack_130);
          FUN_141679370(*plVar8,uVar6,uVar12);
        }
        uVar12 = uVar12 + 1;
      } while (uVar12 < 9);
      uVar19 = uVar19 + 1;
      plVar8 = plVar8 + 1;
    } while (uVar19 < 7);
    FUN_14167eda0(lVar15,param_3);
    uVar11 = param_3;
    FUN_14167ecd0(lVar15,param_3);
    uVar19 = 0;
    do {
      uVar12 = 0;
      lVar9 = 0x1d0;
      do {
        if ((param_3 == 0) || (plVar8 = *(longlong **)(param_3 + 0x278), plVar8 == (longlong *)0x0))
        {
          if (uVar12 < 9) {
            uVar21 = *(undefined8 *)(lVar9 + *plVar18);
          }
          else {
            uVar21 = 0;
          }
          uVar11 = uVar11 & 0xffffffffffffff00;
        }
        else {
          auStack_130[0] = (uint)(*(int *)(lVar15 + 0x3d4) != 0);
          auStack_138[0] = uVar12;
          auStack_128[0] = uVar19;
          bVar5 = (**(code **)(*plVar8 + 0x10))(plVar8,auStack_128,auStack_138,auStack_130);
          uVar11 = (ulonglong)bVar5;
          if (uVar12 < 9) {
            uVar21 = *(undefined8 *)(lVar9 + *plVar18);
          }
          else {
            uVar21 = 0;
          }
        }
        FUN_141666240(uVar21,uVar11);
        uVar12 = uVar12 + 1;
        lVar9 = lVar9 + 8;
      } while (uVar12 < 9);
      uVar19 = uVar19 + 1;
      plVar18 = plVar18 + 1;
    } while (uVar19 < 7);
  default:
    goto LAB_14167f4e5;
  case 7:
  case 8:
  case 9:
  case 10:
  case 0x11:
  case 0x12:
    lVar9 = *(longlong *)(lVar15 + 0x230);
    if (lVar9 != 0) {
      plVar8 = *(longlong **)(lVar9 + 0x1d0);
      if (plVar8 != (longlong *)0x0) {
        *(undefined2 *)(_DAT_142e99460 + 0xb4) = 0xa4;
        uVar21 = (**(code **)(*plVar8 + 0x108))(plVar8,1);
        *(uint *)(plVar8 + 8) = *(uint *)(plVar8 + 8) & 0xfffffff7;
        lVar9 = *plVar8;
        uVar21 = FUN_14167d370(uVar21,0xa4);
        (**(code **)(lVar9 + 0x298))(plVar8,uVar21);
        lVar9 = *(longlong *)(lVar15 + 0x230);
      }
      if ((lVar9 != 0) && (plVar8 = *(longlong **)(lVar9 + 0x1d8), plVar8 != (longlong *)0x0)) {
        *(undefined2 *)(_DAT_142e99460 + 0xb6) = 0xa5;
        uVar21 = (**(code **)(*plVar8 + 0x108))(plVar8,1);
        *(uint *)(plVar8 + 8) = *(uint *)(plVar8 + 8) & 0xfffffff7;
        lVar9 = *plVar8;
        uVar21 = FUN_14167d370(uVar21,0xa5);
        (**(code **)(lVar9 + 0x298))(plVar8,uVar21);
      }
    }
    *(undefined1 *)(lVar15 + 0x3c5) = 1;
    lVar15 = *(longlong *)(lVar15 + 0x230);
    break;
  case 0x10:
    ppuVar17 = &puStack_70;
    uVar11 = 0;
    uStack_98 = _UNK_1427b6340;
    uStack_90 = _UNK_1427b6348;
    uStack_50 = 0x9e;
    uVar19 = 0;
    uStack_88 = _UNK_1427b6450;
    uStack_80 = _UNK_1427b6458;
    puStack_70 = (uint *)0x910090008f008e;
    uStack_68 = 0x930092;
    uStack_64 = 0x950094;
    uStack_78 = 0x7d;
    uStack_60 = 0x970096;
    uStack_5c = 0x990098;
    uStack_58 = 0x9b009a;
    uStack_54 = 0x9d009c;
    do {
      plVar8 = *(longlong **)(param_3 + 0x38);
      auStack_130[0] = (uint)(*(int *)(lVar10 + 0x3d4) != 0);
      auStack_138[0] = uVar19;
      if (plVar8 == (longlong *)0x0) {
        FUN_141227b58();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      cVar4 = (**(code **)(*plVar8 + 0x10))(plVar8,auStack_138,auStack_130);
      if (cVar4 != '\0') {
        uVar12 = (uint)uVar11;
        if (6 < uVar12) break;
        plVar8 = *(longlong **)(param_3 + 0xb8);
        auStack_130[0] = (uint)(*(int *)(lVar10 + 0x3d4) != 0);
        auStack_138[0] = uVar12;
        if (plVar8 == (longlong *)0x0) {
          FUN_141227b58();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        cVar4 = (**(code **)(*plVar8 + 0x10))(plVar8,auStack_138,auStack_130);
        if ((cVar4 != '\0') && (*(short *)ppuVar17 == 0x95)) {
          plStack_120 = (longlong *)&uStack_60;
          puStack_70 = (uint *)&uStack_98;
          auStack_138[0] = 0;
          auStack_130[0] = 0;
          goto code_r0x00014167f740;
        }
        uVar11 = (ulonglong)(uVar12 + 1);
      }
      uVar19 = uVar19 + 1;
      ppuVar17 = (uint **)((longlong)ppuVar17 + 2);
    } while (uVar19 < 8);
    goto code_r0x00014167f6db;
  case 0x13:
    lVar9 = *(longlong *)(lVar15 + 0x228);
    if (lVar9 != 0) {
      plVar8 = *(longlong **)(lVar9 + 0x1d0);
      if (plVar8 != (longlong *)0x0) {
        *(undefined2 *)(_DAT_142e99460 + 0xa2) = 0xa4;
        uVar21 = (**(code **)(*plVar8 + 0x108))(plVar8,1);
        *(uint *)(plVar8 + 8) = *(uint *)(plVar8 + 8) & 0xfffffff7;
        lVar9 = *plVar8;
        uVar21 = FUN_14167d370(uVar21,0xa4);
        (**(code **)(lVar9 + 0x298))(plVar8,uVar21);
        lVar9 = *(longlong *)(lVar15 + 0x228);
      }
      if ((lVar9 != 0) && (plVar8 = *(longlong **)(lVar9 + 0x1d8), plVar8 != (longlong *)0x0)) {
        *(undefined2 *)(_DAT_142e99460 + 0xa4) = 0xa5;
        uVar21 = (**(code **)(*plVar8 + 0x108))(plVar8,1);
        *(uint *)(plVar8 + 8) = *(uint *)(plVar8 + 8) & 0xfffffff7;
        lVar9 = *plVar8;
        uVar21 = FUN_14167d370(uVar21,0xa5);
        (**(code **)(lVar9 + 0x298))(plVar8,uVar21);
      }
    }
    *(undefined1 *)(lVar15 + 0x3c4) = 1;
    lVar15 = *(longlong *)(lVar15 + 0x228);
  }
  *(undefined4 *)(lVar15 + 0x264) = 2;
  FUN_141679860();
LAB_14167f4e5:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_168);
  return;
code_r0x00014167f740:
  do {
    uVar19 = *puStack_70;
    iVar14 = 0;
    uVar13 = 1;
    do {
      iVar7 = FUN_1417abbf0(uVar13 & 0xffff);
      if (iVar7 != 0) {
        if ((ushort)((short)uVar13 - 1U) < 500) {
          if (500 < (ulonglong)(uVar13 & 0xffff)) {
            FUN_140584f70();
            pcVar3 = (code *)swi(3);
            (*pcVar3)();
            return;
          }
          plVar8 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)(uVar13 & 0xffff) * 8);
        }
        else {
          plVar8 = (longlong *)0x0;
        }
        cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8);
        if (cVar4 != '\0') {
          if (*(byte *)((longlong)plVar8 + 0xe) == uVar19) {
            iVar14 = iVar14 + (uint)*(ushort *)((longlong)plVar8 + 0x12);
          }
          if (*(byte *)((longlong)plVar8 + 0x14) == uVar19) {
            iVar14 = iVar14 + (uint)*(ushort *)(plVar8 + 3);
          }
          if (*(byte *)((longlong)plVar8 + 0x1a) == uVar19) {
            iVar14 = iVar14 + (uint)*(ushort *)((longlong)plVar8 + 0x1e);
          }
        }
      }
      plVar8 = plStack_120;
      uVar13 = uVar13 + 1;
    } while (uVar13 != 0x1f5);
    if (iVar14 != 0) {
      plVar18 = *(longlong **)(param_3 + 0x2b8);
      if (plVar18 != (longlong *)0x0) {
        auStack_118[0] = (uint)(*(int *)(lStack_110 + 0x3d4) != 0);
        auStack_128[0] = CONCAT22(auStack_128[0]._2_2_,(short)*plStack_120);
        cVar4 = (**(code **)(*plVar18 + 0x10))(plVar18,auStack_128,auStack_118);
        if (cVar4 == '\0') goto code_r0x00014167f858;
      }
      uVar19 = auStack_138[0];
      uStack_148 = 0;
      FUN_14167e130(lStack_110,uVar11,auStack_138[0],(short)*plVar8);
      auStack_138[0] = uVar19 + 1;
      plVar8 = plStack_120;
    }
code_r0x00014167f858:
    lVar10 = lStack_110;
    uVar19 = auStack_138[0];
    plStack_120 = (longlong *)((longlong)plVar8 + 2);
    auStack_130[0] = auStack_130[0] + 1;
    puStack_70 = puStack_70 + 1;
  } while (auStack_130[0] < 9);
  *(bool *)(uVar11 + 0x3c1 + lStack_110) = auStack_138[0] != 0;
  lVar15 = lStack_110 + uVar11 * 8;
  *(uint *)(*(longlong *)(lVar15 + 0x210) + 0x264) = auStack_138[0];
  FUN_141679860();
  uVar13 = 0;
  if (uVar19 != 0) {
    do {
      plVar8 = *(longlong **)(param_3 + 0x1f8);
      if (plVar8 != (longlong *)0x0) {
        auStack_118[0] = (uint)(*(int *)(lVar10 + 0x3d4) != 0);
        auStack_138[0] = uVar12;
        auStack_130[0] = uVar13;
        uVar6 = (**(code **)(*plVar8 + 0x10))(plVar8,auStack_138,auStack_130,auStack_118);
        FUN_141679370(*(undefined8 *)(lVar15 + 0x210),uVar6,uVar13);
      }
      uVar13 = uVar13 + 1;
    } while (uVar13 < uVar19);
  }
code_r0x00014167f6db:
  FUN_14167ecd0(lVar10,param_3);
  FUN_14167eda0(lVar10,param_3);
  goto LAB_14167f4e5;
}

