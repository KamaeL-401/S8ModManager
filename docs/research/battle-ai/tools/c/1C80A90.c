
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c80a90(longlong *param_1,longlong *param_2)

{
  ulonglong *puVar1;
  int iVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  bool bVar6;
  char cVar7;
  byte bVar8;
  undefined1 uVar9;
  char cVar10;
  char cVar11;
  uint uVar12;
  int iVar13;
  longlong lVar14;
  longlong *plVar15;
  longlong lVar16;
  uint *puVar17;
  undefined8 uVar18;
  longlong *plVar19;
  undefined4 *puVar20;
  ulonglong uVar21;
  ulonglong uVar22;
  short sVar23;
  undefined8 unaff_RBX;
  longlong *plVar24;
  short *psVar25;
  short **ppsVar26;
  int iVar27;
  undefined4 uVar28;
  longlong lVar29;
  longlong *plVar30;
  undefined4 uVar31;
  longlong *plVar32;
  byte bVar33;
  bool bVar34;
  longlong lStackX_8;
  undefined1 auStackX_10 [24];
  uint *puStack_9818;
  undefined *puStack_9810;
  uint *puStack_9808;
  longlong *plStack_9800;
  undefined *puStack_97f8;
  uint *puStack_97f0;
  short *psStack_97e8;
  longlong *plStack_97e0;
  undefined *puStack_97d8;
  uint *puStack_97d0;
  longlong *plStack_97c8;
  longlong lStack_97c0;
  undefined8 uStack_97b8;
  undefined8 uStack_97b0;
  undefined4 uStack_97a8;
  int iStack_97a4;
  undefined4 uStack_97a0;
  undefined4 uStack_979c;
  undefined4 uStack_9798;
  undefined2 uStack_9794;
  undefined1 uStack_9792;
  undefined4 uStack_9790;
  undefined1 uStack_978c;
  undefined *puStack_9788;
  uint *puStack_9780;
  longlong *plStack_9778;
  longlong lStack_9770;
  undefined4 uStack_9760;
  undefined8 uStack_9758;
  longlong lStack_9750;
  undefined8 uStack_9748;
  undefined8 uStack_9740;
  undefined8 uStack_9738;
  undefined *puStack_9730;
  longlong lStack_9728;
  undefined **ppuStack_96f8;
  undefined *puStack_96f0;
  longlong lStack_96e8;
  undefined **ppuStack_96b8;
  undefined1 auStack_96a8 [9600];
  longlong *plStack_7128;
  longlong *plStack_7120;
  undefined **ppuStack_7118;
  undefined **ppuStack_7110;
  undefined **ppuStack_7108;
  undefined1 auStack_70f8 [9600];
  longlong *plStack_4b78;
  longlong *plStack_4b70;
  undefined8 uStack_4b68;
  undefined8 uStack_4b60;
  undefined8 uStack_4b58;
  undefined1 *puStack_4b48;
  longlong lStack_4b40;
  undefined8 uStack_4b30;
  undefined4 uStack_4b24;
  undefined4 uStack_4b20;
  undefined4 uStack_4ab0;
  undefined4 uStack_4a58;
  undefined4 uStack_4a30;
  undefined1 *puStack_4a18;
  undefined1 auStack_4a08 [9280];
  undefined1 *puStack_25c8;
  longlong lStack_25c0;
  undefined8 uStack_25b0;
  undefined4 uStack_25a4;
  undefined4 uStack_25a0;
  undefined4 uStack_2530;
  undefined4 uStack_24d8;
  undefined4 uStack_24b0;
  undefined1 *puStack_2498;
  undefined1 auStack_2488 [9280];
  short *psStack_48;
  ulonglong uStack_40;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_40 = 0x141c80ab6;
  lVar14 = FUN_141229490();
  lVar14 = -lVar14;
  uStack_9738 = 0xfffffffffffffffe;
  *(undefined8 *)(&stack0x00009878 + lVar14) = unaff_RBX;
  uStack_40 = _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14);
  pcVar3 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80aee;
  plStack_9800 = param_1;
  plStack_9778 = param_2;
  cVar7 = (*pcVar3)();
  if ((cVar7 == '\0') || (param_2 == (longlong *)0x0)) goto LAB_141c82395;
  pcVar3 = *(code **)(*param_2 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80b08;
  cVar7 = (*pcVar3)(param_2);
  if ((cVar7 == '\0') ||
     ((((char)param_2[0x3c] != '\0' || ((*(byte *)(param_2 + 0x51) & 4) != 0)) ||
      ((longlong *)param_1[0x13] == (longlong *)0x0)))) goto LAB_141c82395;
  pcVar3 = *(code **)(*(longlong *)param_1[0x13] + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80b40;
  cVar7 = (*pcVar3)();
  if ((((cVar7 == '\0') || (999999 < *(uint *)(_DAT_142e98bc8 + 0x72e0))) ||
      (*(short *)(_DAT_142e98bc8 + 0x72ec) == 0)) ||
     ((8 < (byte)(*(char *)(_DAT_142e98bc8 + 0x72ea) - 1U) ||
      ((*(short *)(_DAT_142e98bc8 + 0x72d0) == (short)*(undefined4 *)(_DAT_142e98bc8 + 0x72e6) &&
       (*(char *)(_DAT_142e98bc8 + 0x72d2) ==
        (char)((uint)*(undefined4 *)(_DAT_142e98bc8 + 0x72e6) >> 0x10))))))) goto LAB_141c82395;
  puStack_9788 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80bbf;
    EnterCriticalSection();
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_9780 = (uint *)0x0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80be3;
    puStack_9780 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80bfd;
    LeaveCriticalSection(0x142e9a720);
  }
  lVar29 = param_1[0x13];
  plVar24 = *(longlong **)(lVar29 + 0x10);
  if (plVar24 != (longlong *)0x0) {
    pcVar3 = *(code **)(*plVar24 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80c1c;
    (*pcVar3)(plVar24);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80c46;
  FUN_14175b800(&puStack_9788,lVar29,0);
  *(undefined **)(&stack0x00000030 + lVar14) = &UNK_142578a30;
  plVar24 = (longlong *)0x0;
  *(undefined8 *)(&stack0x00000038 + lVar14) = 0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80c67;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    *(undefined8 *)(&stack0x00000038 + lVar14) = 0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80c8a;
    uVar18 = FUN_140011170(0x1434c8668);
    *(undefined8 *)(&stack0x00000038 + lVar14) = uVar18;
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80ca4;
    LeaveCriticalSection(0x142e9a720);
  }
  puStack_9810 = &UNK_142578a30;
  puStack_9808 = (uint *)0x0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80cc3;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_9808 = (uint *)0x0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80ce5;
    puStack_9808 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80cff;
    LeaveCriticalSection(0x142e9a720);
  }
  puStack_97d8 = &UNK_142578a30;
  puStack_97d0 = (uint *)0x0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80d1e;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_97d0 = (uint *)0x0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80d40;
    puStack_97d0 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80d5a;
    LeaveCriticalSection(0x142e9a720);
  }
  puStack_97f8 = &UNK_142578a30;
  puStack_97f0 = (uint *)0x0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80d79;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_97f0 = (uint *)0x0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80d9b;
    puStack_97f0 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80db5;
    LeaveCriticalSection(0x142e9a720);
  }
  lVar29 = _DAT_142e98bc8 + 0x72c8;
  if ((puStack_9780 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_9780 < _DAT_1434c8660)) {
      plVar24 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_9780 * 8);
    }
  }
  iVar27 = 1;
  lStack_9770 = lVar29;
  for (; plVar24 != (longlong *)0x0; plVar24 = (longlong *)plVar24[1]) {
    plVar30 = (longlong *)*plVar24;
    if (plVar30 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar30 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80e25;
      cVar7 = (*pcVar3)(plVar30);
      if ((cVar7 != '\0') && ((char)plVar30[0x1f] != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80e50;
          EnterCriticalSection(0x142e9a720);
        }
        if (*(undefined4 **)(&stack0x00000038 + lVar14) == (undefined4 *)0x0) {
          uVar31 = 0x14000;
        }
        else {
          uVar31 = **(undefined4 **)(&stack0x00000038 + lVar14);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80e71;
        plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar31,1);
        if (plVar15 != (longlong *)0x0) {
          *plVar15 = (longlong)plVar30;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80e8f;
          LeaveCriticalSection(0x142e9a720);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80e97;
        uVar12 = FUN_141726890(plVar30);
        *(uint *)(plVar30 + 0x69) = uVar12;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80ea4;
        lVar16 = FUN_140685840();
        if (uVar12 < *(uint *)(lVar16 + 0x294)) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80edb;
          lVar16 = FUN_140685840();
          if (uVar12 < *(uint *)(lVar16 + 0x2b0)) {
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80f0b;
            lVar16 = FUN_140685840();
            if (uVar12 <= *(uint *)(lVar16 + 0x298)) {
              cVar7 = '\0';
              if ((*(char *)((longlong)param_1 + 0x105) == '\x03') &&
                 (cVar7 = '\0', (char)plVar30[0x1f] == '\x05')) {
                cVar7 = '\x01';
              }
              lVar16 = plVar30[0x1f];
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80f3f;
              uVar9 = func_0x000141785820((char)lVar16);
              lVar16 = param_1[1];
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80f50;
              cVar11 = func_0x0001416e91a0(lVar29,(char)lVar16,uVar9);
              if ((cVar11 == '\0') && (cVar7 == '\0')) {
                if (_DAT_142e9a6ec != 0) {
                  *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80f6f;
                  EnterCriticalSection(0x142e9a720);
                }
                if (puStack_97f0 == (uint *)0x0) goto LAB_141c80f7c;
                uVar12 = *puStack_97f0;
                goto LAB_141c80f7f;
              }
            }
            goto LAB_141c80fad;
          }
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80ef9;
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_97d0 == (uint *)0x0) goto LAB_141c80f7c;
          uVar12 = *puStack_97d0;
        }
        else {
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80ec2;
            EnterCriticalSection(0x142e9a720);
          }
          if (puStack_9808 == (uint *)0x0) {
LAB_141c80f7c:
            uVar12 = 0x14000;
          }
          else {
            uVar12 = *puStack_9808;
          }
        }
LAB_141c80f7f:
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80f8f;
        plVar15 = (longlong *)FUN_140011050(0x1434c8620,uVar12,1);
        if (plVar15 != (longlong *)0x0) {
          *plVar15 = (longlong)plVar30;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c80fad;
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
LAB_141c80fad:
  }
  plVar24 = (longlong *)0x0;
  pcVar3 = *(code **)(*param_1 + 0x48);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c80fc9;
  cVar7 = (*pcVar3)(param_1);
  plVar30 = plVar24;
  if (cVar7 != '\0') {
    plVar30 = (longlong *)param_1[0x13];
  }
  plVar15 = plVar24;
  plStack_97e0 = plVar30;
  if ((puStack_9808 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_9808 < _DAT_1434c8660)) {
      plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_9808 * 8);
    }
  }
  for (; plVar15 != (longlong *)0x0; plVar15 = (longlong *)plVar15[1]) {
    plVar19 = (longlong *)*plVar15;
    if (plVar19 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar19 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81025;
      cVar7 = (*pcVar3)(plVar19);
      if ((cVar7 != '\0') && (plVar19 != plVar30)) {
        if (plVar24 != (longlong *)0x0) {
          pcVar3 = *(code **)(*plVar24 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8103c;
          cVar7 = (*pcVar3)(plVar24);
          if ((cVar7 != '\0') && (*(uint *)(plVar19 + 0x69) <= *(uint *)(plVar24 + 0x69)))
          goto LAB_141c81051;
        }
        plVar24 = plVar19;
      }
    }
LAB_141c81051:
  }
  uVar12 = *(uint *)((longlong)param_1 + 0xbc);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81066;
  lVar16 = FUN_140685840();
  lVar29 = _DAT_142e98bc8;
  bVar33 = *(uint *)(lVar16 + 0x2a4) <= uVar12;
  (&stack0x00000028)[lVar14] = bVar33;
  plVar30 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar30 == (longlong *)0x0) {
LAB_141c810a9:
    plStack_97c8 = (longlong *)0x0;
  }
  else {
    pcVar3 = *(code **)(*plVar30 + 0x48);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81092;
    cVar7 = (*pcVar3)(plVar30);
    if (cVar7 == '\0') goto LAB_141c810a9;
    plStack_97c8 = *(longlong **)(*(longlong *)(lVar29 + 0xe0) + 0x20);
  }
  plVar19 = (longlong *)0x0;
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c810b4;
  lVar29 = FUN_140014ed0();
  plVar15 = *(longlong **)(lVar29 + 0x28);
  uStack_9760 = 0x37;
  uStack_9758 = 0;
  pcVar3 = *(code **)(*plVar15 + 0x28);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c810d2;
  psStack_48 = (short *)(*pcVar3)(plVar15,0x200);
  if (psStack_48 == (short *)0x0) {
    psStack_48 = (short *)0x0;
  }
  else {
    *psStack_48 = 0;
  }
  if (*(uint **)(&stack0x00000038 + lVar14) == (uint *)0x0) {
    uVar21 = 0x14000;
  }
  else {
    uVar21 = (ulonglong)**(uint **)(&stack0x00000038 + lVar14);
  }
  psVar25 = psStack_48;
  psStack_97e8 = psStack_48;
  if (*(longlong *)(_DAT_1434c8630 + uVar21 * 8) != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8111e;
    cVar7 = FUN_1417a55c0(plStack_9800);
    plVar15 = plStack_9800;
    if (cVar7 != '\0') {
      puVar17 = *(uint **)(&stack0x00000038 + lVar14);
      if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81150;
          EnterCriticalSection(0x142e9a720);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81166;
            LeaveCriticalSection(0x142e9a720);
          }
          puVar17 = *(uint **)(&stack0x00000038 + lVar14);
        }
        if (puVar17 == (uint *)0x0) {
          uVar12 = 0x14000;
        }
        else {
          uVar12 = *puVar17;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81183;
        FUN_14069cd90(0x1434c8620,uVar12);
        puVar17 = *(uint **)(&stack0x00000038 + lVar14);
      }
      plVar15 = plVar19;
      if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if ((_DAT_1434c8630 != 0) && (*puVar17 < _DAT_1434c8660)) {
          plVar15 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar17 * 8);
        }
      }
      plVar32 = plVar19;
      if (plVar15 != (longlong *)0x0) {
        do {
          plVar4 = (longlong *)*plVar15;
          if (plVar4 != (longlong *)0x0) {
            pcVar3 = *(code **)(*plVar4 + 0x48);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c811d1;
            cVar7 = (*pcVar3)(plVar4);
            if (cVar7 != '\0') {
              if (plVar19 != (longlong *)0x0) {
                pcVar3 = *(code **)(*plVar19 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c811e3;
                cVar7 = (*pcVar3)(plVar19);
                if (cVar7 != '\0') {
                  if ((int)plVar19[0x69] == *(int *)(plVar4 + 0x69)) {
                    plVar32 = (longlong *)(ulonglong)((int)plVar32 + 1);
                  }
                  else {
                    plVar32 = (longlong *)0x0;
                  }
                }
              }
              *(int *)((longlong)plVar4 + 0x34c) = iVar27 - (int)plVar32;
              iVar27 = iVar27 + 1;
              plVar19 = plVar4;
            }
          }
          plVar15 = (longlong *)plVar15[1];
        } while (plVar15 != (longlong *)0x0);
        bVar33 = (&stack0x00000028)[lVar14];
      }
      _DAT_142c6f714 = 1;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81237;
      FUN_14001b790(&puStack_4b48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8123d;
      lStack_4b40 = FUN_140186360();
      lVar29 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar29 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar29 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x97a + lVar29)
                 + lVar29;
      }
      uStack_4b24 = 1;
      uStack_4b20 = 1;
      puStack_4b48 = &stack0x00000030 + lVar14;
      uStack_4a30 = 0x4f2;
      uStack_4ab0 = 1;
      if (lVar29 == 0) {
        puStack_4a18 = (undefined1 *)0x0;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c812b7;
        FUN_141720190(auStack_4a08,lVar29);
        puStack_4a18 = auStack_4a08;
      }
      lStack_4b40 = lStack_4b40 + 0x109678;
      uStack_4b30 = 0x142c6f4b0;
      uStack_4a58 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81303;
      FUN_14001b790(auStack_96a8);
      plVar15 = plStack_9800;
      plStack_7128 = plStack_9800;
      plStack_7120 = plStack_9778;
      ppuStack_7118 = &puStack_9810;
      ppuStack_7110 = &puStack_97d8;
      ppuStack_7108 = &puStack_97f8;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8134e;
      FUN_140034d80(auStack_96a8,&puStack_4b48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81358;
      FUN_141c7ebd0(&stack0x00000030 + lVar14);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8135d;
      lVar29 = FUN_14000f0b0();
      lVar29 = *(longlong *)(lVar29 + 0x48);
      if (lVar29 != 0) {
        if (*(uint **)(&stack0x00000038 + lVar14) == (uint *)0x0) {
          uVar21 = 0x14000;
        }
        else {
          uVar21 = (ulonglong)**(uint **)(&stack0x00000038 + lVar14);
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar21 * 8) != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8138c;
          func_0x00014069b960();
          *(undefined4 *)(lVar29 + 0x58) = 0;
          puStack_9730 = &UNK_1426d9ee8;
          ppuStack_96f8 = &puStack_9730;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c813af;
          lStack_9728 = lVar29;
          uVar18 = FUN_14000f0b0();
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c813c9;
          FUN_14069c620(uVar18,&UNK_1420a2068,auStack_96a8,&puStack_9730);
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c813d1;
          FUN_141be4fd0(lVar29);
        }
      }
      *(longlong **)(&stack0xfffffffffffffff8 + lVar14) = plVar24;
      *(undefined ***)(&stack0xfffffffffffffff0 + lVar14) = &puStack_97f8;
      *(undefined ***)(&stack0xffffffffffffffe8 + lVar14) = &puStack_97d8;
      lVar29 = plStack_97c8[0x13];
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81404;
      bVar8 = FUN_141c7ba80(&stack0x00000030 + lVar14,plVar30,lVar29,&puStack_9810);
      bVar33 = bVar33 & bVar8;
      (&stack0x00000028)[lVar14] = bVar33;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81418;
      FUN_1400179f0(auStack_96a8);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81425;
      FUN_1400179f0(&puStack_4b48);
    }
    if (plVar30 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar30 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81440;
      cVar7 = (*pcVar3)(plVar30);
      if ((cVar7 != '\0') && ((longlong *)plVar30[4] == plVar15)) {
        pcVar3 = *(code **)(*plVar30 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8145c;
        cVar7 = (*pcVar3)(plVar30);
        if ((cVar7 != '\0') && ((char)plVar30[0x1f] != '\0')) {
          *(undefined1 *)(_DAT_142e98bc8 + 0x1ed598) = 1;
        }
        cVar7 = (char)plVar30[0x1f];
        if ((byte)(cVar7 - 1U) < 5) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81491;
          bVar33 = func_0x000141785820(cVar7);
        }
        else {
          bVar33 = 0;
        }
        bVar34 = false;
        if (((byte)(*(byte *)(plVar15 + 1) - 1) < 0x33) && (bVar34 = false, (byte)(bVar33 - 1) < 5))
        {
          bVar34 = (*(ulonglong *)(lStack_9770 + 0x1e4a10 + (ulonglong)bVar33 * 8) &
                   1L << ((ulonglong)*(byte *)(plVar15 + 1) - 1 & 0x3f)) != 0;
        }
        if ((cVar7 != '\x05') || (bVar6 = true, *(char *)((longlong)plVar15 + 0x105) == '\0')) {
          bVar6 = false;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c814ef;
        uVar12 = FUN_141726890(plVar30);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c814f6;
        lVar29 = FUN_140685840();
        if (((bVar34) || (bVar6)) || (*(uint *)(lVar29 + 0x2ac) <= uVar12)) {
          *(undefined1 *)(_DAT_142e98bc8 + 0x1ed593) = 1;
        }
        bVar33 = (&stack0x00000028)[lVar14];
      }
    }
    if (plVar24 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar24 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8153c;
      cVar7 = (*pcVar3)(plVar24);
      plVar30 = plStack_97e0;
      if ((cVar7 != '\0') && (plVar24 != plStack_97e0)) {
        if (bVar33 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8155b;
          lVar29 = FUN_140685840();
          iVar27 = *(int *)(lVar29 + 0x2a4);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8156b;
          func_0x000141710f00(plVar15,-iVar27);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81570;
          lVar29 = FUN_140685840();
          uVar31 = *(undefined4 *)(lVar29 + 0x2a4);
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c8157e;
          func_0x0001417103a0(plVar24,uVar31);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81586;
        uVar9 = FUN_1417b0580(plVar30);
        auStackX_10[lVar14 + -0x10] = 0;
        (&stack0xfffffffffffffff8)[lVar14] = uVar9;
        *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c815ac;
        FUN_1417b28c0(plVar24,(bVar33 ^ 1) + 8,0,0);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c815b4;
        cVar7 = FUN_1417b0580(plVar24);
        if (cVar7 != '\0') {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c815c5;
          FUN_141727260(1,1);
        }
        lStack_97c0 = 0;
        uStack_97b0 = 0;
        uStack_97b8 = 0;
        uStack_97a0 = 0;
        uStack_979c = 2;
        uStack_9798 = 0x10000;
        uStack_9794 = 0;
        uStack_9792 = 0;
        uStack_9790 = 0;
        uStack_978c = 0;
        uStack_97a8 = 0;
        iStack_97a4 = (bVar33 != 0) + 1;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8160f;
        cVar7 = FUN_1417b0580(plVar24);
        plVar15 = plVar30;
        if (cVar7 != '\0') {
          plVar15 = plVar24;
        }
        plVar19 = plVar24;
        if (plVar15 == plVar24) {
          plVar19 = plVar30;
        }
        uStack_97a0 = 0;
        uStack_979c = 1;
        uStack_9798 = CONCAT22(uStack_9798._2_2_,1);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81638;
        cVar7 = FUN_1417b0580(plVar24);
        if (cVar7 == '\0') {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81644;
          cVar7 = FUN_1417b0580(plVar30);
          uVar9 = 0;
          if (cVar7 != '\0') goto LAB_141c81648;
        }
        else {
LAB_141c81648:
          uVar9 = 1;
        }
        uStack_9794 = CONCAT11(uVar9,(undefined1)uStack_9794);
        uStack_97b8 = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81664;
        plStack_97c8 = plVar19;
        FUN_140033f50(&lStack_97c0,0,&plStack_97c8);
        lStack_9750 = 0;
        uStack_9748 = 0;
        uStack_9740 = 0;
        *(undefined8 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81688;
        FUN_1417ace20(&lStack_97c0,plVar15,&lStack_9750,0);
        lVar29 = lStack_9750;
        if (lStack_9750 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81697;
          lVar16 = FUN_140014ed0();
          plVar30 = *(longlong **)(lVar16 + 0x28);
          pcVar3 = *(code **)(*plVar30 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c816a4;
          (*pcVar3)(plVar30,lVar29);
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c816ad;
        cVar7 = FUN_1417b0580(plVar24);
        lVar29 = lStack_97c0;
        if (cVar7 != '\0') {
          *(char *)(_DAT_142e98bc8 + 0x1ed56b) = *(char *)(_DAT_142e98bc8 + 0x1ed56b) + '\x01';
        }
        *(undefined2 *)((longlong)plVar24 + 0x102) = 0;
        if (lStack_97c0 != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c816d4;
          lVar16 = FUN_140014ed0();
          plVar24 = *(longlong **)(lVar16 + 0x28);
          pcVar3 = *(code **)(*plVar24 + 0x58);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c816e1;
          (*pcVar3)(plVar24,lVar29);
        }
      }
    }
    if ((puStack_97f0 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141c81713:
      plVar24 = (longlong *)0x0;
    }
    else {
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= *puStack_97f0)) goto LAB_141c81713;
      plVar24 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_97f0 * 8);
    }
    for (; plVar24 != (longlong *)0x0; plVar24 = (longlong *)plVar24[1]) {
      uVar21 = 0;
      plVar30 = (longlong *)*plVar24;
      if (plVar30 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar30 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81735;
        cVar7 = (*pcVar3)(plVar30);
        if (cVar7 != '\0') {
          pcVar3 = *(code **)(*plVar30 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81746;
          cVar7 = (*pcVar3)(plVar30);
          iVar27 = 0;
          if (cVar7 != '\0') {
            lVar29 = plVar30[4];
            lVar16 = plVar30[0x1f];
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81760;
            iVar27 = FUN_14179d030((char)lVar16,lVar29);
          }
          sVar23 = 0;
          plVar15 = (longlong *)((longlong)plVar30 + 0xfa);
          uVar22 = uVar21;
          if (plVar15 <= plVar30 + 0x20) {
            do {
              sVar23 = sVar23 + (short)*plVar15;
              plVar15 = (longlong *)((longlong)plVar15 + 2);
              uVar22 = uVar22 + 1;
            } while (uVar22 != 3);
          }
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c817a4;
          lVar29 = FUN_140685840();
          iVar2 = *(int *)(lVar29 + 0x2a8);
          pcVar3 = *(code **)(*plVar30 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c817bb;
          cVar7 = (*pcVar3)(plVar30);
          if ((cVar7 != '\0') && (plVar30 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
            plStack_97e0 = (longlong *)0x1f500000001;
            uVar12 = 1;
            do {
              plVar15 = (longlong *)0x0;
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c817fe;
              iVar13 = FUN_1417abbf0(uVar12 & 0xffff);
              if (iVar13 != 0) {
                if ((ushort)((short)uVar12 - 1U) < 500) {
                  if (500 < (ulonglong)(uVar12 & 0xffff)) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c823c4;
                    FUN_140584f70();
                    pcVar3 = (code *)swi(3);
                    (*pcVar3)();
                    return;
                  }
                  plVar15 = *(longlong **)
                             (_DAT_142e98bc8 + 0x588ef0 + (ulonglong)(uVar12 & 0xffff) * 8);
                }
                pcVar3 = *(code **)(*plVar15 + 0x48);
                *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81837;
                cVar7 = (*pcVar3)(plVar15);
                if (cVar7 != '\0') {
                  if (*(char *)((longlong)plVar15 + 0xe) == '2') {
                    uVar21 = (ulonglong)((int)uVar21 + (uint)*(ushort *)((longlong)plVar15 + 0x12));
                  }
                  if (*(char *)((longlong)plVar15 + 0x14) == '2') {
                    uVar21 = (ulonglong)((int)uVar21 + (uint)*(ushort *)(plVar15 + 3));
                  }
                  if (*(char *)((longlong)plVar15 + 0x1a) == '2') {
                    uVar21 = (ulonglong)((int)uVar21 + (uint)*(ushort *)((longlong)plVar15 + 0x1e));
                  }
                }
              }
              uVar12 = uVar12 + 1;
            } while (uVar12 != 0x1f5);
            if ((int)uVar21 != 0) goto LAB_141c8187b;
          }
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c8187b;
          func_0x0001416f6170(plVar30,(iVar27 - sVar23) * iVar2);
        }
      }
LAB_141c8187b:
    }
    plVar24 = (longlong *)0x0;
    psVar25 = psStack_48;
    if ((*(uint **)(&stack0x00000038 + lVar14) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar12 = **(uint **)(&stack0x00000038 + lVar14);
      if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
        plVar24 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
      }
    }
    for (; plVar24 != (longlong *)0x0; plVar24 = (longlong *)plVar24[1]) {
      plVar30 = (longlong *)*plVar24;
      if (plVar30 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar30 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c818e5;
        cVar7 = (*pcVar3)(plVar30);
        if (cVar7 != '\0') {
          cVar7 = 'F';
          if (puStack_9808 == (uint *)0x0) {
            uVar21 = 0x14000;
          }
          else {
            uVar21 = (ulonglong)*puStack_9808;
          }
          if ((_DAT_1434c8630 != 0) && ((uint)uVar21 < _DAT_1434c8660)) {
            for (puVar5 = *(undefined8 **)(_DAT_1434c8630 + uVar21 * 8); puVar5 != (undefined8 *)0x0
                ; puVar5 = (undefined8 *)puVar5[1]) {
              if ((longlong *)*puVar5 == plVar30) {
                if (puVar5 != (undefined8 *)0x0) {
                  cVar11 = ((char)plVar30[0x1f] == '\x05') + '7';
                  cVar7 = ((char)plVar30[0x1f] == '\x05') + 'F';
                  goto LAB_141c81946;
                }
                break;
              }
            }
          }
          cVar11 = ((char)plVar30[0x1f] == '\x05') + '9';
LAB_141c81946:
          lVar29 = 0;
          sVar23 = 0;
          plVar19 = (longlong *)((longlong)plVar30 + 0xfa);
          plVar15 = plVar19;
          if (plVar19 <= plVar30 + 0x20) {
            do {
              sVar23 = sVar23 + (short)*plVar15;
              plVar15 = (longlong *)((longlong)plVar15 + 2);
              lVar29 = lVar29 + 1;
            } while (lVar29 != 3);
            lVar29 = 3;
            if (0 < sVar23) {
              pcVar3 = *(code **)(*plVar30 + 0x48);
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81991;
              cVar10 = (*pcVar3)();
              if ((cVar10 == '\0') || (plVar30 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
                *(undefined4 *)(auStackX_10 + lVar14 + -0x10) = 0;
                (&stack0xfffffffffffffff8)[lVar14] = 0;
                *(undefined8 *)(&stack0xfffffffffffffff0 + lVar14) = 0;
                *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
              }
              else {
                *(undefined4 *)(auStackX_10 + lVar14 + -0x10) = 0;
                (&stack0xfffffffffffffff8)[lVar14] = 1;
                *(short ***)(&stack0xfffffffffffffff0 + lVar14) = &psStack_97e8;
                *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
              }
              *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81a13;
              FUN_141759ca0(plVar30,cVar11,0,1);
            }
          }
          lVar16 = 0;
          sVar23 = 0;
          plVar15 = plVar19;
          if (plVar19 <= plVar30 + 0x20) {
            do {
              sVar23 = sVar23 + (short)*plVar15;
              plVar15 = (longlong *)((longlong)plVar15 + 2);
              lVar16 = lVar16 + 1;
            } while (lVar16 != lVar29);
            if (0 < sVar23) {
              if (puStack_9808 == (uint *)0x0) {
                uVar21 = 0x14000;
              }
              else {
                uVar21 = (ulonglong)*puStack_9808;
              }
              if ((_DAT_1434c8630 != 0) && ((uint)uVar21 < _DAT_1434c8660)) {
                for (puVar5 = *(undefined8 **)(_DAT_1434c8630 + uVar21 * 8);
                    puVar5 != (undefined8 *)0x0; puVar5 = (undefined8 *)puVar5[1]) {
                  if ((longlong *)*puVar5 == plVar30) {
                    if (puVar5 != (undefined8 *)0x0) {
                      pcVar3 = *(code **)(*plVar30 + 0x48);
                      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81a9e;
                      cVar11 = (*pcVar3)(plVar30);
                      if ((cVar11 == '\0') || (plVar30 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
                        auStackX_10[lVar14] = 0;
                        *(undefined8 *)((longlong)&lStackX_8 + lVar14) = 0;
                      }
                      else {
                        auStackX_10[lVar14] = 1;
                        *(short ***)((longlong)&lStackX_8 + lVar14) = &psStack_97e8;
                      }
                      *(undefined8 *)(auStackX_10 + lVar14 + -0x10) = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff8 + lVar14) = 0;
                      *(undefined4 *)(&stack0xfffffffffffffff0 + lVar14) = 1;
                      *(undefined4 *)(&stack0xffffffffffffffe8 + lVar14) = 0;
                      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81af1;
                      FUN_1417b2f20(plVar30,2,cVar7,0);
                    }
                    break;
                  }
                }
              }
            }
          }
          pcVar3 = *(code **)(*plVar30 + 0x48);
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81afa;
          cVar7 = (*pcVar3)(plVar30);
          if ((cVar7 != '\0') && (plVar30 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
            if (puStack_9808 == (uint *)0x0) {
              uVar21 = 0x14000;
            }
            else {
              uVar21 = (ulonglong)*puStack_9808;
            }
            if ((_DAT_1434c8630 != 0) && ((uint)uVar21 < _DAT_1434c8660)) {
              for (puVar5 = *(undefined8 **)(_DAT_1434c8630 + uVar21 * 8);
                  puVar5 != (undefined8 *)0x0; puVar5 = (undefined8 *)puVar5[1]) {
                if ((longlong *)*puVar5 == plVar30) {
                  if (puVar5 != (undefined8 *)0x0) {
                    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81b6a;
                    lVar29 = FUN_140685840();
                    plVar15 = *(longlong **)(_DAT_142e98bc8 + 0x574188);
                    uVar31 = *(undefined4 *)(lVar29 + 0x2b4);
                    uVar9 = 0;
                    if (plVar15 != (longlong *)0x0) {
                      pcVar3 = *(code **)(*plVar15 + 0x48);
                      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81b90;
                      cVar7 = (*pcVar3)(plVar15);
                      if (cVar7 != '\0') {
                        uVar9 = (undefined1)plVar15[1];
                      }
                    }
                    *(undefined8 *)(&stack0xfffffffffffffff8 + lVar14) = 0;
                    *(undefined8 *)(&stack0xfffffffffffffff0 + lVar14) = 0;
                    (&stack0xffffffffffffffe8)[lVar14] = 1;
                    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81bbc;
                    FUN_14179e360(plVar30,uVar9,uVar31,0);
                  }
                  break;
                }
              }
            }
          }
          *(short *)plVar19 = 0;
          *(undefined4 *)((longlong)plVar30 + 0xfc) = 0;
          plVar30[0x69] = 0;
        }
      }
      psVar25 = psStack_97e8;
    }
  }
  uVar28 = 1;
  uVar31 = 0x14000;
  *(undefined **)(&stack0x00000040 + lVar14) = &UNK_142578a30;
  plVar24 = (longlong *)0x0;
  if (_DAT_142e9a6ec != 0) {
    *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81c33;
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_9818 = (uint *)0x0;
  }
  else {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81c55;
    puStack_9818 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81c6f;
    LeaveCriticalSection(0x142e9a720);
  }
  puVar17 = puStack_9780;
  plVar30 = plVar24;
  plVar15 = plStack_9800;
  if ((puStack_9780 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_9780 < _DAT_1434c8660)) {
      plVar30 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_9780 * 8);
    }
  }
  for (; plStack_9800 = plVar15, plVar30 != (longlong *)0x0; plVar30 = (longlong *)plVar30[1]) {
    plVar15 = (longlong *)*plVar30;
    if (plVar15 != (longlong *)0x0) {
      pcVar3 = *(code **)(*plVar15 + 0x48);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81cc5;
      cVar7 = (*pcVar3)(plVar15);
      if ((cVar7 != '\0') &&
         ((((uVar12 = *(uint *)(plVar15 + 100), (uVar12 >> 0x14 & 1) != 0 ||
            ((uVar12 >> 0x15 & 1) != 0)) || ((uVar12 >> 0x16 & 1) != 0)) ||
          (((uVar12 >> 0x17 & 1) != 0 || ((uVar12 >> 0x18 & 1) != 0)))))) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81d15;
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_9818 == (uint *)0x0) {
          uVar12 = 0x14000;
        }
        else {
          uVar12 = *puStack_9818;
        }
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81d34;
        plVar19 = (longlong *)FUN_140011050(0x1434c8620,uVar12,1);
        if (plVar19 != (longlong *)0x0) {
          *plVar19 = (longlong)plVar15;
        }
        if (_DAT_142e9a6ec != 0) {
          *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81d52;
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    plVar15 = plStack_9800;
  }
  if (puStack_9818 == (uint *)0x0) {
    uVar21 = 0x14000;
  }
  else {
    uVar21 = (ulonglong)*puStack_9818;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar21 * 8) != 0) {
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81d8d;
    cVar7 = FUN_1417a55c0(plVar15);
    if (cVar7 != '\0') {
      if ((puStack_9818 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81dbe;
          EnterCriticalSection(0x142e9a720);
          if (_DAT_142e9a6ec != 0) {
            *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81dd4;
            LeaveCriticalSection(0x142e9a720);
          }
        }
        if (puStack_9818 == (uint *)0x0) {
          uVar12 = 0x14000;
        }
        else {
          uVar12 = *puStack_9818;
        }
        *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81df0;
        FUN_14069cf60(0x1434c8620,uVar12);
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81e0a;
      _DAT_142c7430c = uVar28;
      _DAT_142c74364 = uVar28;
      FUN_14001b790(&puStack_25c8);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81e10;
      lStack_25c0 = FUN_140186360();
      lVar29 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar29 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lVar29 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x97a + lVar29)
                 + lVar29;
      }
      puStack_25c8 = &stack0x00000040 + lVar14;
      uStack_24b0 = 0x4f2;
      uStack_25a4 = uVar28;
      uStack_25a0 = uVar28;
      uStack_2530 = uVar28;
      if (lVar29 == 0) {
        puStack_2498 = (undefined1 *)0x0;
      }
      else {
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81e8a;
        FUN_141720190(auStack_2488,lVar29);
        puStack_2498 = auStack_2488;
      }
      lStack_25c0 = lStack_25c0 + 0x11c638;
      uStack_25b0 = 0x142c6f4b0;
      uStack_24d8 = 0;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81ed0;
      FUN_14001b790(auStack_70f8);
      uStack_4b68 = 0;
      uStack_4b60 = 0;
      uStack_4b58 = 0;
      plStack_4b70 = plStack_9778;
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f07;
      plStack_4b78 = plVar15;
      FUN_140034d80(auStack_70f8,&puStack_25c8);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f11;
      FUN_141c7e890(&stack0x00000040 + lVar14);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f16;
      lVar29 = FUN_14000f0b0();
      lVar29 = *(longlong *)(lVar29 + 0x48);
      if (lVar29 != 0) {
        if (puStack_9818 == (uint *)0x0) {
          uVar21 = 0x14000;
        }
        else {
          uVar21 = (ulonglong)*puStack_9818;
        }
        if (*(longlong *)(_DAT_1434c8630 + uVar21 * 8) != 0) {
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f4a;
          func_0x00014069b960();
          *(undefined4 *)(lVar29 + 0x58) = 0;
          puStack_96f0 = &UNK_1426d9eb0;
          ppuStack_96b8 = &puStack_96f0;
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f76;
          lStack_96e8 = lVar29;
          uVar18 = FUN_14000f0b0();
          *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81f93;
          FUN_14069c620(uVar18,&UNK_1420a2080,auStack_70f8,&puStack_96f0);
          lVar29 = *(longlong *)(lVar29 + 0x50);
          if (lVar29 != 0) {
            LOCK();
            *(undefined4 *)(lVar29 + 0x70) = 1;
            UNLOCK();
            uVar18 = *(undefined8 *)(lVar29 + 0x60);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81faa;
            SetEvent(uVar18);
            uVar18 = *(undefined8 *)(*(longlong *)(lVar29 + 8) + 0x20);
            *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81fbd;
            WaitForSingleObject(uVar18,0xffffffff);
            psVar25 = psStack_97e8;
            puVar17 = puStack_9780;
          }
        }
      }
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81fcf;
      FUN_141c7e500(&stack0x00000040 + lVar14);
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c81fdc;
      FUN_1400179f0(auStack_70f8);
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c81fe9;
      FUN_1400179f0(&puStack_25c8);
    }
    plVar30 = plVar24;
    if ((puStack_9818 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puStack_9818 < _DAT_1434c8660)) {
        plVar30 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_9818 * 8);
      }
    }
    for (; plVar30 != (longlong *)0x0; plVar30 = (longlong *)plVar30[1]) {
      plVar15 = (longlong *)*plVar30;
      if (plVar15 != (longlong *)0x0) {
        pcVar3 = *(code **)(*plVar15 + 0x48);
        *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82031;
        cVar7 = (*pcVar3)(plVar15);
        if (cVar7 != '\0') {
          *(undefined4 *)((longlong)plVar15 + 0xfa) = 0;
          *(undefined2 *)((longlong)plVar15 + 0xfe) = 0;
        }
      }
      plVar15 = plStack_9800;
    }
  }
  psStack_48 = (short *)CONCAT35(psStack_48._5_3_,0x403050201);
  ppsVar26 = &psStack_48;
  do {
    bVar33 = *(byte *)(plVar15 + 1) - 1;
    if ((bVar33 < 0x33) && ((byte)(*(byte *)ppsVar26 - 1) < 5)) {
      uVar22 = (ulonglong)*(byte *)(plVar15 + 1) - 1;
      puVar1 = (ulonglong *)(lStack_9770 + ((ulonglong)*(byte *)ppsVar26 + 0x3c942) * 8);
      uVar21 = *puVar1;
      if (((1L << (uVar22 & 0x3f) & uVar21) != 0) && (bVar33 < 0x33)) {
        *puVar1 = uVar21 & ~(1L << (uVar22 & 0x3f));
      }
    }
    uVar12 = (int)plVar24 + 1;
    plVar24 = (longlong *)(ulonglong)uVar12;
    ppsVar26 = (short **)((longlong)ppsVar26 + 1);
  } while (uVar12 < 5);
  if (psVar25 != (short *)0x0) {
    if (*psVar25 != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c820dc;
      FUN_14000fd60(psVar25,0,0);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c820e2;
    lVar29 = FUN_140014ed0();
    plVar24 = *(longlong **)(lVar29 + 0x28);
    pcVar3 = *(code **)(*plVar24 + 0x58);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c820ef;
    (*pcVar3)(plVar24,psVar25);
  }
  *(undefined **)(&stack0x00000040 + lVar14) = &UNK_142578a30;
  if ((puStack_9818 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82125;
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_9818 == (uint *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puStack_9818;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82141;
    FUN_140015010(0x1434c8620,uVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82151;
    FUN_140015180(0x1434c8668,puStack_9818);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c82167;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puStack_97f8 = &UNK_142578a30;
  if ((puStack_97f0 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82198;
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_97f0 == (uint *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puStack_97f0;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c821b4;
    FUN_140015010(0x1434c8620,uVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c821c4;
    FUN_140015180(0x1434c8668,puStack_97f0);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c821da;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puStack_97f0 = (uint *)0x0;
  puStack_97d8 = &UNK_142578a30;
  if ((puStack_97d0 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8220b;
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_97d0 == (uint *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puStack_97d0;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82227;
    FUN_140015010(0x1434c8620,uVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82237;
    FUN_140015180(0x1434c8668,puStack_97d0);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c8224d;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puStack_97d0 = (uint *)0x0;
  puStack_9810 = &UNK_142578a30;
  if ((puStack_9808 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8227e;
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_9808 == (uint *)0x0) {
      uVar12 = 0x14000;
    }
    else {
      uVar12 = *puStack_9808;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8229a;
    FUN_140015010(0x1434c8620,uVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c822aa;
    FUN_140015180(0x1434c8668,puStack_9808);
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c822c0;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puStack_9808 = (uint *)0x0;
  *(undefined **)(&stack0x00000030 + lVar14) = &UNK_142578a30;
  puVar20 = *(undefined4 **)(&stack0x00000038 + lVar14);
  if ((puVar20 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c822f3;
      EnterCriticalSection(0x142e9a720);
      puVar20 = *(undefined4 **)(&stack0x00000038 + lVar14);
    }
    if (puVar20 != (undefined4 *)0x0) {
      uVar31 = *puVar20;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8230f;
    FUN_140015010(0x1434c8620,uVar31);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82320;
    FUN_140015180(0x1434c8668,*(undefined8 *)(&stack0x00000038 + lVar14));
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c82336;
      LeaveCriticalSection(0x142e9a720);
    }
  }
  *(undefined8 *)(&stack0x00000038 + lVar14) = 0;
  if ((puVar17 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      *(undefined1 **)((longlong)&uStack_40 + lVar14) = &LAB_141c82360;
      EnterCriticalSection(0x142e9a720);
    }
    uVar12 = *puVar17;
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8236f;
    FUN_140015010(0x1434c8620,uVar12);
    *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c8237e;
    FUN_140015180(0x1434c8668,puVar17);
    if (_DAT_142e9a6ec != 0) {
      *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c82394;
      LeaveCriticalSection(0x142e9a720);
    }
  }
LAB_141c82395:
  uVar21 = uStack_40 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar14);
  *(undefined8 *)((longlong)&uStack_40 + lVar14) = 0x141c823a4;
  FUN_1412286e0(uVar21);
  return;
}

