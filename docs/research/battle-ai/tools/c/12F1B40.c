
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412f1b40(longlong param_1,ushort param_2,int param_3)

{
  longlong lVar1;
  longlong *plVar2;
  code *pcVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined1 *puVar8;
  undefined1 auStack_308 [32];
  undefined *puStack_2e8;
  undefined4 uStack_2e0;
  undefined2 uStack_2dc;
  undefined1 uStack_2da;
  undefined2 uStack_2d8;
  undefined8 uStack_2d0;
  undefined8 uStack_2c8;
  undefined4 uStack_2c0;
  undefined2 uStack_2bc;
  undefined8 uStack_2b8;
  undefined2 uStack_2b0;
  undefined1 uStack_2ae;
  undefined1 auStack_2a8 [8];
  undefined **ppuStack_2a0;
  undefined **ppuStack_298;
  undefined4 uStack_290;
  undefined8 uStack_288;
  undefined *puStack_278;
  longlong lStack_270;
  undefined **ppuStack_240;
  undefined *puStack_238;
  undefined8 uStack_230;
  undefined4 uStack_228;
  undefined1 uStack_224;
  undefined1 auStack_220 [66];
  undefined1 auStack_1de [30];
  undefined1 auStack_1c0 [362];
  undefined2 uStack_56;
  undefined1 uStack_54;
  undefined1 uStack_53;
  undefined2 uStack_52;
  ulonglong uStack_48;
  
  uStack_288 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_308;
  lVar1 = *(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58) + 0x10);
  plVar2 = *(longlong **)(lVar1 + 0x1d0);
  (**(code **)(**(longlong **)(lVar1 + 0x1b8) + 0x108))(*(longlong **)(lVar1 + 0x1b8),0);
  (**(code **)(*plVar2 + 0x108))(plVar2,0);
  puStack_238 = &UNK_142594df0;
  uVar7 = 0;
  puVar8 = auStack_220;
  for (lVar6 = 0x42; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = auStack_1de;
  for (lVar6 = 0x1e; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = auStack_1c0;
  for (lVar6 = 0x16a; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  uStack_230 = 0x10000;
  uStack_228 = 0;
  uStack_224 = 0;
  puVar8 = auStack_220;
  for (lVar6 = 0x42; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = auStack_1de;
  for (lVar6 = 0x1e; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  puVar8 = auStack_1c0;
  for (lVar6 = 0x16a; lVar6 != 0; lVar6 = lVar6 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  uStack_56 = 0;
  uStack_52 = 0;
  uStack_54 = 0;
  uStack_53 = *(undefined1 *)(_DAT_142e99c98 + 0x188);
  puStack_2e8 = &UNK_1426886e8;
  uStack_2e0 = 0;
  uStack_2dc = 0;
  uStack_2da = 0;
  uStack_2d8 = 0;
  uStack_2d0 = 0;
  uStack_2c8 = 0;
  uStack_2c0 = 0xffff0000;
  uStack_2b0 = 0;
  uStack_2bc = 0xffff;
  uStack_2b8 = 0;
  uStack_2ae = 1;
  if (param_3 == 0) {
    uVar5 = uVar7;
    if ((ushort)(param_2 - 0x12d) < 100) {
      if (99 < (ulonglong)(param_2 - 0x12d)) goto LAB_1412f1ed7;
      uVar5 = *(undefined8 *)(_DAT_142ea6840 + 0x4048 + (ulonglong)(param_2 - 0x12d) * 8);
    }
    func_0x0001400a02c0(&puStack_238,uVar5);
    uVar5 = uVar7;
    if ((ushort)(param_2 - 1) < 400) {
      if (400 < (ulonglong)param_2) {
        FUN_140584f70();
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      uVar5 = *(undefined8 *)(_DAT_142e98bc8 + 0x574290 + (ulonglong)param_2 * 8);
    }
    FUN_141713460(uVar5,&puStack_2e8);
  }
  else {
    iVar4 = FUN_1412f1ef0(param_1,&puStack_238,&puStack_2e8);
    if (iVar4 != 0) {
      uStack_230 = CONCAT62(uStack_230._2_6_,param_2);
      uStack_2e0 = CONCAT22(uStack_2e0._2_2_,param_2);
      FUN_141712020(_DAT_142e98bc8 + 0x72c8,param_2,&puStack_238);
    }
  }
  if ((short)uStack_230 != 0) {
    lVar6 = FUN_14000f0b0();
    lVar6 = *(longlong *)(lVar6 + 0x48);
    if (lVar6 != 0) {
      auStack_2a8[0] = 2;
      ppuStack_2a0 = &puStack_238;
      ppuStack_298 = &puStack_2e8;
      uStack_290 = 1;
      puStack_278 = &UNK_1425927d0;
      ppuStack_240 = &puStack_278;
      lStack_270 = lVar6;
      uVar5 = FUN_14000f0b0();
      FUN_1400a21f0(uVar5,&UNK_141fe5df0,auStack_2a8,&puStack_278);
      lVar6 = *(longlong *)(lVar6 + 0x50);
      if (lVar6 != 0) {
        LOCK();
        *(undefined4 *)(lVar6 + 0x70) = 1;
        UNLOCK();
        SetEvent(*(undefined8 *)(lVar6 + 0x60));
        WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x20),0xffffffff);
      }
    }
    if ((short)uStack_230 != 0) {
      if (param_3 == 0) {
        if ((ushort)(param_2 - 0x12d) < 100) {
          if (99 < (ulonglong)(param_2 - 0x12d)) {
            FUN_140584f70();
LAB_1412f1ed7:
            FUN_140584f70();
            pcVar3 = (code *)swi(3);
            (*pcVar3)();
            return;
          }
          uVar7 = *(undefined8 *)(_DAT_142ea6840 + 0x4048 + (ulonglong)(param_2 - 0x12d) * 8);
        }
        func_0x0001400a02c0(uVar7,&puStack_238);
      }
      else {
        FUN_141f25020(_DAT_142ea6840,param_2,&puStack_238);
      }
    }
  }
  FUN_1416e7560(_DAT_142e98bc8);
  (**(code **)(**(longlong **)(lVar1 + 0x1b8) + 0x108))(*(longlong **)(lVar1 + 0x1b8),1);
  (**(code **)(**(longlong **)(lVar1 + 0x1d0) + 0x108))(*(longlong **)(lVar1 + 0x1d0),1);
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_308);
  return;
}

