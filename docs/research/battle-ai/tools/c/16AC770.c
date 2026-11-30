
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416ac770(void)

{
  longlong *plVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  longlong lVar6;
  bool bVar7;
  undefined2 auStackX_18 [2];
  undefined2 uStackX_1c;
  longlong lStackX_20;
  undefined1 auStack_40 [8];
  int iStack_38;
  
  lVar6 = FUN_14000f410();
  if (lVar6 == 0) {
LAB_1416ac7e0:
    if (_DAT_142c7c4d8 == 0) goto LAB_1416ac84f;
  }
  else if (_DAT_142c7c4dc == 0) {
    lVar6 = FUN_14000f410();
    if (*(int *)(lVar6 + 0x550) == 0) {
      if (_DAT_142c7c4dc == 0) goto LAB_1416ac7e0;
      goto LAB_1416ac7c6;
    }
    _DAT_142c7c4d8 = 0x100000001;
  }
  else {
LAB_1416ac7c6:
    lVar6 = FUN_14000f410();
    if (*(int *)(lVar6 + 0x550) != 0) goto LAB_1416ac7e0;
    _DAT_142c7c4d8 = 1;
  }
  GetCursorPos(auStackX_18);
  uVar2 = DefWindowProcA(_DAT_142c7c3b8,0x84,0,CONCAT22(uStackX_1c,auStackX_18[0]));
  (**(code **)(_DAT_142c7c3a0 + 0x40))(&DAT_142c7c3a0,_DAT_142c7c3b8,_DAT_142c7c3b8,uVar2,0x20);
  _DAT_142c7c4d8 = _DAT_142c7c4d8 & 0xffffffff00000000;
LAB_1416ac84f:
  if (_DAT_1434f7318 != 0) {
    lStackX_20 = *_DAT_1434f7310;
    if (*(int *)(lStackX_20 + 0x10) == 0) {
      PostMessageA(_DAT_142c7c3b8,*(undefined4 *)(lStackX_20 + 0x14),
                   *(undefined8 *)(lStackX_20 + 0x18),*(undefined8 *)(lStackX_20 + 0x20));
      plVar1 = (longlong *)*_DAT_1434f7310;
      *(longlong *)plVar1[1] = *plVar1;
      *(longlong *)(*plVar1 + 8) = plVar1[1];
      _DAT_1434f7318 = _DAT_1434f7318 + -1;
      lVar6 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),plVar1);
    }
    else {
      *(int *)(lStackX_20 + 0x10) = *(int *)(lStackX_20 + 0x10) + -1;
    }
  }
  iVar3 = PeekMessageA(auStack_40,0,0,0,1);
  if (iVar3 != 0) {
    while (lVar6 = _DAT_142e99c98, iStack_38 != 0x12) {
      TranslateMessage(auStack_40);
      DispatchMessageA(auStack_40);
      iVar3 = PeekMessageA(auStack_40,0,0,0,1);
      if (iVar3 == 0) {
        return;
      }
    }
    LOCK();
    uVar4 = *(uint *)(_DAT_142e99c98 + 0x10);
    if (uVar4 == 0) {
      *(uint *)(_DAT_142e99c98 + 0x10) = 0;
      uVar4 = 0;
    }
    UNLOCK();
    do {
      LOCK();
      uVar5 = *(uint *)(lVar6 + 0x10);
      if (uVar4 == uVar5) {
        *(uint *)(lVar6 + 0x10) = uVar4 | 0x80000000;
        uVar5 = uVar4;
      }
      UNLOCK();
      bVar7 = uVar5 != uVar4;
      uVar4 = uVar5;
    } while (bVar7);
  }
  return;
}

