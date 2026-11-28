
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14132cd80(undefined8 param_1,undefined4 param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uStack_a8;
  undefined4 uStack_a0;
  undefined *puStack_98;
  longlong lStack_90;
  undefined **ppuStack_60;
  undefined8 uStack_58;
  undefined1 auStack_50 [56];
  undefined8 uStack_18;
  
  uStack_58 = 0xfffffffffffffffe;
  lVar1 = FUN_14000f0b0();
  lVar1 = *(longlong *)(lVar1 + 0x48);
  if (lVar1 != 0) {
    puStack_98 = &DAT_14259ddb8;
    ppuStack_60 = &puStack_98;
    uStack_18 = 0;
    uStack_a8 = param_1;
    uStack_a0 = param_2;
    lStack_90 = lVar1;
    uStack_18 = (*_DAT_14259ddb8)(&puStack_98,auStack_50);
    uVar2 = FUN_14000f0b0();
    FUN_1400cebb0(uVar2,&UNK_14259dd58,&uStack_a8,auStack_50);
    if (ppuStack_60 != (undefined **)0x0) {
      (**(code **)(*ppuStack_60 + 0x20))
                (ppuStack_60,
                 CONCAT71((int7)((ulonglong)&puStack_98 >> 8),ppuStack_60 != &puStack_98));
    }
    lVar1 = *(longlong *)(lVar1 + 0x50);
    if (lVar1 != 0) {
      LOCK();
      *(undefined4 *)(lVar1 + 0x70) = 1;
      UNLOCK();
      SetEvent(*(undefined8 *)(lVar1 + 0x60));
      WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar1 + 8) + 0x20),0xffffffff);
    }
  }
  return;
}

