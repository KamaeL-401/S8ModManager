
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141804770(longlong *param_1,uint *param_2,undefined8 param_3,undefined8 param_4,
                  uint *param_5)

{
  uint uVar1;
  undefined4 uVar2;
  char cVar3;
  uint *puVar4;
  int *piVar5;
  undefined8 *puVar6;
  char *pcVar7;
  uint uVar8;
  longlong lVar10;
  int iVar11;
  uint *puVar12;
  uint *puVar13;
  undefined *puVar14;
  undefined *puVar15;
  longlong lVar16;
  undefined *puVar17;
  longlong *plVar18;
  longlong *plVar19;
  uint *puVar20;
  undefined1 auStack_9b8 [32];
  undefined8 **ppuStack_998;
  undefined *puStack_990;
  uint uStack_988;
  char acStack_984 [4];
  undefined4 auStack_980 [2];
  uint *puStack_978;
  longlong lStack_970;
  undefined8 uStack_968;
  undefined8 uStack_960;
  longlong *plStack_958;
  undefined4 *puStack_950;
  undefined8 uStack_948;
  uint **ppuStack_940;
  uint uStack_908;
  uint uStack_904;
  longlong lStack_900;
  uint *puStack_8f8;
  undefined4 auStack_8b8 [2];
  longlong alStack_8b0 [11];
  char acStack_858 [1023];
  undefined1 uStack_459;
  undefined1 auStack_458 [1024];
  ulonglong uStack_58;
  uint *puVar9;
  
  uStack_948 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_9b8;
  puVar12 = (uint *)0x0;
  uStack_988 = 0;
  ppuStack_998 = (undefined8 **)_guard_check_icall;
  puStack_978 = param_2;
  uStack_968 = param_4;
  uStack_960 = param_3;
  FUN_141228d34(&uStack_908,0x18,3,&UNK_140581cf0);
  (**(code **)(*param_1 + 0x10))(param_1,&uStack_908,3,0);
  auStack_980[0] = 0;
  acStack_984[0] = '\0';
  acStack_984[1] = '\0';
  acStack_984[2] = '\0';
  acStack_984[3] = '\0';
  uVar1 = *param_5;
  puVar20 = &uStack_904;
  puVar13 = puVar12;
  do {
    puVar4 = puVar12;
    if (uVar1 != 0) {
      puVar9 = puVar12;
      do {
        puVar4 = (uint *)((longlong)puVar9 * 0x20 + *(longlong *)(param_5 + 2));
        if ((*puVar20 == puVar4[1]) && (((*puVar4 ^ puVar20[-1]) & 0xf000000) == 0)) break;
        uVar8 = (int)puVar9 + 1;
        puVar9 = (uint *)(ulonglong)uVar8;
        puVar4 = puVar12;
      } while (uVar8 < uVar1);
    }
    iVar11 = (int)puVar13;
    if (iVar11 == 0) {
      lVar16 = (ulonglong)(*puVar4 & 0xffffff) *
               *(longlong *)(&UNK_142752120 + (ulonglong)(*puVar4 >> 0x18 & 0xf) * 8);
      pcVar7 = acStack_858;
LAB_1418048cc:
      FUN_14124e060(pcVar7,*(undefined8 *)(puVar4 + 6),lVar16);
    }
    else {
      if (iVar11 == 1) {
        lVar16 = (ulonglong)(*puVar4 & 0xffffff) *
                 *(longlong *)(&UNK_142752120 + (ulonglong)(*puVar4 >> 0x18 & 0xf) * 8);
        pcVar7 = (char *)auStack_980;
        goto LAB_1418048cc;
      }
      if (iVar11 == 2) {
        lVar16 = (ulonglong)(*puVar4 & 0xffffff) *
                 *(longlong *)(&UNK_142752120 + (ulonglong)(*puVar4 >> 0x18 & 0xf) * 8);
        pcVar7 = acStack_984;
        goto LAB_1418048cc;
      }
    }
    puVar13 = (uint *)(ulonglong)(iVar11 + 1U);
    puVar20 = puVar20 + 6;
    if (2 < iVar11 + 1U) {
      piVar5 = (int *)FUN_140172990();
      puVar20 = puStack_978;
      if (*piVar5 != 0) {
        piVar5 = (int *)FUN_140172990();
        puVar6 = (undefined8 *)SteamInternal_ContextInit(0x142c7e570);
        cVar3 = (**(code **)(*(longlong *)*puVar6 + 0x110))();
        if ((cVar3 != '\0') ||
           (puVar14 = &UNK_14200d174, *(int *)(&UNK_1420deef0 + (longlong)*piVar5 * 0x28) != 0)) {
          puVar14 = &UNK_1420dec90;
        }
        piVar5 = (int *)FUN_140172990();
        lVar16 = FUN_1417ea330();
        cVar3 = func_0x0001417ea420(lVar16 + 8,0x30);
        if ((cVar3 != '\x01') ||
           (puVar15 = *(undefined **)(&UNK_1420deed8 + (longlong)*piVar5 * 0x28),
           puVar15 == &UNK_1420019b7)) {
          puVar15 = *(undefined **)(&UNK_1420deed0 + (longlong)*piVar5 * 0x28);
        }
        piVar5 = (int *)FUN_140172990();
        lVar16 = (longlong)*piVar5 * 0x28;
        if ((int)*(undefined8 *)(&UNK_1420deee8 + lVar16) == 0) {
          puVar17 = &UNK_1420dec98;
          if (*(int *)(&UNK_1420deef4 + lVar16) != 0) {
            puVar17 = &UNK_1420dec48;
          }
        }
        else {
          puVar17 = &UNK_1420dec98;
          if (*(int *)(&UNK_1420deef4 + lVar16) != 0) {
            puVar17 = &UNK_1420dec48;
          }
          FUN_14012e560(auStack_458,&UNK_1420dec50,puVar17);
          puVar17 = auStack_458;
        }
        ppuStack_998 = (undefined8 **)puVar15;
        puStack_990 = puVar14;
        FUN_14015d3b0(acStack_858,0x400,&UNK_1420860d8,puVar17);
      }
      uStack_459 = 0;
      lVar16 = -1;
      do {
        lVar10 = lVar16;
        lVar16 = lVar10 + 1;
      } while (acStack_858[lVar10 + 1] != '\0');
      ppuStack_940 = &puStack_978;
      plStack_958 = &lStack_970;
      if ((int)uStack_908 < 0) {
        uStack_988 = 1;
        puStack_8f8 = puVar12;
      }
      else {
        uStack_988 = 2;
      }
      if ((uStack_988 & 2) != 0) {
        uStack_988 = uStack_988 & 0xfffffffd;
      }
      if ((uStack_988 & 1) != 0) {
        uStack_988 = uStack_988 & 0xfffffffe;
      }
      lStack_970 = lStack_900;
      uStack_908 = (uStack_908 >> 0x18 & 0xf) << 0x18 | (int)lVar10 + 2U;
      ppuStack_998 = (undefined8 **)_guard_check_icall;
      puStack_978 = puStack_8f8;
      FUN_141228d34(auStack_8b8,0x20,3,&UNK_1405bbb80);
      plVar18 = alStack_8b0;
      plVar19 = &lStack_900;
      do {
        iVar11 = (int)puVar12;
        if (iVar11 == 0) {
          uVar2 = *(undefined4 *)((longlong)plVar19 + -4);
          lVar16 = *plVar19;
          lVar10 = plVar19[1];
          *(int *)(plVar18 + -1) = (int)plVar19[-1];
          *(undefined4 *)((longlong)plVar18 + -4) = uVar2;
          *plVar18 = lVar16;
          plVar18[1] = lVar10;
          plVar18[2] = (longlong)acStack_858;
        }
        else if (iVar11 == 1) {
          uVar2 = *(undefined4 *)((longlong)plVar19 + -4);
          lVar16 = *plVar19;
          lVar10 = plVar19[1];
          *(int *)(plVar18 + -1) = (int)plVar19[-1];
          *(undefined4 *)((longlong)plVar18 + -4) = uVar2;
          *plVar18 = lVar16;
          plVar18[1] = lVar10;
          plVar18[2] = (longlong)auStack_980;
        }
        else if (iVar11 == 2) {
          uVar2 = *(undefined4 *)((longlong)plVar19 + -4);
          lVar16 = *plVar19;
          lVar10 = plVar19[1];
          *(int *)(plVar18 + -1) = (int)plVar19[-1];
          *(undefined4 *)((longlong)plVar18 + -4) = uVar2;
          *plVar18 = lVar16;
          plVar18[1] = lVar10;
          plVar18[2] = (longlong)acStack_984;
        }
        puVar12 = (uint *)(ulonglong)(iVar11 + 1U);
        plVar18 = plVar18 + 4;
        plVar19 = plVar19 + 3;
      } while (iVar11 + 1U < 3);
      plStack_958 = (longlong *)CONCAT44(plStack_958._4_4_,3);
      ppuStack_998 = &plStack_958;
      puStack_950 = auStack_8b8;
      FUN_140188990(param_1,puVar20,uStack_960,uStack_968);
      FUN_141228da4(auStack_8b8,0x20,3,_guard_check_icall);
      FUN_141228da4(&uStack_908,0x18,3,_guard_check_icall);
      FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_9b8);
      return;
    }
  } while( true );
}

