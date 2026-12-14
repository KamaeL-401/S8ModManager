
void FUN_1400b3e80(undefined8 param_1,int param_2,undefined4 param_3,undefined8 param_4,
                  undefined1 param_5)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  undefined8 uVar4;
  undefined4 extraout_XMM0_Da;
  undefined8 uStack_c8;
  longlong *plStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined4 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined4 uStack_88;
  undefined4 uStack_84;
  uint uStack_80;
  undefined8 uStack_78;
  longlong lStack_70;
  undefined *puStack_60;
  longlong lStack_58;
  undefined **ppuStack_28;
  
  uStack_78 = 0xfffffffffffffffe;
  cVar2 = FUN_141c67f90();
  if (cVar2 == '\0') {
    plStack_c0 = (longlong *)0x0;
    uStack_b8 = 0;
    plStack_c0 = (longlong *)FUN_1400b01f0(0,0,0);
    FUN_141c675f0(param_1,&plStack_c0);
    plVar1 = plStack_c0;
    if (0 < param_2) {
      lStack_70 = *plStack_c0;
      uStack_c8 = CONCAT44(param_2,0x33);
      *(undefined8 *)(lStack_70 + 0x2068) = uStack_c8;
    }
    cVar2 = FUN_141c67f90();
    if (cVar2 == '\0') {
      lVar3 = FUN_14000f0b0();
      lVar3 = *(longlong *)(lVar3 + 0x48);
      if (lVar3 != 0) {
        uStack_b0 = 0;
        uStack_a8 = 0;
        uStack_b0 = FUN_1400b01f0(extraout_XMM0_Da,0,0);
        uStack_a0 = 1;
        uStack_98 = 0;
        uStack_90 = 0;
        uStack_88 = 0xffffffff;
        uStack_84 = 1;
        uStack_80 = 0x1000000;
        FUN_1400b5190(&uStack_b0,*plVar1,plVar1);
        uStack_80 = CONCAT13(param_5,(int3)uStack_80) & 0xff00ffff;
        puStack_60 = &UNK_142596848;
        ppuStack_28 = &puStack_60;
        uStack_84 = param_3;
        lStack_58 = lVar3;
        uVar4 = FUN_14000f0b0();
        FUN_1400b0260(uVar4);
        lVar3 = *(longlong *)(lVar3 + 0x50);
        if (lVar3 != 0) {
          LOCK();
          *(undefined4 *)(lVar3 + 0x70) = 1;
          UNLOCK();
          SetEvent(*(undefined8 *)(lVar3 + 0x60));
          WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar3 + 8) + 0x20),0xffffffff);
        }
        FUN_1400afec0(&uStack_b0);
        lVar3 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),uStack_b0);
      }
    }
    FUN_1400afec0(&plStack_c0);
    lVar3 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),plStack_c0);
  }
  return;
}

