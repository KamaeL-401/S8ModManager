
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141758b30(longlong *param_1,longlong *param_2,char param_3,char param_4,int param_5)

{
  ushort uVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined *puVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  byte bVar8;
  uint uVar9;
  longlong *plVar10;
  longlong *plVar11;
  longlong *plVar12;
  longlong *plVar13;
  longlong *plVar14;
  undefined8 uVar15;
  int iVar16;
  ulonglong uVar17;
  longlong lVar18;
  uint uVar19;
  longlong *plVar20;
  ulonglong uVar21;
  ulonglong uVar22;
  ulonglong in_stack_ffffffffffffff48;
  undefined4 uVar23;
  longlong lStack_78;
  undefined8 *puStack_70;
  undefined8 *puStack_68;
  undefined *puStack_58;
  undefined8 *puStack_50;
  undefined8 uStack_48;
  undefined1 uStack_40;
  undefined1 uStack_3f;
  undefined8 uStack_38;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_38 = 0xfffffffffffffffe;
  cVar5 = (**(code **)(*param_1 + 0x48))();
  if (cVar5 == '\0') {
    return;
  }
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar5 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar5 == '\0') {
    return;
  }
  if (param_3 == '\0') {
    plVar2 = (longlong *)param_1[2];
    if (plVar2 == param_2) {
      return;
    }
    if ((((plVar2 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 == '\0')) ||
        ((byte)((char)plVar2[1] - 0xcU) < 3)) && (*(char *)((longlong)param_1 + 0x81) != '\r')) {
      cVar5 = (**(code **)(*param_1 + 0x48))(param_1);
      if (cVar5 == '\0') {
        return;
      }
      if ((longlong *)param_1[2] == (longlong *)0x0) {
        return;
      }
      cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))();
      if (cVar5 == '\0') {
        return;
      }
      if (*(char *)(param_1[2] + 8) != '\x0e') {
        return;
      }
      if (*(char *)((longlong)param_1 + 0x81) != '\x02') {
        return;
      }
    }
  }
  cVar5 = (char)param_2[1];
  plVar2 = (longlong *)param_1[2];
  plVar3 = (longlong *)param_1[3];
  plVar10 = (longlong *)FUN_1417100c0(param_1);
  plVar20 = (longlong *)param_1[4];
  if ((plVar3 == (longlong *)0x0) || (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 == '\0'))
  {
    plVar11 = (longlong *)0x0;
  }
  else {
    plVar11 = (longlong *)plVar3[0x18];
  }
  if ((plVar10 == (longlong *)0x0) ||
     (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 == '\0')) {
    plVar12 = (longlong *)0x0;
  }
  else {
    plVar12 = (longlong *)plVar10[4];
  }
  if ((plVar20 == (longlong *)0x0) ||
     (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 == '\0')) {
    plVar13 = (longlong *)0x0;
  }
  else {
    plVar13 = (longlong *)plVar20[0x13];
  }
  if ((plVar20 == (longlong *)0x0) ||
     (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 == '\0')) {
    plVar14 = (longlong *)0x0;
  }
  else {
    plVar14 = (longlong *)FUN_1417b7dc0(plVar20);
  }
  cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
  if (((cVar6 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) && (cVar5 == '\a')) {
    *(undefined1 *)(_DAT_142e98bc8 + 0x7229) = 0;
  }
  cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
  lVar18 = _DAT_142e98bc8;
  if ((cVar6 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    if (*(byte *)(param_2 + 1) < 9) {
      cVar6 = (&UNK_14268d438)[*(byte *)(param_2 + 1)];
    }
    else {
      cVar6 = '\x02';
    }
    if (*(char *)(_DAT_142e98bc8 + 0x5c48) == cVar6) {
      cVar7 = FUN_141721310(param_1);
      if ((byte)(cVar7 - 1U) < 0xb) {
        *(char *)(lVar18 + 0x5c48) = cVar7;
      }
      *(undefined1 *)(lVar18 + 0x5c49) = 0;
      *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) | 0x400;
    }
    if (*(byte *)(plVar2 + 1) < 9) {
      cVar7 = (&UNK_14268d438)[*(byte *)(plVar2 + 1)];
    }
    else {
      cVar7 = '\x02';
    }
    if (cVar6 != cVar7) {
      *(uint *)(lVar18 + 0x71e4) = *(uint *)(lVar18 + 0x71e4) | 0x8000;
    }
  }
  FUN_141711320(param_1,param_2);
  if (cVar5 == '\x01') {
    param_1[0x1e] = *(longlong *)(_DAT_142e98bc8 + 0x546e00);
    *(undefined4 *)((longlong)param_1 + 0x374) = 0xffffffff;
    if ((plVar3 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0')) {
      if (((byte)(param_4 - 1U) < 0x14) && (plVar11 != (longlong *)0x0)) {
        cVar6 = (**(code **)(*plVar11 + 0x48))(plVar11);
        uVar23 = (undefined4)(in_stack_ffffffffffffff48 >> 0x20);
        if (cVar6 != '\0') {
          uVar15 = FUN_1416e7520(_DAT_142e98bc8,param_4);
          in_stack_ffffffffffffff48 = CONCAT44(uVar23,1);
          FUN_141758b30(plVar11,uVar15,0,0,in_stack_ffffffffffffff48);
        }
      }
      plVar3[0x18] = (longlong)param_1;
      FUN_141710a40(plVar3,&lStack_78);
      uStack_40 = (undefined1)plVar3[1];
      puStack_50 = (undefined8 *)0x0;
      uStack_48 = 0;
      puStack_58 = &UNK_1425955f8;
      uStack_3f = 0;
      if (puStack_70 != (undefined8 *)0x0) {
        do {
          plVar20 = (longlong *)*puStack_70;
          if (((plVar20 != (longlong *)0x0) &&
              (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 != '\0')) &&
             (plVar20 != param_1)) {
            FUN_1417b5eb0(param_1,plVar20);
          }
          do {
            puStack_70 = (undefined8 *)puStack_70[1];
            if (puStack_70 == puStack_68) break;
            cVar6 = (**(code **)(lStack_78 + 8))(&lStack_78);
          } while (cVar6 == '\0');
        } while (puStack_70 != puStack_50);
      }
      if ((char)plVar2[1] != '\b') {
        FUN_1417b58a0(param_1,0);
      }
    }
    *(undefined1 *)(param_1 + 0x25) = 0;
    param_1[0x26] = 0;
    *(uint *)(param_1 + 100) = *(uint *)(param_1 + 100) & 0xfffeffff;
    FUN_141758ab0(param_1);
    param_1[0x66] = 0;
    *(undefined4 *)((longlong)param_1 + 0x374) = 0xffffffff;
    func_0x0001416e7d80(_DAT_142e98bc8 + 0x72c8,param_1);
    goto LAB_14175916d;
  }
  if (cVar5 == '\b') {
    lVar18 = *(longlong *)(_DAT_142e98bc8 + 0x546e08);
LAB_141758f43:
    param_1[0x1e] = lVar18;
    *(undefined4 *)((longlong)param_1 + 0x374) = 0xffffffff;
  }
  else {
    if (cVar5 == '\t') {
      lVar18 = *(longlong *)(_DAT_142e98bc8 + 0x546e10);
      goto LAB_141758f43;
    }
    if (cVar5 == '\n') {
      param_1[0x1e] = 0;
      *(undefined4 *)((longlong)param_1 + 0x374) = 0xffffffff;
    }
    else {
      if (cVar5 == '\x02') {
        if ((plVar10 != (longlong *)0x0) &&
           (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 != '\0')) {
          if (((byte)(param_4 - 1U) < 0x14) && (plVar12 != (longlong *)0x0)) {
            cVar6 = (**(code **)(*plVar12 + 0x48))(plVar12);
            uVar23 = (undefined4)(in_stack_ffffffffffffff48 >> 0x20);
            if (cVar6 != '\0') {
              uVar15 = FUN_1416e7520(_DAT_142e98bc8,param_4);
              in_stack_ffffffffffffff48 = CONCAT44(uVar23,1);
              FUN_141758b30(plVar12,uVar15,0,0,in_stack_ffffffffffffff48);
            }
          }
          plVar10[4] = (longlong)param_1;
          *(uint *)(param_1 + 100) = *(uint *)(param_1 + 100) & 0xfffeffff;
          FUN_141758ab0(param_1);
        }
        goto LAB_14175916d;
      }
      if (cVar5 == '\x03') {
        if ((plVar20 != (longlong *)0x0) &&
           (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 != '\0')) {
          if (((byte)(param_4 - 1U) < 0x14) && (plVar13 != (longlong *)0x0)) {
            cVar6 = (**(code **)(*plVar13 + 0x48))(plVar13);
            uVar23 = (undefined4)(in_stack_ffffffffffffff48 >> 0x20);
            if (cVar6 != '\0') {
              uVar15 = FUN_1416e7520(_DAT_142e98bc8,param_4);
              in_stack_ffffffffffffff48 = CONCAT44(uVar23,1);
              FUN_141758b30(plVar13,uVar15,0,0,in_stack_ffffffffffffff48);
            }
          }
          plVar20[0x13] = (longlong)param_1;
          FUN_141758ab0(param_1);
        }
        goto LAB_14175916d;
      }
      if ((byte)(cVar5 - 4U) < 3) {
        if (((plVar20 != (longlong *)0x0) &&
            (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 != '\0')) &&
           (((byte)(param_4 - 1U) < 0x14 && (plVar14 != (longlong *)0x0)))) {
          cVar6 = (**(code **)(*plVar14 + 0x48))(plVar14);
          uVar23 = (undefined4)(in_stack_ffffffffffffff48 >> 0x20);
          if (cVar6 != '\0') {
            uVar15 = FUN_1416e7520(_DAT_142e98bc8,param_4);
            in_stack_ffffffffffffff48 = CONCAT44(uVar23,1);
            FUN_141758b30(plVar14,uVar15,0,0,in_stack_ffffffffffffff48);
          }
        }
        goto LAB_14175916d;
      }
    }
  }
  if (cVar5 == '\b') {
    *(undefined1 *)(param_1 + 0x25) = 0;
    param_1[0x26] = 0;
    if ((char)plVar2[1] == '\t') {
      FUN_1417b58a0(param_1,0);
    }
    *(uint *)(param_1 + 100) = *(uint *)(param_1 + 100) & 0xfffeffff;
  }
  else if (cVar5 != '\t') {
    if (cVar5 != '\n') goto LAB_14175916d;
    param_1[3] = 0;
    lVar18 = FUN_140685840();
    bVar8 = *(byte *)(lVar18 + 0x2b24);
    if (0x24 < *(byte *)(lVar18 + 0x2b24)) {
      bVar8 = 0x24;
    }
    *(byte *)((longlong)param_1 + 0x30a) = bVar8;
  }
  FUN_141758ab0(param_1);
  param_1[0x66] = 0;
  *(undefined4 *)((longlong)param_1 + 0x374) = 0xffffffff;
LAB_14175916d:
  uVar21 = 0;
  if (((((char)plVar2[1] == '\x01') &&
       ((((cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 == '\0' ||
          (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
         (plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar20 != (longlong *)0x0)) &&
        ((cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 != '\0' &&
         (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), cVar6 != '\0')))))) &&
      (cVar6 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar6 != '\0')) &&
     (((plVar10 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_1,plVar20),
       plVar10 != (longlong *)0x0 &&
       (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 != '\0')) &&
      (((char)plVar10[3] == '\x01' && ((*(byte *)((longlong)plVar10 + 0x19) & 1) == 0)))))) {
    if (param_5 != 0) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)param_1[1];
      _DAT_142c6719a = 0;
      lVar18 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar18 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar18 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x827 + lVar18)
                 + lVar18;
      }
      in_stack_ffffffffffffff48 = 0;
      FUN_14171ff10(&DAT_142c64650,lVar18,0,0,0);
      uVar15 = FUN_14171cec0(&DAT_142c64650,0xef427);
      FUN_14000fd60(uVar15,0,0);
    }
    in_stack_ffffffffffffff48 = in_stack_ffffffffffffff48 & 0xffffffffffffff00;
    FUN_1417bb280(param_1,plVar20);
  }
  plVar20 = (longlong *)(_DAT_142e98bc8 + 0x57ae38);
  uVar17 = (ulonglong)((longlong)(_DAT_142e98bc8 + 0x580bf8U) + (7 - (longlong)plVar20)) >> 3;
  if ((longlong *)(_DAT_142e98bc8 + 0x580bf8U) < plVar20) {
    uVar17 = uVar21;
  }
  uVar22 = uVar21;
  if (uVar17 != 0) {
    do {
      plVar10 = (longlong *)*plVar20;
      if (((plVar10 != (longlong *)0x0) &&
          (cVar6 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar6 != '\0')) &&
         (((char)plVar10[1] == '\x04' &&
          ((param_1 == (longlong *)plVar10[2] || (param_1 == (longlong *)plVar10[3])))))) {
        uVar15 = FUN_141711720(plVar10,param_1);
        FUN_14174a6e0(param_1,uVar15,param_5);
      }
      plVar20 = plVar20 + 1;
      uVar22 = uVar22 + 1;
    } while (uVar22 != uVar17);
  }
  cVar6 = (**(code **)(*plVar2 + 0x48))(plVar2);
  if ((((cVar6 != '\0') &&
       (cVar6 = (**(code **)(*param_1 + 0x48))(param_1), lVar18 = _DAT_142e98bc8, cVar6 != '\0')) &&
      (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
     ((1 < (byte)((char)plVar2[1] - 10U) && (cVar5 == '\n')))) {
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed56b) = 0;
    *(undefined1 *)(lVar18 + 0x1ed590) = 0;
    *(undefined2 *)(lVar18 + 0x1ed593) = 0;
    *(undefined1 *)(lVar18 + 0x1ed595) = 0;
    *(undefined4 *)(lVar18 + 0x1ed598) = 0;
    *(undefined2 *)(lVar18 + 0x1ed59c) = 0;
    plVar20 = (longlong *)(lVar18 + 0x554e08);
    if (plVar20 != (longlong *)(lVar18 + 0x557390)) {
      do {
        plVar10 = (longlong *)*plVar20;
        if (((plVar10 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), lVar18 = _DAT_142e98bc8, cVar5 != '\0'
            )) && ((*(char *)((longlong)plVar10 + 0xc) == '\x01' &&
                   (plVar11 = (longlong *)plVar10[2], plVar11 != (longlong *)0x0)))) {
          cVar5 = (**(code **)(*plVar11 + 0x48))(plVar11);
          uVar23 = (undefined4)(in_stack_ffffffffffffff48 >> 0x20);
          lVar18 = _DAT_142e98bc8;
          if ((cVar5 != '\0') &&
             ((*(char *)((longlong)plVar11 + 0xc) == '\x04' ||
              (*(char *)((longlong)plVar11 + 0xc) == '\a')))) {
            uVar1 = *(ushort *)(plVar11 + 1);
            if (((0x39 < uVar1) || ((0x200460000000000U >> ((ulonglong)uVar1 & 0x3f) & 1) == 0)) &&
               ((uVar1 != 0x7e && (uVar1 != 0x87)))) {
              *(undefined2 *)(plVar10 + 0x1f) = 0;
              *(undefined2 *)(plVar10 + 0x20) = 0;
              *(undefined1 *)((longlong)plVar10 + 0x102) = 0;
              *(undefined2 *)((longlong)plVar10 + 0xfd) = 0;
              *(undefined2 *)(plVar11 + 0xc) = 0;
              *(undefined1 *)(plVar11 + 9) = 0;
              *(bool *)((longlong)plVar11 + 0x62) = *(char *)((longlong)plVar11 + 0x62) == '\x01';
              *(undefined2 *)((longlong)plVar11 + 0x66) = 0;
              *(undefined1 *)(plVar11 + 0xd) = 0;
              *(undefined2 *)((longlong)plVar11 + 0x6a) = 0;
              *(undefined1 *)((longlong)plVar11 + 0x6c) = 0;
              *(undefined2 *)((longlong)plVar11 + 0x6e) = 0;
              *(undefined1 *)(plVar11 + 0xe) = 0;
              uVar17 = uVar21;
              do {
                iVar16 = (int)uVar17;
                plVar11[uVar17 + 0xf] = 0;
                if (iVar16 + 1U < 5) {
                  plVar11[(ulonglong)(iVar16 + 1U) + 0xf] = 0;
                }
                if (iVar16 + 2U < 5) {
                  plVar11[(ulonglong)(iVar16 + 2U) + 0xf] = 0;
                }
                if (iVar16 + 3U < 5) {
                  plVar11[(ulonglong)(iVar16 + 3U) + 0xf] = 0;
                }
                if (iVar16 + 4U < 5) {
                  plVar11[(ulonglong)(iVar16 + 4U) + 0xf] = 0;
                }
                uVar17 = (ulonglong)(iVar16 + 5U);
                uVar22 = uVar21;
              } while (iVar16 + 5U < 5);
              do {
                iVar16 = (int)uVar22;
                plVar11[uVar22 + 0x14] = 0;
                if (iVar16 + 1U < 5) {
                  plVar11[(ulonglong)(iVar16 + 1U) + 0x14] = 0;
                }
                if (iVar16 + 2U < 5) {
                  plVar11[(ulonglong)(iVar16 + 2U) + 0x14] = 0;
                }
                if (iVar16 + 3U < 5) {
                  plVar11[(ulonglong)(iVar16 + 3U) + 0x14] = 0;
                }
                if (iVar16 + 4U < 5) {
                  plVar11[(ulonglong)(iVar16 + 4U) + 0x14] = 0;
                }
                uVar22 = (ulonglong)(iVar16 + 5U);
              } while (iVar16 + 5U < 5);
              *(undefined1 *)((longlong)plVar11 + 0x65) = 0;
              puStack_58 = (undefined *)0x0;
              puStack_50 = (undefined8 *)0x0;
              uStack_48 = 0;
              uVar15 = FUN_140168930(&lStack_78,&puStack_58);
              in_stack_ffffffffffffff48 = CONCAT44(uVar23,1);
              FUN_141b8e100(plVar11,uVar15,1,0,in_stack_ffffffffffffff48);
              puVar4 = puStack_58;
              lVar18 = _DAT_142e98bc8;
              if (puStack_58 != (undefined *)0x0) {
                lVar18 = FUN_140014ed0();
                (**(code **)(**(longlong **)(lVar18 + 0x28) + 0x58))
                          (*(longlong **)(lVar18 + 0x28),puVar4);
                lVar18 = _DAT_142e98bc8;
              }
            }
          }
        }
        plVar20 = plVar20 + 1;
      } while (plVar20 != (longlong *)(lVar18 + 0x557390));
    }
    *(uint *)(lVar18 + 0x71e4) = *(uint *)(lVar18 + 0x71e4) | 0x100;
  }
  cVar5 = (**(code **)(*param_1 + 0x48))(param_1);
  lVar18 = _DAT_142e98bc8;
  if ((cVar5 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    plVar20 = (longlong *)param_1[2];
    cVar5 = FUN_14173e150(plVar2,plVar20);
    if (cVar5 == '\0') {
      if ((((longlong *)param_1[2] != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 != '\0')) &&
         (*(char *)(param_1[2] + 8) == '\x02')) {
        *(undefined1 *)(lVar18 + 0x1ed59a) = 1;
      }
      if ((((longlong *)param_1[2] != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 != '\0')) &&
         (*(char *)(param_1[2] + 8) == '\x03')) {
        *(undefined1 *)(lVar18 + 0x1ed59b) = 1;
      }
      plVar10 = (longlong *)param_1[2];
      if (((plVar10 != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0')) &&
         ((byte)((char)plVar10[1] - 4U) < 3)) {
        *(undefined1 *)(lVar18 + 0x1ed59c) = 1;
      }
    }
    if (((((((longlong *)param_1[2] != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 != '\0')) &&
          (*(char *)(param_1[2] + 8) == '\x02')) ||
         ((((longlong *)param_1[2] != (longlong *)0x0 &&
           (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 != '\0')) &&
          (*(char *)(param_1[2] + 8) == '\x01')))) ||
        ((((longlong *)param_1[2] != (longlong *)0x0 &&
          (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 != '\0')) &&
         (*(char *)(param_1[2] + 8) == '\b')))) &&
       ((1 < (byte)((char)plVar2[1] - 1U) && ((char)plVar2[1] != '\b')))) {
      *(uint *)(_DAT_142e98bc8 + 0x71e4) = *(uint *)(_DAT_142e98bc8 + 0x71e4) | 0x100;
    }
    cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if (((((cVar5 != '\0') && ((char)plVar2[1] == '\n')) && (plVar20 != (longlong *)0x0)) &&
        (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) &&
       (((cVar5 = FUN_140015420(param_1), cVar5 != '\0' ||
         (cVar5 = FUN_140015460(param_1), cVar5 != '\0')) ||
        (((plVar20 = (longlong *)param_1[2], plVar20 != (longlong *)0x0 &&
          ((cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0' &&
           ((byte)((char)plVar20[1] - 4U) < 3)))) || (cVar5 = FUN_14009f060(param_1), cVar5 != '\0')
         ))))) {
      *(undefined1 *)(lVar18 + 0x1ed59d) = 1;
    }
    plVar20 = (longlong *)param_1[0x1e];
    if ((plVar20 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) {
      FUN_1417b84b0((char)plVar20[1],0);
    }
  }
  if ((((plVar3 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) && ((char)plVar2[1] == '\b'))
     && (((char)plVar3[0x3c] != '\0' || ((*(byte *)(plVar3 + 0x51) & 4) != 0)))) {
    uVar19 = *(uint *)((longlong)plVar3 + 0x284);
    uVar9 = FUN_1417969c0(plVar3);
    if (uVar9 < uVar19) {
      uVar19 = uVar9;
    }
    *(uint *)((longlong)plVar3 + 0x284) = uVar19;
  }
  return;
}

