
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b5d760(longlong param_1)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  char cVar15;
  undefined1 uVar16;
  ushort uVar17;
  int iVar18;
  longlong *plVar19;
  longlong lVar20;
  longlong lVar21;
  ulonglong uVar22;
  undefined8 uVar23;
  undefined8 *puVar24;
  longlong lVar25;
  undefined8 *puVar26;
  undefined8 uVar27;
  longlong lVar28;
  longlong *plVar29;
  undefined1 *puVar30;
  longlong *plVar31;
  undefined4 uVar32;
  undefined1 auStack_4f8 [48];
  undefined8 auStack_4c8 [72];
  undefined4 uStack_288;
  undefined2 auStack_284 [280];
  undefined4 uStack_54;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined4 auStack_48 [6];
  ulonglong uStack_30;
  
  lVar20 = _DAT_142e98bc8;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_4f8;
  plVar29 = (longlong *)0x0;
  uStack_288 = 100000;
  auStack_284[0] = 0;
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  uStack_54 = 0;
  uStack_50 = 0;
  uStack_4c = 0;
  uVar17 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar31 = plVar29;
  if ((ushort)(uVar17 - 1) < 0x1450) {
    plVar31 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar17 * 8);
  }
  lVar28 = 4;
  if ((plVar2 != (longlong *)0x0) &&
     (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 != '\0')) {
    if ((plVar31 == (longlong *)0x0) ||
       (cVar15 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar15 == '\0')) {
      if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar1 = **(uint **)(_DAT_142e98bc8 + 0x40);
        if ((_DAT_1434c8630 != 0) && (plVar29 = (longlong *)0x0, uVar1 < _DAT_1434c8660)) {
          plVar29 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
        }
      }
      for (; plVar29 != (longlong *)0x0; plVar29 = (longlong *)plVar29[1]) {
        plVar19 = (longlong *)*plVar29;
        if (((((plVar19 != (longlong *)0x0) &&
              (cVar15 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar15 != '\0')) &&
             (plVar3 = (longlong *)plVar19[2], plVar3 != (longlong *)0x0)) &&
            ((cVar15 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar15 != '\0' &&
             (2 < (byte)((char)plVar3[1] - 0xcU))))) &&
           (((longlong *)plVar19[2] == (longlong *)0x0 ||
            ((cVar15 = (**(code **)(*(longlong *)plVar19[2] + 0x48))(), cVar15 == '\0' ||
             (*(char *)(plVar19[2] + 8) != '\v')))))) {
          if (((ushort)(*(ushort *)(plVar19 + 1) - 1) < 0x1450) &&
             (iVar18 = *(int *)(_DAT_142e98bc8 + 0x226078 + (ulonglong)*(ushort *)(plVar19 + 1) * 4)
             , iVar18 != -1)) {
            uVar16 = *(undefined1 *)((longlong)iVar18 + 0x5cb2 + lVar20);
          }
          else {
            uVar16 = 0;
          }
          cVar15 = (**(code **)(*plVar19 + 0x48))(plVar19);
          if ((((cVar15 != '\0') && (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 != '\0')
               ) && (plVar19 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar19,plVar2),
                    plVar19 != (longlong *)0x0)) &&
             (((cVar15 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar15 != '\0' &&
               ((char)plVar19[3] == '\x02')) && ((*(byte *)((longlong)plVar19 + 0x19) & 1) == 0))))
          {
            uVar16 = 4;
          }
          iVar18 = func_0x000141b8f4c0(uVar16,*(undefined4 *)(param_1 + 0x10),
                                       *(undefined4 *)(param_1 + 0xc));
          if (iVar18 != 0) {
            uStack_54 = 1;
            break;
          }
        }
      }
    }
    else {
      plVar29 = (longlong *)plVar31[2];
      if (((plVar29 != (longlong *)0x0) &&
          (cVar15 = (**(code **)(*plVar29 + 0x48))(plVar29), cVar15 != '\0')) &&
         ((2 < (byte)((char)plVar29[1] - 0xcU) && (cVar15 = FUN_14009fd10(plVar31), cVar15 == '\0'))
         )) {
        uVar16 = func_0x00014170af10(lVar20 + 0xd8,(short)plVar31[1]);
        uStack_54 = func_0x000141b8f4c0(uVar16,*(undefined4 *)(param_1 + 0x10),
                                        *(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  FUN_141720240(&DAT_142c64650);
  if ((plVar2 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar15 == '\0')) {
    lVar20 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar20 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x13f + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar20 = FUN_141b44e40(0x235b);
  }
  lVar21 = _DAT_142c0a268;
  puVar30 = (undefined1 *)0x142c65d98;
  for (lVar25 = 0x200; lVar25 != 0; lVar25 = lVar25 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c65d98,0x1fe,lVar20);
    lVar21 = _DAT_142c0a268;
  }
  if ((plVar31 == (longlong *)0x0) ||
     (cVar15 = (**(code **)(*plVar31 + 0x48))(plVar31), lVar21 = _DAT_142c0a268, cVar15 == '\0')) {
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar21 = (ulonglong)
               *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x137 + _DAT_142c643a0 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
               (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
    }
  }
  else {
    lVar21 = FUN_141b44e40(*(undefined4 *)(param_1 + 8));
  }
  puVar30 = (undefined1 *)0x142c65f98;
  for (lVar20 = 0x200; lVar20 != 0; lVar20 = lVar20 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar21 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c65f98,0x1fe,lVar21);
  }
  _DAT_142c65d70 = *(undefined4 *)(param_1 + 0x10);
  auStack_48[0] = 0x30d5a;
  uVar22 = (ulonglong)*(uint *)(param_1 + 0xc);
  if (4 < *(uint *)(param_1 + 0xc)) {
    uVar22 = 4;
  }
  auStack_48[1] = 0x30d59;
  auStack_48[2] = 0x30d58;
  auStack_48[3] = 0x30d57;
  auStack_48[4] = 0x30d56;
  lVar20 = FUN_14171cec0(&DAT_142c64650,auStack_48[uVar22]);
  puVar30 = (undefined1 *)0x142c66198;
  for (lVar21 = 0x200; lVar21 != 0; lVar21 = lVar21 + -1) {
    *puVar30 = 0;
    puVar30 = puVar30 + 1;
  }
  if (lVar20 != 0) {
    FUN_140014c70();
    uVar32 = FUN_140014c70();
    FUN_140014510(uVar32,0x142c66198,0x1fe,lVar20);
  }
  if (plVar31 != (longlong *)0x0) {
    cVar15 = (**(code **)(*plVar31 + 0x48))(plVar31);
    uVar27 = 0x30e90;
    if (cVar15 != '\0') goto LAB_141b5dbd8;
  }
  uVar27 = 0x30e91;
LAB_141b5dbd8:
  uVar27 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar27);
  uVar23 = FUN_140014c70();
  FUN_140014c50(uVar23,auStack_284,0x2000,uVar27);
  puVar13 = auStack_4c8;
  puVar14 = (undefined8 *)&uStack_288;
  do {
    puVar26 = puVar14;
    puVar24 = puVar13;
    uVar27 = puVar26[1];
    uVar23 = puVar26[2];
    uVar11 = puVar26[3];
    *puVar24 = *puVar26;
    puVar24[1] = uVar27;
    uVar27 = puVar26[4];
    uVar12 = puVar26[5];
    puVar24[2] = uVar23;
    puVar24[3] = uVar11;
    uVar23 = puVar26[6];
    uVar11 = puVar26[7];
    puVar24[4] = uVar27;
    puVar24[5] = uVar12;
    uVar27 = puVar26[8];
    uVar12 = puVar26[9];
    puVar24[6] = uVar23;
    puVar24[7] = uVar11;
    uVar23 = puVar26[10];
    uVar11 = puVar26[0xb];
    puVar24[8] = uVar27;
    puVar24[9] = uVar12;
    uVar27 = puVar26[0xc];
    uVar12 = puVar26[0xd];
    puVar24[10] = uVar23;
    puVar24[0xb] = uVar11;
    uVar23 = puVar26[0xe];
    uVar11 = puVar26[0xf];
    puVar24[0xc] = uVar27;
    puVar24[0xd] = uVar12;
    puVar24[0xe] = uVar23;
    puVar24[0xf] = uVar11;
    lVar28 = lVar28 + -1;
    puVar13 = puVar24 + 0x10;
    puVar14 = puVar26 + 0x10;
  } while (lVar28 != 0);
  uVar27 = puVar26[0x11];
  iVar18 = *(int *)(param_1 + 4);
  uVar23 = puVar26[0x12];
  uVar11 = puVar26[0x13];
  puVar24[0x10] = puVar26[0x10];
  puVar24[0x11] = uVar27;
  uVar32 = *(undefined4 *)(puVar26 + 0x14);
  uVar4 = *(undefined4 *)((longlong)puVar26 + 0xa4);
  uVar5 = *(undefined4 *)(puVar26 + 0x15);
  uVar6 = *(undefined4 *)((longlong)puVar26 + 0xac);
  puVar24[0x12] = uVar23;
  puVar24[0x13] = uVar11;
  uVar7 = *(undefined4 *)(puVar26 + 0x16);
  uVar8 = *(undefined4 *)((longlong)puVar26 + 0xb4);
  uVar9 = *(undefined4 *)(puVar26 + 0x17);
  uVar10 = *(undefined4 *)((longlong)puVar26 + 0xbc);
  *(undefined4 *)(puVar24 + 0x14) = uVar32;
  *(undefined4 *)((longlong)puVar24 + 0xa4) = uVar4;
  *(undefined4 *)(puVar24 + 0x15) = uVar5;
  *(undefined4 *)((longlong)puVar24 + 0xac) = uVar6;
  *(undefined4 *)(puVar24 + 0x16) = uVar7;
  *(undefined4 *)((longlong)puVar24 + 0xb4) = uVar8;
  *(undefined4 *)(puVar24 + 0x17) = uVar9;
  *(undefined4 *)((longlong)puVar24 + 0xbc) = uVar10;
  FUN_141b46c80(_DAT_142e9c960,auStack_4c8,iVar18 != 0);
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_4f8);
  return;
}

