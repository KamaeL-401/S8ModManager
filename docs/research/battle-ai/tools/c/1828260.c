
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141828260(longlong param_1)

{
  longlong lVar1;
  uint *puVar2;
  char cVar3;
  undefined2 uVar4;
  uint uVar5;
  int iVar6;
  undefined8 uVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong lVar10;
  undefined8 *puVar11;
  undefined4 uVar12;
  undefined1 auStack_108 [32];
  undefined1 *puStack_e8;
  undefined4 uStack_e0;
  undefined4 uStack_d8;
  undefined8 uStack_c8;
  longlong *plStack_c0;
  longlong alStack_b8 [2];
  undefined1 *puStack_a8;
  undefined1 auStack_a0 [48];
  undefined1 *puStack_70;
  undefined8 uStack_68;
  undefined *puStack_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined8 uStack_48;
  undefined *puStack_40;
  undefined8 uStack_38;
  undefined *puStack_30;
  uint *puStack_28;
  undefined **ppuStack_20;
  ulonglong uStack_18;
  
  lVar10 = *(longlong *)(param_1 + 0x20);
  if ((lVar10 != 0) && (((byte)*(undefined4 *)(lVar10 + 0x40) & 3) == 3)) {
    if (*(longlong *)(lVar10 + 8) != 0) {
      uVar5 = *(uint *)(lVar10 + 0x10);
      if (uVar5 == 0xffffffff) {
        puStack_40 = (undefined *)0x141828298;
        iVar6 = FUN_141ede760();
        uVar5 = (uint)(iVar6 != 0);
        *(uint *)(lVar10 + 0x10) = (uint)(iVar6 != 0);
      }
      if (uVar5 == 0) goto LAB_1418282d8;
    }
    lVar10 = *(longlong *)(param_1 + 0x20);
    if (*(longlong *)(lVar10 + 0x1d8) != 0) {
      puStack_40 = (undefined *)0x1418282bc;
      cVar3 = FUN_141698930();
      if (cVar3 != '\0') {
        return;
      }
      puStack_40 = (undefined *)0x1418282d0;
      cVar3 = FUN_1416989b0(*(undefined8 *)(lVar10 + 0x1d8));
      if (cVar3 != '\0') {
        return;
      }
    }
  }
LAB_1418282d8:
  switch(*(undefined4 *)(param_1 + 0x28)) {
  case 1:
    if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
      puStack_40 = &UNK_141828310;
      FUN_14163a170();
    }
    if (*(longlong *)(param_1 + 0x20) != 0) {
      puStack_40 = &UNK_14182831e;
      FUN_14156a310();
      puStack_40 = &UNK_141828330;
      (**(code **)(**(longlong **)(param_1 + 0x20) + 0x108))(*(longlong **)(param_1 + 0x20),1);
      lVar10 = *(longlong *)(param_1 + 0x20);
      lVar1 = *(longlong *)(lVar10 + 0x1d8);
      if ((lVar1 != 0) && (*(int *)(lVar1 + 0x1c8) != 1)) {
        puStack_40 = &UNK_141828356;
        FUN_141697f90(lVar1,0x55f,0);
        lVar10 = *(longlong *)(param_1 + 0x20);
      }
      if (((byte)(*(byte *)(lVar10 + 0x270) - 1) < 5) &&
         (lVar1 = *(longlong *)(lVar10 + 0x1f0 + (ulonglong)*(byte *)(lVar10 + 0x270) * 8),
         lVar1 != 0)) {
        puStack_40 = &UNK_141828384;
        FUN_14156c1a0(lVar1,*(undefined8 *)(lVar10 + 0x268));
      }
      *(undefined1 *)(lVar10 + 0x270) = 0;
    }
    puStack_40 = &UNK_141828390;
    uVar12 = FUN_1400b1bc0();
    puStack_40 = &UNK_14182839a;
    FUN_141528670(uVar12,0x16);
    uStack_18 = CONCAT71(uStack_18._1_7_,1);
    puStack_40 = &UNK_1418283b4;
    FUN_14168ca70(_DAT_14350a4b8,0,1);
    puStack_40 = &UNK_1418283c3;
    (**(code **)(**(longlong **)(param_1 + 0x20) + 0x238))(*(longlong **)(param_1 + 0x20),0);
    *(undefined4 *)(param_1 + 0x28) = 2;
    return;
  case 2:
    break;
  case 3:
    plVar9 = *(longlong **)(param_1 + 0x20);
    if (plVar9 != (longlong *)0x0) {
      puStack_40 = &UNK_1418283fb;
      (**(code **)(*plVar9 + 0x108))(plVar9,0);
    }
    *(undefined4 *)(param_1 + 0x28) = 4;
    return;
  default:
    return;
  case 5:
    *(undefined4 *)(param_1 + 0x28) = 1;
    return;
  case 6:
    *(undefined4 *)(param_1 + 0x28) = 7;
    return;
  case 7:
    *(undefined4 *)(param_1 + 0x28) = 8;
    return;
  case 8:
    alStack_b8[1] = 0xfffffffffffffffe;
    uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_108;
    if (*(longlong *)(param_1 + 0x20) == 0) {
      *(undefined4 *)(param_1 + 0x28) = 0xb;
    }
    else {
      *(undefined1 *)
       (*(longlong *)
         (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 8) + 4) =
           0x47;
      **(undefined4 **)
        (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 8) =
           *(undefined4 *)(*(longlong *)(param_1 + 0x20) + 0x274);
      alStack_b8[0] = _DAT_142e99460;
      uVar7 = *(undefined8 *)(_DAT_142e98bc8 + 0xe0);
      plVar9 = *(longlong **)(param_1 + 0x20);
      lVar10 = plVar9[0x4e];
      plStack_c0 = alStack_b8;
      puStack_58 = &UNK_142696758;
      uStack_c8._0_4_ = (undefined4)param_1;
      uStack_c8._4_4_ = (undefined4)((ulonglong)param_1 >> 0x20);
      uStack_50 = (undefined4)uStack_c8;
      uStack_4c = uStack_c8._4_4_;
      ppuStack_20 = &puStack_58;
      uStack_48 = plStack_c0;
      if (plVar9 != (longlong *)0x0) {
        uStack_c8 = (undefined *)param_1;
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
      uStack_c8 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        plStack_c0 = (longlong *)0x0;
      }
      else {
        plStack_c0 = (longlong *)FUN_140011170(0x1434c8668);
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      FUN_141766cd0(&uStack_c8,uVar7);
      puStack_a8 = auStack_a0;
      uStack_68 = 0;
      if (ppuStack_20 != (undefined **)0x0) {
        uStack_68 = (**(code **)*ppuStack_20)(ppuStack_20,auStack_a0);
      }
      uStack_d8 = 0;
      uStack_e0 = 2;
      puStack_e8 = auStack_a0;
      FUN_141767520((char)lVar10,uVar7,&uStack_c8);
      uVar5 = *(ushort *)(_DAT_142e98bc8 + 0x5bc8) + 1;
      uVar4 = (undefined2)uVar5;
      if (0xffff < uVar5) {
        uVar4 = 0xffff;
      }
      *(undefined2 *)(_DAT_142e98bc8 + 0x5bc8) = uVar4;
      uVar12 = FUN_1400b1bc0();
      FUN_14150fd70(uVar12,0x23,0x47);
      FUN_1418092a0(*(undefined8 *)(param_1 + 0x18),uVar7,(char)lVar10);
      plVar9 = plStack_c0;
      if ((plStack_c0 != (longlong *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,(int)*plVar9);
        FUN_140015180(0x1434c8668,plVar9);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      if (ppuStack_20 != (undefined **)0x0) {
        (**(code **)(*ppuStack_20 + 0x20))
                  (ppuStack_20,
                   CONCAT71((int7)((ulonglong)&puStack_58 >> 8),ppuStack_20 != &puStack_58));
      }
      *(undefined4 *)(param_1 + 0x28) = 0xb;
    }
    FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_108);
    return;
  case 9:
    *(undefined1 *)(param_1 + 0x2c) = 1;
    puStack_40 = &UNK_141828472;
    FUN_140168a00(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x10,0x18);
    *(undefined4 *)(param_1 + 0x28) = 0;
    return;
  case 10:
    if (((*(longlong *)(param_1 + 0x20) != 0) &&
        (lVar10 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x1d8), lVar10 != 0)) &&
       (*(int *)(lVar10 + 0x1c8) != 0)) {
      puStack_40 = &UNK_1418284a9;
      FUN_141697d10(lVar10,0);
    }
    *(undefined4 *)(param_1 + 0x28) = 0xb;
    return;
  case 0xb:
    puStack_40 = &UNK_1418284d4;
    FUN_140168a00(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x10,3);
    puStack_40 = &UNK_1418284ea;
    (**(code **)(**(longlong **)(_DAT_142e99460 + 0x18) + 0x108))
              (*(longlong **)(_DAT_142e99460 + 0x18),0);
    *(undefined4 *)(param_1 + 0x28) = 0;
    return;
  }
  uStack_38 = 0xfffffffffffffffe;
  lVar10 = *(longlong *)(param_1 + 0x20);
  if (lVar10 != 0) {
    if ((byte)(*(char *)(lVar10 + 0x270) - 1U) < 5) {
      puStack_70 = (undefined1 *)0x141827e59;
      FUN_141720240(&DAT_142c64650);
      puStack_70 = (undefined1 *)0x141827e6a;
      uVar7 = FUN_14171cec0(&DAT_142c64650,0x445d7);
      puStack_40 = (undefined *)((ulonglong)puStack_40 & 0xffffffffffffff00);
      uStack_48._0_4_ = 0x7fffffff;
      puStack_70 = (undefined1 *)0x141827e8b;
      iVar6 = FUN_140016710(uVar7,0x4d0,0x4ac,0);
      plVar9 = *(longlong **)(param_1 + 0x20);
      if (iVar6 == 0) {
        if (((byte)(*(byte *)(plVar9 + 0x4e) - 1) < 5) &&
           (plVar9[(ulonglong)*(byte *)(plVar9 + 0x4e) + 0x3e] != 0)) {
          puStack_30 = &UNK_141569303;
          FUN_14156c1a0(plVar9[(ulonglong)*(byte *)(plVar9 + 0x4e) + 0x3e],plVar9[0x4d]);
        }
        *(undefined1 *)(plVar9 + 0x4e) = 0;
        return;
      }
      lVar10 = plVar9[0x3b];
      if ((lVar10 != 0) && (*(int *)(lVar10 + 0x1c8) != 0)) {
        puStack_70 = (undefined1 *)0x141827ec9;
        FUN_141697d10(lVar10,0);
        plVar9 = *(longlong **)(param_1 + 0x20);
      }
      puStack_70 = (undefined1 *)0x141827ed6;
      (**(code **)(*plVar9 + 0x240))();
      *(undefined4 *)(param_1 + 0x28) = 8;
      lVar10 = *(longlong *)(param_1 + 0x20);
    }
    if (lVar10 != 0) {
      if (*(char *)(lVar10 + 0x278) != '\0') {
        *(undefined1 *)(lVar10 + 0x278) = 0;
        lVar10 = *(longlong *)(*(longlong *)(param_1 + 0x20) + 0x1d8);
        if ((lVar10 != 0) && (*(int *)(lVar10 + 0x1c8) != 0)) {
          puStack_70 = &LAB_141827f1a;
          FUN_141697d10(lVar10,0);
        }
        *(undefined4 *)(param_1 + 0x28) = 9;
        return;
      }
      if (*(char *)(lVar10 + 0x279) != '\0') {
        *(undefined1 *)(lVar10 + 0x279) = 0;
        plVar9 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        puStack_30 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = &LAB_141827f78;
          EnterCriticalSection(0x142e9a720);
        }
        puVar11 = (undefined8 *)0x0;
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_28 = (uint *)0x0;
        }
        else {
          puStack_70 = (undefined1 *)0x141827f9f;
          puStack_28 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar2 = puStack_28;
        if (_DAT_142e9a6ec != 0) {
          puStack_70 = (undefined1 *)0x141827fbc;
          LeaveCriticalSection(0x142e9a720);
        }
        if (plVar9 != (longlong *)0x0) {
          puStack_70 = (undefined1 *)0x141827fcb;
          cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9);
          if (cVar3 != '\0') {
            if (_DAT_142e9a6ec != 0) {
              puStack_70 = &LAB_141827fe5;
              EnterCriticalSection(0x142e9a720);
            }
            if (puVar2 == (uint *)0x0) {
              uVar5 = 0x14000;
            }
            else {
              uVar5 = *puVar2;
            }
            puStack_70 = (undefined1 *)0x141828002;
            plVar8 = (longlong *)FUN_140011050(0x1434c8620,uVar5,1);
            if (plVar8 != (longlong *)0x0) {
              *plVar8 = (longlong)plVar9;
            }
            if (_DAT_142e9a6ec != 0) {
              puStack_70 = &LAB_141828020;
              LeaveCriticalSection(0x142e9a720);
            }
          }
        }
        puStack_70 = (undefined1 *)0x14182802f;
        uVar7 = FUN_1400d9100(&ppuStack_20,&puStack_30);
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (puVar11 = (undefined8 *)0x0, *puVar2 < _DAT_1434c8660)) {
            puVar11 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)*puVar2 * 8);
          }
        }
        uStack_48._0_4_ = CONCAT31(uStack_48._1_3_,1);
        puStack_70 = (undefined1 *)0x14182806e;
        FUN_14016b6d0(uVar7,*puVar11);
        if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            puStack_70 = &LAB_141828094;
            EnterCriticalSection(0x142e9a720);
          }
          puStack_70 = (undefined1 *)0x1418280a2;
          FUN_140015010(0x1434c8620,*puVar2);
          puStack_70 = (undefined1 *)0x1418280b1;
          FUN_140015180(0x1434c8668,puVar2);
          if (_DAT_142e9a6ec != 0) {
            puStack_70 = (undefined1 *)0x1418280c7;
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
    }
  }
  return;
}

