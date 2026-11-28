
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd5150(void)

{
  longlong lVar1;
  byte bVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined1 auStack_d8 [32];
  undefined8 *puStack_b8;
  undefined4 uStack_b0;
  undefined8 uStack_a8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined8 uStack_94;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined8 uStack_6c;
  undefined8 uStack_64;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined2 uStack_24;
  ulonglong uStack_18;
  
  uStack_30 = 0x41bd5164;
  uStack_2c = 1;
  lVar4 = FUN_14000f0b0();
  plVar6 = *(longlong **)(lVar4 + 0x20);
  plVar5 = plVar6 + *(longlong *)(lVar4 + 0x10);
  for (; plVar6 != plVar5; plVar6 = plVar6 + 1) {
    lVar4 = *plVar6;
    uStack_30 = 0x41bd5193;
    uStack_2c = 1;
    iVar3 = FUN_141f3ae00(lVar4 + 0x71,&UNK_14209fee0);
    if (iVar3 == 0) goto LAB_141bd51a2;
  }
  lVar4 = 0;
LAB_141bd51a2:
  if (*_DAT_1435100b8 == lVar4 + 0x4b0) {
    uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_d8;
    plVar5 = (longlong *)0x0;
    lVar1 = *(longlong *)(_DAT_142e99c98 + 400);
    if (*(longlong *)(lRam0000000142e9a748 + 0x30) != 0) {
      if (lVar1 == 0) {
        plVar5 = (longlong *)0x0;
      }
      else {
        plVar5 = *(longlong **)(*(longlong *)(lRam0000000142e9a748 + 0x30) + 0x20);
      }
    }
    FUN_141897380(lVar4 + 0x750);
    uStack_a8 = 1;
    uStack_94 = 0;
    uStack_8c = 0;
    uStack_88 = _UNK_1427b83d0;
    uStack_84 = _UNK_1427b83d4;
    uStack_80 = _UNK_1427b83d8;
    uStack_7c = _UNK_1427b83dc;
    uStack_78 = 0x3f800000;
    uStack_74 = 0x10;
    uStack_70 = 1;
    uStack_6c = 0x3f800000;
    uStack_50 = 0xffffffff;
    uStack_4c = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0;
    uStack_a0 = 1;
    uStack_9c = 1;
    uStack_98 = 1;
    uStack_64 = 0;
    uStack_5c = 0xbf800000;
    uStack_58 = 0xbf800000;
    uStack_48 = 0xffffffffffffffff;
    uStack_38 = 0;
    uStack_40 = 0xffffffffffffffff;
    uStack_30 = 0;
    uStack_54 = 0;
    if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0) {
      iVar3 = FUN_141335760();
      if (0 < iVar3) {
        uStack_54 = 4;
      }
    }
    else {
      uStack_54 = 2;
    }
    puStack_b8 = &uStack_a8;
    uStack_b0 = 0xffffffff;
    (**(code **)(*plVar5 + 0x490))(plVar5,0,lVar1,8);
    lVar4 = FUN_1417ea330();
    bVar2 = func_0x0001417ea420(lVar4 + 8,0x14);
    if (bVar2 < 2) {
      *(undefined4 *)((longlong)plVar5 + 0x1024) = 0;
      *(undefined4 *)(plVar5 + 0x2eb) = 0;
      *(undefined4 *)(plVar5 + 0x170) = 1;
      if (bVar2 == 0) {
        *(undefined4 *)(plVar5 + 0x250) = 0;
        *(undefined4 *)((longlong)plVar5 + 0x16a4) = 0;
        *(undefined4 *)(plVar5 + 0x2e2) = 0;
        *(undefined4 *)((longlong)plVar5 + 0x171c) = 0;
      }
    }
    (**(code **)(*plVar5 + 0x438))(plVar5,lVar1,_UNK_1427aa7cc);
    (**(code **)(*plVar5 + 0x440))(plVar5,lVar1);
    FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_d8);
    return;
  }
  if (*_DAT_1435100b8 == lVar4 + 0x898) {
    uStack_30 = 0x41bd51e7;
    uStack_2c = 1;
    FUN_141bda8c0(lVar4);
  }
  return;
}

