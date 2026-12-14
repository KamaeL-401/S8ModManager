
undefined8 FUN_14059e1e0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined8 uVar2;
  longlong *plVar3;
  undefined8 uVar4;
  undefined4 auStack_60 [2];
  undefined8 uStack_58;
  undefined *puStack_50;
  longlong lStack_48;
  undefined **ppuStack_18;
  
  uVar4 = 0xfffffffffffffffe;
  lVar1 = FUN_140014ed0();
  auStack_60[0] = 0x35;
  uVar2 = 0;
  uStack_58 = 0;
  lVar1 = (**(code **)(**(longlong **)(lVar1 + 0x118) + 0x28))
                    (*(longlong **)(lVar1 + 0x118),0x22b0,auStack_60,param_4,uVar4);
  if (lVar1 != 0) {
    uVar2 = FUN_1417d7010(lVar1);
  }
  *(undefined8 *)(param_1 + 0x478) = uVar2;
  FUN_1417d7130(uVar2,param_1 + 0x480);
  plVar3 = *(longlong **)(param_1 + 0x478);
  if (plVar3[0x3b] != 0) {
    *(undefined1 *)(plVar3[0x3b] + 0x1cc) = 0;
    plVar3 = *(longlong **)(param_1 + 0x478);
  }
  (**(code **)(*plVar3 + 0x298))(plVar3,1);
  puStack_50 = &UNK_142689e58;
  ppuStack_18 = &puStack_50;
  lStack_48 = param_1;
  FUN_14000ef40(*(undefined8 *)(param_1 + 0x478),100,&puStack_50);
  return 1;
}

