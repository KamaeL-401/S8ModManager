
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1413fbb10(ulonglong param_1,longlong param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  code *pcVar5;
  bool bVar6;
  bool bVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  short *psVar11;
  short *psVar12;
  longlong *plVar13;
  longlong lVar14;
  undefined2 uVar15;
  undefined8 uVar16;
  uint uVar17;
  uint uVar18;
  longlong lVar19;
  ulonglong uVar20;
  bool bVar21;
  undefined1 auStack_108 [32];
  ulonglong *puStack_e8;
  uint uStack_e0;
  ulonglong uStack_d8;
  undefined2 uStack_c8;
  ulonglong uStack_c0;
  ulonglong auStack_b8 [9];
  ulonglong *puStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined4 uStack_58;
  ulonglong uStack_50;
  
  auStack_b8[1] = 0xfffffffffffffffe;
  uStack_50 = _DAT_142c03448 ^ (ulonglong)auStack_108;
  if ((*(longlong **)(param_2 + 0x2168) != (longlong *)0x0) &&
     ((**(code **)(**(longlong **)(param_2 + 0x2168) + 0x10))(), *(char *)(param_2 + 0x2170) != '\0'
     )) goto LAB_1413fc837;
  if ((*(int *)(param_2 + 0x2058) != -1) &&
     ((*(int *)(param_2 + 0x2058) != *(int *)(param_1 + 0x24ac) ||
      (*(int *)(param_2 + 0x205c) != *(int *)(param_1 + 0x24b0))))) {
    iVar9 = FUN_141ede760(*(undefined8 *)(param_1 + 0x1a0));
    if (iVar9 == 0) {
      uVar2 = *(undefined4 *)(param_2 + 0x205c);
      uVar3 = *(undefined4 *)(param_2 + 0x2058);
      FUN_1413feb70(*(undefined8 *)(param_1 + 0x1a0),uVar3,uVar2);
      *(undefined4 *)(param_1 + 0x24ac) = uVar3;
      *(undefined4 *)(param_1 + 0x24b0) = uVar2;
      FUN_1413fb960(param_1);
    }
    else {
      FUN_1413fb850(param_1,*(undefined4 *)(param_2 + 0x2058),*(undefined4 *)(param_2 + 0x205c));
    }
  }
  uStack_c8 = (ushort)uStack_c8._1_1_ << 8;
  uVar18 = 0;
  uStack_c0 = 5;
  do {
    lVar19 = (longlong)(int)uVar18;
    plVar13 = *(longlong **)(param_2 + lVar19 * 8);
    if (plVar13 == (longlong *)0x0) {
      bVar21 = false;
    }
    else {
      cVar8 = (**(code **)(*plVar13 + 0x48))();
      bVar21 = cVar8 != '\0';
    }
    plVar13 = *(longlong **)(param_2 + lVar19 * 8);
    if (((plVar13 == (longlong *)0x0) || (cVar8 = (**(code **)(*plVar13 + 0x48))(), cVar8 == '\0'))
       || (plVar13 = *(longlong **)(param_2 + lVar19 * 8),
          plVar13 == *(longlong **)(param_1 + 0x1f8 + lVar19 * 8))) {
      bVar6 = false;
      plVar13 = *(longlong **)(param_2 + lVar19 * 8);
    }
    else {
      bVar6 = true;
    }
    if (((plVar13 == (longlong *)0x0) || (cVar8 = (**(code **)(*plVar13 + 0x48))(), cVar8 == '\0'))
       && ((plVar13 = *(longlong **)(param_1 + 0x1f8 + lVar19 * 8), plVar13 != (longlong *)0x0 &&
           (cVar8 = (**(code **)(*plVar13 + 0x48))(), cVar8 != '\0')))) {
      bVar7 = true;
    }
    else {
      bVar7 = false;
    }
    plVar13 = *(longlong **)(param_1 + 0x1b0 + lVar19 * 8);
    (**(code **)(*plVar13 + 0x108))(plVar13,bVar21);
    plVar13 = *(longlong **)(param_2 + lVar19 * 8);
    if ((plVar13 != (longlong *)0x0) && (cVar8 = (**(code **)(*plVar13 + 0x48))(), cVar8 != '\0')) {
      plVar13 = *(longlong **)(param_2 + lVar19 * 8);
      if ((uVar18 < 5) &&
         ((plVar13 != (longlong *)0x0 &&
          (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')))) {
        FUN_1413fb2a0(param_1,uVar18,*(undefined2 *)((longlong)plVar13 + 0x2e));
      }
      if ((((*(longlong **)(param_2 + 0x28) != (longlong *)0x0) &&
           (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x28) + 0x48))(), cVar8 != '\0')) &&
          (*(longlong *)(param_2 + 0x28) == *(longlong *)(param_2 + lVar19 * 8))) &&
         ((uVar18 < 5 && (*(longlong *)(param_1 + 0x1b0 + lVar19 * 8) != 0)))) {
        uStack_68 = _DAT_1427b35e0;
        uStack_60 = _UNK_1427b35e8;
        uStack_58 = 7;
        if ((*(longlong *)(*(longlong *)(param_1 + 0x148) + 0x10) != 0) &&
           (*(longlong *)
             (*(longlong *)(param_1 + 0x148) +
             (longlong)*(int *)((longlong)&uStack_68 + lVar19 * 4) * 8) != 0)) {
          FUN_141d13b00();
        }
      }
    }
    *(undefined8 *)(param_1 + 0x1f8 + lVar19 * 8) = *(undefined8 *)(param_2 + lVar19 * 8);
    if (bVar6) {
      if (*(char *)(param_1 + 0x24a9) == '\0') {
        if (uVar18 < 5) {
          plVar13 = *(longlong **)(param_1 + 0x1b0 + lVar19 * 8);
          (**(code **)(*plVar13 + 0x108))(plVar13,1);
          if (uVar18 == 0) {
LAB_1413fbe4e:
            FUN_1413fe7b0(*(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8));
          }
          else if (uVar18 == 1) {
            FUN_1413fe490(*(undefined8 *)(param_1 + 0x1b8));
          }
          else {
            if (uVar18 == 2) {
              uVar16 = *(undefined8 *)(param_1 + 0x1c0);
            }
            else {
              if (uVar18 == 3) goto LAB_1413fbe4e;
              uVar16 = *(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8);
              if (uVar18 != 4) {
                FUN_1413fe490();
                goto LAB_1413fbf29;
              }
            }
            FUN_1413fe620(uVar16);
          }
        }
        goto LAB_1413fbf29;
      }
      if (uVar18 < 5) {
        plVar13 = *(longlong **)(param_1 + 0x1b0 + lVar19 * 8);
        (**(code **)(*plVar13 + 0x108))(plVar13,1);
        if (uVar18 == 0) {
LAB_1413fbdec:
          FUN_1413fe740(*(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8));
          goto LAB_1413fbdf9;
        }
        if (uVar18 == 1) {
          FUN_1413fe420(*(undefined8 *)(param_1 + 0x1b8));
          uStack_c8 = CONCAT11(uStack_c8._1_1_,1);
          cVar8 = '\x01';
        }
        else {
          if (uVar18 == 2) {
            uVar16 = *(undefined8 *)(param_1 + 0x1c0);
          }
          else {
            if (uVar18 == 3) goto LAB_1413fbdec;
            uVar16 = *(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8);
            if (uVar18 != 4) {
              FUN_1413fe420();
              uStack_c8 = CONCAT11(uStack_c8._1_1_,1);
              cVar8 = '\x01';
              goto LAB_1413fbf2d;
            }
          }
          FUN_1413fe5b0(uVar16);
          uStack_c8 = CONCAT11(uStack_c8._1_1_,1);
          cVar8 = '\x01';
        }
      }
      else {
LAB_1413fbdf9:
        uStack_c8 = CONCAT11(uStack_c8._1_1_,1);
        cVar8 = '\x01';
      }
    }
    else {
      if (((bVar7) && (uVar18 < 5)) &&
         (lVar14 = *(longlong *)(param_1 + 0x1b0 + lVar19 * 8),
         ((byte)*(undefined4 *)(lVar14 + 0x40) & 3) == 3)) {
        if (*(longlong *)(lVar14 + 8) != 0) {
          uVar17 = *(uint *)(lVar14 + 0x10);
          if (uVar17 == 0xffffffff) {
            iVar9 = FUN_141ede760();
            uVar17 = (uint)(iVar9 != 0);
            *(uint *)(lVar14 + 0x10) = uVar17;
          }
          if (uVar17 == 0) goto LAB_1413fbf29;
        }
        if (uVar18 == 0) {
LAB_1413fbf1c:
          FUN_1413fe690(*(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8));
        }
        else if (uVar18 == 1) {
          FUN_1413fe370(*(undefined8 *)(param_1 + 0x1b8));
        }
        else {
          if (uVar18 == 2) {
            uVar16 = *(undefined8 *)(param_1 + 0x1c0);
          }
          else {
            if (uVar18 == 3) goto LAB_1413fbf1c;
            uVar16 = *(undefined8 *)(param_1 + 0x1b0 + lVar19 * 8);
            if (uVar18 != 4) {
              FUN_1413fe370();
              goto LAB_1413fbf29;
            }
          }
          FUN_1413fe500(uVar16);
        }
      }
LAB_1413fbf29:
      cVar8 = (char)uStack_c8;
    }
LAB_1413fbf2d:
    uVar18 = uVar18 + 1;
  } while (uVar18 != (uint)uStack_c0);
  if (cVar8 != '\0') {
    uStack_c0 = 0x500000000;
    uVar18 = 0;
    do {
      if (uVar18 < 5) {
        lVar19 = *(longlong *)(param_1 + 0x1b0 + (longlong)(int)uVar18 * 8) + 0xa8;
        iVar9 = FUN_141ed1040(lVar19,_DAT_142115178);
        if (((iVar9 != 0) || (iVar9 = FUN_141ed1040(lVar19,_DAT_142115160), iVar9 != 0)) ||
           (iVar9 = FUN_141ed1040(lVar19,_DAT_142115190), iVar9 != 0)) {
          FUN_1413fe100(*(undefined8 *)(param_1 + 0x1b0 + (longlong)(int)uVar18 * 8));
        }
      }
      uVar18 = uVar18 + 1;
    } while (uVar18 != 5);
  }
  if (*(int *)(param_2 + 0x2120) != -1) {
    puStack_e8 = (ulonglong *)CONCAT44(puStack_e8._4_4_,1);
    FUN_141565f40(_DAT_142e99738 + 0x140,*(int *)(param_2 + 0x2120),0,0);
  }
  psVar11 = _DAT_142c0a268;
  iVar9 = 0;
  if (((*(short *)(param_2 + 0x2038) != 0) && (*(longlong **)(param_2 + 0x2040) != (longlong *)0x0))
     && (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x2040) + 0x48))(), lVar19 = _DAT_142e99738,
        cVar8 != '\0')) {
    uVar20 = 0;
    uStack_c0 = uStack_c0 & 0xffffffff00000000;
    uVar18 = *(uint *)(param_2 + 0x2054);
    auStack_b8[0] = *(ulonglong *)(param_2 + 0x2048);
    plVar13 = *(longlong **)(param_2 + 0x2040);
    uStack_c8 = *(short *)(param_2 + 0x2038);
    if ((plVar13 == (longlong *)0x0) ||
       (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) {
      iVar9 = 0;
    }
    else {
      uStack_e0 = uVar18 - 1;
      if ((int)uVar18 < 1) {
        uStack_e0 = uVar18;
      }
      uStack_d8 = uStack_d8 & 0xffffffffffffff00;
      puStack_e8 = &uStack_c0;
      iVar9 = FUN_141563320(lVar19,uStack_c8,plVar13,auStack_b8[0]);
      uVar20 = uStack_c0 & 0xffffffff;
    }
    if ((*(char *)(param_2 + 0x2050) != '\0') && ((int)uVar20 != 0)) {
      FUN_141720240(&DAT_142c64650);
      if (*(longlong *)(param_2 + 0x2040) != 0) {
        _DAT_142c67198 = *(undefined2 *)(*(longlong *)(param_2 + 0x2040) + 8);
      }
      if (*(longlong *)(param_2 + 0x2048) != 0) {
        _DAT_142c6719a = *(undefined2 *)(*(longlong *)(param_2 + 0x2048) + 8);
      }
      psVar11 = (short *)FUN_14171cec0(&DAT_142c64650,uVar20);
    }
  }
  psVar12 = psVar11;
  if (*(char *)(param_2 + 0x2050) == '\0') {
    psVar12 = (short *)(param_2 + 0x38);
  }
  FUN_1413f9540(*(undefined8 *)(param_1 + 0x1d8),psVar12);
  if ((*(longlong **)(param_2 + 0x28) == (longlong *)0x0) ||
     (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x28) + 0x48))(), cVar8 == '\0')) {
    uVar16 = *(undefined8 *)(param_1 + 0x1d8);
    psVar12 = _DAT_142c0a268;
LAB_1413fc16f:
    FUN_1413f94b0(uVar16,psVar12);
  }
  else {
    plVar13 = *(longlong **)(param_2 + 0x28);
    uVar16 = *(undefined8 *)(param_1 + 0x1d8);
    if ((plVar13 != (longlong *)0x0) &&
       (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')) {
      psVar12 = (short *)FUN_141713db0(plVar13);
      goto LAB_1413fc16f;
    }
  }
  lVar19 = *(longlong *)(param_1 + 0x1d8);
  if (((byte)*(undefined4 *)(lVar19 + 0x40) & 3) == 3) {
    if (*(longlong *)(lVar19 + 8) != 0) {
      uVar18 = *(uint *)(lVar19 + 0x10);
      if (uVar18 == 0xffffffff) {
        iVar10 = FUN_141ede760();
        uVar18 = (uint)(iVar10 != 0);
        *(uint *)(lVar19 + 0x10) = uVar18;
      }
      if (uVar18 == 0) goto LAB_1413fc1ae;
    }
  }
  else {
LAB_1413fc1ae:
    FUN_1413fb7d0(param_1);
  }
  if (*(char *)(param_2 + 0x2179) != '\0') {
    if (iVar9 == 0) {
      iVar9 = *(int *)(param_2 + 0x217c);
    }
    if (*(char *)(param_2 + 0x2050) == '\0') {
      psVar11 = (short *)(param_2 + 0x38);
    }
    psVar12 = _DAT_142c0a268;
    if ((*(longlong **)(param_2 + 0x28) != (longlong *)0x0) &&
       (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x28) + 0x48))(), psVar12 = _DAT_142c0a268,
       cVar8 != '\0')) {
      psVar12 = (short *)FUN_141713db0(*(undefined8 *)(param_2 + 0x28));
    }
    if ((*(longlong **)(param_2 + 0x28) == (longlong *)0x0) ||
       (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x28) + 0x48))(), cVar8 == '\0')) {
      uVar15 = 0;
    }
    else {
      uVar15 = *(undefined2 *)(*(longlong *)(param_2 + 0x28) + 8);
    }
    iVar10 = 0;
    FUN_1417d8820(uVar15,psVar11,psVar12,iVar9);
    FUN_140014c70();
    if ((psVar11 != (short *)0x0) && (iVar9 = iVar10, *psVar11 != 0)) {
      do {
        psVar11 = psVar11 + 1;
        iVar9 = iVar9 + 1;
      } while (*psVar11 != 0);
      if ((iVar9 != 0) && (*(longlong *)(param_1 + 0x1d8) != 0)) {
        plVar13 = (longlong *)FUN_1400b1bc0();
        lVar19 = *plVar13;
        lVar14 = FUN_1417ea330();
        cVar8 = func_0x0001417ea420(lVar14 + 8,10);
        if ((cVar8 == '\x01') || (*(int *)(lVar19 + 8) == 0)) {
          iVar10 = 1;
        }
        lVar19 = *(longlong *)(*(longlong *)(param_1 + 0x1d8) + 0x1b0);
        if (lVar19 != 0) {
          plVar13 = (longlong *)
                    FUN_141d15440(lVar19 + 0x140,3 - (uint)(*(int *)(lVar19 + 0x1b8) != 0));
          if ((plVar13 != (longlong *)0x0) ||
             (plVar13 = (longlong *)func_0x000141d15980(lVar19 + 0x140), plVar13 != (longlong *)0x0)
             ) {
            (**(code **)(*plVar13 + 0x110))(plVar13,iVar10);
          }
        }
      }
    }
  }
  uVar2 = _DAT_142756574;
  if (*(int *)(param_2 + 0x2060) != -1) {
    FUN_1417d8950(*(undefined8 *)(param_1 + 0x1e8),*(int *)(param_2 + 0x2060),
                  *(undefined4 *)(param_2 + 0x2064));
    (**(code **)(**(longlong **)(param_1 + 0x1e8) + 0x108))(*(longlong **)(param_1 + 0x1e8),1);
    lVar14 = *(longlong *)(param_1 + 0x1e8);
    lVar19 = lVar14 + 0xa8;
    iVar9 = FUN_141ed1040(lVar19,_DAT_142115ea8);
    if (iVar9 == 0) {
      FUN_141ede800(lVar14);
      FUN_141ed4880(lVar19,_DAT_142115ea8,0,uVar2);
    }
  }
  if (*(int *)(param_2 + 0x2068) != -1) {
    (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x268))
              (*(longlong **)(param_1 + 0x1f0),*(int *)(param_2 + 0x2068),
               *(undefined4 *)(param_2 + 0x206c));
    (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x108))(*(longlong **)(param_1 + 0x1f0),1);
    (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x240))();
  }
  if ((*(longlong **)(param_2 + 0x28) == (longlong *)0x0) ||
     (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x28) + 0x48))(), cVar8 == '\0')) {
    if ((*(longlong **)(param_2 + 0x30) != (longlong *)0x0) &&
       (cVar8 = (**(code **)(**(longlong **)(param_2 + 0x30) + 0x48))(), cVar8 != '\0')) {
      uStack_c0 = 0x500000000;
      iVar9 = 0;
      do {
        lVar19 = (longlong)iVar9;
        if (*(longlong *)(param_1 + 0x1f8 + lVar19 * 8) == *(longlong *)(param_2 + 0x30)) {
          FUN_14168f750(*(undefined8 *)(*(longlong *)(param_1 + 0x1b0 + lVar19 * 8) + 0x1a0));
        }
        else {
          lVar19 = *(longlong *)(*(longlong *)(param_1 + 0x1b0 + lVar19 * 8) + 0x1a0);
          uVar18 = *(uint *)(lVar19 + 0x1d0);
          if (((uVar18 & 4) == 0) && ((uVar18 & 0x10) == 0)) {
            if ((uVar18 & 0x20) != 0) {
              FUN_1416617e0(lVar19);
            }
            FUN_141ed4880(lVar19 + 0xa8,_DAT_142116f80,0,uVar2);
            *(uint *)(lVar19 + 0x1d0) = *(uint *)(lVar19 + 0x1d0) | 4;
            *(undefined1 *)(lVar19 + 0x1dc) = 1;
          }
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 != 5);
    }
  }
  else {
    uStack_c0 = 0x500000000;
    iVar9 = 0;
    do {
      lVar19 = (longlong)iVar9;
      if (*(longlong *)(param_1 + 0x1f8 + lVar19 * 8) == *(longlong *)(param_2 + 0x28)) {
        FUN_14168f750(*(undefined8 *)(*(longlong *)(param_1 + 0x1b0 + lVar19 * 8) + 0x1a0));
      }
      else {
        lVar19 = *(longlong *)(*(longlong *)(param_1 + 0x1b0 + lVar19 * 8) + 0x1a0);
        uVar18 = *(uint *)(lVar19 + 0x1d0);
        if (((uVar18 & 4) == 0) && ((uVar18 & 0x10) == 0)) {
          if ((uVar18 & 0x20) != 0) {
            FUN_1416617e0(lVar19);
          }
          FUN_141ed4880(lVar19 + 0xa8,_DAT_142116f80,0,uVar2);
          *(uint *)(lVar19 + 0x1d0) = *(uint *)(lVar19 + 0x1d0) | 4;
          *(undefined1 *)(lVar19 + 0x1dc) = 1;
        }
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 != 5);
  }
  if (*(longlong *)(param_2 + 0x2070) != 0) {
    lVar19 = *(longlong *)(param_1 + 0x1d8);
    if (((byte)*(undefined4 *)(lVar19 + 0x40) & 3) == 3) {
      if (*(longlong *)(lVar19 + 8) != 0) {
        uVar18 = *(uint *)(lVar19 + 0x10);
        if (uVar18 == 0xffffffff) {
          iVar9 = FUN_141ede760();
          uVar18 = (uint)(iVar9 != 0);
          *(uint *)(lVar19 + 0x10) = (uint)(iVar9 != 0);
        }
        if (uVar18 == 0) {
          bVar21 = false;
          goto LAB_1413fc5c1;
        }
      }
      bVar21 = true;
      (**(code **)(**(longlong **)(param_1 + 0x1d8) + 0x108))(*(longlong **)(param_1 + 0x1d8),0);
    }
    else {
      bVar21 = false;
    }
LAB_1413fc5c1:
    if (*(ulonglong *)(param_2 + 0x2078) < 2) {
      if ((*(longlong *)(param_2 + 0x20c8) == *(longlong *)(param_2 + 0x20d0)) ||
         (puVar4 = *(undefined8 **)(param_2 + 0x2118), puVar4 == (undefined8 *)0x0)) {
        uStack_e0 = uStack_e0 & 0xffffff00;
        puStack_e8 = (ulonglong *)CONCAT44(puStack_e8._4_4_,0x7fffffff);
        iVar9 = FUN_140016710(*(undefined8 *)(param_2 + 0x2080),0x4d0,0x4ac,0);
        uVar18 = (uint)(iVar9 == 0);
      }
      else {
        puStack_70 = (ulonglong *)0x0;
        puStack_70 = (ulonglong *)(**(code **)*puVar4)(puVar4,auStack_b8 + 2);
        puStack_e8 = (ulonglong *)CONCAT44(puStack_e8._4_4_,0x4ac);
        uStack_d8 = param_1;
        iVar9 = FUN_1400e6d70(*(undefined8 *)(param_2 + 0x2080),param_2 + 0x20c8,auStack_b8 + 2,
                              0x4d0);
        uVar18 = (uint)(iVar9 == 0);
        if (puStack_70 != (ulonglong *)0x0) {
          (**(code **)(*puStack_70 + 0x20))
                    (puStack_70,
                     CONCAT71((int7)((ulonglong)(auStack_b8 + 2) >> 8),puStack_70 != auStack_b8 + 2)
                    );
          puStack_70 = (ulonglong *)0x0;
        }
      }
    }
    else {
      FUN_141d14b00(param_1 + 0x140,auStack_b8,9);
      uStack_d8 = 0;
      puStack_e8 = auStack_b8;
      uVar18 = FUN_1417d8a00(*(undefined8 *)(param_2 + 0x2070),*(undefined4 *)(param_2 + 0x2078),
                             *(undefined8 *)(param_2 + 0x2080),0);
    }
    plVar13 = *(longlong **)(param_2 + 0x20c0);
    if (plVar13 != (longlong *)0x0) {
      uStack_c0 = CONCAT44(uStack_c0._4_4_,uVar18);
      (**(code **)(*plVar13 + 0x10))(plVar13,&uStack_c0);
    }
    if (bVar21) {
      (**(code **)(**(longlong **)(param_1 + 0x1d8) + 0x108))(*(longlong **)(param_1 + 0x1d8),0);
    }
  }
  if (*(longlong *)(param_1 + 0x2508) != 0) {
    uVar1 = *(ushort *)(param_2 + 0x2124);
    if ((ushort)(uVar1 - 1) < 300) {
      if (300 < (ulonglong)uVar1) {
        FUN_140584f70();
        pcVar5 = (code *)swi(3);
        (*pcVar5)();
        return;
      }
      plVar13 = *(longlong **)(_DAT_142e98bc8 + 0x57a4d0 + (ulonglong)uVar1 * 8);
      if ((plVar13 != (longlong *)0x0) &&
         (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')) {
        (**(code **)(**(longlong **)(param_1 + 0x2508) + 0x108))(*(longlong **)(param_1 + 0x2508),1)
        ;
        FUN_1413f8920(*(undefined8 *)(param_1 + 0x2508),plVar13);
        if (*(longlong *)(param_1 + 0x2508) != 0) {
          FUN_1413f8f40();
        }
        goto LAB_1413fc78c;
      }
    }
    (**(code **)(**(longlong **)(param_1 + 0x2508) + 0x108))(*(longlong **)(param_1 + 0x2508),0);
  }
LAB_1413fc78c:
  plVar13 = *(longlong **)(param_1 + 0x2510);
  if (plVar13 != (longlong *)0x0) {
    if (*(longlong *)(param_2 + 0x2128) == 0) {
      (**(code **)(*plVar13 + 0x108))(plVar13,0);
    }
    else {
      (**(code **)(*plVar13 + 0x108))(plVar13,1);
      FUN_1413f79f0(*(undefined8 *)(param_1 + 0x2510),*(undefined8 *)(param_2 + 0x2128));
      if (*(longlong *)(param_1 + 0x2510) != 0) {
        FUN_1413f8f40();
      }
    }
  }
  plVar13 = *(longlong **)(param_1 + 0x2518);
  if (plVar13 != (longlong *)0x0) {
    if (*(char *)(param_2 + 0x2180) == '\0') {
      (**(code **)(*plVar13 + 0x108))(plVar13,0);
    }
    else {
      (**(code **)(*plVar13 + 0x108))(plVar13,1);
      FUN_1413f8bf0(*(undefined8 *)(param_1 + 0x2518),param_2 + 0x2182);
      if (*(longlong *)(param_1 + 0x2518) != 0) {
        FUN_1413f8f40();
      }
    }
  }
  *(undefined1 *)(param_1 + 0x24a9) = 1;
LAB_1413fc837:
  FUN_1412286e0(uStack_50 ^ (ulonglong)auStack_108);
  return;
}

