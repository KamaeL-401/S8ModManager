
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141458b10(longlong param_1,int *param_2,longlong param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  longlong lVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  float fVar10;
  uint *puVar11;
  uint *puVar12;
  char cVar13;
  uint uVar14;
  int iVar15;
  longlong *plVar16;
  undefined8 *puVar17;
  ulonglong uVar18;
  longlong *plVar19;
  undefined8 *puVar20;
  longlong *plVar21;
  longlong *plVar22;
  longlong lVar23;
  uint uVar24;
  longlong *plVar25;
  bool bVar26;
  undefined1 auStack_258 [32];
  float afStack_238 [2];
  int iStack_230;
  int iStack_22c;
  int iStack_228;
  longlong lStack_220;
  undefined *puStack_218;
  longlong *plStack_210;
  longlong *plStack_208;
  undefined1 uStack_200;
  int *piStack_1f8;
  undefined *puStack_1f0;
  uint *puStack_1e8;
  undefined *puStack_1e0;
  uint *puStack_1d8;
  undefined *puStack_1d0;
  longlong *plStack_1c8;
  undefined8 uStack_1c0;
  undefined1 uStack_1b8;
  undefined8 uStack_1b0;
  undefined **ppuStack_1a8;
  undefined *puStack_1a0;
  longlong *plStack_198;
  undefined8 uStack_190;
  undefined1 uStack_188;
  undefined *puStack_178;
  longlong *plStack_170;
  longlong *plStack_168;
  undefined1 uStack_160;
  undefined *puStack_158;
  longlong *plStack_150;
  undefined8 uStack_148;
  undefined1 uStack_140;
  undefined1 auStack_138 [28];
  uint uStack_11c;
  undefined1 auStack_118 [208];
  ulonglong uStack_48;
  
  uStack_1b0 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_258;
  piStack_1f8 = param_2;
  if ((*(longlong **)(param_1 + 0x90) == (longlong *)0x0) ||
     (cVar13 = (**(code **)(**(longlong **)(param_1 + 0x90) + 0x48))(), cVar13 == '\0')) {
    lVar23 = 0;
  }
  else {
    lVar23 = *(longlong *)(*(longlong *)(param_1 + 0x90) + 0x10);
  }
  puStack_1f0 = &UNK_14258bfe8;
  lStack_220 = lVar23;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_1e8 = (uint *)0x0;
  }
  else {
    puStack_1e8 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar11 = puStack_1e8;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  fVar10 = _DAT_1427aade4;
  if ((*(uint **)(param_3 + 8) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141458c24:
    plVar22 = (longlong *)0x0;
  }
  else {
    uVar24 = **(uint **)(param_3 + 8);
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar24)) goto LAB_141458c24;
    plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar24 * 8);
  }
  for (; _DAT_1427aade4 = fVar10, plVar22 != (longlong *)0x0; plVar22 = (longlong *)plVar22[1]) {
    lVar6 = *plVar22;
    if ((lVar6 != param_1) && (*(int *)(lVar6 + 0x290) == 1)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puVar11 == (uint *)0x0) {
        uVar24 = 0x14000;
      }
      else {
        uVar24 = *puVar11;
      }
      plVar16 = (longlong *)FUN_140011050(0x1434c8620,uVar24,1);
      if (plVar16 != (longlong *)0x0) {
        *plVar16 = lVar6;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    fVar10 = _DAT_1427aade4;
  }
  if ((puVar11 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141458cce:
    plVar22 = (longlong *)0x0;
  }
  else {
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar11)) goto LAB_141458cce;
    plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar11 * 8);
  }
  for (; plVar22 != (longlong *)0x0; plVar22 = (longlong *)plVar22[1]) {
    lVar6 = *plVar22;
    afStack_238[0] = 0.0;
    FUN_14145d6d0(lVar6,afStack_238);
    (&uStack_11c)[*(byte *)(lVar6 + 8)] = (uint)(longlong)(afStack_238[0] * fVar10);
  }
  FUN_140123d30(&puStack_1f0,auStack_118);
  afStack_238[0] = 0.0;
  puStack_1e0 = &UNK_14258bfe8;
  do {
    fVar10 = afStack_238[0];
    bVar26 = afStack_238[0] != 0.0;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_1d8 = (uint *)0x0;
    }
    else {
      puStack_1d8 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar12 = puStack_1d8;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    ppuStack_1a8 = &puStack_1d0;
    uStack_1b8 = *(undefined1 *)(lVar23 + 8);
    plStack_1c8 = (longlong *)0x0;
    uStack_1c0 = 0;
    puStack_1d0 = &UNK_1425955c8;
    puVar17 = (undefined8 *)FUN_1417110d0(lVar23,auStack_138);
    plVar22 = plStack_1c8;
    puStack_178 = &UNK_1425955c8;
    puStack_158 = &UNK_1425955c8;
    plStack_210 = (longlong *)puVar17[1];
    plStack_208 = (longlong *)puVar17[2];
    uStack_200 = *(undefined1 *)(puVar17 + 3);
    *puVar17 = &UNK_1425955e0;
    puStack_1d0 = &UNK_1425955e0;
    puStack_218 = &UNK_1425955c8;
    puStack_1a0 = &UNK_1425955c8;
    plStack_170 = plStack_210;
    plStack_168 = plStack_208;
    uStack_160 = uStack_200;
    plStack_150 = plStack_1c8;
    uStack_148 = uStack_1c0;
    uStack_140 = uStack_1b8;
    plStack_198 = plStack_1c8;
    uStack_190 = uStack_1c0;
    uStack_188 = uStack_1b8;
joined_r0x000141458e42:
    if (plStack_210 != plVar22) {
      lVar23 = *plStack_210;
      if ((lVar23 != param_1) && (*(int *)(lVar23 + 0x290) == bVar26 + 2)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar12 == (uint *)0x0) {
          uVar24 = 0x14000;
        }
        else {
          uVar24 = *puVar12;
        }
        plVar16 = (longlong *)FUN_140011050(0x1434c8620,uVar24,1);
        if (plVar16 != (longlong *)0x0) {
          *plVar16 = lVar23;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      do {
        plStack_210 = (longlong *)plStack_210[1];
        if (plStack_210 == plStack_208) break;
        cVar13 = (**(code **)(puStack_218 + 8))(&puStack_218);
      } while (cVar13 == '\0');
      goto joined_r0x000141458e42;
    }
    puStack_218 = &UNK_1425955e0;
    lVar23 = _DAT_142e98bc8;
    iVar15 = _DAT_142e99700;
    if ((puVar12 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141458f29:
      plVar22 = (longlong *)0x0;
    }
    else {
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar12)) goto LAB_141458f29;
      plVar22 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar12 * 8);
    }
    for (; plVar22 != (longlong *)0x0; plVar22 = (longlong *)plVar22[1]) {
      lVar6 = *plVar22;
      _DAT_142e99700 = iVar15 + 1;
      bVar1 = *(byte *)(lVar23 + 0x72d2);
      sVar4 = *(short *)(lVar23 + 0x72d0);
      uVar5 = *(ushort *)(lVar23 + 0x7358);
      bVar2 = *(byte *)(param_1 + 8);
      bVar3 = *(byte *)(lVar6 + 8);
      plVar16 = *(longlong **)(lVar23 + 0xe0);
      if ((plVar16 == (longlong *)0x0) ||
         (cVar13 = (**(code **)(*plVar16 + 0x48))(plVar16), lVar23 = _DAT_142e98bc8, cVar13 == '\0')
         ) {
        uVar24 = 0;
      }
      else {
        uVar24 = (uint)*(ushort *)(plVar16 + 1);
      }
      uVar24 = (uint)bVar3 +
               (uint)bVar2 + iVar15 + (uint)(ushort)((ushort)bVar1 + sVar4 * 0xc + -1) + (uint)uVar5
               + uVar24;
      uVar14 = (uVar24 & 0xf) + 1;
      uVar18 = (ulonglong)uVar14;
      if (uVar14 != 0) {
        do {
          uVar24 = uVar24 * 0x693d4b5 + 0xd6faaf49;
          uVar24 = uVar24 * 0x10000 | uVar24 >> 0x10;
          uVar18 = uVar18 - 1;
        } while (uVar18 != 0);
      }
      uVar24 = uVar24 * 0x41c64e6d + 0x3039;
      (&uStack_11c)[*(byte *)(lVar6 + 8)] = (uVar24 * 0x10000 & 0x7fffffff | uVar24 >> 0x10) % 100;
      iVar15 = _DAT_142e99700;
      fVar10 = afStack_238[0];
    }
    _DAT_142e99700 = iVar15;
    if (puVar12 == (uint *)0x0) {
LAB_141459198:
      puVar17 = (undefined8 *)0x0;
    }
    else {
      if (_DAT_1434c8628 != 0) {
        if ((_DAT_142e9a6ec != 0) && (EnterCriticalSection(0x142e9a720), _DAT_142e9a6ec != 0)) {
          LeaveCriticalSection(0x142e9a720);
        }
        uVar18 = (ulonglong)*puVar12;
        lVar23 = *(longlong *)(_DAT_1434c8630 + uVar18 * 8);
        if (lVar23 != 0) {
          plVar22 = *(longlong **)(lVar23 + 8);
          while (plVar16 = plVar22, plVar16 != (longlong *)0x0) {
            plVar25 = (longlong *)plVar16[2];
            plVar22 = (longlong *)plVar16[1];
            if ((*plVar16 != 0) &&
               ((*plVar25 == 0 ||
                ((&uStack_11c)[*(byte *)(*plVar25 + 8)] < (&uStack_11c)[*(byte *)(*plVar16 + 8)]))))
            {
              plVar19 = plVar25;
              plVar21 = plVar22;
              if (plVar16 == *(longlong **)(_DAT_1434c8638 + uVar18 * 8)) {
                *(longlong **)(_DAT_1434c8638 + uVar18 * 8) = plVar25;
                plVar19 = (longlong *)plVar16[2];
                plVar21 = (longlong *)plVar16[1];
              }
              if (plVar19 != (longlong *)0x0) {
                plVar19[1] = (longlong)plVar21;
                plVar21 = (longlong *)plVar16[1];
              }
              if (plVar21 != (longlong *)0x0) {
                plVar21[2] = plVar16[2];
              }
              plVar16[1] = 0;
              plVar16[2] = 0;
              if ((longlong *)plVar25[2] != (longlong *)0x0) {
                plVar19 = (longlong *)plVar25[2];
                do {
                  plVar21 = plVar19;
                  if ((*plVar16 == 0) ||
                     ((*plVar21 != 0 &&
                      ((&uStack_11c)[*(byte *)(*plVar16 + 8)] <=
                       (&uStack_11c)[*(byte *)(*plVar21 + 8)])))) {
                    plVar21[1] = (longlong)plVar16;
                    plVar16[2] = (longlong)plVar21;
                    break;
                  }
                  plVar19 = (longlong *)plVar21[2];
                  plVar25 = plVar21;
                } while ((longlong *)plVar21[2] != (longlong *)0x0);
              }
              plVar25[2] = (longlong)plVar16;
              plVar16[1] = (longlong)plVar25;
              if (plVar25 == *(longlong **)(_DAT_1434c8630 + uVar18 * 8)) {
                *(longlong **)(_DAT_1434c8630 + uVar18 * 8) = plVar16;
              }
            }
          }
        }
      }
      if ((puVar12 == (uint *)0x0) || (_DAT_1434c8628 == 0)) goto LAB_141459198;
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puVar12)) goto LAB_141459198;
      puVar17 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar12 * 8);
    }
    for (; puVar17 != (undefined8 *)0x0; puVar17 = (undefined8 *)puVar17[1]) {
      uVar7 = *puVar17;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puVar11 == (uint *)0x0) {
        uVar24 = 0x14000;
      }
      else {
        uVar24 = *puVar11;
      }
      puVar20 = (undefined8 *)FUN_140011050(0x1434c8620,uVar24,1);
      if (puVar20 != (undefined8 *)0x0) {
        *puVar20 = uVar7;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    if ((puVar12 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puVar12);
      FUN_140015180(0x1434c8668,puVar12);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
    puStack_1d8 = (uint *)0x0;
    afStack_238[0] = (float)((int)fVar10 + 1);
    lVar23 = lStack_220;
  } while ((int)afStack_238[0] < 2);
  if ((puVar11 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar11 < _DAT_1434c8660)) {
      puVar17 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar11 * 8);
      goto joined_r0x0001414592b0;
    }
  }
  puVar17 = (undefined8 *)0x0;
joined_r0x0001414592b0:
  for (; puVar17 != (undefined8 *)0x0; puVar17 = (undefined8 *)puVar17[1]) {
    iVar15 = FUN_1417a6190(*puVar17,&iStack_230);
    if (iVar15 != 0) {
      iVar15 = iStack_228;
      if (piStack_1f8[2] < iStack_228) {
        iVar15 = piStack_1f8[2];
      }
      iVar8 = iStack_230;
      if (*piStack_1f8 < iStack_230) {
        iVar8 = *piStack_1f8;
      }
      iVar9 = iStack_22c;
      if (piStack_1f8[1] < iStack_22c) {
        iVar9 = piStack_1f8[1];
      }
      if (((iVar15 != 0) || (iVar8 != 0)) || (iVar9 != 0)) break;
    }
  }
  if ((puVar11 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar11);
    FUN_140015180(0x1434c8668,puVar11);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_258);
  return;
}

