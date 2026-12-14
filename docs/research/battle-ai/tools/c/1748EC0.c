
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141748ec0(longlong *param_1,longlong *param_2,int param_3)

{
  code *pcVar1;
  bool bVar2;
  int iVar3;
  longlong *plVar4;
  char cVar5;
  undefined1 uVar6;
  uint uVar7;
  int iVar8;
  longlong *plVar9;
  longlong lVar10;
  undefined8 *puVar11;
  short *psVar12;
  undefined8 uVar13;
  longlong lVar14;
  longlong *plVar15;
  ulonglong uVar16;
  byte bVar17;
  ushort uVar18;
  uint uVar19;
  longlong *plVar20;
  longlong *plVar21;
  longlong lVar22;
  byte bVar23;
  uint uVar24;
  uint *puVar25;
  undefined2 *puVar26;
  ulonglong uVar27;
  uint uVar28;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar29;
  byte bStackX_20;
  uint in_stack_fffffffffffffed8;
  undefined *puStack_118;
  uint *puStack_110;
  uint *puStack_108;
  longlong *plStack_100;
  undefined8 uStack_f8;
  undefined1 uStack_f0;
  undefined1 uStack_ef;
  undefined *puStack_e8;
  longlong *plStack_e0;
  longlong *plStack_d8;
  undefined1 uStack_d0;
  undefined1 uStack_cf;
  longlong *plStack_c8;
  undefined8 uStack_c0;
  longlong *plStack_a8;
  longlong lStack_a0;
  longlong *plStack_98;
  undefined *puStack_88;
  longlong *plStack_80;
  longlong *plStack_78;
  undefined1 uStack_70;
  undefined1 uStack_6f;
  undefined *puStack_68;
  longlong *plStack_60;
  undefined8 uStack_58;
  undefined1 uStack_50;
  undefined1 uStack_4f;
  undefined8 uStack_48;
  
  lVar14 = _DAT_142e98bc8;
  uStack_48 = 0xfffffffffffffffe;
  lVar22 = _DAT_142e98bc8 + 0xd8;
  plVar15 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  lStack_a0 = lVar22;
  uVar7 = FUN_14178ec00();
  uVar19 = 0;
  if (plVar15 != (longlong *)0x0) {
    cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15);
    if ((cVar5 != '\0') && (uVar7 >= 3)) {
      plVar21 = (longlong *)(lVar14 + 0x5b50);
      do {
        if ((((longlong *)*plVar21 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*(longlong *)*plVar21 + 0x48))(), cVar5 != '\0')) &&
           ((longlong *)*plVar21 != param_1)) {
          in_stack_fffffffffffffed8 = 0;
          FUN_141758b30((longlong *)*plVar21,*(undefined8 *)(_DAT_142e98bc8 + 0x585648),0,0,1);
        }
        uVar19 = uVar19 + 1;
        plVar21 = plVar21 + 5;
      } while (uVar19 < 3);
    }
    cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15);
    if (cVar5 != '\0') {
      *(int *)(param_1 + 0x60) = (int)plVar15[0x60];
    }
  }
  *(undefined1 *)(param_1 + 0x25) = 0;
  param_1[0x26] = 0;
  puVar11 = (undefined8 *)(_DAT_142e98bc8 + 0x576c88);
  if (puVar11 != (undefined8 *)(_DAT_142e98bc8 + 0x57a4d0)) {
    do {
      plVar21 = (longlong *)*puVar11;
      if (((((plVar21 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 != '\0')) &&
           (((longlong *)plVar21[2] == (longlong *)0x0 ||
            ((cVar5 = (**(code **)(*(longlong *)plVar21[2] + 0x48))(), cVar5 == '\0' ||
             (*(char *)(plVar21[2] + 8) != '\r')))))) &&
          (*(char *)((longlong)plVar21 + 0x81) == '\r')) &&
         (*(char *)((longlong)plVar21 + 0x61) != '\0')) {
        plVar20 = (longlong *)plVar21[9];
        plVar9 = (longlong *)plVar21[10];
        if (((((plVar20 != (longlong *)0x0) &&
              (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) &&
             (plVar20 == plVar15)) ||
            (((plVar9 != (longlong *)0x0 &&
              (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) && (plVar9 == plVar15)
             ))) && (((plVar20 != param_1 && (plVar9 != param_1)) && (plVar21 != param_1)))) {
          in_stack_fffffffffffffed8 = 0;
          FUN_141758b30(plVar21,*(undefined8 *)(_DAT_142e98bc8 + 0x585648),0,0,1);
        }
      }
      puVar11 = puVar11 + 1;
    } while (puVar11 != (undefined8 *)(_DAT_142e98bc8 + 0x57a4d0));
  }
  uVar19 = 1;
  plVar21 = (longlong *)0x0;
  uVar28 = 0;
  if (uVar7 < 3) {
    puVar26 = (undefined2 *)(lVar14 + 0x5c92);
    plVar20 = (longlong *)(lVar14 + 0x5b40);
    plVar9 = plVar21;
    do {
      uVar7 = (uint)plVar9;
      if ((((longlong *)*plVar20 == param_1) && (plVar15 != (longlong *)0x0)) &&
         (cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 != '\0')) {
        if (uVar7 < 3) {
          *plVar20 = (longlong)plVar15;
LAB_14174922f:
          *(undefined2 *)((longlong)plVar20 + 9) = 0;
        }
      }
      else if (uVar7 < 3) {
        plVar20[2] = 0;
        *plVar20 = 0;
        *puVar26 = 0;
        *(undefined1 *)(puVar26 + 1) = 0;
        goto LAB_14174922f;
      }
      plVar9 = (longlong *)(ulonglong)(uVar7 + 1);
      puVar26 = puVar26 + 2;
      plVar20 = plVar20 + 5;
    } while (uVar7 + 1 < 3);
  }
  else {
    *(undefined8 *)(lVar14 + 0x5b50) = 0;
    uVar7 = uVar19;
    do {
      if ((byte)((char)uVar7 - 1U) < 5) {
        *(undefined1 *)(((ulonglong)uVar7 & 0xff) + 0x5a80 + lVar22) = 0;
        *(undefined1 *)(((ulonglong)uVar7 & 0xff) + 0x5a85 + lVar22) = 0;
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 != 6);
    *(undefined8 *)(lVar14 + 0x5b40) = 0;
    *(undefined2 *)(lVar14 + 0x5c92) = 0;
    *(undefined1 *)(lVar14 + 0x5c94) = 0;
    *(undefined2 *)(lVar14 + 0x5b49) = 0;
    *(undefined8 *)(lVar14 + 0x5b78) = 0;
    uVar7 = uVar19;
    do {
      bVar17 = (char)uVar7 - 1;
      if (bVar17 < 5) {
        *(undefined1 *)(((ulonglong)uVar7 & 0xff) + 0x5aa8 + lVar22) = 0;
      }
      if (bVar17 < 5) {
        *(undefined1 *)(((ulonglong)uVar7 & 0xff) + 0x5aad + lVar22) = 0;
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 != 6);
    *(undefined8 *)(lVar14 + 0x5b68) = 0;
    *(undefined2 *)(lVar14 + 0x5c96) = 0;
    *(undefined1 *)(lVar14 + 0x5c98) = 0;
    *(undefined2 *)(lVar14 + 0x5b71) = 0;
    *(undefined8 *)(lVar14 + 0x5ba0) = 0;
    do {
      bVar17 = (char)uVar19 - 1;
      if (bVar17 < 5) {
        *(undefined1 *)(((ulonglong)uVar19 & 0xff) + 0x5ad0 + lVar22) = 0;
      }
      if (bVar17 < 5) {
        *(undefined1 *)(((ulonglong)uVar19 & 0xff) + 0x5ad5 + lVar22) = 0;
      }
      uVar19 = uVar19 + 1;
    } while (uVar19 != 6);
    *(undefined8 *)(lVar14 + 0x5b90) = 0;
    *(undefined2 *)(lVar14 + 0x5c9a) = 0;
    *(undefined1 *)(lVar14 + 0x5c9c) = 0;
    *(undefined2 *)(lVar14 + 0x5b99) = 0;
  }
  plVar20 = *(longlong **)(lVar14 + 0xe0);
  plVar9 = plVar21;
  if ((plVar20 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) {
    plVar9 = (longlong *)plVar20[3];
  }
  if (((plVar9 == (longlong *)0x0) || (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 == '\0')
      ) || (bVar2 = false, plVar9 != (longlong *)param_1[3])) {
    bVar2 = true;
  }
  *(undefined2 *)(lVar14 + 0xe8) = 0;
  *(undefined8 *)(lVar14 + 0xf0) = 0;
  *(undefined2 *)(lVar14 + 0xf8) = 0;
  puStack_118 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_110 = (uint *)0x0;
  }
  else {
    puStack_110 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar25 = puStack_110;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (puVar25 == (uint *)0x0) {
    uVar7 = 0x14000;
  }
  else {
    uVar7 = *puVar25;
  }
  plVar9 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
  if (plVar9 != (longlong *)0x0) {
    *plVar9 = (longlong)plVar20;
  }
  uVar29 = extraout_XMM0_Da;
  if (_DAT_142e9a6ec != 0) {
    uVar29 = LeaveCriticalSection(0x142e9a720);
  }
  plStack_c8 = (longlong *)0x0;
  uStack_c0 = 0;
  plStack_c8 = (longlong *)FUN_14015d890(uVar29,0,0);
  FUN_14175af40(&puStack_118,&plStack_c8,0x57);
  plVar4 = plStack_c8;
  plVar20 = (longlong *)*plStack_c8;
  plVar9 = plVar20;
  if (plVar20 != plStack_c8) {
    do {
      uVar28 = *(uint *)(plVar9 + 4);
      if (*(uint *)(plVar9 + 4) <= (uint)plVar21) {
        uVar28 = (uint)plVar21;
      }
      plVar9 = (longlong *)*plVar9;
      plVar21 = (longlong *)(ulonglong)uVar28;
    } while (plVar9 != plStack_c8);
    if (100 < uVar28) {
      uVar28 = 100;
    }
  }
  *plStack_c8 = (longlong)plStack_c8;
  plStack_c8[1] = (longlong)plStack_c8;
  while (plVar20 != plVar4) {
    plVar21 = (longlong *)*plVar20;
    lVar10 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))(*(longlong **)(lVar10 + 0x28),plVar20);
    plVar20 = plVar21;
  }
  lVar10 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))(*(longlong **)(lVar10 + 0x28),plVar4);
  puVar25 = puStack_110;
  if ((puStack_110 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar25);
    FUN_140015180(0x1434c8668,puVar25);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar16 = 1;
  while (bVar17 = (byte)uVar16, (byte)(bVar17 - 1) < 0x33) {
    if ((bVar2) && (bVar17 < 0x34)) {
      *(undefined1 *)(uVar16 + 0x22 + lVar22) = 0;
    }
    for (uVar7 = 1; (byte)((char)uVar7 - 1U) < 10; uVar7 = (uint)(byte)((char)uVar7 + 1)) {
      uVar24 = (int)uVar16 - 1;
      uVar19 = uVar7 - 1;
      if (uVar24 < 0x34) {
        if (uVar19 < 0xb) {
          bVar23 = (byte)uVar28;
          if (100 < bVar23) {
            bVar23 = 100;
          }
          *(byte *)(lVar22 + (ulonglong)uVar19 + 0x70 + (ulonglong)uVar24 * 0xb) = bVar23;
        }
        if ((uVar24 < 0x34) && (uVar19 < 0xb)) {
          *(undefined1 *)(lVar22 + (ulonglong)uVar19 + 0x2ac + (ulonglong)uVar24 * 0xb) = 0;
        }
      }
    }
    uVar16 = (ulonglong)(byte)(bVar17 + 1);
  }
  uVar18 = 0;
  while (uVar18 < 600) {
    uVar18 = uVar18 + 1;
    *(undefined1 *)((ulonglong)uVar18 + 0x5628 + lVar22) = 0;
  }
  *(undefined8 *)(lVar14 + 0x130) = 0;
  *(undefined8 *)(lVar14 + 0x138) = 0;
  *(undefined8 *)(lVar14 + 0x140) = 0;
  *(undefined8 *)(lVar14 + 0x5960) = 0;
  *(undefined2 *)(lVar14 + 0x5968) = 0;
  *(undefined1 *)(lVar14 + 0x596a) = 0;
  *(undefined8 *)(lVar14 + 0x5970) = 0;
  *(undefined8 *)(lVar14 + 0x5978) = 0;
  *(undefined8 *)(lVar14 + 0x5980) = 0;
  *(undefined4 *)(lVar14 + 0x5988) = 0;
  *(undefined2 *)(lVar14 + 0x598c) = 0;
  *(undefined8 *)(lVar14 + 0x5990) = 0;
  *(undefined2 *)(lVar14 + 0x5998) = 0;
  *(undefined1 *)(lVar14 + 0x599a) = 0;
  *(undefined8 *)(lVar14 + 0x59a0) = 0;
  *(undefined8 *)(lVar14 + 0x59a8) = 0;
  *(undefined8 *)(lVar14 + 0x59b0) = 0;
  *(undefined4 *)(lVar14 + 0x59b8) = 0;
  *(undefined2 *)(lVar14 + 0x59bc) = 0;
  *(undefined8 *)(lVar14 + 0x59c0) = 0;
  *(undefined2 *)(lVar14 + 0x59c8) = 0;
  *(undefined1 *)(lVar14 + 0x59ca) = 0;
  *(undefined8 *)(lVar14 + 0x59d0) = 0;
  *(undefined8 *)(lVar14 + 23000) = 0;
  *(undefined8 *)(lVar14 + 0x59e0) = 0;
  *(undefined4 *)(lVar14 + 0x59e8) = 0;
  *(undefined2 *)(lVar14 + 0x59ec) = 0;
  *(undefined8 *)(lVar14 + 0x59f0) = 0;
  *(undefined2 *)(lVar14 + 0x59f8) = 0;
  *(undefined1 *)(lVar14 + 0x59fa) = 0;
  *(undefined8 *)(lVar14 + 0x5a00) = 0;
  *(undefined8 *)(lVar14 + 0x5a08) = 0;
  *(undefined8 *)(lVar14 + 0x5a10) = 0;
  *(undefined4 *)(lVar14 + 0x5a18) = 0;
  *(undefined2 *)(lVar14 + 0x5a1c) = 0;
  *(undefined8 *)(lVar14 + 0x5a20) = 0;
  *(undefined2 *)(lVar14 + 0x5a28) = 0;
  *(undefined1 *)(lVar14 + 0x5a2a) = 0;
  *(undefined8 *)(lVar14 + 0x5a30) = 0;
  *(undefined8 *)(lVar14 + 0x5a38) = 0;
  *(undefined8 *)(lVar14 + 0x5a40) = 0;
  *(undefined4 *)(lVar14 + 0x5a48) = 0;
  *(undefined2 *)(lVar14 + 0x5a4c) = 0;
  *(undefined8 *)(lVar14 + 0x5a50) = 0;
  *(undefined2 *)(lVar14 + 0x5a58) = 0;
  *(undefined1 *)(lVar14 + 0x5a5a) = 0;
  *(undefined8 *)(lVar14 + 0x5a60) = 0;
  *(undefined8 *)(lVar14 + 0x5a68) = 0;
  *(undefined8 *)(lVar14 + 0x5a70) = 0;
  *(undefined4 *)(lVar14 + 0x5a78) = 0;
  *(undefined2 *)(lVar14 + 0x5a7c) = 0;
  *(undefined8 *)(lVar14 + 0x5a80) = 0;
  *(undefined2 *)(lVar14 + 0x5a88) = 0;
  *(undefined1 *)(lVar14 + 0x5a8a) = 0;
  *(undefined8 *)(lVar14 + 0x5a90) = 0;
  *(undefined8 *)(lVar14 + 0x5a98) = 0;
  *(undefined8 *)(lVar14 + 0x5aa0) = 0;
  *(undefined4 *)(lVar14 + 0x5aa8) = 0;
  *(undefined2 *)(lVar14 + 0x5aac) = 0;
  *(undefined8 *)(lVar14 + 0x5ab0) = 0;
  *(undefined2 *)(lVar14 + 0x5ab8) = 0;
  *(undefined1 *)(lVar14 + 0x5aba) = 0;
  *(undefined8 *)(lVar14 + 0x5ac0) = 0;
  *(undefined8 *)(lVar14 + 0x5ac8) = 0;
  *(undefined8 *)(lVar14 + 0x5ad0) = 0;
  *(undefined4 *)(lVar14 + 0x5ad8) = 0;
  *(undefined2 *)(lVar14 + 0x5adc) = 0;
  *(undefined8 *)(lVar14 + 0x5ae0) = 0;
  *(undefined2 *)(lVar14 + 0x5ae8) = 0;
  *(undefined1 *)(lVar14 + 0x5aea) = 0;
  *(undefined8 *)(lVar14 + 0x5af0) = 0;
  *(undefined8 *)(lVar14 + 0x5af8) = 0;
  *(undefined8 *)(lVar14 + 0x5b00) = 0;
  *(undefined4 *)(lVar14 + 0x5b08) = 0;
  *(undefined2 *)(lVar14 + 0x5b0c) = 0;
  *(undefined8 *)(lVar14 + 0x5b10) = 0;
  *(undefined2 *)(lVar14 + 0x5b18) = 0;
  *(undefined1 *)(lVar14 + 0x5b1a) = 0;
  *(undefined8 *)(lVar14 + 0x5b20) = 0;
  *(undefined8 *)(lVar14 + 0x5b28) = 0;
  *(undefined8 *)(lVar14 + 0x5b30) = 0;
  *(undefined4 *)(lVar14 + 0x5b38) = 0;
  *(undefined2 *)(lVar14 + 0x5b3c) = 0;
  *(longlong **)(lVar14 + 0xe0) = param_1;
  *(undefined1 *)(lVar14 + 0xea) = 0;
  if (param_3 != 0) {
    *(uint *)(param_1 + 100) = *(uint *)(param_1 + 100) | 2;
    cVar5 = (**(code **)(*param_1 + 0x48))(param_1);
    if ((cVar5 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      *(uint *)(lVar14 + 0x71e4) = *(uint *)(lVar14 + 0x71e4) | 0x20;
    }
    plVar21 = (longlong *)param_1[4];
    if ((plVar21 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 != '\0')) {
      uStack_f0 = (undefined1)plVar21[1];
      plStack_100 = (longlong *)0x0;
      uStack_f8 = 0;
      puStack_108 = (uint *)&UNK_142595610;
      uStack_ef = 0;
      puVar11 = (undefined8 *)FUN_141710900(plVar21,&plStack_c8,0);
      plVar21 = plStack_100;
      puStack_88 = &UNK_142595610;
      puStack_68 = &UNK_142595610;
      plStack_e0 = (longlong *)puVar11[1];
      plStack_d8 = (longlong *)puVar11[2];
      uStack_d0 = *(undefined1 *)(puVar11 + 3);
      uStack_cf = *(undefined1 *)((longlong)puVar11 + 0x19);
      *puVar11 = &UNK_142595628;
      puStack_e8 = &UNK_142595610;
      puStack_108 = (uint *)&UNK_142595610;
      plStack_80 = plStack_e0;
      plStack_78 = plStack_d8;
      uStack_70 = uStack_d0;
      uStack_6f = uStack_cf;
      plStack_60 = plStack_100;
      uStack_58 = uStack_f8;
      uStack_50 = uStack_f0;
      uStack_4f = uStack_ef;
joined_r0x00014174984b:
      if (plStack_e0 != plVar21) {
        plVar20 = (longlong *)*plStack_e0;
        if (((plVar20 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) &&
           (plVar20[3] == param_1[3])) {
          *(uint *)(plVar20 + 100) = *(uint *)(plVar20 + 100) | 3;
        }
        do {
          plStack_e0 = (longlong *)plStack_e0[1];
          if (plStack_e0 == plStack_d8) break;
          cVar5 = (**(code **)(puStack_e8 + 8))(&puStack_e8);
        } while (cVar5 == '\0');
        goto joined_r0x00014174984b;
      }
    }
  }
  plStack_c8 = (longlong *)0x0;
  uStack_c0 = 0;
  plStack_c8 = (longlong *)FUN_14015d890(0,0,0);
  FUN_141797b10(param_1,&plStack_c8,0x57);
  uVar7 = 0;
  for (plVar21 = (longlong *)*plStack_c8; plVar21 != plStack_c8; plVar21 = (longlong *)*plVar21) {
    uVar19 = *(uint *)(plVar21 + 4);
    if (*(uint *)(plVar21 + 4) <= uVar7) {
      uVar19 = uVar7;
    }
    if (100 < uVar19) {
      uVar19 = 100;
    }
    uVar7 = uVar19;
  }
  for (uVar19 = 1; (byte)((char)uVar19 - 1U) < 0x33; uVar19 = (uint)(byte)((char)uVar19 + 1)) {
    for (bVar17 = 1; (byte)(bVar17 - 1) < 10; bVar17 = bVar17 + 1) {
      if ((uVar19 - 1 < 0x34) && (bVar17 - 1 < 0xb)) {
        bVar23 = (byte)uVar7;
        if (100 < bVar23) {
          bVar23 = 100;
        }
        *(byte *)(lVar22 + (ulonglong)(bVar17 - 1) + 0x70 + (ulonglong)(uVar19 - 1) * 0xb) = bVar23;
      }
    }
  }
  if ((*(uint **)(_DAT_142e98bc8 + 0x40) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141749999:
    plVar21 = (longlong *)0x0;
  }
  else {
    uVar7 = **(uint **)(_DAT_142e98bc8 + 0x40);
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar7)) goto LAB_141749999;
    plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar7 * 8);
  }
  for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
    plVar20 = (longlong *)*plVar21;
    if ((plVar20 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) {
      *(uint *)(plVar20 + 100) = *(uint *)(plVar20 + 100) & 0xfbf7e3f3;
      if (((ushort)(*(ushort *)(plVar20 + 1) - 1) < 0x1450) &&
         (iVar8 = *(int *)(_DAT_142e98bc8 + ((ulonglong)*(ushort *)(plVar20 + 1) + 0x8981e) * 4),
         iVar8 != -1)) {
        *(undefined1 *)((longlong)iVar8 + 0x69f8 + lVar22) = 0;
      }
    }
  }
  plVar21 = (longlong *)0x0;
  *(undefined1 *)(lVar14 + 0x63bc) = 0;
  uVar7 = 1;
  do {
    if ((byte)((char)uVar7 - 1U) < 0x28) {
      *(undefined2 *)(lVar14 + (ulonglong)(uVar7 & 0xff) * 2 + 0x5bba) = 0;
    }
    uVar7 = uVar7 + 1;
  } while (uVar7 != 0x29);
  if ((param_2 == (longlong *)0x0) || (cVar5 = (**(code **)(*param_2 + 0x48))(), cVar5 == '\0')) {
    puStack_118 = &UNK_14258c038;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_110 = (uint *)0x0;
    }
    else {
      puStack_110 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar25 = puStack_110;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c8628 != 0) {
        FUN_140015010(0x1434c8620,*puVar25);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    if ((plVar15 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 != '\0')) {
      if (((uint *)plVar15[0x6c] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar7 = *(uint *)plVar15[0x6c];
        if ((_DAT_1434c8630 != 0) && (uVar7 < _DAT_1434c8660)) {
          plVar21 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar7 * 8);
        }
      }
      for (; plVar21 != (longlong *)0x0; plVar21 = (longlong *)plVar21[1]) {
        plVar20 = (longlong *)*plVar21;
        if (((plVar20 != (longlong *)0x0) &&
            (cVar5 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar5 != '\0')) &&
           (*(char *)((longlong)plVar20 + 0x29) != '\0')) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar25 == (uint *)0x0) {
            uVar7 = 0x14000;
          }
          else {
            uVar7 = *puVar25;
          }
          plVar9 = (longlong *)FUN_140011050(0x1434c8620,uVar7,1);
          if (plVar9 != (longlong *)0x0) {
            *plVar9 = (longlong)plVar20;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
    }
    FUN_1417b6c60(param_1,&puStack_118,1,0,in_stack_fffffffffffffed8 & 0xffffff00,0);
    puVar25 = puStack_110;
    if ((puStack_110 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar25);
      FUN_140015180(0x1434c8668,puVar25);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  lVar14 = _DAT_142e98bc8;
  *(undefined2 *)(_DAT_142e98bc8 + 0x1ed56b) = 0;
  *(undefined1 *)(lVar14 + 0x1ed56d) = 0;
  *(undefined2 *)(lVar14 + 0x1ed593) = 0;
  *(undefined1 *)(lVar14 + 0x1ed595) = 0;
  *(undefined4 *)(lVar14 + 0x1ed598) = 0;
  *(undefined2 *)(lVar14 + 0x1ed59c) = 0;
  plVar21 = (longlong *)param_1[3];
  plVar20 = (longlong *)plVar15[3];
  plStack_a8 = plVar20;
  plStack_98 = plVar21;
  cVar5 = (**(code **)(*param_1 + 0x48))(param_1);
  if (((cVar5 != '\0') && (cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 != '\0')) &&
     (plVar21 != plVar20)) {
    *(undefined1 *)(lVar14 + 0x1ed590) = 0;
  }
  uVar7 = 0x32;
  do {
    if ((ushort)((short)uVar7 + 0x15eU) < 600) {
      uVar16 = (ulonglong)(ushort)((short)uVar7 + 0x15f);
      if (600 < uVar16) {
        FUN_140584f70();
        pcVar1 = (code *)swi(3);
        (*pcVar1)();
        return;
      }
      plVar15 = *(longlong **)(_DAT_142e98bc8 + (uVar16 * 2 + 0x15d670) * 4);
      if ((plVar15 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 != '\0')) {
        plVar21 = (longlong *)plVar15[2];
        plVar15 = (longlong *)plVar15[10];
        if (((plVar21 == (longlong *)0x0) ||
            ((((cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 == '\0' ||
               (999 < (ushort)((short)plVar21[1] - 1U))) || (plVar15 == (longlong *)0x0)) ||
             ((cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 == '\0' ||
              (*(char *)((longlong)plVar15 + 0xf9) == '\0')))))) && (uVar7 < 100)) {
          *(undefined1 *)(lVar14 + (ulonglong)uVar7 + 0x1ed580) = 0;
        }
      }
    }
    uVar7 = uVar7 + 1;
  } while (uVar7 < 100);
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x554e08);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557390)) {
    do {
      plVar21 = (longlong *)*plVar15;
      if (((plVar21 != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 != '\0')) &&
         ((*(char *)((longlong)plVar21 + 0xc) == '\x01' &&
          (((longlong *)plVar21[2] != (longlong *)0x0 &&
           (cVar5 = (**(code **)(*(longlong *)plVar21[2] + 0x48))(), cVar5 != '\0')))))) {
        lVar14 = plVar21[2];
        if ((*(char *)(lVar14 + 0xc) != '\x01') && (*(char *)(lVar14 + 0xc) != '\x06')) {
          uVar27 = 0;
          *(undefined2 *)(plVar21 + 0x1f) = 0;
          *(undefined2 *)(plVar21 + 0x20) = 0;
          *(undefined1 *)((longlong)plVar21 + 0x102) = 0;
          *(undefined2 *)((longlong)plVar21 + 0xfc) = 0;
          *(undefined1 *)((longlong)plVar21 + 0xfe) = 0;
          *(undefined2 *)(lVar14 + 0x60) = 0;
          *(undefined1 *)(lVar14 + 100) = 0;
          *(undefined1 *)(lVar14 + 0x48) = 0;
          *(bool *)(lVar14 + 0x62) = *(char *)(lVar14 + 0x62) == '\x01';
          *(undefined2 *)(lVar14 + 0x66) = 0;
          *(undefined1 *)(lVar14 + 0x68) = 0;
          *(undefined2 *)(lVar14 + 0x6a) = 0;
          *(undefined1 *)(lVar14 + 0x6c) = 0;
          *(undefined2 *)(lVar14 + 0x6e) = 0;
          *(undefined1 *)(lVar14 + 0x70) = 0;
          uVar29 = 0;
          uVar16 = uVar27;
          do {
            iVar8 = (int)uVar16;
            *(undefined8 *)(lVar14 + 0x78 + uVar16 * 8) = 0;
            if (iVar8 + 1U < 5) {
              *(undefined8 *)(lVar14 + 0x78 + (ulonglong)(iVar8 + 1U) * 8) = 0;
            }
            if (iVar8 + 2U < 5) {
              *(undefined8 *)(lVar14 + 0x78 + (ulonglong)(iVar8 + 2U) * 8) = 0;
            }
            if (iVar8 + 3U < 5) {
              *(undefined8 *)(lVar14 + 0x78 + (ulonglong)(iVar8 + 3U) * 8) = 0;
            }
            if (iVar8 + 4U < 5) {
              *(undefined8 *)(lVar14 + 0x78 + (ulonglong)(iVar8 + 4U) * 8) = 0;
            }
            uVar16 = (ulonglong)(iVar8 + 5U);
          } while (iVar8 + 5U < 5);
          do {
            iVar8 = (int)uVar27;
            *(undefined8 *)(lVar14 + 0xa0 + uVar27 * 8) = 0;
            if (iVar8 + 1U < 5) {
              *(undefined8 *)(lVar14 + 0xa0 + (ulonglong)(iVar8 + 1U) * 8) = 0;
            }
            if (iVar8 + 2U < 5) {
              *(undefined8 *)(lVar14 + 0xa0 + (ulonglong)(iVar8 + 2U) * 8) = 0;
            }
            if (iVar8 + 3U < 5) {
              *(undefined8 *)(lVar14 + 0xa0 + (ulonglong)(iVar8 + 3U) * 8) = 0;
            }
            if (iVar8 + 4U < 5) {
              *(undefined8 *)(lVar14 + 0xa0 + (ulonglong)(iVar8 + 4U) * 8) = 0;
            }
            uVar27 = (ulonglong)(iVar8 + 5U);
          } while (iVar8 + 5U < 5);
          *(undefined1 *)(lVar14 + 0x65) = 0;
          psVar12 = (short *)&UNK_14268d538;
          do {
            if (*(short *)(lVar14 + 8) == *psVar12) {
              uVar29 = 1;
              break;
            }
            psVar12 = psVar12 + 1;
          } while ((longlong)psVar12 < 0x14268d546);
          puStack_108 = (uint *)0x0;
          plStack_100 = (longlong *)0x0;
          uStack_f8 = 0;
          uVar13 = FUN_140168930(&puStack_e8,&puStack_108);
          FUN_141b8e100(lVar14,uVar13,1,0,uVar29);
          if (puStack_108 != (uint *)0x0) {
            lVar14 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))();
          }
        }
      }
      plVar15 = plVar15 + 1;
      lVar22 = lStack_a0;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x557390));
  }
  plVar15 = (longlong *)(_DAT_142e98bc8 + 0x574290);
  if (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x574f18)) {
    do {
      plVar21 = (longlong *)*plVar15;
      if ((plVar21 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 != '\0')) {
        *(undefined1 *)((longlong)plVar21 + 0x39) = 0;
        uVar6 = *(undefined1 *)((longlong)plVar21 + 0x39);
        if ((longlong *)plVar21[6] == param_1) {
          uVar6 = 1;
        }
        *(undefined1 *)((longlong)plVar21 + 0x39) = uVar6;
      }
      plVar15 = plVar15 + 1;
    } while (plVar15 != (longlong *)(_DAT_142e98bc8 + 0x574f18));
  }
  cVar5 = FUN_141721310(param_1);
  if ((byte)(cVar5 - 1U) < 0xb) {
    *(char *)(lVar22 + 0x5b70) = cVar5;
  }
  lVar14 = FUN_14000f0b0();
  plVar21 = *(longlong **)(lVar14 + 0x20);
  plVar15 = plVar21 + *(longlong *)(lVar14 + 0x10);
  for (; plVar21 != plVar15; plVar21 = plVar21 + 1) {
    lVar14 = *plVar21;
    iVar8 = FUN_141f3ae00(lVar14 + 0x71,&UNK_142082be8);
    if (iVar8 == 0) {
      if (lVar14 != 0) {
        FUN_141809ac0(*(longlong *)(lVar14 + 0x478) + 8,param_1);
      }
      break;
    }
  }
  cVar5 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar5 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    plVar15 = (longlong *)(_DAT_142e98bc8 + 0x576c88);
    uVar27 = 0;
    uVar16 = (ulonglong)((longlong)(_DAT_142e98bc8 + 0x57a4d0U) + (7 - (longlong)plVar15)) >> 3;
    if ((longlong *)(_DAT_142e98bc8 + 0x57a4d0U) < plVar15) {
      uVar16 = uVar27;
    }
    if (uVar16 != 0) {
      do {
        plVar21 = (longlong *)*plVar15;
        if ((((plVar21 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar21 + 0x48))(plVar21), cVar5 != '\0')) &&
            ((ushort)(*(ushort *)(plVar21 + 1) - 1) < 0x1450)) &&
           (iVar8 = *(int *)(_DAT_142e98bc8 + ((ulonglong)*(ushort *)(plVar21 + 1) + 0x8981e) * 4),
           iVar8 != -1)) {
          *(undefined1 *)((longlong)iVar8 + 0x5bda + lVar22) = 0;
        }
        plVar15 = plVar15 + 1;
        uVar27 = uVar27 + 1;
      } while (uVar27 != uVar16);
    }
    puVar11 = (undefined8 *)0x0;
    FUN_14059c810(&puStack_118);
    FUN_14177aeb0(param_1,&puStack_118,2,0);
    puVar25 = puStack_110;
    if ((puStack_110 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puStack_110 < _DAT_1434c8660)) {
        puVar11 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puStack_110 * 8);
      }
    }
    for (; puVar11 != (undefined8 *)0x0; puVar11 = (undefined8 *)puVar11[1]) {
      plVar15 = (longlong *)FUN_141702130(*puVar11,param_1);
      if (((plVar15 != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*plVar15 + 0x48))(plVar15), cVar5 != '\0')) &&
         (((ushort)(*(ushort *)(plVar15 + 1) - 1) < 0x1450 &&
          (iVar8 = *(int *)(_DAT_142e98bc8 + ((ulonglong)*(ushort *)(plVar15 + 1) + 0x8981e) * 4),
          iVar8 != -1)))) {
        *(undefined1 *)((longlong)iVar8 + 0x5bda + lVar22) = 4;
      }
    }
    if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar25);
      FUN_140015180(0x1434c8668,puVar25);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  *(undefined1 *)(lVar22 + 0x69ee) = 0x42;
  FUN_141779d20(param_1,1);
  FUN_14059c810(&puStack_118);
  plVar21 = (longlong *)0x0;
  iVar8 = 0;
  FUN_14177aeb0(param_1,&puStack_118,0,0);
  puVar25 = puStack_110;
  plVar20 = plVar21;
  plVar15 = plVar21;
  iVar3 = iVar8;
  plVar9 = plStack_98;
  if ((puStack_110 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (plVar15 = (longlong *)0x0, *puStack_110 < _DAT_1434c8660)) {
      plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_110 * 8);
    }
  }
  for (; plStack_98 = plVar9, plVar15 != (longlong *)0x0; plVar15 = (longlong *)plVar15[1]) {
    plVar9 = (longlong *)*plVar15;
    if (((plVar9 != (longlong *)0x0) &&
        (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
       ((*(byte *)((longlong)plVar9 + 0x19) & 1) == 0)) {
      if ((char)plVar9[3] == '\x02') {
        cVar5 = FUN_1417b6aa0(plVar9[1],plVar9[2],0);
        if (1 < (byte)(cVar5 - 1U)) {
          plVar21 = (longlong *)(ulonglong)((int)plVar21 + 1);
        }
      }
      else if (((char)plVar9[3] == '\x01') &&
              (cVar5 = FUN_1417b6aa0(plVar9[1],plVar9[2],0), cVar5 != '\x03')) {
        plVar20 = (longlong *)(ulonglong)((int)plVar20 + 1);
      }
    }
    iVar8 = (int)plVar21;
    iVar3 = (int)plVar20;
    plVar9 = plStack_98;
  }
  bVar17 = *(byte *)(lVar22 + 0x69ee);
  if ((int)(uint)(bVar17 >> 4) < iVar8) {
    if (iVar8 < 9) {
      if (0xf < (byte)iVar8) goto LAB_14174a368;
    }
    else {
      iVar8 = 8;
    }
    bStackX_20 = (byte)iVar8;
    bVar17 = bStackX_20 << 4 | bVar17 & 0xf;
    *(byte *)(lVar22 + 0x69ee) = bVar17;
  }
LAB_14174a368:
  if ((int)(uint)(bVar17 & 0xf) < iVar3) {
    if (iVar3 < 5) {
      if (0xf < (byte)iVar3) goto LAB_14174a39e;
    }
    else {
      iVar3 = 4;
    }
    bStackX_20 = (byte)iVar3;
    *(byte *)(lVar22 + 0x69ee) = (bStackX_20 ^ bVar17) & 0xf ^ bVar17;
  }
LAB_14174a39e:
  *(uint *)(lVar22 + 0x710c) = *(uint *)(lVar22 + 0x710c) & 0xffffffef;
  uVar7 = *(uint *)(lVar22 + 0x710c);
  if (plVar9 != plStack_a8) {
    if ((plVar9 != (longlong *)0x0) && (cVar5 = (**(code **)(*plVar9 + 0x48))(), cVar5 != '\0')) {
      bVar2 = false;
      uVar7 = 1;
      uVar16 = 1;
      do {
        if ((uVar16 & 0xff) - 1 < 5) {
          bVar17 = *(byte *)((uVar16 & 0xff) + 0x204 + (longlong)plVar9);
        }
        else {
          bVar17 = 0;
        }
        if ((bVar17 < 5) && (iVar8 = FUN_1417a83f0(plVar9,uVar16 & 0xff,bVar17 + 1), iVar8 != 0)) {
          bVar2 = true;
        }
        uVar7 = uVar7 + 1;
        uVar16 = (ulonglong)uVar7;
      } while (uVar7 != 6);
      puVar25 = puStack_110;
      if (bVar2) {
        uVar7 = *(uint *)(lVar22 + 0x710c) | 0x40;
        goto LAB_14174a463;
      }
    }
    uVar7 = *(uint *)(lVar22 + 0x710c) & 0xffffffbf;
  }
LAB_14174a463:
  *(undefined1 *)(lVar22 + 0x7170) = 0;
  *(undefined4 *)(lVar22 + 0x7172) = 0;
  *(undefined2 *)(lVar22 + 0x7176) = 0;
  *(uint *)(lVar22 + 0x710c) = uVar7 & 0xffffdfff;
  cVar5 = FUN_14009f0a0(param_1);
  if (cVar5 != '\0') {
    lVar14 = param_1[0x1e];
    if ((((longlong *)param_1[2] == (longlong *)0x0) ||
        (cVar5 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar5 == '\0')) ||
       (*(char *)(param_1[2] + 8) != '\x01')) {
      cVar5 = *(char *)(lVar14 + 8);
      if (((byte)(cVar5 - 1U) < 0x16) && (cVar5 != '\x15')) {
        *(char *)(lVar22 + 0x7170) = cVar5;
      }
    }
    else {
      *(undefined1 *)(lVar22 + 0x7170) = 0x14;
    }
  }
  uVar18 = *(ushort *)((longlong)param_1 + 0x106);
  lVar14 = FUN_140685840();
  if (*(ushort *)(lVar14 + 0x26c0) < uVar18) {
    uVar18 = *(ushort *)(lVar14 + 0x26c0);
  }
  *(ushort *)(lVar22 + 0x7172) = uVar18;
  uVar18 = *(ushort *)((longlong)param_1 + 0x104);
  lVar14 = FUN_140685840();
  if (*(ushort *)(lVar14 + 0x26c0) < uVar18) {
    uVar18 = *(ushort *)(lVar14 + 0x26c0);
  }
  *(ushort *)(lVar22 + 0x7174) = uVar18;
  uVar18 = *(ushort *)(param_1 + 0x21);
  lVar14 = FUN_140685840();
  if (*(ushort *)(lVar14 + 0x26c0) < uVar18) {
    uVar18 = *(ushort *)(lVar14 + 0x26c0);
  }
  *(ushort *)(lVar22 + 0x7176) = uVar18;
  if ((puVar25 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar25);
    FUN_140015180(0x1434c8668,puVar25);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_140010c50(&plStack_c8);
  lVar14 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar14 + 0x28) + 0x58))(*(longlong **)(lVar14 + 0x28),plStack_c8);
  return;
}

