
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141827ae0(longlong param_1)

{
  undefined8 uVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined2 uVar5;
  uint uVar6;
  undefined4 uVar7;
  undefined1 auStack_108 [32];
  undefined1 *puStack_e8;
  undefined4 uStack_e0;
  undefined4 uStack_d8;
  undefined8 uStack_c8;
  undefined8 *puStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined1 *puStack_a8;
  undefined1 auStack_a0 [56];
  undefined8 uStack_68;
  undefined *puStack_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined8 uStack_48;
  undefined **ppuStack_20;
  ulonglong uStack_18;
  
  uStack_b0 = 0xfffffffffffffffe;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_108;
  if (*(longlong *)(param_1 + 0x20) == 0) {
    *(undefined4 *)(param_1 + 0x28) = 0xb;
  }
  else {
    *(undefined1 *)
     (*(longlong *)(*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 8)
     + 4) = 0x47;
    **(undefined4 **)
      (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 8) =
         *(undefined4 *)(*(longlong *)(param_1 + 0x20) + 0x274);
    uStack_b8 = _DAT_142e99460;
    uVar1 = *(undefined8 *)(_DAT_142e98bc8 + 0xe0);
    plVar2 = *(longlong **)(param_1 + 0x20);
    lVar3 = plVar2[0x4e];
    puStack_c0 = &uStack_b8;
    puStack_58 = &UNK_142696758;
    uStack_c8._0_4_ = (undefined4)param_1;
    uStack_c8._4_4_ = (undefined4)((ulonglong)param_1 >> 0x20);
    uStack_50 = (undefined4)uStack_c8;
    uStack_4c = uStack_c8._4_4_;
    ppuStack_20 = &puStack_58;
    uStack_48 = puStack_c0;
    if (plVar2 != (longlong *)0x0) {
      uStack_c8 = (undefined *)param_1;
      (**(code **)(*plVar2 + 0x108))(plVar2,0);
    }
    uStack_c8 = &UNK_142578a30;
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_c0 = (undefined8 *)0x0;
    }
    else {
      puStack_c0 = (undefined8 *)FUN_140011170(0x1434c8668);
    }
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    FUN_141766cd0(&uStack_c8,uVar1);
    puStack_a8 = auStack_a0;
    uStack_68 = 0;
    if (ppuStack_20 != (undefined **)0x0) {
      uStack_68 = (**(code **)*ppuStack_20)(ppuStack_20,auStack_a0);
    }
    uStack_d8 = 0;
    uStack_e0 = 2;
    puStack_e8 = auStack_a0;
    FUN_141767520((char)lVar3,uVar1,&uStack_c8);
    uVar6 = *(ushort *)(_DAT_142e98bc8 + 0x5bc8) + 1;
    uVar5 = (undefined2)uVar6;
    if (0xffff < uVar6) {
      uVar5 = 0xffff;
    }
    *(undefined2 *)(_DAT_142e98bc8 + 0x5bc8) = uVar5;
    uVar7 = FUN_1400b1bc0();
    FUN_14150fd70(uVar7,0x23,0x47);
    FUN_1418092a0(*(undefined8 *)(param_1 + 0x18),uVar1,(char)lVar3);
    puVar4 = puStack_c0;
    if ((puStack_c0 != (undefined8 *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*(undefined4 *)puVar4);
      FUN_140015180(0x1434c8668,puVar4);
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
}

