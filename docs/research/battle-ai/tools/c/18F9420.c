
/* WARNING: Removing unreachable block (ram,0x0001418fa639) */
/* WARNING: Removing unreachable block (ram,0x0001418fabb5) */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1418f9420(longlong *******param_1,longlong *******param_2)

{
  char *pcVar1;
  longlong *******ppppppplVar2;
  longlong lVar3;
  longlong ******pppppplVar4;
  undefined4 *puVar5;
  longlong ******pppppplVar6;
  uint *puVar7;
  uint *puVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  byte bVar12;
  int iVar13;
  undefined4 uVar14;
  longlong ******pppppplVar15;
  longlong lVar16;
  undefined8 *puVar17;
  longlong *****ppppplVar18;
  undefined8 uVar19;
  longlong *plVar20;
  longlong ******pppppplVar21;
  undefined8 uVar22;
  longlong *******ppppppplVar23;
  ulonglong uVar24;
  undefined8 *puVar25;
  undefined4 uVar26;
  longlong ****pppplVar27;
  longlong ******pppppplVar28;
  undefined1 uVar29;
  uint uVar30;
  longlong ******pppppplVar31;
  longlong *******ppppppplVar32;
  longlong ******pppppplVar33;
  longlong ******pppppplVar34;
  bool bVar35;
  longlong *******ppppppplStackX_8;
  longlong *******ppppppplStackX_10;
  longlong ******pppppplStackX_18;
  ulonglong uStackX_20;
  ulonglong in_stack_fffffffffffffd78;
  char *pcVar36;
  longlong *******ppppppplStack_258;
  longlong *****ppppplStack_248;
  undefined4 *puStack_240;
  longlong ******pppppplStack_238;
  longlong *******ppppppplStack_230;
  longlong ******pppppplStack_228;
  longlong *****ppppplStack_220;
  undefined4 *puStack_218;
  longlong *****ppppplStack_210;
  undefined4 *puStack_208;
  longlong ******pppppplStack_200;
  longlong *******ppppppplStack_1f8;
  longlong *******ppppppplStack_1f0;
  longlong ******pppppplStack_1e8;
  undefined *puStack_1e0;
  uint *puStack_1d8;
  longlong ******pppppplStack_1d0;
  longlong *****ppppplStack_1c8;
  uint *puStack_1c0;
  undefined *puStack_1b8;
  uint *puStack_1b0;
  undefined *puStack_1a8;
  uint *puStack_1a0;
  undefined *puStack_198;
  uint *puStack_190;
  longlong *******ppppppplStack_188;
  undefined1 auStack_180 [8];
  longlong *******ppppppplStack_178;
  longlong ******apppppplStack_170 [2];
  longlong *****ppppplStack_160;
  longlong *****ppppplStack_158;
  longlong ******pppppplStack_150;
  undefined4 uStack_148;
  undefined2 uStack_144;
  undefined1 uStack_142;
  undefined1 uStack_141;
  longlong *******ppppppplStack_138;
  longlong ******pppppplStack_130;
  longlong ******pppppplStack_128;
  longlong ******pppppplStack_120;
  longlong *******ppppppplStack_118;
  longlong ******pppppplStack_110;
  longlong ******pppppplStack_108;
  longlong *******ppppppplStack_100;
  undefined8 uStack_f8;
  undefined **ppuStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  longlong ******pppppplStack_d8;
  longlong ******pppppplStack_d0;
  longlong *******ppppppplStack_c8;
  longlong ******pppppplStack_c0;
  undefined4 uStack_b8;
  longlong *******ppppppplStack_b0;
  longlong ******pppppplStack_a8;
  longlong ******pppppplStack_a0;
  undefined *puStack_98;
  undefined4 *puStack_90;
  undefined8 uStack_88;
  longlong ******apppppplStack_80 [2];
  longlong ******apppppplStack_70 [2];
  undefined1 auStack_60 [16];
  undefined8 uStack_50;
  
  uStack_50 = 0xfffffffffffffffe;
  if (*param_1 == (longlong ******)0x0) {
    return;
  }
  ppppppplStackX_8 = param_1;
  ppppppplStackX_10 = param_2;
  cVar9 = (*(code *)(**param_1)[9])();
  if (cVar9 == '\0') {
    return;
  }
  if (param_1[4] == (longlong ******)0x0) {
    return;
  }
  cVar9 = (*(code *)(*param_1[4])[9])();
  if (cVar9 == '\0') {
    return;
  }
  if ((((param_1[2] != (longlong ******)0x0) &&
       (cVar9 = (*(code *)(*param_1[2])[9])(), cVar9 != '\0')) &&
      (param_1[3] != (longlong ******)0x0)) &&
     (cVar9 = (*(code *)(*param_1[3])[9])(), cVar9 != '\0')) {
    return;
  }
  if ((param_1[2] == (longlong ******)0x0) || (cVar9 = (*(code *)(*param_1[2])[9])(), cVar9 == '\0')
     ) {
    if (param_1[3] == (longlong ******)0x0) {
      return;
    }
    cVar9 = (*(code *)(*param_1[3])[9])();
    if (cVar9 == '\0') {
      return;
    }
  }
  if (((param_1[3] != (longlong ******)0x0) &&
      (cVar9 = (*(code *)(*param_1[3])[9])(), cVar9 != '\0')) &&
     ((*(char *)(param_1[3] + 0x3c) == '\0' && (((ulonglong)param_1[3][0x51] & 4) == 0)))) {
    return;
  }
  ppppppplStack_258 = *(longlong ********)(_DAT_142e98bc8 + 0xe0);
  pppppplVar4 = *param_1;
  pppppplStack_200 = param_1[4];
  apppppplStack_80[0] = param_1[6];
  ppppppplStack_230 = (longlong *******)0x0;
  if ((param_1[2] != (longlong ******)0x0) && (cVar9 = (*(code *)(*param_1[2])[9])(), cVar9 != '\0')
     ) {
    ppppppplStack_230 = (longlong *******)param_1[2];
  }
  pppppplStack_1e8 = (longlong ******)0x0;
  if ((param_1[3] != (longlong ******)0x0) && (cVar9 = (*(code *)(*param_1[3])[9])(), cVar9 != '\0')
     ) {
    pppppplStack_1e8 = param_1[3];
  }
  if ((param_1[1] == (longlong ******)0x0) || (cVar9 = (*(code *)(*param_1[1])[9])(), cVar9 == '\0')
     ) {
    pppppplVar15 = (longlong ******)FUN_1417121d0(pppppplVar4);
  }
  else {
    pppppplVar15 = param_1[1];
  }
  pppppplStack_238 = pppppplVar15;
  if (((pppppplVar15 == (longlong ******)0x0) ||
      (cVar9 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar9 == '\0')) ||
     ((*(char *)(pppppplVar15 + 0x3c) == '\0' && (((ulonglong)pppppplVar15[0x51] & 4) == 0)))) {
    cVar9 = '\0';
  }
  else {
    cVar9 = '\x01';
  }
  uStackX_20 = CONCAT71(uStackX_20._1_7_,cVar9);
  if (((pppppplVar15 == (longlong ******)0x0) ||
      (cVar10 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar10 == '\0')) ||
     (((ulonglong)pppppplVar15[0x51] & 4) == 0)) {
    cVar10 = '\0';
  }
  else {
    cVar10 = '\x01';
  }
  pppppplStackX_18 = (longlong ******)CONCAT71(pppppplStackX_18._1_7_,cVar10);
  if ((cVar9 == '\0') && (cVar10 == '\0')) {
    ppppppplStack_1f0 = (longlong *******)pppppplVar4[0x13];
    ppppplVar18 = pppppplVar4[0x12];
  }
  else {
    ppppppplStack_1f0 = (longlong *******)pppppplVar15[0x18];
    if ((cVar9 == '\0') && (cVar10 == '\0')) {
      ppppplVar18 = pppppplVar4[0x12];
    }
    else {
      ppppplVar18 = (longlong *****)0x0;
    }
  }
  ppppppplVar32 = ppppppplStack_1f0;
  pppplVar27 = (longlong ****)0x0;
  if ((ppppplVar18 != (longlong *****)0x0) &&
     (cVar11 = (*(code *)(*ppppplVar18)[9])(ppppplVar18), cVar11 != '\0')) {
    pppplVar27 = ppppplVar18[4];
  }
  pppppplStack_1d0 = (longlong ******)pppppplStack_200[3];
  if ((((((pppppplVar15 == (longlong ******)0x0) ||
         (cVar11 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar11 == '\0')) ||
        (ppppplVar18 = pppppplVar15[0x18], ppppplVar18 == (longlong *****)0x0)) ||
       ((cVar11 = (*(code *)(*ppppplVar18)[9])(ppppplVar18), cVar11 == '\0' ||
        (ppppplVar18 != *(longlong ******)(_DAT_142e98bc8 + 0xe0))))) &&
      ((pppplVar27 == (longlong ****)0x0 ||
       ((cVar11 = (*(code *)(*pppplVar27)[9])(pppplVar27), cVar11 == '\0' ||
        (pppplVar27 != *(longlong *****)(_DAT_142e98bc8 + 0xe0))))))) &&
     ((ppppppplVar32 == (longlong *******)0x0 ||
      ((cVar11 = (*(code *)(*ppppppplVar32)[9])(ppppppplVar32), cVar11 == '\0' ||
       (ppppppplVar32 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))))))) {
    ppppppplStack_258 = ppppppplVar32;
  }
  puStack_1b8 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_1b0 = (uint *)0x0;
  }
  else {
    puStack_1b0 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar25 = (undefined8 *)0x0;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  puStack_1e0 = &UNK_14258bfe8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_1d8 = (uint *)0x0;
  }
  else {
    puStack_1d8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar7 = puStack_1d8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1417b6070(&puStack_1e0,0,0,pppppplVar4,in_stack_fffffffffffffd78 & 0xffffffffffffff00);
  puVar8 = puStack_1b0;
  ppppppplVar23 = ppppppplStack_230;
  pppppplVar15 = pppppplStack_238;
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar7 < _DAT_1434c8660)) {
      puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
    }
  }
  if (puVar25 != (undefined8 *)0x0) {
    do {
      ppppppplVar32 = (longlong *******)*puVar25;
      if (((((((ppppppplVar32 != (longlong *******)0x0) &&
              (cVar9 = (*(code *)(*ppppppplVar32)[9])(ppppppplVar32), cVar9 != '\0')) &&
             (ppppppplVar32[0x12] != (longlong ******)0x0)) &&
            ((cVar9 = (*(code *)(*ppppppplVar32[0x12])[9])(), cVar9 != '\0' &&
             (ppppppplVar32[0x12][2] != (longlong *****)0x0)))) &&
           (cVar9 = (*(code *)(*ppppppplVar32[0x12][2])[9])(), cVar9 != '\0')) &&
          (((ppppppplVar23 == (longlong *******)0x0 ||
            (cVar9 = (*(code *)(*ppppppplVar23)[9])(ppppppplVar23), cVar9 == '\0')) ||
           (ppppppplVar32 != ppppppplVar23)))) &&
         (((pppppplVar15 != (longlong ******)0x0 &&
           (cVar9 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar9 != '\0')) &&
          (lVar16 = FUN_1417121d0(ppppppplVar32),
          *(char *)(lVar16 + 8) == *(char *)(pppppplVar15 + 1))))) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar8 == (uint *)0x0) {
          uVar30 = 0x14000;
        }
        else {
          uVar30 = *puVar8;
        }
        puVar17 = (undefined8 *)FUN_140011050(0x1434c8620,uVar30,1);
        if (puVar17 != (undefined8 *)0x0) {
          *puVar17 = ppppppplVar32;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      puVar25 = (undefined8 *)puVar25[1];
    } while (puVar25 != (undefined8 *)0x0);
    ppppppplVar32 = ppppppplStack_1f0;
    cVar9 = (char)uStackX_20;
    cVar10 = (char)pppppplStackX_18;
  }
  if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar7);
    FUN_140015180(0x1434c8668,puVar7);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uVar24 = 0;
  pppppplStack_228 = (longlong ******)0x0;
  ppppplStack_248 = (longlong *****)&UNK_14258bfe8;
  puStack_240 = (undefined4 *)0x0;
  FUN_140010d10(&ppppplStack_248);
  pppppplStackX_18 = (longlong ******)0x0;
  if ((puStack_1b0 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_1b0 < _DAT_1434c8660)) {
      uVar24 = *(ulonglong *)(_DAT_1434c8630 + (ulonglong)*puStack_1b0 * 8);
    }
  }
  uStackX_20 = uVar24;
  FUN_140030340(&ppppplStack_248,&uStackX_20,&pppppplStackX_18);
  ppppppplVar2 = ppppppplStackX_10;
  pcVar1 = (char *)((longlong)ppppppplStackX_10 + 0x319);
  ppppplVar18 = (longlong *****)&ppppplStack_248;
  pppppplVar33 = pppppplStack_238;
  pppppplVar15 = pppppplStack_200;
  pcVar36 = pcVar1;
  cVar11 = FUN_1418f5570(ppppppplStack_258,pppppplStack_1d0,ppppppplStack_230,pppppplVar4,
                         pppppplStack_238,pppppplStack_200);
  ppppppplVar23 = ppppppplStackX_8;
  if (*pcVar1 != '\0') goto LAB_1418fb331;
  if (cVar11 == '\0') {
    pppppplStackX_18 = &ppppplStack_1c8;
    ppppplVar18 = (longlong *****)FUN_1400e5620(&ppppplStack_1c8,ppppppplStackX_8 + 7);
    uVar19 = FUN_14001c7d0(&puStack_1e0,&puStack_1b8);
    pppppplVar15 = (longlong ******)&pppppplStack_228;
    pppppplVar33 = pppppplStack_1d0;
    cVar11 = FUN_1418f8590(ppppppplStack_258,uVar19,ppppppplStack_230,pppppplVar4,pppppplStack_1d0,
                           pppppplVar15,ppppppplVar32,ppppplVar18,pcVar36);
    pppppplVar34 = pppppplStack_228;
    if (cVar11 != '\0') {
      if ((pppppplStack_228 != (longlong ******)0x0) &&
         (cVar9 = (*(code *)(*pppppplStack_228)[9])(pppppplStack_228), cVar9 != '\0')) {
        *(undefined1 *)(ppppppplVar2 + 99) = *(undefined1 *)(pppppplVar34 + 1);
      }
      goto LAB_1418fb331;
    }
  }
  puStack_1e0 = &UNK_14258bfa8;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_1d8 = (uint *)0x0;
  }
  else {
    puStack_1d8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar7 = puStack_1d8;
  puVar25 = (undefined8 *)0x0;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  ppppppplStack_1f0 = ppppppplVar23 + 7;
  pppppplVar34 = ppppppplVar23[8];
  if ((pppppplVar34 != (longlong ******)0x0) && (_DAT_1434c8628 != 0)) {
    uVar30 = *(uint *)pppppplVar34;
    if ((_DAT_1434c8630 != 0) && (uVar30 < _DAT_1434c8660)) {
      puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar30 * 8);
    }
  }
  for (; puVar25 != (undefined8 *)0x0; puVar25 = (undefined8 *)puVar25[1]) {
    uVar19 = *puVar25;
    cVar11 = FUN_14189be90(uVar19);
    if (((cVar11 != '\0') &&
        (plVar20 = (longlong *)FUN_14189de40(uVar19), plVar20 != (longlong *)0x0)) &&
       (cVar11 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar11 != '\0')) {
      if ((puVar7 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418f9c03:
        puVar17 = (undefined8 *)0x0;
      }
      else {
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar7)) goto LAB_1418f9c03;
        puVar17 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
      }
      for (; puVar17 != (undefined8 *)0x0; puVar17 = (undefined8 *)puVar17[1]) {
        if (plVar20 == (longlong *)*puVar17) goto LAB_1418f9c6d;
      }
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puVar7 == (uint *)0x0) {
        uVar30 = 0x14000;
      }
      else {
        uVar30 = *puVar7;
      }
      puVar17 = (undefined8 *)FUN_140011050(0x1434c8620,uVar30,1);
      if (puVar17 != (undefined8 *)0x0) {
        *puVar17 = plVar20;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
LAB_1418f9c6d:
  }
  cVar11 = '\x01';
  puStack_1a8 = &UNK_14258bfe8;
  pppppplVar21 = (longlong ******)0x0;
  puStack_1a0 = (uint *)0x0;
  FUN_140010d10(&puStack_1a8);
  puStack_198 = &UNK_14258bfa8;
  puStack_190 = (uint *)0x0;
  FUN_140010d10(&puStack_198);
  ppppppplVar23 = ppppppplStack_230;
  pppppplVar34 = pppppplStack_238;
  ppppppplStack_178 = (longlong *******)0x0;
  apppppplStack_170[0] = (longlong ******)0x0;
  if (((cVar9 != '\0') || (pppppplVar28 = pppppplVar21, pppppplVar31 = pppppplVar4, cVar10 != '\0'))
     && ((pppppplVar28 = pppppplStack_238, pppppplVar31 = (longlong ******)0x0, cVar9 == '\0' &&
         (cVar10 == '\0')))) {
    pppppplVar28 = pppppplVar21;
    pppppplVar31 = pppppplVar21;
  }
  if ((((ppppppplStack_230 == (longlong *******)0x0) ||
       (cVar9 = (*(code *)(*ppppppplStack_230)[9])(ppppppplStack_230),
       pppppplVar21 = apppppplStack_170[0], cVar9 == '\0')) &&
      (pppppplVar6 = pppppplStack_1e8, ppppppplVar23 = ppppppplStack_178,
      pppppplVar21 = apppppplStack_170[0], pppppplStack_1e8 != (longlong ******)0x0)) &&
     (cVar9 = (*(code *)(*pppppplStack_1e8)[9])(pppppplStack_1e8), ppppppplVar23 = ppppppplStack_178
     , pppppplVar21 = apppppplStack_170[0], cVar9 != '\0')) {
    pppppplVar21 = pppppplVar6;
  }
  ppppppplVar2 = ppppppplStackX_10;
  *ppppppplStackX_10 = pppppplVar31;
  ppppppplStackX_10[1] = pppppplVar28;
  ppppppplStackX_10[2] = (longlong ******)ppppppplVar23;
  ppppppplStackX_10[3] = pppppplVar21;
  func_0x000141899d10(ppppppplStackX_10,3);
  uVar24 = 0;
  ppppppplVar2[5] = (longlong ******)0x0;
  FUN_141899e30();
  FUN_14189b9d0(ppppppplVar2);
  ppppppplVar23 = ppppppplStack_1f0;
  uVar19 = FUN_1400e5620(&ppppplStack_1c8,ppppppplStack_1f0);
  FUN_141462cc0(uVar19,ppppppplVar2,0,0xffffffff);
  bVar12 = FUN_141339a40(1);
  uStackX_20 = CONCAT44(uStackX_20._4_4_,(uint)bVar12);
  if (((ppppppplStack_258 == (longlong *******)0x0) ||
      (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258), cVar9 == '\0')) ||
     (ppppppplStack_258 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))) {
    pppppplStack_228 = ppppppplVar2[0x60];
    pppppplVar15 = ppppppplVar2[0x61];
    ppppplStack_1c8 = (longlong *****)&UNK_14269d4a0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_1c0 = (uint *)0x0;
    }
    else {
      puStack_1c0 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar7 = puStack_1c0;
    ppppppplVar32 = ppppppplStackX_10;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
      ppppppplVar32 = ppppppplStackX_10;
    }
    do {
      if (((ppppppplVar32[uVar24 * 9 + 6] != (longlong ******)0x0) &&
          (cVar9 = (*(code *)(*ppppppplVar32[uVar24 * 9 + 6])[9])(), cVar9 != '\0')) &&
         ((ppppppplVar32[uVar24 * 9 + 9] != (longlong ******)0x0 &&
          ((cVar9 = (*(code *)(*ppppppplVar32[uVar24 * 9 + 9])[9])(), cVar9 != '\0' &&
           (0 < *(int *)(ppppppplVar32 + uVar24 * 9 + 0xb))))))) {
        ppppppplVar23 = ppppppplVar32;
        if ((uint)uVar24 < 10) {
          ppppppplVar23 = ppppppplVar32 + uVar24 * 9;
        }
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar7 == (uint *)0x0) {
          uVar30 = 0x14000;
        }
        else {
          uVar30 = *puVar7;
        }
        plVar20 = (longlong *)FUN_140011050(0x1434c8620,uVar30,1);
        if (plVar20 != (longlong *)0x0) {
          *plVar20 = (longlong)(ppppppplVar23 + 6);
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      pppppplVar33 = pppppplStack_228;
      pppppplVar34 = pppppplStack_238;
      uVar14 = (undefined4)((ulonglong)pcVar36 >> 0x20);
      uVar30 = (uint)uVar24 + 1;
      uVar24 = (ulonglong)uVar30;
    } while (uVar30 < 10);
    ppppplStack_248 = (longlong *****)&UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_240 = (undefined4 *)0x0;
    }
    else {
      puStack_240 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    uVar24 = uStackX_20;
    pppppplVar21 = pppppplVar34;
    FUN_14145dcc0(&ppppplStack_248,ppppppplStack_230,pppppplStack_1e8,pppppplVar4,pppppplVar34,
                  pppppplVar33,&puStack_1e0,(ulonglong)ppppplVar18 & 0xffffffff00000000,
                  CONCAT44(uVar14,(int)uStackX_20));
    uVar14 = (undefined4)((ulonglong)pppppplVar21 >> 0x20);
    FUN_1418f8300(&puStack_1a8,&ppppplStack_248,uVar24 & 0xffffffff);
    puVar5 = puStack_240;
    if ((puStack_240 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar5);
      FUN_140015180(0x1434c8668,puVar5);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    ppppppplVar23 = ppppppplStackX_10;
    if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar7);
      FUN_140015180(0x1434c8668,puVar7);
      ppppppplVar23 = ppppppplStackX_10;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
        ppppppplVar23 = ppppppplStackX_10;
      }
    }
  }
  else {
    ppppplStack_210 = (longlong *****)&UNK_14258bfe8;
    puStack_208 = (undefined4 *)0x0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_208 = (undefined4 *)0x0;
    }
    else {
      puStack_208 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    ppppplStack_220 = (longlong *****)&UNK_14258bfa8;
    puStack_218 = (undefined4 *)0x0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_218 = (undefined4 *)0x0;
    }
    else {
      puStack_218 = (undefined4 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    ppppplStack_1c8 = (longlong *****)&UNK_14258bfa8;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_1c0 = (uint *)0x0;
    }
    else {
      puStack_1c0 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar7 = puStack_1c0;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    pppppplStackX_18 = (longlong ******)((ulonglong)pppppplStackX_18 & 0xffffffffffffff00);
    apppppplStack_70[0] = &ppppplStack_248;
    ppppplStack_248 = (longlong *****)&UNK_14258bfa8;
    pppppplVar21 = (longlong ******)0x0;
    puStack_240 = (undefined4 *)0x0;
    FUN_140010d10(&ppppplStack_248);
    uStack_88 = 0;
    if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar7 < _DAT_1434c8660)) {
        pppppplVar21 = *(longlong *******)(_DAT_1434c8630 + (ulonglong)*puVar7 * 8);
      }
    }
    ppppppplStack_1f8 = (longlong *******)pppppplVar21;
    FUN_140030340(&ppppplStack_248,&ppppppplStack_1f8,&uStack_88);
    ppppppplStack_1f8 = (longlong *******)&ppppplStack_248;
    pppppplVar21 = (longlong ******)FUN_1400e5620(auStack_60,ppppppplVar23);
    if (puStack_1b0 == (uint *)0x0) {
      uVar30 = 0x14000;
    }
    else {
      uVar30 = *puStack_1b0;
    }
    lVar16 = *(longlong *)(_DAT_1434c8630 + (ulonglong)uVar30 * 8);
    ppppppplStack_138 = ppppppplVar2;
    apppppplStack_70[0] = pppppplVar21;
    FUN_1400e5620(&pppppplStack_130,pppppplVar21);
    FUN_14001c6e0(&pppppplStack_120,&ppppplStack_248);
    pppppplStack_110 = &ppppplStack_210;
    pppppplStack_108 = &ppppplStack_220;
    ppppppplStack_100 = &pppppplStackX_18;
    bVar35 = lVar16 != 0;
    uStack_f8._0_7_ = CONCAT16(bVar35,0x1000000000a);
    *pppppplVar21 = (longlong *****)&UNK_1425af5d8;
    ppppplVar18 = pppppplVar21[1];
    if ((ppppplVar18 != (longlong *****)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
        ppppplVar18 = pppppplVar21[1];
      }
      if (ppppplVar18 == (longlong *****)0x0) {
        uVar14 = 0x14000;
      }
      else {
        uVar14 = *(undefined4 *)ppppplVar18;
      }
      FUN_140015010(0x1434c8620,uVar14);
      FUN_140015180(0x1434c8668,pppppplVar21[1]);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    pppppplVar21[1] = (longlong *****)0x0;
    ppppplStack_248 = (longlong *****)&UNK_14258bfa8;
    if ((puStack_240 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_240 == (undefined4 *)0x0) {
        uVar14 = 0x14000;
      }
      else {
        uVar14 = *puStack_240;
      }
      FUN_140015010(0x1434c8620,uVar14);
      FUN_140015180(0x1434c8668,puStack_240);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    ppppppplVar2 = ppppppplStack_138;
    uVar24 = uStackX_20;
    puStack_240 = (undefined4 *)0x0;
    uVar29 = (undefined1)uStackX_20;
    uStack_f8 = (longlong *******)CONCAT17(uVar29,(undefined7)uStack_f8);
    ppppppplStack_1f8 = (longlong *******)&ppppppplStack_188;
    ppppppplStack_188 = ppppppplStack_138;
    FUN_1400e5620(auStack_180,&pppppplStack_130);
    FUN_14001c6e0(apppppplStack_170,&pppppplStack_120);
    ppppplStack_160 = (longlong *****)&ppppplStack_210;
    ppppplStack_158 = (longlong *****)&ppppplStack_220;
    pppppplStack_150 = (longlong ******)&pppppplStackX_18;
    uStack_148 = 10;
    uStack_144 = 0x100;
    uStack_142 = bVar35;
    uStack_141 = uVar29;
    iVar13 = FUN_141431570(&ppppppplStack_188);
    ppppppplVar23 = ppppppplStackX_10;
    while (uVar14 = (undefined4)((ulonglong)pppppplVar33 >> 0x20), ppppppplStackX_10 = ppppppplVar23
          , iVar13 == 0) {
      FUN_141720240(&DAT_142c64650);
      uVar19 = FUN_14171cec0(&DAT_142c64650,0xeb1c);
      pppppplVar15 = (longlong ******)((ulonglong)pppppplVar15 & 0xffffffffffffff00);
      pppppplVar33 = (longlong ******)CONCAT44(uVar14,0x7fffffff);
      iVar13 = FUN_140016710(uVar19,0x4d0,0x4ac,0,pppppplVar33,pppppplVar15);
      if (iVar13 != 0) {
        ppppppplStackX_8 = apppppplStack_70;
        uVar19 = FUN_1400e5620(apppppplStack_70,ppppppplStack_1f0);
        uVar22 = FUN_14001c7d0(apppppplStack_80,&puStack_1b8);
        FUN_1418f8590(ppppppplStack_258,uVar22,ppppppplStack_230,pppppplVar4,pppppplStack_1d0,
                      &pppppplStack_228,ppppppplVar32,uVar19);
        ppppppplVar32 = ppppppplStackX_10;
        FUN_14189d4c0(ppppppplStackX_10);
        *(undefined1 *)(ppppppplVar32 + 99) = *(undefined1 *)(pppppplStack_228 + 1);
        FUN_1400eb200(&ppppppplStack_138);
        if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar7);
          FUN_140015180(0x1434c8668,puVar7);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        ppppplStack_220 = (longlong *****)&UNK_14258bfa8;
        if ((puStack_218 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_218 == (undefined4 *)0x0) {
            uVar14 = 0x14000;
          }
          else {
            uVar14 = *puStack_218;
          }
          FUN_140015010(0x1434c8620,uVar14);
          FUN_140015180(0x1434c8668,puStack_218);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puStack_218 = (undefined4 *)0x0;
        ppppplStack_210 = (longlong *****)&UNK_14258bfe8;
        if ((puStack_208 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_208 == (undefined4 *)0x0) {
            uVar14 = 0x14000;
          }
          else {
            uVar14 = *puStack_208;
          }
          FUN_140015010(0x1434c8620,uVar14);
          FUN_140015180(0x1434c8668,puStack_208);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        goto LAB_1418fb2ca;
      }
      ppppppplStack_1f8 = (longlong *******)&ppppppplStack_188;
      ppppppplStack_188 = ppppppplVar2;
      FUN_1400e5620(auStack_180,&pppppplStack_130);
      FUN_14001c6e0(apppppplStack_170,&pppppplStack_120);
      ppppplStack_160 = (longlong *****)&ppppplStack_210;
      ppppplStack_158 = (longlong *****)&ppppplStack_220;
      pppppplStack_150 = (longlong ******)&pppppplStackX_18;
      uStack_148 = 10;
      uStack_144 = 0x100;
      uStack_142 = bVar35;
      uStack_141 = uVar29;
      iVar13 = FUN_141431570(&ppppppplStack_188);
      ppppppplVar23 = ppppppplStackX_10;
    }
    pppppplVar33 = ppppppplVar23[0x60];
    pppppplVar15 = ppppppplVar23[0x61];
    pppppplStack_228 = pppppplVar33;
    FUN_1418f8050(&puStack_1a8,&ppppplStack_210,&ppppplStack_220,uVar24 & 0xffffffff);
    FUN_1400eb200(&ppppppplStack_138);
    if ((puVar7 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar7);
      FUN_140015180(0x1434c8668,puVar7);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    ppppplStack_220 = (longlong *****)&UNK_14258bfa8;
    if ((puStack_218 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_218 == (undefined4 *)0x0) {
        uVar26 = 0x14000;
      }
      else {
        uVar26 = *puStack_218;
      }
      FUN_140015010(0x1434c8620,uVar26);
      FUN_140015180(0x1434c8668,puStack_218);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puStack_218 = (undefined4 *)0x0;
    ppppplStack_210 = (longlong *****)&UNK_14258bfe8;
    if ((puStack_208 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_208 == (undefined4 *)0x0) {
        uVar26 = 0x14000;
      }
      else {
        uVar26 = *puStack_208;
      }
      FUN_140015010(0x1434c8620,uVar26);
      FUN_140015180(0x1434c8668,puStack_208);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puStack_208 = (undefined4 *)0x0;
  }
  if ((((pppppplVar33 != (longlong ******)0x0) &&
       (cVar9 = (*(code *)(*pppppplVar33)[9])(pppppplVar33), cVar9 != '\0')) &&
      (pppppplVar33 == *(longlong *******)(_DAT_142e98bc8 + 0xe0))) &&
     (((ppppppplStack_258 == (longlong *******)0x0 ||
       (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258), cVar9 == '\0')) ||
      (ppppppplStack_258 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))))) {
    uVar19 = CONCAT44(uVar14,3);
    cVar11 = FUN_1418fc720(ppppppplStack_258,pppppplVar4,pppppplVar34,0,uVar19,0,0,pppppplStack_200)
    ;
    uVar14 = (undefined4)((ulonglong)uVar19 >> 0x20);
  }
  if (((pppppplVar15 != (longlong ******)0x0) &&
      (cVar9 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar9 != '\0')) &&
     ((pppppplVar15 == *(longlong *******)(_DAT_142e98bc8 + 0xe0) &&
      (((ppppppplStack_258 == (longlong *******)0x0 ||
        (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258), cVar9 == '\0')) ||
       (ppppppplStack_258 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))))))) {
    cVar11 = FUN_1418fc720(ppppppplStack_258,pppppplVar4,pppppplVar34,1,CONCAT44(uVar14,3),0,0,
                           pppppplStack_200);
  }
  if ((((pppppplVar33 == (longlong ******)0x0) ||
       (cVar9 = (*(code *)(*pppppplVar33)[9])(pppppplVar33), cVar9 == '\0')) ||
      (pppppplVar33 != *(longlong *******)(_DAT_142e98bc8 + 0xe0))) &&
     ((((pppppplVar15 == (longlong ******)0x0 ||
        (cVar9 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar9 == '\0')) ||
       (pppppplVar15 != *(longlong *******)(_DAT_142e98bc8 + 0xe0))) &&
      ((((ppppppplStack_258 == (longlong *******)0x0 ||
         (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258), cVar9 == '\0')) ||
        (ppppppplStack_258 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))) &&
       ((plVar20 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar20 != (longlong *)0x0 &&
        (cVar9 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar9 != '\0')))))))) {
    uVar30 = 0;
    ppppppplVar23 = ppppppplVar23 + 6;
    do {
      if (((*ppppppplVar23 != (longlong ******)0x0) &&
          (cVar9 = (*(code *)(**ppppppplVar23)[9])(), cVar9 != '\0')) &&
         (*(short *)(*ppppppplVar23 + 1) == (short)plVar20[1])) {
        if (uVar30 != 0xffffffff) {
          cVar11 = FUN_1418fc720(ppppppplStack_258,pppppplVar4,pppppplVar34,2,3,0,0,pppppplStack_200
                                );
        }
        break;
      }
      uVar30 = uVar30 + 1;
      ppppppplVar23 = ppppppplVar23 + 9;
    } while (uVar30 < 10);
  }
  plVar20 = (longlong *)0x0;
  ppppppplVar32 = ppppppplStackX_10;
  if (cVar11 == '\0') {
    if ((((pppppplVar33 == (longlong ******)0x0) ||
         (cVar9 = (*(code *)(*pppppplVar33)[9])(pppppplVar33), cVar9 == '\0')) ||
        (pppppplVar33 != *(longlong *******)(_DAT_142e98bc8 + 0xe0))) &&
       (((pppppplVar15 == (longlong ******)0x0 ||
         (cVar9 = (*(code *)(*pppppplVar15)[9])(pppppplVar15), cVar9 == '\0')) ||
        (pppppplVar15 != *(longlong *******)(_DAT_142e98bc8 + 0xe0))))) {
      ppppppplVar32 = ppppppplStackX_10;
      FUN_141899670(ppppppplStackX_10);
      goto LAB_1418faaeb;
    }
    FUN_14189d4c0(ppppppplStackX_10);
  }
  else {
LAB_1418faaeb:
    ppppppplStack_1f8 = ppppppplVar32;
    FUN_14001a0c0(ppppppplStack_1f0,&ppppppplStack_1f8);
    cVar9 = FUN_141899380(ppppppplVar32);
    if ((cVar9 != '\0') ||
       (((ppppppplVar23 = ppppppplStackX_8, ppppppplStack_258 != (longlong *******)0x0 &&
         (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258),
         ppppppplVar23 = ppppppplStackX_8, cVar9 != '\0')) &&
        (ppppppplStack_258 == *(longlong ********)(_DAT_142e98bc8 + 0xe0))))) {
      ppppplStack_248 = (longlong *****)&UNK_142578a30;
      puStack_240 = (undefined4 *)0x0;
      FUN_140010d10(&ppppplStack_248);
      puVar5 = puStack_240;
      ppppppplVar23 = ppppppplStackX_8;
      if ((ppppppplStackX_8[8] != (longlong ******)0x0) && (_DAT_1434c8628 != 0)) {
        uVar30 = *(uint *)ppppppplStackX_8[8];
        if ((_DAT_1434c8630 != 0) && (uVar30 < _DAT_1434c8660)) {
          plVar20 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar30 * 8);
        }
      }
      for (; plVar20 != (longlong *)0x0; plVar20 = (longlong *)plVar20[1]) {
        uVar24 = 0;
        lVar16 = *plVar20;
        if (*(int *)(lVar16 + 0x20) == 1) {
          do {
            lVar3 = lVar16 + uVar24 * 0x48;
            if ((((*(longlong **)(lVar3 + 0x30) != (longlong *)0x0) &&
                 (cVar9 = (**(code **)(**(longlong **)(lVar3 + 0x30) + 0x48))(), cVar9 != '\0')) &&
                (*(longlong **)(lVar3 + 0x48) != (longlong *)0x0)) &&
               ((cVar9 = (**(code **)(**(longlong **)(lVar3 + 0x48) + 0x48))(), cVar9 != '\0' &&
                (0 < *(int *)(lVar3 + 0x58))))) {
              uVar19 = *(undefined8 *)(lVar3 + 0x30);
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              if (puVar5 == (undefined4 *)0x0) {
                uVar14 = 0x14000;
              }
              else {
                uVar14 = *puVar5;
              }
              puVar25 = (undefined8 *)FUN_140011050(0x1434c8620,uVar14,1);
              if (puVar25 != (undefined8 *)0x0) {
                *puVar25 = uVar19;
              }
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
            uVar30 = (int)uVar24 + 1;
            uVar24 = (ulonglong)uVar30;
          } while (uVar30 < 10);
        }
        pppppplVar33 = pppppplStack_228;
        ppppppplVar32 = ppppppplStackX_10;
      }
      uVar19 = FUN_1400d9100(auStack_60,&ppppplStack_248);
      FUN_1418fce50(pppppplVar33,3,uVar19);
      if ((puVar5 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar5);
        FUN_140015180(0x1434c8668,puVar5);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    puVar25 = (undefined8 *)0x0;
    if ((ppppppplVar23[8] != (longlong ******)0x0) && (_DAT_1434c8628 != 0)) {
      uVar30 = *(uint *)ppppppplVar23[8];
      if ((_DAT_1434c8630 != 0) && (uVar30 < _DAT_1434c8660)) {
        puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar30 * 8);
      }
    }
    for (; puVar25 != (undefined8 *)0x0; puVar25 = (undefined8 *)puVar25[1]) {
      cVar9 = FUN_141899380(*puVar25);
      if (cVar9 != '\0') goto LAB_1418fade5;
    }
    if (((((ppppppplStack_258 == (longlong *******)0x0) ||
          (cVar9 = (*(code *)(*ppppppplStack_258)[9])(ppppppplStack_258), cVar9 == '\0')) ||
         (ppppppplStack_258 != *(longlong ********)(_DAT_142e98bc8 + 0xe0))) &&
        (cVar9 = FUN_1417b9540(pppppplStack_238), cVar9 != '\0')) ||
       ((((pppppplVar15 = apppppplStack_80[0], apppppplStack_80[0] == (longlong ******)0x0 ||
          (cVar9 = (*(code *)(*apppppplStack_80[0])[9])(apppppplStack_80[0]), cVar9 == '\0')) ||
         (pppppplVar15 != *(longlong *******)(_DAT_142e98bc8 + 0xe0))) &&
        (cVar9 = FUN_1417b9540(pppppplStack_1d0), cVar9 != '\0')))) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = *(undefined2 *)(pppppplVar33 + 1);
      _DAT_142c6719a = 0;
      uVar19 = FUN_14171cec0(&DAT_142c64650,0xeafa);
      FUN_14000fd60(uVar19,0,0);
    }
LAB_1418fade5:
    FUN_1405e1220(&uStack_e8);
    ppppppplVar2 = ppppppplStack_230;
    pppppplVar15 = pppppplStack_238;
    pppppplStack_d0 = pppppplStack_238;
    pppppplStack_d8 = pppppplVar4;
    if ((ppppppplStack_230 == (longlong *******)0x0) ||
       (cVar9 = (*(code *)(*ppppppplStack_230)[9])(ppppppplStack_230), cVar9 == '\0')) {
      pppppplStack_c0 = pppppplStack_1e8;
    }
    else {
      ppppppplStack_c8 = ppppppplVar2;
    }
    uStack_b8 = 4;
    pppppplStack_a0 = pppppplStack_200;
    ppppppplStack_b0 = ppppppplStack_258;
    pppppplStack_a8 = pppppplVar33;
    FUN_14001c4b0(&puStack_98,ppppppplVar23 + 7);
    bVar35 = false;
    if ((ppppppplVar23[8] == (longlong ******)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418fae9a:
      plVar20 = (longlong *)0x0;
    }
    else {
      uVar30 = *(uint *)ppppppplVar23[8];
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar30)) goto LAB_1418fae9a;
      plVar20 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar30 * 8);
    }
    for (; plVar20 != (longlong *)0x0; plVar20 = (longlong *)plVar20[1]) {
      lVar16 = *plVar20;
      cVar9 = FUN_14189be90(lVar16);
      pppppplVar15 = pppppplStack_238;
      if ((cVar9 != '\0') && (*(int *)(lVar16 + 0x20) == 3)) {
        bVar35 = true;
        break;
      }
    }
    if (((pppppplVar33 != (longlong ******)0x0) &&
        (cVar9 = (*(code *)(*pppppplVar33)[9])(pppppplVar33), cVar9 != '\0')) && (bVar35)) {
      if ((int)uStackX_20 == 0) {
        if (puStack_1a0 == (uint *)0x0) {
          uVar24 = 0x14000;
        }
        else {
          uVar24 = (ulonglong)*puStack_1a0;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar24 * 8) != 0) {
          if ((puStack_1a0 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418fafb6:
            puVar25 = (undefined8 *)0x0;
          }
          else {
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_1a0)) goto LAB_1418fafb6;
            puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puStack_1a0 * 8);
          }
          uStack_e8 = *puVar25;
          uStack_e0 = 0;
          ppppppplVar2 = ppppppplVar32 + 100;
          FUN_1418fbb30(&uStack_e8,ppppppplVar2,0xffffffff);
          cVar9 = FUN_14189be90(ppppppplVar2);
          if (cVar9 != '\0') {
            ppppppplStackX_8 = ppppppplVar2;
            FUN_14001a0c0(ppppppplVar23 + 7,&ppppppplStackX_8);
            FUN_14001c4b0(&puStack_98,ppppppplVar23 + 7);
          }
          FUN_1400b47f0(&puStack_1a8);
        }
        if (puStack_1a0 == (uint *)0x0) {
          uVar24 = 0x14000;
        }
        else {
          uVar24 = (ulonglong)*puStack_1a0;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar24 * 8) != 0) {
          if ((puStack_1a0 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418fb06c:
            puVar25 = (undefined8 *)0x0;
          }
          else {
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_1a0)) goto LAB_1418fb06c;
            puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puStack_1a0 * 8);
          }
          uStack_e8 = *puVar25;
          uStack_e0 = 0;
          ppppppplVar2 = ppppppplVar32 + 199;
          FUN_1418fbb30(&uStack_e8,ppppppplVar2,0xffffffff);
          cVar9 = FUN_14189be90(ppppppplVar2);
          if (cVar9 != '\0') {
            ppppppplStackX_8 = ppppppplVar2;
            FUN_14001a0c0(ppppppplVar23 + 7,&ppppppplStackX_8);
            FUN_14001c4b0(&puStack_98,ppppppplVar23 + 7);
          }
          FUN_1400b47f0(&puStack_1a8);
        }
        if (puStack_190 == (uint *)0x0) {
          uVar24 = 0x14000;
        }
        else {
          uVar24 = (ulonglong)*puStack_190;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar24 * 8) != 0) {
          uStack_e8 = 0;
          if ((puStack_190 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418fb124:
            puVar25 = (undefined8 *)0x0;
          }
          else {
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_190)) goto LAB_1418fb124;
            puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puStack_190 * 8);
          }
          uStack_e0 = *puVar25;
          ppppppplVar2 = ppppppplVar32 + 0x12a;
          FUN_1418fbb30(&uStack_e8,ppppppplVar2,0xffffffff);
          cVar9 = FUN_14189be90(ppppppplVar2);
          if (cVar9 != '\0') {
            ppppppplStackX_8 = ppppppplVar2;
            FUN_14001a0c0(ppppppplVar23 + 7,&ppppppplStackX_8);
            FUN_14001c4b0(&puStack_98,ppppppplVar23 + 7);
          }
          FUN_1400b47f0(&puStack_198);
        }
        if (puStack_190 == (uint *)0x0) {
          uVar24 = 0x14000;
        }
        else {
          uVar24 = (ulonglong)*puStack_190;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar24 * 8) != 0) {
          uStack_e8 = 0;
          if ((puStack_190 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1418fb1d5:
            puVar25 = (undefined8 *)0x0;
          }
          else {
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_190)) goto LAB_1418fb1d5;
            puVar25 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puStack_190 * 8);
          }
          uStack_e0 = *puVar25;
          ppppppplVar32 = ppppppplVar32 + 0x18d;
          FUN_1418fbb30(&uStack_e8,ppppppplVar32,0xffffffff);
          cVar9 = FUN_14189be90(ppppppplVar32);
          if (cVar9 != '\0') {
            ppppppplStackX_8 = ppppppplVar32;
            FUN_14001a0c0(ppppppplVar23 + 7,&ppppppplStackX_8);
            FUN_14001c4b0(&puStack_98,ppppppplVar23 + 7);
          }
          FUN_1400b47f0(&puStack_198);
        }
      }
      else {
        uStack_f8 = ppppppplVar23 + 7;
        ppppppplStack_138 = ppppppplVar2;
        pppppplStack_130 = pppppplStack_1e8;
        ppppppplStack_118 = ppppppplStack_258;
        pppppplStack_110 = pppppplStack_200;
        pppppplStack_128 = pppppplVar4;
        pppppplStack_120 = pppppplVar15;
        pppppplStack_108 = pppppplVar33;
        ppppppplStack_100 = ppppppplVar32;
        ppuStack_f0 = &puStack_1a8;
        FUN_1418fd7f0(ppppppplVar32 + 0x1f0,ppppppplVar23,&ppppppplStack_138);
      }
    }
    puStack_98 = &UNK_1425af5d8;
    if ((puStack_90 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_90 == (undefined4 *)0x0) {
        uVar14 = 0x14000;
      }
      else {
        uVar14 = *puStack_90;
      }
      FUN_140015010(0x1434c8620,uVar14);
      FUN_140015180(0x1434c8668,puStack_90);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puStack_90 = (undefined4 *)0x0;
  }
LAB_1418fb2ca:
  FUN_1405ea140(&puStack_1a8);
  puVar7 = puStack_1d8;
  if ((puStack_1d8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar7);
    FUN_140015180(0x1434c8668,puVar7);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_1418fb331:
  puVar7 = puStack_1b0;
  if ((puStack_1b0 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar7);
    FUN_140015180(0x1434c8668,puVar7);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return;
}

