
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_1419b2f90(longlong param_1)

{
  int *piVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined ***pppuVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  undefined8 uVar11;
  longlong lVar12;
  uint *puVar13;
  int iVar14;
  ulonglong uVar15;
  undefined1 auStack_168 [32];
  undefined **ppuStack_148;
  undefined *puStack_140;
  longlong lStack_138;
  undefined **ppuStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  longlong lStack_f0;
  undefined **ppuStack_c0;
  undefined2 auStack_b8 [4];
  longlong lStack_b0;
  undefined4 uStack_74;
  undefined *puStack_70;
  undefined *apuStack_60 [3];
  undefined4 uStack_48;
  undefined ***pppuStack_40;
  undefined8 uStack_38;
  undefined **ppuStack_30;
  undefined ***pppuStack_28;
  undefined *puStack_20;
  uint *puStack_18;
  
  apuStack_60[0] = (undefined *)0x1419b2f9e;
  puVar13 = (uint *)FUN_141897bd0();
  if ((int)puVar13 != 0) {
    return puVar13;
  }
  apuStack_60[0] = (undefined *)0x1419b2fab;
  puVar13 = (uint *)FUN_14000f740();
  if (puVar13[2] - 2 < 2) {
    return puVar13;
  }
  apuStack_60[0] = (undefined *)0x1419b2fbf;
  puVar13 = (uint *)FUN_14000f740();
  if (puVar13[2] < 2) {
    return puVar13;
  }
  if (*(longlong *)(param_1 + 0x28) != 0) {
    apuStack_60[0] = (undefined *)0x1419b2fd7;
    puVar13 = (uint *)FUN_1419fb990();
    if ((char)puVar13 != '\0') {
      return puVar13;
    }
  }
  puVar13 = (uint *)(longlong)*(int *)(param_1 + 0x20);
  switch(*(int *)(param_1 + 0x20)) {
  case 0:
    apuStack_60[0] = &UNK_1419b3009;
    puVar13 = (uint *)FUN_14000f740();
    if (puVar13[2] == 4) {
      apuStack_60[0] = &UNK_1419b3018;
      plVar10 = (longlong *)FUN_14000f740();
      ppuStack_30 = (undefined **)0x141d16d3a;
      FUN_141d0f360();
      ppuStack_30 = (undefined **)0x141d16d42;
      FUN_141d0f2d0(plVar10);
      piVar1 = (int *)(*plVar10 + 0x1c0);
      ppuStack_30 = (undefined **)0x141d16d56;
      FUN_1416291f0(*plVar10,0xffffffff,piVar1);
      iVar14 = *piVar1;
      *(uint *)(plVar10 + 1) = 3 - (uint)(iVar14 != 0);
      return (uint *)(ulonglong)(uint)-iVar14;
    }
    break;
  case 1:
    uStack_100 = 0xfffffffffffffffe;
    puStack_18 = (uint *)(_DAT_142c03448 ^ (ulonglong)auStack_168);
    if ((*(longlong **)(param_1 + 0x58) == (longlong *)0x0) ||
       (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x58) + 0x48))(), cVar4 == '\0')) {
      *(undefined4 *)(param_1 + 0x20) = 0xd;
    }
    else {
      lVar12 = FUN_14000f740();
      if (*(int *)(lVar12 + 8) == 4) {
        plVar10 = (longlong *)FUN_14000f740();
        FUN_141d0f360(plVar10);
        FUN_141d0f2d0(plVar10);
        piVar1 = (int *)(*plVar10 + 0x1c0);
        FUN_1416291f0(*plVar10,0xffffffff,piVar1);
        *(uint *)(plVar10 + 1) = 3 - (uint)(*piVar1 != 0);
      }
      FUN_140016630(auStack_b8);
      puStack_20 = (undefined *)0x1;
      auStack_b8[0] = 1;
      lStack_b0 = _DAT_142c0a268;
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar12 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        lStack_b0 = (ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xa0e + lVar12) + lVar12
        ;
      }
      uStack_74 = 0x50a;
      puStack_140 = &UNK_1426a79e0;
      ppuStack_108 = &puStack_140;
      ppuStack_148 = &puStack_140;
      lStack_138 = param_1;
      FUN_140010830(apuStack_60,&puStack_140);
      if (ppuStack_108 != (undefined **)0x0) {
        (**(code **)(*ppuStack_108 + 0x20))
                  (ppuStack_108,
                   CONCAT71((int7)((ulonglong)&puStack_140 >> 8),ppuStack_108 != &puStack_140));
      }
      lVar12 = FUN_14000f0b0();
      lVar12 = *(longlong *)(lVar12 + 0x48);
      puStack_f8 = &UNK_1426a7a18;
      ppuStack_c0 = &puStack_f8;
      lStack_f0 = lVar12;
      uVar11 = FUN_14000f0b0();
      FUN_140032e70(uVar11,&UNK_142093d50,auStack_b8,&puStack_f8);
      lVar12 = *(longlong *)(lVar12 + 0x50);
      if (lVar12 != 0) {
        LOCK();
        *(undefined4 *)(lVar12 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar12 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar12 + 8) + 0x20),0xffffffff);
      }
      if (pppuStack_28 != (undefined ***)0x0) {
        (**(code **)((longlong)*pppuStack_28 + 0x20))
                  (pppuStack_28,
                   CONCAT71((int7)((ulonglong)apuStack_60 >> 8),
                            pppuStack_28 != (undefined ***)apuStack_60));
      }
    }
    puVar13 = (uint *)FUN_1412286e0((ulonglong)puStack_18 ^ (ulonglong)auStack_168);
    return puVar13;
  case 2:
    lVar12 = *(longlong *)(param_1 + 0x28);
    if (lVar12 != 0) {
      if (*(longlong *)(lVar12 + 0x1b8) != 0) {
        apuStack_60[0] = &UNK_1419b306c;
        puVar13 = (uint *)FUN_141aac970(*(longlong *)(lVar12 + 0x1b8),
                                        *(undefined8 *)(param_1 + 0x58),
                                        *(undefined8 *)(param_1 + 0x60),
                                        *(undefined8 *)(param_1 + 0x50));
        lVar12 = *(longlong *)(param_1 + 0x28);
      }
      lVar2 = *(longlong *)(lVar12 + 0x1b0);
      if ((lVar2 != 0) && (*(int *)(lVar2 + 0x1c8) != 1)) {
        apuStack_60[0] = &UNK_1419b309a;
        puVar13 = (uint *)FUN_141697f90(lVar2,0x50a,0);
        if (*(longlong *)(lVar12 + 0x1b8) != 0) {
          apuStack_60[0] = &UNK_1419b30af;
          puVar13 = (uint *)FUN_141aac670();
          *(undefined4 *)(param_1 + 0x20) = 0;
          return puVar13;
        }
      }
    }
    goto code_r0x0001419b3347;
  case 3:
    break;
  case 4:
    cVar4 = '\x01';
    goto FUN_1419b2e10;
  case 5:
    cVar4 = '\0';
FUN_1419b2e10:
    if (*(longlong *)(param_1 + 0x28) == 0) {
      *(undefined4 *)(param_1 + 0x20) = 0xd;
      return puVar13;
    }
    if (cVar4 != '\0') {
      apuStack_60[0] = &UNK_1419b2e47;
      puVar13 = (uint *)FUN_141946b40(*(undefined8 *)(param_1 + 0x58));
      if ((char)puVar13 == '\0') {
        *(undefined4 *)(param_1 + 0x20) = 0;
        return puVar13;
      }
    }
    apuStack_60[0] = &UNK_1419b2e6b;
    FUN_1419fb830(*(undefined8 *)(param_1 + 0x28));
    lVar12 = *(longlong *)(param_1 + 0x28);
    apuStack_60[0] = &UNK_1419b2e77;
    uVar6 = func_0x0001419fba60();
    if (*(longlong *)(lVar12 + 0x1b8) == 0) {
      iVar14 = 0;
    }
    else {
      apuStack_60[0] = &UNK_1419b2e88;
      lVar12 = FUN_140685840();
      iVar14 = *(int *)(lVar12 + 0x39b4);
    }
    puStack_18 = (uint *)CONCAT71(puStack_18._1_7_,cVar4);
    puStack_20 = (undefined *)((ulonglong)puStack_20 & 0xffffffffffffff00);
    pppuStack_28 = (undefined ***)0x0;
    ppuStack_30 = (undefined **)CONCAT44(ppuStack_30._4_4_,iVar14);
    uStack_38 = CONCAT71(uStack_38._1_7_,iVar14 != 0);
    apuStack_60[0] = &UNK_1419b2ec6;
    puVar13 = (uint *)FUN_141942210(*(undefined8 *)(param_1 + 0x58),*(undefined8 *)(param_1 + 0x50),
                                    *(undefined8 *)(param_1 + 0x60),uVar6);
    *(undefined4 *)(param_1 + 0x20) = 0xd;
    return puVar13;
  case 6:
    if (*(longlong *)(param_1 + 0x28) != 0) {
      apuStack_60[0] = &UNK_1419b3320;
      puVar13 = (uint *)FUN_1419fb830();
    }
    *(undefined4 *)(param_1 + 0x20) = 1;
    return puVar13;
  case 7:
    puVar13 = (uint *)0x0;
    if (*(longlong *)(param_1 + 0x28) != 0) {
      if (*(longlong *)(*(longlong *)(param_1 + 0x28) + 0x1b8) != 0) {
        apuStack_60[0] = &UNK_1419b30dd;
        FUN_140685840();
      }
      apuStack_60[0] = &UNK_1419b30f8;
      uVar7 = FUN_141797c80(*(undefined8 *)(*(longlong *)(param_1 + 0x58) + 0x18));
      puStack_20 = &stack0x00000010;
      pppuStack_28 = (undefined ***)((ulonglong)uVar7 << 0x20);
      uStack_38 = 0x21c000003c0;
      puStack_18 = (uint *)CONCAT44(puStack_18._4_4_,0xb);
      apuStack_60[0] = &UNK_1419b3130;
      FUN_14162dbb0(&uStack_38);
      puVar13 = *(uint **)(param_1 + 0x28);
      lVar12 = *(longlong *)(puVar13 + 0x6e);
      if (lVar12 != 0) {
        apuStack_60[0] = &UNK_1419b315a;
        FUN_141aac970(lVar12,*(undefined8 *)(lVar12 + 0x310),*(undefined8 *)(lVar12 + 0x318),
                      *(undefined8 *)(lVar12 + 0x308));
        puVar13 = *(uint **)(param_1 + 0x28);
      }
      plVar10 = *(longlong **)(puVar13 + 0x6e);
      if (plVar10 != (longlong *)0x0) {
        apuStack_60[0] = &UNK_1419b3179;
        puVar13 = (uint *)(**(code **)(*plVar10 + 0x238))(plVar10,0);
        *(undefined4 *)(param_1 + 0x20) = 2;
        return puVar13;
      }
code_r0x0001419b327a:
      *(undefined4 *)(param_1 + 0x20) = 2;
      return puVar13;
    }
    break;
  case 8:
    if (*(longlong *)(param_1 + 0x28) != 0) {
      apuStack_60[0] = &UNK_1419b31a7;
      uVar7 = func_0x0001419fba60();
      puStack_20 = &stack0x00000010;
      pppuStack_28 = (undefined ***)0x3c0000000c;
      uStack_38 = 0x21c000003c0;
      puStack_18 = (uint *)CONCAT44(puStack_18._4_4_,0xb);
      apuStack_60[0] = &UNK_1419b31e9;
      puVar13 = (uint *)FUN_14162dbb0(&uStack_38);
      lVar12 = *(longlong *)(param_1 + 0x28);
      lVar2 = *(longlong *)(lVar12 + 0x1b8);
      if ((lVar2 != 0) && (lVar3 = *(longlong *)(lVar2 + 0x248), lVar3 != 0)) {
        uVar5 = 0xc;
        if ((0xb < uVar7) && (uVar5 = uVar7, 0x3c < uVar7)) {
          uVar5 = 0x3c;
        }
        if (uVar5 <= *(uint *)(lVar3 + 0x230)) {
          uVar5 = *(uint *)(lVar3 + 0x230);
        }
        uVar7 = *(uint *)(lVar3 + 0x234);
        if (uVar5 <= *(uint *)(lVar3 + 0x234)) {
          uVar7 = uVar5;
        }
        *(uint *)(lVar3 + 0x238) = uVar7;
        apuStack_60[0] = &UNK_1419b3238;
        FUN_141a84e40(lVar3);
        apuStack_60[0] = &UNK_1419b3255;
        puVar13 = (uint *)FUN_141aac970(lVar2,*(undefined8 *)(lVar2 + 0x310),
                                        *(undefined8 *)(lVar2 + 0x318),
                                        *(undefined8 *)(lVar2 + 0x308));
        lVar12 = *(longlong *)(param_1 + 0x28);
      }
      plVar10 = *(longlong **)(lVar12 + 0x1b8);
      if (plVar10 != (longlong *)0x0) {
        apuStack_60[0] = &UNK_1419b327a;
        puVar13 = (uint *)(**(code **)(*plVar10 + 0x238))(plVar10,0);
      }
      goto code_r0x0001419b327a;
    }
    break;
  case 9:
    uStack_38 = 0xfffffffffffffffe;
    if (*(longlong *)(param_1 + 0x28) != 0) {
      uVar11 = *(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 0x58) + 0x18) + 0xc0);
      puStack_20 = &UNK_14258c038;
      puStack_18 = (uint *)0x0;
      if (_DAT_142e9a6ec != 0) {
        puStack_70 = &UNK_1419b0cff;
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_18 = (uint *)0x0;
      }
      else {
        puStack_70 = &UNK_1419b0d22;
        puStack_18 = (uint *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        puStack_70 = &UNK_1419b0d3c;
        LeaveCriticalSection(0x142e9a720);
      }
      puStack_70 = &UNK_1419b0d4d;
      FUN_1417b6b40(uVar11,&puStack_20,1);
      ppuStack_30 = (undefined **)&UNK_14258c038;
      pppuStack_28 = (undefined ***)0x0;
      if (_DAT_142e9a6ec != 0) {
        puStack_70 = &UNK_1419b0d6d;
        EnterCriticalSection(0x142e9a720);
      }
      pppuVar8 = (undefined ***)0x0;
      if (_DAT_1434c86a0 != _DAT_1434c8698) {
        puStack_70 = &UNK_1419b0d8e;
        pppuVar8 = (undefined ***)FUN_140011170(0x1434c8668);
      }
      pppuStack_28 = pppuVar8;
      if (_DAT_142e9a6ec != 0) {
        puStack_70 = &UNK_1419b0da9;
        LeaveCriticalSection(0x142e9a720);
      }
      uVar7 = 0x14000;
      if (pppuStack_28 == (undefined ***)0x0) {
        uVar15 = 0x14000;
      }
      else {
        uVar15 = (ulonglong)*(uint *)pppuStack_28;
      }
      pppuStack_40 = &ppuStack_30;
      if (*(longlong *)(_DAT_1434c8630 + uVar15 * 2) == 0) {
        pppuStack_40 = (undefined ***)0x0;
      }
      uStack_48 = 0x50a;
      puStack_70 = &UNK_1419b0df1;
      plVar10 = (longlong *)FUN_141902490(&puStack_20,pppuStack_40,_DAT_142c0a268);
      if (plVar10 != (longlong *)0x0) {
        puStack_70 = &UNK_1419b0dff;
        (**(code **)(*plVar10 + 0x48))(plVar10);
      }
      *(undefined4 *)(param_1 + 0x20) = 2;
      ppuStack_30 = (undefined **)&UNK_14258c038;
      if ((pppuStack_28 != (undefined ***)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = &UNK_1419b0e35;
          EnterCriticalSection(0x142e9a720);
        }
        if (pppuStack_28 == (undefined ***)0x0) {
          uVar5 = 0x14000;
        }
        else {
          uVar5 = *(uint *)pppuStack_28;
        }
        puStack_70 = &UNK_1419b0e51;
        FUN_140015010(0x1434c8620,uVar5);
        puStack_70 = &UNK_1419b0e62;
        FUN_140015180(0x1434c8668,pppuStack_28);
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = &UNK_1419b0e78;
          LeaveCriticalSection(0x142e9a720);
        }
      }
      pppuStack_28 = (undefined ***)0x0;
      puStack_20 = &UNK_14258c038;
      puVar13 = puStack_18;
      if ((puStack_18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = &UNK_1419b0eac;
          EnterCriticalSection(0x142e9a720);
        }
        if (puStack_18 != (uint *)0x0) {
          uVar7 = *puStack_18;
        }
        puStack_70 = &UNK_1419b0ec6;
        FUN_140015010(0x1434c8620,uVar7);
        puStack_70 = &UNK_1419b0ed7;
        puVar13 = (uint *)FUN_140015180(0x1434c8668,puStack_18);
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = &UNK_1419b0eed;
          puVar13 = (uint *)LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    return puVar13;
  case 10:
    pppuStack_28 = (undefined ***)0xfffffffffffffffe;
    puStack_20 = &UNK_14258bfa8;
    puStack_18 = (uint *)0x0;
    if (_DAT_142e9a6ec != 0) {
      apuStack_60[0] = &UNK_1419b19a9;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_18 = (uint *)0x0;
    }
    else {
      apuStack_60[0] = &UNK_1419b19cc;
      puStack_18 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      apuStack_60[0] = &UNK_1419b19e6;
      LeaveCriticalSection(0x142e9a720);
    }
    apuStack_60[0] = &UNK_1419b19f5;
    FUN_1419523f0(*(undefined8 *)(param_1 + 0x58),&puStack_20);
    puVar13 = _DAT_1434c8630;
    uVar7 = 0x14000;
    if (puStack_18 == (uint *)0x0) {
      uVar5 = 0x14000;
    }
    else {
      uVar5 = *puStack_18;
    }
    if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar5 * 2) == 0) {
      *(undefined4 *)(param_1 + 0x20) = 0;
    }
    else {
      if (*(longlong *)(param_1 + 0x28) != 0) {
        apuStack_60[0] = &UNK_1419b1a30;
        FUN_1419fb830();
      }
      apuStack_60[0] = &UNK_1419b1a79;
      plVar10 = (longlong *)FUN_141902b50(&puStack_20);
      puVar13 = (uint *)0x0;
      if (plVar10 != (longlong *)0x0) {
        apuStack_60[0] = &UNK_1419b1a8a;
        puVar13 = (uint *)(**(code **)(*plVar10 + 0x48))(plVar10);
        if ((char)puVar13 != '\0') {
          *(longlong **)(param_1 + 0x50) = plVar10;
          apuStack_60[0] = &UNK_1419b1a9a;
          FUN_1419b1360(param_1);
          puVar13 = *(uint **)(param_1 + 0x28);
          if (*(longlong *)(puVar13 + 0x6e) != 0) {
            apuStack_60[0] = &UNK_1419b1abb;
            puVar13 = (uint *)FUN_141aac970(*(longlong *)(puVar13 + 0x6e),
                                            *(undefined8 *)(param_1 + 0x58),
                                            *(undefined8 *)(param_1 + 0x60),
                                            *(undefined8 *)(param_1 + 0x50));
          }
          *(undefined4 *)(param_1 + 0x20) = 2;
          goto code_r0x0001419b1ad0;
        }
      }
      *(undefined4 *)(param_1 + 0x20) = 0xd;
    }
code_r0x0001419b1ad0:
    puStack_20 = &UNK_14258bfa8;
    if ((puStack_18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        apuStack_60[0] = &UNK_1419b1afa;
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_18 != (uint *)0x0) {
        uVar7 = *puStack_18;
      }
      apuStack_60[0] = &UNK_1419b1b14;
      FUN_140015010(0x1434c8620,uVar7);
      apuStack_60[0] = &UNK_1419b1b25;
      puVar13 = (uint *)FUN_140015180(0x1434c8668,puStack_18);
      if (_DAT_142e9a6ec != 0) {
        apuStack_60[0] = &UNK_1419b1b3b;
        puVar13 = (uint *)LeaveCriticalSection(0x142e9a720);
      }
    }
    return puVar13;
  case 0xb:
    pppuStack_28 = (undefined ***)0xfffffffffffffffe;
    puStack_20 = &UNK_142578a30;
    puStack_18 = (uint *)0x0;
    if (_DAT_142e9a6ec != 0) {
      apuStack_60[0] = &UNK_1419b116a;
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_18 = (uint *)0x0;
    }
    else {
      apuStack_60[0] = &UNK_1419b118d;
      puStack_18 = (uint *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      apuStack_60[0] = &UNK_1419b11a7;
      LeaveCriticalSection(0x142e9a720);
    }
    uVar7 = 0x14000;
    if (*(longlong **)(param_1 + 0x60) != (longlong *)0x0) {
      apuStack_60[0] = &UNK_1419b11bc;
      cVar4 = (**(code **)(**(longlong **)(param_1 + 0x60) + 0x48))();
      if (cVar4 != '\0') {
        if (_DAT_142e9a6ec != 0) {
          apuStack_60[0] = &UNK_1419b11d6;
          EnterCriticalSection(0x142e9a720);
        }
        uVar11 = *(undefined8 *)(param_1 + 0x60);
        if (puStack_18 == (uint *)0x0) {
          uVar5 = 0x14000;
        }
        else {
          uVar5 = *puStack_18;
        }
        apuStack_60[0] = &UNK_1419b11f9;
        puVar9 = (undefined8 *)FUN_140011050(0x1434c8620,uVar5,1);
        if (puVar9 != (undefined8 *)0x0) {
          *puVar9 = uVar11;
        }
        if (_DAT_142e9a6ec != 0) {
          apuStack_60[0] = &UNK_1419b1217;
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    apuStack_60[0] = &UNK_1419b121f;
    FUN_1419b1360(param_1);
    if (*(longlong *)(param_1 + 0x28) != 0) {
      apuStack_60[0] = &UNK_1419b122d;
      FUN_1419fb830();
    }
    if (puStack_18 == (uint *)0x0) {
      uVar15 = 0x14000;
    }
    else {
      uVar15 = (ulonglong)*puStack_18;
    }
    ppuStack_30 = &puStack_20;
    if (*(longlong *)(_DAT_1434c8630 + uVar15 * 2) == 0) {
      ppuStack_30 = (undefined **)0x0;
    }
    uStack_38 = CONCAT44(uStack_38._4_4_,0x50a);
    apuStack_60[0] = &UNK_1419b12a9;
    plVar10 = (longlong *)FUN_141947070(param_1 + 0x68);
    if (plVar10 != (longlong *)0x0) {
      apuStack_60[0] = &UNK_1419b12ba;
      cVar4 = (**(code **)(*plVar10 + 0x48))(plVar10);
      if (cVar4 != '\0') {
        *(longlong **)(param_1 + 0x60) = plVar10;
      }
    }
    *(undefined4 *)(param_1 + 0x20) = 2;
    puStack_20 = &UNK_142578a30;
    puVar13 = puStack_18;
    if ((puStack_18 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        apuStack_60[0] = &UNK_1419b12f8;
        EnterCriticalSection(0x142e9a720);
      }
      if (puStack_18 != (uint *)0x0) {
        uVar7 = *puStack_18;
      }
      apuStack_60[0] = &UNK_1419b1312;
      FUN_140015010(0x1434c8620,uVar7);
      apuStack_60[0] = &UNK_1419b1323;
      puVar13 = (uint *)FUN_140015180(0x1434c8668,puStack_18);
      if (_DAT_142e9a6ec != 0) {
        apuStack_60[0] = &UNK_1419b1339;
        puVar13 = (uint *)LeaveCriticalSection(0x142e9a720);
      }
    }
    return puVar13;
  case 0xc:
    if (*(longlong *)(param_1 + 0x28) != 0) {
      *(uint **)(param_1 + 0x60) = *(uint **)(param_1 + 0x90);
      *(undefined4 *)(param_1 + 0x20) = 2;
      return *(uint **)(param_1 + 0x90);
    }
    break;
  case 0xd:
    apuStack_60[0] = &UNK_1419b3347;
    puVar13 = (uint *)FUN_1400eca90(**(longlong **)(param_1 + 0x18) + 0x10,3);
code_r0x0001419b3347:
    *(undefined4 *)(param_1 + 0x20) = 0;
    break;
  default:
    goto LAB_1419b3353;
  }
LAB_1419b3353:
  return puVar13;
}

