
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141c5b380(longlong param_1,longlong param_2,longlong param_3)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 uVar3;
  char cVar4;
  uint uVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  undefined7 uVar10;
  longlong *plVar11;
  uint *puVar12;
  undefined4 auStackX_10 [2];
  undefined *puStack_d8;
  uint *puStack_d0;
  undefined *puStack_c8;
  undefined4 uStack_c0;
  undefined2 uStack_bc;
  undefined4 uStack_ba;
  undefined1 uStack_b6;
  undefined2 uStack_b4;
  undefined2 uStack_b2;
  undefined1 uStack_b0;
  undefined1 uStack_af;
  undefined1 uStack_ae;
  undefined2 uStack_ac;
  undefined1 uStack_aa;
  undefined8 uStack_a9;
  undefined8 uStack_a1;
  undefined8 uStack_99;
  undefined8 uStack_91;
  undefined8 uStack_89;
  undefined8 uStack_81;
  undefined4 uStack_79;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined8 uStack_64;
  undefined4 uStack_5c;
  undefined2 uStack_58;
  undefined8 uStack_48;
  
  uStack_48 = 0xfffffffffffffffe;
  plVar11 = (longlong *)0x0;
  plVar2 = plVar11;
  if ((*(uint **)(param_2 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar5 = **(uint **)(param_2 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar5 < _DAT_1434c8660)) {
      plVar2 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
    }
  }
  for (; plVar2 != (longlong *)0x0; plVar2 = (longlong *)plVar2[1]) {
    plVar7 = plVar11;
    if ((ushort)(*(ushort *)(*plVar2 + 8) - 1) < 0x1450) {
      plVar7 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(*plVar2 + 8) * 8);
    }
    FUN_141c5b280(plVar7);
  }
  plVar2 = plVar11;
  lVar9 = _DAT_142e98bc8;
  uVar3 = _DAT_142ea6840;
  if ((*(uint **)(param_3 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar5 = **(uint **)(param_3 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar5 < _DAT_1434c8660)) {
      plVar2 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
    }
  }
  do {
    _DAT_142e98bc8 = lVar9;
    _DAT_142ea6840 = uVar3;
    if (plVar2 == (longlong *)0x0) {
      puStack_c8 = &UNK_1425cc498;
      uStack_c0 = *(undefined4 *)(lVar9 + 0x72e0);
      uStack_bc = *(undefined2 *)(lVar9 + 0x72e4);
      auStackX_10[0] = *(undefined4 *)(lVar9 + 0x72e6);
      uStack_b6 = *(undefined1 *)(lVar9 + 0x72ea);
      uStack_b4 = *(undefined2 *)(lVar9 + 0x72ec);
      uStack_b2 = *(undefined2 *)(lVar9 + 0x72ee);
      uStack_b0 = *(undefined1 *)(lVar9 + 0x72f0);
      uStack_af = *(undefined1 *)(lVar9 + 0x72f1);
      uStack_ae = *(undefined1 *)(lVar9 + 0x72f2);
      uStack_ac = *(undefined2 *)(lVar9 + 0x72f4);
      uStack_aa = *(undefined1 *)(lVar9 + 0x72f6);
      uStack_a9 = *(undefined8 *)(lVar9 + 0x72f7);
      uStack_a1 = *(undefined8 *)(lVar9 + 0x72ff);
      uStack_99 = *(undefined8 *)(lVar9 + 0x7307);
      uStack_91 = *(undefined8 *)(lVar9 + 0x730f);
      uStack_89 = *(undefined8 *)(lVar9 + 0x7317);
      uStack_81 = *(undefined8 *)(lVar9 + 0x731f);
      uStack_79 = *(undefined4 *)(lVar9 + 0x7327);
      uStack_74 = *(undefined4 *)(lVar9 + 0x732c);
      uStack_70 = *(undefined4 *)(lVar9 + 0x7330);
      uStack_6c = *(undefined4 *)(lVar9 + 0x7334);
      uStack_68 = *(undefined4 *)(lVar9 + 0x7338);
      uStack_64 = *(undefined8 *)(lVar9 + 0x733c);
      uStack_5c = *(undefined4 *)(lVar9 + 0x7344);
      uStack_58 = *(undefined2 *)(lVar9 + 0x7348);
      uStack_ba = auStackX_10[0];
      FUN_141f18680(uStack_58,auStackX_10);
      FUN_141f0ccd0(uVar3,param_1 + 0x4e0,0);
      FUN_141f0dd20(uVar3,0,1);
      FUN_141f0d9a0(uVar3);
      return;
    }
    plVar7 = plVar11;
    if ((ushort)(*(ushort *)(*plVar2 + 8) - 1) < 0x1450) {
      plVar7 = *(longlong **)(lVar9 + 0x21bdf0 + (ulonglong)*(ushort *)(*plVar2 + 8) * 8);
    }
    plVar8 = (longlong *)plVar7[2];
    if (((plVar8 == (longlong *)0x0) ||
        (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 == '\0')) ||
       ((byte)((char)plVar8[1] - 0xcU) < 3)) {
      puStack_d8 = &UNK_14258c038;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_d0 = (uint *)0x0;
      }
      else {
        puStack_d0 = (uint *)FUN_140011170(0x1434c8668);
      }
      puVar12 = puStack_d0;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      plVar8 = plVar11;
      if (((uint *)plVar7[0x6c] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
        uVar5 = *(uint *)plVar7[0x6c];
        if ((_DAT_1434c8630 != 0) && (uVar5 < _DAT_1434c8660)) {
          plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
        }
      }
      if (puVar12 == (uint *)0x0) {
LAB_141c5b62d:
        uVar5 = 0x14000;
      }
      else {
        if (_DAT_1434c8628 != 0) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar12);
          for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
            lVar1 = *plVar8;
            lVar9 = CONCAT71((int7)((ulonglong)lVar9 >> 8),1);
            plVar6 = (longlong *)FUN_140011050(0x1434c8620,*puVar12,lVar9);
            if (plVar6 != (longlong *)0x0) {
              *plVar6 = lVar1;
            }
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        if (puVar12 == (uint *)0x0) goto LAB_141c5b62d;
        uVar5 = *puVar12;
      }
      if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar5 * 8) != 0) {
        lVar9 = 0;
        FUN_1417b6c60(0,&puStack_d8,0,0,1,0);
        puVar12 = puStack_d0;
      }
      uVar10 = (undefined7)((ulonglong)lVar9 >> 8);
      FUN_141743a10(plVar7);
      FUN_14177be30(plVar7,1);
      FUN_141758b30(plVar7,*(undefined8 *)(_DAT_142e98bc8 + 0x585648),CONCAT71(uVar10,1),0,1);
      puStack_d8 = &UNK_14258c038;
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
      puStack_d0 = (uint *)0x0;
    }
    else {
      FUN_14179efc0(plVar7,1,0);
    }
    plVar7[3] = 0;
    plVar7[4] = 0;
    *(undefined1 *)((longlong)plVar7 + 0xec) = 0;
    plVar8 = plVar11;
    if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar5 = **(uint **)(_DAT_142e98bc8 + 0x40);
      if ((_DAT_1434c8630 != 0) && (uVar5 < _DAT_1434c8660)) {
        plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar5 * 8);
      }
    }
    for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
      if ((longlong *)*plVar8 == plVar7) {
        FUN_1416c75d0(_DAT_142e98bc8,plVar7);
        break;
      }
    }
    plVar2 = (longlong *)plVar2[1];
    lVar9 = _DAT_142e98bc8;
    uVar3 = _DAT_142ea6840;
  } while( true );
}

