
undefined8 FUN_140011960(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 uVar3;
  undefined4 auStack_60 [2];
  undefined8 uStack_58;
  undefined *puStack_50;
  longlong lStack_48;
  undefined **ppuStack_18;
  
  uVar3 = 0xfffffffffffffffe;
  lVar1 = FUN_140014ed0();
  auStack_60[0] = 0x35;
  plVar2 = (longlong *)0x0;
  uStack_58 = 0;
  lVar1 = (**(code **)(**(longlong **)(lVar1 + 0x118) + 0x28))
                    (*(longlong **)(lVar1 + 0x118),0x280,auStack_60,param_4,uVar3);
  if (lVar1 != 0) {
    plVar2 = (longlong *)FUN_141c9e8c0(lVar1);
  }
  *(longlong **)(param_1 + 0x478) = plVar2;
  (**(code **)(*plVar2 + 0x308))(plVar2,param_1 + 0x480);
  plVar2 = *(longlong **)(param_1 + 0x478);
  if (plVar2[0x3b] != 0) {
    *(undefined1 *)(plVar2[0x3b] + 0x1cc) = 0;
    plVar2 = *(longlong **)(param_1 + 0x478);
  }
  (**(code **)(*plVar2 + 0x298))(plVar2,1);
  puStack_50 = &UNK_142575b48;
  ppuStack_18 = &puStack_50;
  lStack_48 = param_1;
  FUN_14000ef40(*(undefined8 *)(param_1 + 0x478),100,&puStack_50);
  return 1;
}

