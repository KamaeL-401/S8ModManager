
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b59980(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  char cVar8;
  byte bVar9;
  ushort uVar10;
  longlong lVar11;
  undefined8 uVar12;
  undefined8 *puVar13;
  longlong lVar14;
  undefined8 *puVar15;
  undefined8 uVar16;
  undefined1 *puVar17;
  undefined4 uVar18;
  undefined1 auStack_568 [40];
  undefined *puStack_540;
  longlong *plStack_538;
  longlong *plStack_530;
  undefined1 uStack_528;
  undefined1 uStack_527;
  undefined *puStack_520;
  longlong *plStack_518;
  undefined8 uStack_510;
  undefined1 uStack_508;
  undefined1 uStack_507;
  undefined1 auStack_4f8 [8];
  longlong *plStack_4f0;
  longlong *plStack_4e8;
  undefined1 uStack_4e0;
  undefined1 uStack_4df;
  longlong *plStack_4d0;
  undefined8 uStack_4c8;
  undefined1 uStack_4c0;
  undefined1 uStack_4bf;
  undefined8 uStack_4b8;
  undefined8 auStack_4a8 [72];
  undefined4 uStack_268;
  undefined2 auStack_264 [280];
  undefined4 uStack_34;
  undefined2 uStack_30;
  undefined4 uStack_2c;
  ulonglong uStack_28;
  
  uStack_4b8 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_568;
  uStack_268 = 100000;
  uVar16 = 0;
  auStack_264[0] = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  uVar10 = *(ushort *)(param_1 + 8);
  if ((ushort)(uVar10 - 1) < 400) {
    if (400 < (ulonglong)uVar10) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (ulonglong)uVar10 * 8);
    if ((plVar1 != (longlong *)0x0) &&
       (cVar8 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar8 != '\0')) {
      uVar10 = FUN_141b45c10(*(undefined4 *)(param_1 + 0xc),0);
      if ((ushort)(uVar10 - 1) < 0x1450) {
        uVar16 = *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar10 * 8);
      }
      bVar9 = FUN_141b45980(*(undefined4 *)(param_1 + 0xc));
      if ((byte)(bVar9 - 1) < 0x78) {
        if (0x78 < (ulonglong)bVar9) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x557390 + (ulonglong)bVar9 * 8);
        if ((plVar2 != (longlong *)0x0) &&
           (cVar8 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar8 != '\0')) {
          FUN_14170ffd0(plVar2,auStack_4f8);
          plStack_538 = plStack_4f0;
          plStack_530 = plStack_4e8;
          puStack_540 = &UNK_1425955f8;
          uStack_528 = uStack_4e0;
          uStack_527 = uStack_4df;
          plStack_518 = plStack_4d0;
          uStack_510 = uStack_4c8;
          puStack_520 = &UNK_1425955f8;
          uStack_508 = uStack_4c0;
          uStack_507 = uStack_4bf;
LAB_141b59b0f:
          if (plStack_538 != plStack_4d0) {
            plVar2 = (longlong *)*plStack_538;
            if (((plVar2 != (longlong *)0x0) &&
                (cVar8 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar8 != '\0')) &&
               (plVar2 == (longlong *)plVar1[6])) {
              uStack_34 = 1;
              goto LAB_141b59b75;
            }
            do {
              plStack_538 = (longlong *)plStack_538[1];
              if (plStack_538 == plStack_530) break;
              cVar8 = (**(code **)(puStack_540 + 8))(&puStack_540,plStack_538);
            } while (cVar8 == '\0');
            goto LAB_141b59b0f;
          }
        }
      }
LAB_141b59b75:
      FUN_141720240(&DAT_142c64650);
      lVar11 = FUN_141b42bd0(plVar1);
      puVar17 = (undefined1 *)0x142c65d98;
      for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
        *puVar17 = 0;
        puVar17 = puVar17 + 1;
      }
      if (lVar11 != 0) {
        FUN_140014c70();
        uVar18 = FUN_140014c70();
        FUN_140014510(uVar18,0x142c65d98,0x1fe,lVar11);
      }
      lVar11 = FUN_141b44550(uVar16);
      puVar17 = (undefined1 *)0x142c65f98;
      for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
        *puVar17 = 0;
        puVar17 = puVar17 + 1;
      }
      if (lVar11 != 0) {
        FUN_140014c70();
        uVar18 = FUN_140014c70();
        FUN_140014510(uVar18,0x142c65f98,0x1fe,lVar11);
      }
      uVar16 = 0x30d67;
      if (*(int *)(param_1 + 4) != 0) {
        uVar16 = 0x30d68;
      }
      lVar11 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar16);
      puVar17 = (undefined1 *)0x142c66198;
      for (lVar14 = 0x200; lVar14 != 0; lVar14 = lVar14 + -1) {
        *puVar17 = 0;
        puVar17 = puVar17 + 1;
      }
      if (lVar11 != 0) {
        FUN_140014c70();
        uVar18 = FUN_140014c70();
        FUN_140014510(uVar18,0x142c66198,0x1fe,lVar11);
      }
      uVar16 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x30dea);
      uVar12 = FUN_140014c70();
      FUN_140014c50(uVar12,auStack_264,0x2000,uVar16);
      lVar11 = 4;
      puVar6 = auStack_4a8;
      puVar7 = (undefined8 *)&uStack_268;
      do {
        puVar15 = puVar7;
        puVar13 = puVar6;
        uVar16 = puVar15[1];
        *puVar13 = *puVar15;
        puVar13[1] = uVar16;
        uVar16 = puVar15[3];
        puVar13[2] = puVar15[2];
        puVar13[3] = uVar16;
        uVar16 = puVar15[5];
        puVar13[4] = puVar15[4];
        puVar13[5] = uVar16;
        uVar16 = puVar15[7];
        puVar13[6] = puVar15[6];
        puVar13[7] = uVar16;
        uVar16 = puVar15[9];
        puVar13[8] = puVar15[8];
        puVar13[9] = uVar16;
        uVar16 = puVar15[0xb];
        puVar13[10] = puVar15[10];
        puVar13[0xb] = uVar16;
        uVar16 = puVar15[0xd];
        puVar13[0xc] = puVar15[0xc];
        puVar13[0xd] = uVar16;
        uVar16 = puVar15[0xf];
        puVar13[0xe] = puVar15[0xe];
        puVar13[0xf] = uVar16;
        lVar11 = lVar11 + -1;
        puVar6 = puVar13 + 0x10;
        puVar7 = puVar15 + 0x10;
      } while (lVar11 != 0);
      uVar16 = puVar15[0x11];
      puVar13[0x10] = puVar15[0x10];
      puVar13[0x11] = uVar16;
      uVar16 = puVar15[0x13];
      puVar13[0x12] = puVar15[0x12];
      puVar13[0x13] = uVar16;
      uVar18 = *(undefined4 *)((longlong)puVar15 + 0xa4);
      uVar4 = *(undefined4 *)(puVar15 + 0x15);
      uVar5 = *(undefined4 *)((longlong)puVar15 + 0xac);
      *(undefined4 *)(puVar13 + 0x14) = *(undefined4 *)(puVar15 + 0x14);
      *(undefined4 *)((longlong)puVar13 + 0xa4) = uVar18;
      *(undefined4 *)(puVar13 + 0x15) = uVar4;
      *(undefined4 *)((longlong)puVar13 + 0xac) = uVar5;
      uVar18 = *(undefined4 *)((longlong)puVar15 + 0xb4);
      uVar4 = *(undefined4 *)(puVar15 + 0x17);
      uVar5 = *(undefined4 *)((longlong)puVar15 + 0xbc);
      *(undefined4 *)(puVar13 + 0x16) = *(undefined4 *)(puVar15 + 0x16);
      *(undefined4 *)((longlong)puVar13 + 0xb4) = uVar18;
      *(undefined4 *)(puVar13 + 0x17) = uVar4;
      *(undefined4 *)((longlong)puVar13 + 0xbc) = uVar5;
      FUN_141b46c80(_DAT_142e9c960,auStack_4a8,*(int *)(param_1 + 4) != 0);
    }
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_568);
  return;
}

