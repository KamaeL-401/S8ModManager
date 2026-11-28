
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b75c50(longlong param_1)

{
  byte bVar1;
  longlong *plVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  char cVar10;
  ushort uVar11;
  longlong lVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  longlong *plVar15;
  longlong lVar16;
  undefined8 *puVar17;
  undefined8 uVar18;
  longlong *plVar19;
  longlong *plVar20;
  undefined1 *puVar21;
  longlong *plVar22;
  undefined4 uVar23;
  undefined1 auStack_568 [40];
  undefined *puStack_540;
  longlong *plStack_538;
  longlong *plStack_530;
  undefined1 uStack_528;
  undefined8 uStack_520;
  undefined *puStack_518;
  longlong *plStack_510;
  undefined8 uStack_508;
  undefined1 uStack_500;
  undefined1 auStack_4f8 [8];
  longlong *plStack_4f0;
  longlong *plStack_4e8;
  undefined1 uStack_4e0;
  longlong *plStack_4d0;
  undefined8 uStack_4c8;
  undefined1 uStack_4c0;
  undefined8 auStack_4b8 [72];
  undefined4 uStack_278;
  undefined2 auStack_274 [280];
  undefined4 uStack_44;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  ulonglong uStack_38;
  
  uStack_520 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_568;
  uStack_278 = 100000;
  plVar19 = (longlong *)0x0;
  auStack_274[0] = 0;
  bVar7 = false;
  uStack_44 = 0;
  uStack_40 = 0;
  uStack_3c = 0;
  uVar11 = FUN_141b45c10(*(undefined4 *)(param_1 + 8),0);
  plVar20 = plVar19;
  if ((ushort)(uVar11 - 1) < 0x1450) {
    plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar11 * 8);
  }
  if ((((plVar20 == (longlong *)0x0) ||
       (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 == '\0')) ||
      ((longlong *)plVar20[2] == (longlong *)0x0)) ||
     ((cVar10 = (**(code **)(*(longlong *)plVar20[2] + 0x48))(), cVar10 == '\0' ||
      (*(char *)(plVar20[2] + 8) != '\x01')))) {
    bVar7 = true;
  }
  plVar22 = plVar19;
  if ((plVar20 != (longlong *)0x0) &&
     (cVar10 = (**(code **)(*plVar20 + 0x48))(plVar20), cVar10 != '\0')) {
    plVar22 = (longlong *)plVar20[3];
  }
  bVar1 = *(byte *)(param_1 + 0xc);
  if ((byte)(bVar1 - 1) < 0x16) {
    if (0x16 < (ulonglong)bVar1) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x585528 + (ulonglong)bVar1 * 8);
    if ((plVar2 != (longlong *)0x0) &&
       (cVar10 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar10 != '\0')) {
      if (!bVar7) {
        FUN_14170fcc0(plVar2,auStack_4f8);
        plStack_538 = plStack_4f0;
        plStack_530 = plStack_4e8;
        puStack_540 = &UNK_142596890;
        uStack_528 = uStack_4e0;
        plStack_510 = plStack_4d0;
        uStack_508 = uStack_4c8;
        puStack_518 = &UNK_142596890;
        uStack_500 = uStack_4c0;
LAB_141b75dde:
        if (plStack_538 != plStack_4d0) {
          plVar3 = (longlong *)*plStack_538;
          if ((plVar3 != (longlong *)0x0) &&
             (cVar10 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar10 != '\0')) {
            plVar15 = plVar19;
            if (((longlong *)plVar3[0x12] != (longlong *)0x0) &&
               (cVar10 = (**(code **)(*(longlong *)plVar3[0x12] + 0x48))(), cVar10 != '\0')) {
              plVar15 = *(longlong **)(plVar3[0x12] + 0x10);
            }
            if (plVar15 == plVar22) {
              uStack_44 = 1;
              goto LAB_141b75e65;
            }
          }
          do {
            plStack_538 = (longlong *)plStack_538[1];
            if (plStack_538 == plStack_530) break;
            cVar10 = (**(code **)(puStack_540 + 8))(&puStack_540,plStack_538);
          } while (cVar10 == '\0');
          goto LAB_141b75dde;
        }
      }
LAB_141b75e65:
      FUN_141720240(&DAT_142c64650);
      uVar18 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar18 = 0x30d68;
      }
      lVar12 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar18);
      puVar21 = (undefined1 *)0x142c65d98;
      for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
        *puVar21 = 0;
        puVar21 = puVar21 + 1;
      }
      if (lVar12 != 0) {
        FUN_140014c70();
        uVar23 = FUN_140014c70();
        FUN_140014510(uVar23,0x142c65d98,0x1fe,lVar12);
      }
      lVar12 = FUN_141b44550(plVar20);
      puVar21 = (undefined1 *)0x142c65f98;
      for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
        *puVar21 = 0;
        puVar21 = puVar21 + 1;
      }
      if (lVar12 != 0) {
        FUN_140014c70();
        uVar23 = FUN_140014c70();
        FUN_140014510(uVar23,0x142c65f98,0x1fe,lVar12);
      }
      lVar12 = FUN_141b44240(plVar2);
      puVar21 = (undefined1 *)0x142c66198;
      for (lVar16 = 0x200; lVar16 != 0; lVar16 = lVar16 + -1) {
        *puVar21 = 0;
        puVar21 = puVar21 + 1;
      }
      if (lVar12 != 0) {
        FUN_140014c70();
        uVar23 = FUN_140014c70();
        FUN_140014510(uVar23,0x142c66198,0x1fe,lVar12);
      }
      uVar18 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30e43);
      uVar13 = FUN_140014c70();
      FUN_140014c50(uVar13,auStack_274,0x2000,uVar18);
      lVar12 = 4;
      puVar8 = auStack_4b8;
      puVar9 = (undefined8 *)&uStack_278;
      do {
        puVar17 = puVar9;
        puVar14 = puVar8;
        uVar18 = puVar17[1];
        *puVar14 = *puVar17;
        puVar14[1] = uVar18;
        uVar18 = puVar17[3];
        puVar14[2] = puVar17[2];
        puVar14[3] = uVar18;
        uVar18 = puVar17[5];
        puVar14[4] = puVar17[4];
        puVar14[5] = uVar18;
        uVar18 = puVar17[7];
        puVar14[6] = puVar17[6];
        puVar14[7] = uVar18;
        uVar18 = puVar17[9];
        puVar14[8] = puVar17[8];
        puVar14[9] = uVar18;
        uVar18 = puVar17[0xb];
        puVar14[10] = puVar17[10];
        puVar14[0xb] = uVar18;
        uVar18 = puVar17[0xd];
        puVar14[0xc] = puVar17[0xc];
        puVar14[0xd] = uVar18;
        uVar18 = puVar17[0xf];
        puVar14[0xe] = puVar17[0xe];
        puVar14[0xf] = uVar18;
        lVar12 = lVar12 + -1;
        puVar8 = puVar14 + 0x10;
        puVar9 = puVar17 + 0x10;
      } while (lVar12 != 0);
      uVar18 = puVar17[0x11];
      puVar14[0x10] = puVar17[0x10];
      puVar14[0x11] = uVar18;
      uVar18 = puVar17[0x13];
      puVar14[0x12] = puVar17[0x12];
      puVar14[0x13] = uVar18;
      uVar23 = *(undefined4 *)((longlong)puVar17 + 0xa4);
      uVar5 = *(undefined4 *)(puVar17 + 0x15);
      uVar6 = *(undefined4 *)((longlong)puVar17 + 0xac);
      *(undefined4 *)(puVar14 + 0x14) = *(undefined4 *)(puVar17 + 0x14);
      *(undefined4 *)((longlong)puVar14 + 0xa4) = uVar23;
      *(undefined4 *)(puVar14 + 0x15) = uVar5;
      *(undefined4 *)((longlong)puVar14 + 0xac) = uVar6;
      uVar23 = *(undefined4 *)((longlong)puVar17 + 0xb4);
      uVar5 = *(undefined4 *)(puVar17 + 0x17);
      uVar6 = *(undefined4 *)((longlong)puVar17 + 0xbc);
      *(undefined4 *)(puVar14 + 0x16) = *(undefined4 *)(puVar17 + 0x16);
      *(undefined4 *)((longlong)puVar14 + 0xb4) = uVar23;
      *(undefined4 *)(puVar14 + 0x17) = uVar5;
      *(undefined4 *)((longlong)puVar14 + 0xbc) = uVar6;
      FUN_141b46c80(_DAT_142e9c960,auStack_4b8,*(int *)(param_1 + 4) != 0);
    }
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_568);
  return;
}

