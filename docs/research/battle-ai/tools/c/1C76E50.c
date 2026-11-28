
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c76e50(undefined8 param_1)

{
  ulonglong *puVar1;
  byte bVar2;
  longlong *plVar3;
  code *pcVar4;
  char cVar5;
  undefined1 uVar6;
  ushort uVar7;
  uint uVar8;
  undefined4 uVar10;
  undefined8 uVar11;
  ushort uVar12;
  int iVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong lVar16;
  longlong *plVar17;
  longlong *plVar18;
  ulonglong uVar19;
  longlong lVar20;
  uint uVar21;
  byte *pbVar22;
  longlong *plVar23;
  undefined1 auStack_b8 [32];
  ulonglong uStack_98;
  undefined1 uStack_90;
  undefined1 uStack_88;
  undefined1 uStack_80;
  undefined1 uStack_78;
  undefined4 uStack_68;
  int iStack_64;
  uint uStack_60;
  uint uStack_5c;
  undefined8 uStack_58;
  ushort uStack_50;
  undefined1 uStack_4e;
  longlong *plStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  ulonglong uStack_30;
  int iVar9;
  
  uStack_40 = 0xfffffffffffffffe;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_b8;
  uVar10 = *(undefined4 *)(_DAT_142e98bc8 + 0x72e6);
  uVar12 = *(ushort *)(_DAT_142e98bc8 + 0x72d0);
  uVar7 = (ushort)uVar10;
  if (uVar7 <= uVar12) {
    if ((uVar12 != uVar7) || ((byte)((uint)uVar10 >> 0x10) <= *(byte *)(_DAT_142e98bc8 + 0x72d2))) {
      uVar12 = ((uVar12 - uVar7) * 0xc - ((ushort)((uint)uVar10 >> 0x10) & 0xff)) +
               (ushort)*(byte *)(_DAT_142e98bc8 + 0x72d2);
      uVar19 = (ulonglong)uVar12 / 0xc;
      uStack_38._0_3_ = CONCAT12((char)uVar12 + (char)uVar19 * -0xc + '\x01',(short)uVar19);
      uVar10 = (undefined4)uStack_38;
      goto LAB_141c76f04;
    }
  }
  uVar10 = *(undefined4 *)(_DAT_142e98bc8 + 0x72d0);
LAB_141c76f04:
  if (((ushort)(((ushort)((uint)uVar10 >> 0x10) & 0xff) + (short)uVar10 * 0xc) != 1) &&
     (iVar13 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1,
     iVar13 == (iVar13 / 3 + (iVar13 >> 0x1f) +
               (int)(((longlong)iVar13 / 3 + ((longlong)iVar13 >> 0x3f) & 0xffffffffU) >> 0x1f)) * 3
     )) {
    FUN_1417463e0(iVar13,0);
    FUN_141c76c60();
    FUN_141c76360();
    cVar5 = FUN_141c67f90();
    if (cVar5 == '\0') {
      cVar5 = FUN_14176c560();
      if (cVar5 == '\0') {
        FUN_141c71530();
        FUN_141c71110();
        plVar23 = (longlong *)0x0;
        plVar18 = (longlong *)(_DAT_142e98bc8 + 0x1ebde8);
        if (*(char *)(_DAT_142e98bc8 + 0x1ebdf8) == '\0') {
          plVar18 = plVar23;
        }
        if ((plVar18 != (longlong *)0x0) &&
           ((iVar13 = FUN_141339290(plVar18), iVar13 == 0 ||
            (cVar5 = (**(code **)(*plVar18 + 0x18))(plVar18), cVar5 == '\0')))) {
          lVar16 = _DAT_142e98bc8;
          plVar18 = (longlong *)plVar18[1];
          plVar17 = (longlong *)(_DAT_142e98bc8 + 0x1ebde8);
          plVar14 = plVar17;
          if (*(char *)(_DAT_142e98bc8 + 0x1ebdf8) == '\0') {
            plVar14 = plVar23;
          }
          if ((plVar14 != (longlong *)0x0) &&
             ((**(code **)(*plVar14 + 0x10))(), *(char *)(lVar16 + 0x1ebdf8) != '\0')) {
            (**(code **)*plVar17)(plVar17,0);
            *(undefined1 *)(lVar16 + 0x1ebdf8) = 0;
          }
          if ((plVar18 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar5 != '\0')) {
            FUN_141720240(&DAT_142c64650);
            uVar12 = *(short *)((longlong)plVar18 + 10) + 0x52d6;
            lVar16 = _DAT_142c0a268;
            if ((uVar12 < 0x5824) &&
               (((*(char *)(_DAT_142c64390 + 0xc) == '\x01' && (_DAT_142c64390 != 0)) &&
                (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
              lVar16 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
              lVar16 = (ulonglong)
                       *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar12 +
                                lVar16) + lVar16;
            }
            uStack_98 = 0;
            FUN_14171ff10(&DAT_142c64650,lVar16,0,0);
            uVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x9c8e);
            FUN_14000fd60(uVar11,0,0);
          }
        }
        FUN_14132ec10();
        lVar16 = _DAT_142e98bc8;
        if (*(char *)(_DAT_142e98bc8 + 0x72d2) == '\x01') {
          FUN_14124e4c0(*(longlong *)(_DAT_142e98bc8 + 0x1ebe00) + 0x10,0,0x78);
        }
        FUN_141334230(*(undefined8 *)(lVar16 + 0x1ebe00));
        FUN_141c7f070();
        FUN_14176b6b0();
        lVar16 = _DAT_142e98bc8;
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar21 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar21 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            uStack_38 = CONCAT35(uStack_38._5_3_,0x403050201);
            pbVar22 = (byte *)&uStack_38;
            plVar17 = plVar23;
            do {
              bVar2 = *pbVar22;
              if (bVar2 == 1) {
                uVar12 = *(ushort *)((longlong)plVar14 + 0xce);
              }
              else if (bVar2 == 2) {
                uVar12 = *(ushort *)((longlong)plVar14 + 0xd2);
              }
              else if (bVar2 == 3) {
                uVar12 = (ushort)*(byte *)((longlong)plVar14 + 0xde);
              }
              else if (bVar2 == 4) {
                uVar12 = *(ushort *)((longlong)plVar14 + 0xd6);
              }
              else {
                uVar12 = 0;
                if (bVar2 == 5) {
                  uVar12 = *(ushort *)((longlong)plVar14 + 0xda);
                }
              }
              if (bVar2 == 1) {
                uVar7 = *(ushort *)(plVar14 + 0x1a);
LAB_141c77218:
                if (uVar7 <= uVar12) goto LAB_141c7721d;
              }
              else {
                if (bVar2 == 2) {
                  uVar7 = *(ushort *)((longlong)plVar14 + 0xd4);
                  goto LAB_141c77218;
                }
                if (bVar2 == 3) {
                  uVar7 = 100;
                  goto LAB_141c77218;
                }
                if (bVar2 == 4) {
                  uVar7 = *(ushort *)(plVar14 + 0x1b);
                  goto LAB_141c77218;
                }
                if (bVar2 == 5) {
                  uVar7 = *(ushort *)((longlong)plVar14 + 0xdc);
                  goto LAB_141c77218;
                }
LAB_141c7721d:
                if (((byte)(*(byte *)(plVar14 + 1) - 1) < 0x33) && ((byte)(bVar2 - 1) < 5)) {
                  puVar1 = (ulonglong *)(lVar16 + 0x1ebcd8 + (ulonglong)bVar2 * 8);
                  *puVar1 = *puVar1 | 1L << ((ulonglong)*(byte *)(plVar14 + 1) - 1 & 0x3f);
                }
              }
              uVar21 = (int)plVar17 + 1;
              plVar17 = (longlong *)(ulonglong)uVar21;
              pbVar22 = pbVar22 + 1;
            } while (uVar21 < 5);
          }
        }
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar21 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar21 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            FUN_141782130(plVar14,1);
          }
        }
        FUN_141c74440();
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x20) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar21 = **(uint **)(_DAT_142e98bc8 + 0x20);
          if ((_DAT_1434c8630 != 0) && (uVar21 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            if ((char)plVar14[5] != -1) {
              FUN_141931df0(plVar14,0,0,0);
            }
            if (((longlong *)plVar14[0xb] != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*(longlong *)plVar14[0xb] + 0x48))(), cVar5 != '\0')) {
              FUN_141932400(plVar14);
            }
          }
        }
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar21 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar21 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            FUN_14193cc40(plVar14);
          }
        }
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar21 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar21 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar21 * 8);
          }
        }
        uVar21 = 1;
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if (((((plVar14 != (longlong *)0x0) &&
                (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) &&
               ((longlong *)plVar14[0x12] != (longlong *)0x0)) &&
              ((cVar5 = (**(code **)(*(longlong *)plVar14[0x12] + 0x48))(), cVar5 != '\0' &&
               (*(longlong **)(plVar14[0x12] + 0x10) != (longlong *)0x0)))) &&
             (cVar5 = (**(code **)(**(longlong **)(plVar14[0x12] + 0x10) + 0x48))(), cVar5 != '\0'))
          {
            cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14);
            iVar13 = 0;
            if ((cVar5 == '\0') ||
               (iVar13 = FUN_1417a74b0(plVar14,*(undefined2 *)((longlong)plVar14 + 0xd2),1),
               iVar13 < 1)) {
              uVar8 = *(uint *)((longlong)plVar14 + 0xbc);
              iVar9 = -uVar8;
              if ((longlong)-iVar13 <= (longlong)(ulonglong)uVar8) {
                iVar9 = iVar13;
              }
              uVar8 = iVar9 + uVar8;
              if (999999 < uVar8) {
                uVar8 = 999999;
              }
              *(uint *)((longlong)plVar14 + 0xbc) = uVar8;
            }
            else {
              uVar8 = *(int *)((longlong)plVar14 + 0xbc) + iVar13;
              if (999999 < uVar8) {
                uVar8 = 999999;
              }
              if (999999 < uVar8) {
                uVar8 = 999999;
              }
              *(uint *)((longlong)plVar14 + 0xbc) = uVar8;
            }
          }
        }
        uStack_38 = 0;
        plStack_48 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = **(uint **)(_DAT_142e98bc8 + 0x30);
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plStack_48 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        func_0x00014002fda0(&uStack_68,&plStack_48,&uStack_38);
        plVar14 = (longlong *)CONCAT44(uStack_5c,uStack_60);
        for (plVar18 = (longlong *)CONCAT44(iStack_64,uStack_68); plVar18 != plVar14;
            plVar18 = (longlong *)plVar18[1]) {
          plVar17 = (longlong *)*plVar18;
          if (((plVar17 != (longlong *)0x0) &&
              (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 != '\0')) &&
             (((char)plVar17[0x3c] != '\0' || ((*(byte *)(plVar17 + 0x51) & 4) != 0)))) {
            plVar3 = (longlong *)plVar17[0x18];
            plVar15 = plVar23;
            if ((plVar3 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) {
              plVar15 = (longlong *)plVar3[4];
            }
            if ((plVar15 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar15 + 0x48))(), cVar5 != '\0')) {
              uStack_68 = FUN_1417a6e80(plVar17);
              iStack_64 = 0;
              uStack_60 = uStack_60 & 0xffffff00;
              uStack_58 = 0;
              uStack_50 = uStack_50 & 0xff00;
              FUN_141772f70(plVar17,&uStack_68);
            }
          }
        }
        FUN_141c72180();
        FUN_141c71e40();
        plVar18 = plVar23;
        if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = **(uint **)(_DAT_142e98bc8 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            FUN_14177da50(plVar14);
          }
        }
        FUN_141c71ae0();
        plStack_48 = (longlong *)0x0;
        lVar16 = _DAT_142e98bc8;
        func_0x000140010ab0(_DAT_142e98bc8 + 0x28,&uStack_38);
        func_0x00014002fda0(&uStack_68,&uStack_38,&plStack_48);
        plVar14 = (longlong *)CONCAT44(uStack_5c,uStack_60);
        for (plVar18 = (longlong *)CONCAT44(iStack_64,uStack_68); plVar18 != plVar14;
            plVar18 = (longlong *)plVar18[1]) {
          plVar17 = (longlong *)*plVar18;
          if (((plVar17 != (longlong *)0x0) &&
              (cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar5 != '\0')) &&
             (((char)plVar17[0x3c] != '\0' || ((*(byte *)(plVar17 + 0x51) & 4) != 0)))) {
            plVar3 = (longlong *)plVar17[0x18];
            plVar15 = plVar23;
            if ((plVar3 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) {
              plVar15 = (longlong *)plVar3[4];
            }
            if ((plVar15 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar15 + 0x48))(), cVar5 != '\0')) {
              uStack_68 = FUN_141795280(plVar17,1);
              iStack_64 = 0;
              uStack_60 = uStack_60 & 0xffffff00;
              uStack_58 = 0;
              uStack_50 = uStack_50 & 0xff00;
              FUN_141772b70(plVar17,&uStack_68);
            }
          }
          lVar16 = _DAT_142e98bc8;
        }
        plVar18 = plVar23;
        if ((*(uint **)(lVar16 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = **(uint **)(lVar16 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            uStack_38 = 0;
            FUN_141784600(plVar14,&uStack_38);
            FUN_1417843e0(plVar14,uStack_38 & 0xffffffff);
            iStack_64 = -uStack_38._4_4_;
            uStack_68 = CONCAT31(uStack_68._1_3_,3);
            uStack_60 = 0;
            uStack_5c = uStack_5c & 0xffffff00;
            uStack_58 = 0;
            uStack_50 = 0;
            uStack_4e = 0;
            FUN_141783ca0(plVar14,&uStack_68);
          }
          lVar16 = _DAT_142e98bc8;
        }
        plVar18 = plVar23;
        if ((*(uint **)(lVar16 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = **(uint **)(lVar16 + 0x10);
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          plVar14 = (longlong *)*plVar18;
          if ((plVar14 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar5 != '\0')) {
            uVar10 = FUN_1417af140(plVar14);
            uStack_88 = 0;
            uStack_90 = 1;
            uStack_98 = uStack_98 & 0xffffffffffffff00;
            FUN_1417b01f0(plVar14,uVar10,0,0);
            *(undefined4 *)(_DAT_142e98bc8 + 0x2169fc + (ulonglong)*(byte *)(plVar14 + 1) * 4) =
                 uVar10;
          }
        }
        FUN_141c70430();
        FUN_141c6fdc0();
        FUN_141c6f9a0();
        plStack_48 = (longlong *)0x0;
        lVar16 = _DAT_142e98bc8;
        func_0x000140010ab0(_DAT_142e98bc8 + 0x38,&uStack_38);
        func_0x00014002fda0(&uStack_68,&uStack_38,&plStack_48);
        for (plVar18 = (longlong *)CONCAT44(iStack_64,uStack_68);
            plVar18 != (longlong *)CONCAT44(uStack_5c,uStack_60); plVar18 = (longlong *)plVar18[1])
        {
          *(undefined8 *)(*plVar18 + 0x328) = 0;
        }
        *(uint *)(lVar16 + 0x71e4) = *(uint *)(lVar16 + 0x71e4) & 0xfffffffb;
        plVar18 = plVar23;
        if ((*(uint **)(lVar16 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar8 = **(uint **)(lVar16 + 0x30);
          if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
            plVar18 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
          }
        }
        for (; plVar18 != (longlong *)0x0; plVar18 = (longlong *)plVar18[1]) {
          *(byte *)(*plVar18 + 0x288) = *(byte *)(*plVar18 + 0x288) & 0xfe;
        }
        FUN_141c6f6a0();
        if ((*(char *)(_DAT_142e98bc8 + 0x72d2) == '\x01') ||
           (*(char *)(_DAT_142e98bc8 + 0x72d2) == '\a')) {
          FUN_1417600e0();
        }
        FUN_141c6f440();
        FUN_141c6e8f0();
        FUN_141c6e540();
        FUN_141c6e340();
        FUN_1417229f0();
        plVar18 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        if ((plVar18 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar5 != '\0')) {
          uStack_38 = 0x1f500000001;
          uVar19 = 1;
          plVar14 = plVar23;
          do {
            iVar13 = FUN_1417abbf0(uVar19 & 0xffff);
            if (iVar13 != 0) {
              plVar17 = plVar23;
              if ((ushort)((short)uVar19 - 1U) < 500) {
                if (500 < (uVar19 & 0xffff)) {
                  FUN_140584f70();
                  pcVar4 = (code *)swi(3);
                  (*pcVar4)();
                  return;
                }
                plVar17 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar19 & 0xffff) * 8);
              }
              cVar5 = (**(code **)(*plVar17 + 0x48))(plVar17);
              if (cVar5 != '\0') {
                if (*(char *)((longlong)plVar17 + 0xe) == '\x0f') {
                  plVar14 = (longlong *)
                            (ulonglong)((int)plVar14 + (uint)*(ushort *)((longlong)plVar17 + 0x12));
                }
                if (*(char *)((longlong)plVar17 + 0x14) == '\x0f') {
                  plVar14 = (longlong *)(ulonglong)((int)plVar14 + (uint)*(ushort *)(plVar17 + 3));
                }
                if (*(char *)((longlong)plVar17 + 0x1a) == '\x0f') {
                  plVar14 = (longlong *)
                            (ulonglong)((int)plVar14 + (uint)*(ushort *)((longlong)plVar17 + 0x1e));
                }
              }
            }
            uVar21 = uVar21 + 1;
            uVar19 = (ulonglong)uVar21;
          } while (uVar21 != 0x1f5);
          if (((int)plVar14 != 0) &&
             (iVar13 = FUN_141796d60(*(undefined4 *)(_DAT_142e98bc8 + 0x722c),0), 0 < iVar13)) {
            uStack_78 = 0;
            uStack_80 = 0;
            uStack_88 = 1;
            uStack_90 = 0;
            FUN_1417afc10(plVar18,0,iVar13,0);
          }
        }
        FUN_141722460();
        FUN_141721500();
        FUN_141721960();
        lVar16 = _DAT_142e98bc8;
        do {
          uVar21 = (uint)plVar23;
          if (uVar21 < 8) {
            lVar20 = (longlong)(int)uVar21;
            plVar18 = *(longlong **)(lVar16 + 0x1ecf60 + lVar20 * 8);
            if ((plVar18 != (longlong *)0x0) &&
               (cVar5 = (**(code **)(*plVar18 + 0x48))(plVar18), cVar5 != '\0')) {
              bVar2 = *(byte *)(lVar16 + 0x1ecfa0 + lVar20);
              uVar8 = bVar2 - 1;
              if (bVar2 == 0) {
                uVar8 = 0;
              }
              uVar6 = (undefined1)uVar8;
              if (4 < uVar8) {
                uVar6 = 4;
              }
              *(undefined1 *)(lVar16 + 0x1ecfa0 + lVar20) = uVar6;
              if (uVar8 == 0) {
                func_0x0001416e7d80(lVar16 + 0x72c8,plVar18);
              }
            }
          }
          plVar23 = (longlong *)(ulonglong)(uVar21 + 1);
        } while (uVar21 + 1 < 8);
        FUN_141c6dde0();
        FUN_141c6b080(param_1);
        lVar16 = _DAT_142e98bc8;
        *(uint *)(_DAT_142e98bc8 + 0x1ed318) = *(uint *)(_DAT_142e98bc8 + 0x1ed318) | 2;
        *(undefined1 *)(lVar16 + 0x1ed317) = 0;
      }
      else {
        FUN_14147be40(cVar5,0);
      }
    }
  }
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_b8);
  return;
}

