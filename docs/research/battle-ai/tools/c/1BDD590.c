
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bdd590(longlong param_1)

{
  char cVar1;
  int iVar2;
  undefined8 uVar3;
  undefined1 *puVar4;
  longlong *plVar5;
  longlong lVar6;
  uint *puVar7;
  undefined8 uVar8;
  longlong *plVar9;
  longlong lVar10;
  uint uVar11;
  int *piVar13;
  undefined8 *puVar14;
  bool bVar15;
  undefined4 extraout_XMM0_Da;
  undefined1 *puStackX_10;
  undefined1 auStack_60 [48];
  undefined *puStack_30;
  undefined8 uStack_28;
  undefined1 *puVar12;
  
  puVar4 = (undefined1 *)0x0;
  if (_DAT_14350a4b8 != (undefined8 *)0x0) {
    piVar13 = (int *)(_DAT_14350a4b8 + 2);
    puVar12 = puVar4;
    puVar14 = _DAT_14350a4b8;
    do {
      if (*piVar13 == 1) {
        uVar8 = *puVar14;
        uVar3 = FUN_14000f410();
        iVar2 = FUN_141ec1f90(uVar3,uVar8);
        if (iVar2 == 0) {
          (**(code **)(*(longlong *)*puVar14 + 0x48))();
        }
        cVar1 = FUN_14168b530(*puVar14);
        if (cVar1 == '\0') {
          *piVar13 = 0;
        }
      }
      else if ((*piVar13 == 3) && (cVar1 = FUN_14168b530(*puVar14), cVar1 == '\0')) {
        *piVar13 = 2;
        (**(code **)(*(longlong *)*puVar14 + 0x50))();
      }
      uVar11 = (int)puVar12 + 1;
      puVar12 = (undefined1 *)(ulonglong)uVar11;
      piVar13 = piVar13 + 1;
      puVar14 = puVar14 + 1;
    } while (uVar11 < 2);
  }
  plVar5 = _DAT_143510118;
  if (_DAT_143510118 != (longlong *)0x0) {
    iVar2 = (int)_DAT_143510118[3];
    if (iVar2 == 0) {
      if (_DAT_143510118[2] == 0xffffffff) {
        if ((char)_DAT_143510118[1] == '\0') {
          iVar2 = FUN_141ede760(*_DAT_143510118);
          if (iVar2 != 0) {
            (**(code **)(*(longlong *)*plVar5 + 0x108))((longlong *)*plVar5,0);
            goto LAB_141bdd7c4;
          }
          goto LAB_141bdd7b6;
        }
      }
      else {
LAB_141bdd7b6:
        if ((char)plVar5[1] == '\0') goto LAB_141bdd7c4;
      }
      FUN_141526240(plVar5);
    }
    else if (iVar2 == 1) {
      if (((*_DAT_143510118 != 0) &&
          (plVar9 = *(longlong **)(*_DAT_143510118 + 0x1a8), plVar9 != (longlong *)0x0)) &&
         (cVar1 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar1 != '\0')) {
        *(undefined8 *)(*plVar5 + 0x1a8) = 0;
        plVar5 = (longlong *)FUN_1400b1bc0();
        lVar10 = *plVar5;
        iVar2 = FUN_141528630(lVar10);
        if (iVar2 != 0) {
          *(undefined4 *)(lVar10 + 0xc) = 1;
        }
        puStackX_10 = auStack_60;
        uStack_28 = 0;
        FUN_141525880(extraout_XMM0_Da,(short)plVar9[1],auStack_60,1);
      }
    }
    else if (iVar2 == 2) {
      if ((*_DAT_143510118 != 0) && (iVar2 = FUN_141ed1040(*_DAT_143510118 + 0xa8), iVar2 == 0)) {
        *(undefined4 *)(plVar5 + 3) = 3;
        (**(code **)(*(longlong *)*plVar5 + 0x108))();
        *(undefined1 *)(plVar5 + 1) = 0;
        if (_DAT_142ea6858 != 0) {
          if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
            iVar2 = FUN_14125eb40();
            puVar4 = (undefined1 *)(longlong)iVar2;
          }
          else {
            QueryPerformanceCounter(&puStackX_10);
            puVar4 = puStackX_10;
          }
        }
        plVar5[2] = (ulonglong)((longlong)puVar4 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18);
      }
    }
    else if (iVar2 == 3) {
      *(undefined4 *)(_DAT_143510118 + 3) = 0;
    }
  }
LAB_141bdd7c4:
  piVar13 = _DAT_142e996f8;
  if ((_DAT_142e996f8[7] != 0 || _DAT_142e996f8[1] != 0) || *_DAT_142e996f8 != 0) {
    if (*_DAT_142e996f8 != 0) {
      FUN_141384d10(_DAT_142e996f8);
    }
    if (_DAT_142e996f0 != (longlong *)0x0) {
      LOCK();
      bVar15 = piVar13[0x11a] == 0;
      if (bVar15) {
        piVar13[0x11a] = 0;
      }
      UNLOCK();
      (**(code **)(*_DAT_142e996f0 + 0x108))(_DAT_142e996f0,bVar15);
    }
    LOCK();
    bVar15 = piVar13[0x11a] == 0;
    if (bVar15) {
      piVar13[0x11a] = 0;
    }
    UNLOCK();
    if (!bVar15) {
      FUN_141efd9e0(piVar13 + 0x108);
      piVar13[0] = 0;
      piVar13[1] = 0;
      if (_DAT_142e996f0 != (longlong *)0x0) {
        (**(code **)(*_DAT_142e996f0 + 0x50))();
      }
      piVar13[1] = 0;
    }
  }
  if (((_DAT_142efd528 < 1) && (_DAT_142efd534 != 0)) &&
     ((FUN_141388740(0x142edbb60), _DAT_142efd53c == 0 && (_DAT_142efd540 == 0)))) {
    FUN_141388240(0x142edbb60);
  }
  if ((*(int *)(_DAT_142e98bc8 + 0x1ed4ac) != 0) && (*(int *)(_DAT_142e98bc8 + 0x1ed4b0) == 0)) {
    lVar6 = FUN_14000f0b0();
    lVar10 = *(longlong *)(lVar6 + 0x40);
    lVar6 = *(longlong *)(lVar6 + 0x30) * 0x10 + lVar10;
    for (; lVar10 != lVar6; lVar10 = lVar10 + 0x10) {
      if ((*(longlong *)(lVar10 + 8) != 0) &&
         (iVar2 = FUN_141f3ae00(*(longlong *)(lVar10 + 8) + 0x71,&UNK_14209fbe8), iVar2 == 0))
      goto FUN_141bdd0b0;
    }
    if (*(int *)(param_1 + 0xbe8) == 0) {
      puVar7 = (uint *)FUN_1400cfca0();
      lVar10 = FUN_1400d4d40();
      if (*(float *)(param_1 + 0xbec) < _DAT_1427aad80) {
        if (((_DAT_142e99460 == 0) || (cVar1 = FUN_141d07be0(), cVar1 == '\0')) &&
           ((*(int *)(lVar10 + 0x24) != 0 || ((puVar7[(ulonglong)*puVar7 + 2] & 0x4000) != 0)))) {
          FUN_1400e9d10();
          *(float *)(param_1 + 0xbec) =
               (float)*(uint *)(_DAT_142e99c98 + 0x1b8) + *(float *)(param_1 + 0xbec);
        }
        else {
          *(undefined4 *)(param_1 + 0xbec) = 0;
        }
      }
      else {
        *(undefined4 *)(param_1 + 0xbec) = 0;
        lVar6 = _DAT_142e98bc8;
        *(undefined4 *)(_DAT_142e98bc8 + 0x1ed4b0) = 1;
        lVar10 = *(longlong *)(param_1 + 0xbe0);
        if (*(int *)(lVar6 + 0x1ed4ac) != 0) {
          *(undefined4 *)(lVar10 + 0x1b0) = 1;
          FUN_14168ac10(lVar10);
          uVar8 = FUN_141be2f00(*(undefined4 *)(lVar10 + 0x1b0));
          FUN_14168ad40(lVar10,0,uVar8);
        }
        FUN_141565f40(_DAT_142e99738 + 0x140,0x14e,0,0,1);
      }
    }
  }
FUN_141bdd0b0:
  if (*(int *)(param_1 + 0xbf8) < 1) {
    puStack_30 = &UNK_141bdd0d4;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd103;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fbd8);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd119;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd143;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fbc0);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd159;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd183;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fba8);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd199;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd1c3;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fc58);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd1d9;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd203;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fc40);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd219;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd243;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fc18);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd259;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd283;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fc00);
        if (iVar2 == 0) goto code_r0x000141bdd2d0;
      }
    }
    puStack_30 = &UNK_141bdd295;
    lVar10 = FUN_14000f0b0();
    if (*(char *)(lVar10 + 0x50) != '\0') {
      plVar9 = *(longlong **)(lVar10 + 0x20);
      plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
      for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
        puStack_30 = &UNK_141bdd2c3;
        iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fcc8);
        if (iVar2 == 0) {
          if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) != 0) goto DAT_141bdd340;
          puStack_30 = &UNK_141bdd307;
          lVar10 = FUN_14000f0b0();
          if (*(char *)(lVar10 + 0x50) == '\0') goto DAT_141bdd340;
          plVar9 = *(longlong **)(lVar10 + 0x20);
          plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
          goto joined_r0x000141bdd31c;
        }
      }
    }
  }
  goto code_r0x000141bdd2d0;
joined_r0x000141bdd31c:
  if (plVar9 == plVar5) goto DAT_141bdd340;
  puStack_30 = &UNK_141bdd333;
  iVar2 = FUN_141f3ae00(*plVar9 + 0x71,&UNK_14209fca8);
  if (iVar2 == 0) goto code_r0x000141bdd2d0;
  plVar9 = plVar9 + 1;
  goto joined_r0x000141bdd31c;
DAT_141bdd340:
  puStack_30 = &UNK_141bdd34a;
  lVar10 = FUN_14000f0b0();
  plVar9 = *(longlong **)(lVar10 + 0x20);
  plVar5 = plVar9 + *(longlong *)(lVar10 + 0x10);
  for (; plVar9 != plVar5; plVar9 = plVar9 + 1) {
    lVar10 = *plVar9;
    puStack_30 = &UNK_141bdd373;
    iVar2 = FUN_141f3ae00(lVar10 + 0x71,&UNK_14209fc90);
    if (iVar2 == 0) goto code_r0x000141bdd382;
  }
  lVar10 = 0;
code_r0x000141bdd382:
  if (*(longlong **)(lVar10 + 0x488) != (longlong *)0x0) {
    puStack_30 = &UNK_141bdd39d;
    cVar1 = (**(code **)(**(longlong **)(lVar10 + 0x488) + 0x48))();
    if (cVar1 != '\0') {
      puStack_30 = &UNK_141bdd3b1;
      cVar1 = FUN_1417a55c0(*(undefined8 *)(lVar10 + 0x488));
      if (cVar1 == '\0') {
        uVar8 = 1;
        goto code_r0x000141bdd2d2;
      }
    }
  }
code_r0x000141bdd2d0:
  uVar8 = 0;
code_r0x000141bdd2d2:
                    /* WARNING: Could not recover jumptable at 0x000141bdd2eb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0xbf0) + 0x108))(*(longlong **)(param_1 + 0xbf0),uVar8);
  return;
}

