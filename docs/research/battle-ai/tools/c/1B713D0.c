
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b713d0(longlong param_1)

{
  byte bVar1;
  int iVar2;
  longlong *plVar3;
  longlong *plVar4;
  code *pcVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  char cVar17;
  ushort uVar18;
  longlong lVar19;
  undefined8 uVar20;
  undefined8 *puVar21;
  longlong lVar22;
  undefined8 *puVar23;
  undefined8 uVar24;
  longlong *plVar25;
  undefined1 *puVar26;
  undefined4 uVar27;
  undefined1 auStack_4c8 [48];
  undefined8 auStack_498 [72];
  undefined4 uStack_258;
  undefined2 auStack_254 [280];
  undefined4 uStack_24;
  undefined2 uStack_20;
  undefined4 uStack_1c;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_4c8;
  uStack_258 = 100000;
  auStack_254[0] = 0;
  bVar1 = *(byte *)(param_1 + 8);
  uStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  if (0x31 < (byte)(bVar1 - 1)) goto LAB_141b71718;
  if (0x32 < (ulonglong)bVar1) {
    FUN_140584f70();
    pcVar5 = (code *)swi(3);
    (*pcVar5)();
    return;
  }
  plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x580ca0 + (ulonglong)bVar1 * 8);
  if ((plVar3 == (longlong *)0x0) ||
     (cVar17 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar17 == '\0')) goto LAB_141b71718;
  plVar25 = (longlong *)(_DAT_142e98bc8 + 0x557390);
  lVar19 = _DAT_142e98bc8;
  if (plVar25 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
    do {
      plVar4 = (longlong *)*plVar25;
      if ((((plVar4 != (longlong *)0x0) &&
           (cVar17 = (**(code **)(*plVar4 + 0x48))(plVar4), lVar19 = _DAT_142e98bc8, cVar17 != '\0')
           ) && (plVar4 = (longlong *)plVar4[0x3b], plVar4 != (longlong *)0x0)) &&
         ((cVar17 = (**(code **)(*plVar4 + 0x48))(plVar4), lVar19 = _DAT_142e98bc8, cVar17 != '\0'
          && ((char)plVar4[1] == *(char *)(param_1 + 8))))) {
        uStack_24 = 1;
        break;
      }
      plVar25 = plVar25 + 1;
    } while (plVar25 != (longlong *)(lVar19 + 0x557758));
  }
  FUN_141720240(&DAT_142c64650);
  uVar24 = 0x30d65;
  if (*(int *)(param_1 + 4) != 0) {
    uVar24 = 0x30d66;
  }
  lVar19 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  puVar26 = (undefined1 *)0x142c65d98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65d98,0x1fe,lVar19);
  }
  uVar18 = *(short *)((longlong)plVar3 + 10) + 0x3b83;
  lVar19 = _DAT_142c0a268;
  if (((uVar18 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
     ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
    lVar19 = (ulonglong)
             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar18 +
                       _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10)) +
             _DAT_142c64390 + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10);
  }
  puVar26 = (undefined1 *)0x142c65f98;
  for (lVar22 = 0x200; lVar22 != 0; lVar22 = lVar22 + -1) {
    *puVar26 = 0;
    puVar26 = puVar26 + 1;
  }
  if (lVar19 != 0) {
    FUN_140014c70();
    uVar27 = FUN_140014c70();
    FUN_140014510(uVar27,0x142c65f98,0x1fe,lVar19);
  }
  if ((_DAT_142e99c98 == 0) || (cVar17 = *(char *)(_DAT_142e99c98 + 0x188), cVar17 == -1)) {
    cVar17 = FUN_1416ac280();
  }
  if (cVar17 == '\0') {
LAB_141b71634:
    uVar24 = 0x30e7c;
  }
  else {
    if ((_DAT_142e99c98 == 0) || (cVar17 = *(char *)(_DAT_142e99c98 + 0x188), cVar17 == -1)) {
      cVar17 = FUN_1416ac280();
    }
    if (cVar17 == '\x04') goto LAB_141b71634;
    if (*(int *)(param_1 + 4) == 0) {
      uVar24 = 0x30e7d;
    }
    else {
      uVar24 = 0x30e7e;
    }
  }
  uVar24 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar24);
  uVar20 = FUN_140014c70();
  FUN_140014c50(uVar20,auStack_254,0x2000,uVar24);
  lVar19 = 4;
  puVar15 = auStack_498;
  puVar16 = (undefined8 *)&uStack_258;
  do {
    puVar23 = puVar16;
    puVar21 = puVar15;
    uVar24 = puVar23[1];
    uVar20 = puVar23[2];
    uVar13 = puVar23[3];
    *puVar21 = *puVar23;
    puVar21[1] = uVar24;
    uVar24 = puVar23[4];
    uVar14 = puVar23[5];
    puVar21[2] = uVar20;
    puVar21[3] = uVar13;
    uVar20 = puVar23[6];
    uVar13 = puVar23[7];
    puVar21[4] = uVar24;
    puVar21[5] = uVar14;
    uVar24 = puVar23[8];
    uVar14 = puVar23[9];
    puVar21[6] = uVar20;
    puVar21[7] = uVar13;
    uVar20 = puVar23[10];
    uVar13 = puVar23[0xb];
    puVar21[8] = uVar24;
    puVar21[9] = uVar14;
    uVar24 = puVar23[0xc];
    uVar14 = puVar23[0xd];
    puVar21[10] = uVar20;
    puVar21[0xb] = uVar13;
    uVar20 = puVar23[0xe];
    uVar13 = puVar23[0xf];
    puVar21[0xc] = uVar24;
    puVar21[0xd] = uVar14;
    puVar21[0xe] = uVar20;
    puVar21[0xf] = uVar13;
    lVar19 = lVar19 + -1;
    puVar15 = puVar21 + 0x10;
    puVar16 = puVar23 + 0x10;
  } while (lVar19 != 0);
  uVar24 = puVar23[0x11];
  iVar2 = *(int *)(param_1 + 4);
  uVar20 = puVar23[0x12];
  uVar13 = puVar23[0x13];
  puVar21[0x10] = puVar23[0x10];
  puVar21[0x11] = uVar24;
  uVar27 = *(undefined4 *)(puVar23 + 0x14);
  uVar6 = *(undefined4 *)((longlong)puVar23 + 0xa4);
  uVar7 = *(undefined4 *)(puVar23 + 0x15);
  uVar8 = *(undefined4 *)((longlong)puVar23 + 0xac);
  puVar21[0x12] = uVar20;
  puVar21[0x13] = uVar13;
  uVar9 = *(undefined4 *)(puVar23 + 0x16);
  uVar10 = *(undefined4 *)((longlong)puVar23 + 0xb4);
  uVar11 = *(undefined4 *)(puVar23 + 0x17);
  uVar12 = *(undefined4 *)((longlong)puVar23 + 0xbc);
  *(undefined4 *)(puVar21 + 0x14) = uVar27;
  *(undefined4 *)((longlong)puVar21 + 0xa4) = uVar6;
  *(undefined4 *)(puVar21 + 0x15) = uVar7;
  *(undefined4 *)((longlong)puVar21 + 0xac) = uVar8;
  *(undefined4 *)(puVar21 + 0x16) = uVar9;
  *(undefined4 *)((longlong)puVar21 + 0xb4) = uVar10;
  *(undefined4 *)(puVar21 + 0x17) = uVar11;
  *(undefined4 *)((longlong)puVar21 + 0xbc) = uVar12;
  FUN_141b46c80(_DAT_142e9c960,auStack_498,iVar2 != 0);
LAB_141b71718:
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_4c8);
  return;
}

