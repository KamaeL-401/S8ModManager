
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
FUN_141940860(longlong *param_1,longlong *param_2,longlong *param_3,char param_4,undefined4 param_5,
             longlong *param_6,undefined2 *param_7,int param_8,undefined8 param_9,
             undefined4 *param_10,char param_11,char param_12)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  longlong *plVar5;
  longlong *plVar6;
  code *pcVar7;
  undefined2 *puVar8;
  uint *puVar9;
  char cVar10;
  byte bVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined4 uVar16;
  int iVar17;
  uint uVar18;
  longlong *plVar19;
  longlong *plVar20;
  longlong *plVar21;
  longlong lVar22;
  ulonglong uVar23;
  longlong lVar24;
  undefined8 *puVar25;
  undefined8 uVar26;
  uint uVar27;
  ulonglong uVar28;
  int iVar29;
  int iVar30;
  longlong *plVar31;
  bool bVar32;
  float fVar33;
  undefined8 extraout_XMM0_Qa;
  undefined8 extraout_XMM0_Qa_00;
  undefined8 extraout_XMM0_Qa_01;
  undefined8 extraout_XMM0_Qa_02;
  undefined8 extraout_XMM0_Qa_03;
  undefined8 extraout_XMM0_Qa_04;
  int iStack_f4;
  longlong *plStack_e8;
  uint *puStack_e0;
  uint *puStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  int iStack_c0;
  int iStack_bc;
  longlong *plStack_b8;
  undefined *puStack_b0;
  uint *puStack_a8;
  undefined8 uStack_a0;
  undefined1 uStack_98;
  undefined8 uStack_90;
  undefined1 auStack_88 [8];
  uint *puStack_80;
  uint *puStack_78;
  undefined1 uStack_70;
  uint *puStack_60;
  undefined8 uStack_58;
  undefined1 uStack_50;
  
  puVar8 = param_7;
  uStack_90 = 0xfffffffffffffffe;
  *param_7 = 0x1900;
  plVar31 = (longlong *)0x0;
  *(undefined8 *)(param_7 + 4) = 0;
  *(undefined8 *)(param_7 + 8) = 0;
  if (param_10 != (undefined4 *)0x0) {
    *param_10 = 0;
  }
  cVar10 = FUN_141339a40(6);
  if (cVar10 != '\0') goto LAB_14194190a;
  if ((param_2 != (longlong *)0x0) &&
     (cVar10 = (**(code **)(*param_2 + 0x48))(param_2), cVar10 != '\0')) {
    plVar31 = (longlong *)param_2[3];
  }
  if (((((param_2 == (longlong *)0x0) ||
        (cVar10 = (**(code **)(*param_2 + 0x48))(param_2), cVar10 == '\0')) ||
       (param_1 == (longlong *)0x0)) ||
      ((cVar10 = (**(code **)(*param_1 + 0x48))(param_1), cVar10 == '\0' ||
       (plVar31 == (longlong *)0x0)))) ||
     ((cVar10 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar10 == '\0' || (plVar31 == param_1))))
  goto LAB_14194190a;
  if (param_4 == '\x04') {
    if (param_6 == (longlong *)0x0) {
      return 0;
    }
    cVar10 = (**(code **)(*param_6 + 0x48))(param_6);
    if (cVar10 == '\0') {
      return 0;
    }
    if (*(char *)((longlong)param_6 + 0x29) == '\0') goto LAB_14194190a;
  }
  plVar5 = (longlong *)param_1[0x18];
  plVar19 = (longlong *)plVar31[0x18];
  plStack_b8 = plVar19;
  cVar10 = FUN_14193b170(plVar5,plVar19,param_2,param_7);
  if (cVar10 != '\0') {
    *param_7 = 0x502;
    return 0;
  }
  if ((plVar5 != (longlong *)0x0) &&
     (((((cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 != '\0' &&
         (plVar19 != (longlong *)0x0)) &&
        ((cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0' &&
         (((plVar19 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar5,plVar19),
           plVar19 != (longlong *)0x0 &&
           (cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0')) &&
          ((char)plVar19[3] == '\x01')))))) && ((*(byte *)((longlong)plVar19 + 0x19) & 1) == 0)) ||
      (((cVar10 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar10 != '\0' &&
        (cVar10 = (**(code **)(*param_2 + 0x48))(param_2), cVar10 != '\0')) &&
       (((plVar19 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,plVar5,param_2),
         plVar19 != (longlong *)0x0 &&
         ((cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0' &&
          ((char)plVar19[3] == '\x01')))) && ((*(byte *)((longlong)plVar19 + 0x19) & 1) == 0))))))))
  {
    *param_7 = 0x1302;
    return 0;
  }
  plVar19 = (longlong *)param_1[0x3a];
  plVar6 = (longlong *)plVar31[0x3a];
  if (((((char)param_1[0x3c] != '\0') || ((*(byte *)(param_1 + 0x51) & 4) != 0)) ||
      ((char)plVar31[0x3c] != '\0')) || ((*(byte *)(plVar31 + 0x51) & 4) != 0)) goto LAB_141940f49;
  puStack_b0 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_a8 = (uint *)0x0;
  }
  else {
    puStack_a8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar9 = puStack_a8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1417b6070(&puStack_b0,param_1,0,0,1);
  if ((puVar9 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141940b53:
    plVar21 = (longlong *)0x0;
  }
  else {
    uVar27 = *puVar9;
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar27)) goto LAB_141940b53;
    plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar27 * 8);
  }
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    plVar20 = (longlong *)*plVar21;
    if (((plVar20 != (longlong *)0x0) &&
        (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 != '\0')) &&
       (((plVar20 = (longlong *)FUN_1417121d0(plVar20), plVar20 == (longlong *)0x0 ||
         (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 == '\0')) ||
        (((plVar20 != plVar31 &&
          (((bVar11 = *(byte *)(plVar20 + 1), *(byte *)(param_1 + 1) == bVar11 || (0x78 < bVar11))
           || (*(char *)((ulonglong)bVar11 + 0x149 + (longlong)param_1) < '\x01')))) &&
         (((plVar19 == (longlong *)0x0 ||
           (cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 == '\0')) ||
          ((longlong *)plVar20[0x3a] != plVar19)))))))) {
      FUN_140010a20(&puStack_b0);
      FUN_1417b6070(&puStack_b0,plVar31,0,0,1);
      if ((puStack_a8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puStack_a8 < _DAT_1434c8660)) {
          plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_a8 * 8);
          goto LAB_141940c26;
        }
      }
      plVar21 = (longlong *)0x0;
      goto LAB_141940c26;
    }
  }
LAB_141941012:
  *param_7 = 0x1902;
LAB_141941018:
  puVar9 = puStack_a8;
  if ((puStack_a8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar9);
    FUN_140015180(0x1434c8668,puVar9);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return 0;
LAB_141940c26:
  if (plVar21 == (longlong *)0x0) goto LAB_141941012;
  plVar20 = (longlong *)*plVar21;
  if (((plVar20 != (longlong *)0x0) &&
      (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 != '\0')) &&
     (((plVar20 = (longlong *)FUN_1417121d0(plVar20), plVar20 == (longlong *)0x0 ||
       (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 == '\0')) ||
      (((plVar20 != param_1 &&
        (((bVar11 = *(byte *)(plVar20 + 1), *(byte *)(plVar31 + 1) == bVar11 || (0x78 < bVar11)) ||
         (*(char *)((ulonglong)bVar11 + 0x149 + (longlong)plVar31) < '\x01')))) &&
       (((plVar6 == (longlong *)0x0 ||
         (cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 == '\0')) ||
        ((longlong *)plVar20[0x3a] != plVar6)))))))) {
    if ((((param_11 != '\0') ||
         ((cVar10 = FUN_1417b95b0(plVar31), cVar10 == '\0' &&
          (cVar10 = FUN_1417b95b0(param_1), cVar10 == '\0')))) ||
        (plVar21 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar21 == (longlong *)0x0)) ||
       (cVar10 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar10 == '\0')) goto LAB_141940eea;
    cVar10 = FUN_1417116d0(plVar21);
    plStack_e8 = (longlong *)&UNK_14258bfe8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_e0 = (uint *)0x0;
    }
    else {
      puStack_e0 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar9 = puStack_e0;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if ((cVar10 == '\x02') || (cVar10 == '\x05')) {
      uVar26 = FUN_1417100c0(plVar21);
      lVar22 = 0;
LAB_141940d94:
      FUN_1417b6070(&plStack_e8,0,uVar26,lVar22,1);
    }
    else if ((cVar10 != '\x01') && (cVar10 != '\x04')) {
      lVar22 = plVar21[4];
      uVar26 = 0;
      goto LAB_141940d94;
    }
    if (puVar9 == (uint *)0x0) {
      uVar28 = 0x14000;
    }
    else {
      uVar28 = (ulonglong)*puVar9;
    }
    if (*(longlong *)(_DAT_1434c8630 + uVar28 * 8) == 0) goto LAB_141940e8a;
    lVar22 = plVar21[3];
    if ((puVar9 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar9 < _DAT_1434c8660)) {
        puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar9 * 8);
        goto joined_r0x000141940df6;
      }
    }
    puVar25 = (undefined8 *)0x0;
    goto joined_r0x000141940df6;
  }
  plVar21 = (longlong *)plVar21[1];
  goto LAB_141940c26;
joined_r0x000141940df6:
  if (puVar25 == (undefined8 *)0x0) goto LAB_141940e26;
  plVar21 = (longlong *)FUN_1417121d0(*puVar25);
  cVar10 = FUN_1417af090(lVar22,plVar21);
  if (((cVar10 == '\0') && (plVar21 != plVar31)) && (plVar21 != param_1)) goto LAB_141940e8a;
  puVar25 = (undefined8 *)puVar25[1];
  goto joined_r0x000141940df6;
LAB_141940e26:
  *param_7 = 0x1902;
  if ((puVar9 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar9);
    FUN_140015180(0x1434c8668,puVar9);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  goto LAB_141941018;
LAB_141940e8a:
  if ((puVar9 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar9);
    FUN_140015180(0x1434c8668,puVar9);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_141940eea:
  puVar9 = puStack_a8;
  if ((puStack_a8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar9);
    FUN_140015180(0x1434c8668,puVar9);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_141940f49:
  iVar29 = 0;
  if ((plVar19 == plVar31) || (plVar6 == param_1)) {
LAB_14194190a:
    *param_7 = 0x1902;
    return 0;
  }
  if (param_3 != (longlong *)0x0) {
    (**(code **)(*param_3 + 0x48))();
  }
  cVar10 = (**(code **)(*param_2 + 0x48))(param_2);
  if (((cVar10 != '\0') && (cVar10 = (**(code **)(*param_2 + 0x48))(param_2), cVar10 != '\0')) &&
     (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    uVar27 = 1;
    do {
      iVar12 = FUN_1417abbf0(uVar27 & 0xffff);
      if (iVar12 != 0) {
        if ((ushort)((short)uVar27 - 1U) < 500) {
          if (500 < (ulonglong)(uVar27 & 0xffff)) {
            FUN_140584f70();
            pcVar7 = (code *)swi(3);
            uVar26 = (*pcVar7)();
            return uVar26;
          }
          plVar19 = *(longlong **)
                     (_DAT_142e98bc8 + ((ulonglong)(uVar27 & 0xffff) * 2 + 0x1623bc) * 4);
        }
        else {
          plVar19 = (longlong *)0x0;
        }
        cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19);
        if (cVar10 != '\0') {
          if (*(char *)((longlong)plVar19 + 0xe) == '|') {
            iVar29 = iVar29 + (uint)*(ushort *)((longlong)plVar19 + 0x12);
          }
          if (*(char *)((longlong)plVar19 + 0x14) == '|') {
            iVar29 = iVar29 + (uint)*(ushort *)(plVar19 + 3);
          }
          if (*(char *)((longlong)plVar19 + 0x1a) == '|') {
            iVar29 = iVar29 + (uint)*(ushort *)((longlong)plVar19 + 0x1e);
          }
        }
      }
      uVar27 = uVar27 + 1;
    } while (uVar27 != 0x1f5);
    if (0 < iVar29) {
      *param_7 = 0x1801;
      return 1;
    }
  }
  cVar10 = FUN_14174b790(plVar5,param_2);
  if (cVar10 != '\0') {
    *param_7 = 0xb02;
    return 0;
  }
  cVar10 = FUN_1417af8c0(plVar31,param_1);
  if (cVar10 < '\x03') goto LAB_14194190a;
  cVar10 = FUN_1418f1d90(param_2);
  if (cVar10 != '\0') {
    *param_7 = 0x101;
    return 1;
  }
  cVar10 = FUN_1417b95b0(param_1);
  if (cVar10 != '\0') {
    plVar19 = (longlong *)FUN_1417a50a0();
    if ((plVar19 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0')) {
      bVar32 = (longlong *)plVar19[6] == plVar31;
      plVar19 = (longlong *)plVar19[7];
      if ((plVar19 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0')) {
        FUN_14170f940(plVar31,auStack_88);
        puStack_e0 = puStack_80;
        puStack_d8 = puStack_78;
        plStack_e8 = (longlong *)&UNK_1425955c8;
        uStack_d0 = CONCAT71(uStack_d0._1_7_,uStack_70);
        puStack_a8 = puStack_60;
        uStack_a0 = uStack_58;
        puStack_b0 = &UNK_1425955c8;
        uStack_98 = uStack_50;
LAB_1419411c0:
        if (puStack_e0 != puStack_60) {
          plVar6 = *(longlong **)puStack_e0;
          if (((plVar6 != (longlong *)0x0) &&
              (cVar10 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar10 != '\0')) &&
             ((longlong *)plVar6[3] == plVar19)) {
            bVar32 = true;
            goto LAB_14194121e;
          }
          do {
            puStack_e0 = *(uint **)(puStack_e0 + 2);
            if (puStack_e0 == puStack_d8) break;
            cVar10 = (*(code *)plStack_e8[1])(&plStack_e8);
          } while (cVar10 == '\0');
          goto LAB_1419411c0;
        }
LAB_14194121e:
        plStack_e8 = (longlong *)&UNK_1425955e0;
      }
      if (bVar32) goto LAB_14194190a;
    }
    plVar19 = *(longlong **)(*(longlong *)(_DAT_142e98bc8 + 0xe0) + 0x20);
    if ((((plVar19 != (longlong *)0x0) &&
         (cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0')) &&
        (plVar19 = (longlong *)plVar19[0x16], plVar19 != (longlong *)0x0)) &&
       ((cVar10 = (**(code **)(*plVar19 + 0x48))(plVar19), cVar10 != '\0' &&
        (plVar19 = (longlong *)FUN_1417121d0(plVar19), plVar19 == plVar31)))) goto LAB_14194190a;
  }
  lVar22 = FUN_140685840();
  uVar28 = (ulonglong)*(uint *)(lVar22 + 0x6a0);
  if (*(uint *)(lVar22 + 0x6a0) == 0) {
    uVar28 = 1;
  }
  uVar23 = FUN_1417ac6f0(plVar31);
  lVar22 = FUN_140685840();
  lVar24 = FUN_140685840();
  iVar29 = (int)((uVar23 & 0xffffffff) / uVar28);
  param_7._0_4_ = *(int *)(lVar24 + 0x644);
  if ((*(int *)(lVar24 + 0x644) <= iVar29) &&
     (param_7._0_4_ = iVar29, *(int *)(lVar22 + 0x648) < iVar29)) {
    param_7._0_4_ = *(int *)(lVar22 + 0x648);
  }
  lVar22 = FUN_140685840();
  uVar27 = *(uint *)(lVar22 + 0x6a4);
  if (*(uint *)(lVar22 + 0x6a4) == 0) {
    uVar27 = 1;
  }
  uVar28 = FUN_1417ac6f0(param_1);
  lVar22 = FUN_140685840(extraout_XMM0_Qa,(uVar28 & 0xffffffff) % (ulonglong)uVar27);
  lVar24 = FUN_140685840();
  iVar12 = (int)((uVar28 & 0xffffffff) / (ulonglong)uVar27);
  iVar29 = *(int *)(lVar24 + 0x650);
  if ((*(int *)(lVar24 + 0x650) <= iVar12) && (iVar29 = iVar12, *(int *)(lVar22 + 0x654) < iVar12))
  {
    iVar29 = *(int *)(lVar22 + 0x654);
  }
  if (((((char)param_1[0x3c] != '\0') || ((*(byte *)(param_1 + 0x51) & 4) != 0)) ||
      ((char)plVar31[0x3c] != '\0')) || ((*(byte *)(plVar31 + 0x51) & 4) != 0)) {
    iVar29 = 0;
    param_7._0_4_ = 0;
  }
  bVar11 = *(byte *)(param_1 + 1);
  if (*(byte *)(plVar31 + 1) == bVar11) {
    cVar10 = -1;
  }
  else if (bVar11 < 0x79) {
    cVar10 = *(char *)((ulonglong)bVar11 + 0xd0 + (longlong)plVar31);
  }
  else {
    cVar10 = -1;
  }
  lVar22 = FUN_140685840();
  iStack_bc = (int)cVar10 - *(int *)(lVar22 + 0x684);
  lVar22 = FUN_140685840();
  iVar12 = *(int *)(lVar22 + 0x690);
  lVar22 = FUN_140685840();
  iVar30 = *(int *)(lVar22 + 0x694);
  lVar22 = FUN_140685840();
  iVar13 = *(int *)(lVar22 + 0x698);
  if (*(int *)(lVar22 + 0x698) == 0) {
    iVar13 = 1;
  }
  bVar11 = FUN_14175b170(plStack_b8,plVar5);
  iVar30 = (iVar12 - (uint)bVar11) * iVar30;
  iStack_c0 = iVar30 / iVar13;
  iStack_f4 = 0;
  plStack_e8 = plStack_b8;
  puStack_d8 = (uint *)CONCAT62(puStack_d8._2_6_,1);
  uStack_d0 = 0;
  uStack_c8 = 0;
  puStack_e0 = (uint *)plVar5;
  cVar10 = FUN_14178f7d0(&plStack_e8,(longlong)iVar30 % (longlong)iVar13 & 0xffffffff);
  if (cVar10 != '\0') {
    lVar22 = FUN_140685840();
    iStack_f4 = *(int *)(lVar22 + 0x658);
  }
  lVar22 = FUN_140685840();
  iVar12 = *(int *)(lVar22 + 0x660);
  if (iVar12 == 0) {
    iVar12 = 1;
  }
  lVar22 = FUN_140685840();
  iVar30 = *(int *)(lVar22 + 0x660);
  bVar11 = *(byte *)((longlong)param_2 + 0x119);
  lVar22 = FUN_140685840();
  fVar33 = (float)*(byte *)((longlong)param_2 + 0xae) *
           (_DAT_1427aace8 - (float)*(int *)(lVar22 + 0x2d90) * (float)bVar11) * _DAT_1427aa48c;
  iVar13 = FUN_141795f20(param_2,5,0,0);
  iVar14 = FUN_14175c360(param_2,5,0);
  iVar15 = FUN_14175c6a0(param_2,5);
  iVar13 = iVar15 + iVar14 + iVar13 + (int)fVar33;
  if (iVar13 < 2) {
    iVar13 = 1;
  }
  if (iVar30 < iVar13) {
    iVar12 = (iVar13 - iVar30) / iVar12;
  }
  else {
    iVar12 = 0;
  }
  iVar30 = FUN_141773380(plVar31);
  fVar33 = 0.0;
  if ((iVar30 == 1) || (iVar30 == 4)) {
    lVar22 = FUN_140685840();
    iVar30 = *(int *)(lVar22 + 0x664);
LAB_14194151b:
    fVar33 = (float)iVar30;
  }
  else if (iVar30 == 2) {
    lVar22 = FUN_140685840();
    iVar30 = *(int *)(lVar22 + 0x668);
    goto LAB_14194151b;
  }
  FUN_140685840();
  cVar10 = FUN_1417b95b0(plVar31);
  if (cVar10 != '\0') {
    lVar22 = FUN_1417ea330();
    cVar10 = func_0x0001417ea420(lVar22 + 8,0x55);
    if (cVar10 == '\0') {
      lVar22 = FUN_140685840();
      iVar30 = *(int *)(lVar22 + 0x66c);
      uVar26 = extraout_XMM0_Qa_03;
      goto LAB_141941587;
    }
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        lVar22 = FUN_140685840();
        iVar30 = *(int *)(lVar22 + 0x674);
        uVar26 = extraout_XMM0_Qa_02;
        goto LAB_141941587;
      }
      if (cVar10 == '\x03') {
        lVar22 = FUN_140685840();
        iVar30 = *(int *)(lVar22 + 0x678);
        uVar26 = extraout_XMM0_Qa_01;
        goto LAB_141941587;
      }
    }
  }
  lVar22 = FUN_140685840();
  iVar30 = *(int *)(lVar22 + 0x670);
  uVar26 = extraout_XMM0_Qa_00;
LAB_141941587:
  iVar13 = 1;
  if (1 < iVar30) {
    iVar13 = iVar30;
  }
  if (param_4 != '\0') {
    iVar30 = FUN_1418d6570(param_4,param_5,param_6);
    param_8 = iVar30 + param_8;
    uVar26 = extraout_XMM0_Qa_04;
    if (param_8 < 1) {
      param_8 = 0;
    }
  }
  uVar28 = 0;
  iVar14 = param_8 / iVar13;
  lVar22 = FUN_140685840(uVar26,param_8 % iVar13);
  lVar24 = FUN_140685840();
  iVar30 = *(int *)(lVar24 + 0x67c);
  if ((*(int *)(lVar24 + 0x67c) <= iVar14) && (iVar30 = iVar14, *(int *)(lVar22 + 0x680) < iVar14))
  {
    iVar30 = *(int *)(lVar22 + 0x680);
  }
  plStack_e8 = (longlong *)&UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_e0 = (undefined4 *)0x0;
  }
  else {
    puStack_e0 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar9 = puStack_e0;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar9 == (undefined4 *)0x0) {
    uVar16 = 0x14000;
  }
  else {
    uVar16 = *puVar9;
  }
  puVar25 = (undefined8 *)FUN_140011050(0x1434c8620,uVar16,1);
  if (puVar25 != (undefined8 *)0x0) {
    *puVar25 = param_2;
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  lVar22 = FUN_140685840();
  iVar14 = FUN_14175c040(0x22,&plStack_e8);
  iVar13 = *(int *)(lVar22 + 0x68c);
  lVar22 = FUN_140685840();
  uVar27 = *(uint *)(lVar22 + 0x768);
  if (*(uint *)(lVar22 + 0x768) == 0) {
    uVar27 = 1;
  }
  if (*(char *)((longlong)plVar5 + 0xa4) != '\x04') {
    uVar23 = (ulonglong)((uint)*(ushort *)(plStack_b8 + 0x21) - (uint)*(ushort *)(plVar5 + 0x21));
    if ((int)((uint)*(ushort *)(plStack_b8 + 0x21) - (uint)*(ushort *)(plVar5 + 0x21)) < 1) {
      uVar23 = uVar28;
    }
    uVar28 = uVar23 / uVar27;
  }
  lVar22 = FUN_140685840();
  iVar17 = FUN_1418f2510(plVar5,param_2,*(undefined4 *)(lVar22 + 0x688));
  iVar15 = 0;
  cVar10 = FUN_1418f2150(param_3,param_2,plVar5);
  if (cVar10 != '\0') {
    lVar22 = FUN_140685840();
    iVar15 = *(int *)(lVar22 + 0x69c);
  }
  iVar29 = (iVar12 - iVar29) + iStack_f4 + iStack_c0 + iStack_bc;
  bVar11 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
  sVar2 = *(short *)(_DAT_142e98bc8 + 0x72d0);
  uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
  uVar4 = *(ushort *)(param_2 + 1);
  bVar1 = *(byte *)(param_1 + 1);
  plVar31 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar31 == (longlong *)0x0) ||
     (cVar10 = (**(code **)(*plVar31 + 0x48))(plVar31), cVar10 == '\0')) {
    uVar27 = 0;
  }
  else {
    uVar27 = (uint)*(ushort *)(plVar31 + 1);
  }
  puVar9 = puStack_e0;
  uVar27 = (uint)(ushort)((bVar11 - 1) + sVar2 * 0xc) + (uint)uVar3 + (uint)uVar4 + (uint)bVar1 +
           uVar27;
  uVar18 = (uVar27 & 0xf) + 1;
  uVar23 = (ulonglong)uVar18;
  if (uVar18 != 0) {
    do {
      uVar27 = uVar27 * 0x693d4b5 + 0xd6faaf49;
      uVar27 = uVar27 * 0x10000 | uVar27 >> 0x10;
      uVar23 = uVar23 - 1;
    } while (uVar23 != 0);
  }
  uVar27 = uVar27 * 0x41c64e6d + 0x3039;
  if (param_10 != (undefined4 *)0x0) {
    *param_10 = 1;
  }
  if ((param_12 == '\0') &&
     ((int)((((float)(iVar29 + (int)param_7) + fVar33 + (float)iVar30) - (float)uVar28) +
            (float)iVar17 + (float)(iVar14 / iVar13) + (float)iVar15) <=
      (int)(float)((uVar27 * 0x10000 & 0x7fffffff | uVar27 >> 0x10) % 100))) {
    *puVar8 = 0x1902;
    uVar26 = 0;
  }
  else {
    *puVar8 = 0x101;
    uVar26 = 1;
  }
  if (puStack_e0 == (undefined4 *)0x0) {
    return uVar26;
  }
  if (_DAT_1434c8628 == 0) {
    return uVar26;
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  FUN_140015010(0x1434c8620,*puVar9);
  FUN_140015180(0x1434c8668,puVar9);
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
    return uVar26;
  }
  return uVar26;
}

