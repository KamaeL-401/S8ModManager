
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140596ac0(longlong param_1)

{
  undefined **ppuVar1;
  undefined **ppuVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong *plVar5;
  undefined1 auStack_e8 [32];
  longlong lStack_c8;
  undefined4 auStack_c0 [2];
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  longlong lStack_a0;
  undefined **ppuStack_70;
  undefined *puStack_68;
  longlong lStack_60;
  undefined **ppuStack_30;
  ulonglong uStack_28;
  
  uStack_b0 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_e8;
  uVar4 = 0;
  *(undefined8 *)(param_1 + 0x2520) = 0;
  FUN_140010830(param_1 + 0x2568,param_1 + 0x24c8);
  ppuVar1 = (undefined **)(param_1 + 0x2528);
  puStack_a8 = &UNK_142689b48;
  ppuStack_70 = &puStack_a8;
  ppuStack_30 = (undefined **)0x0;
  lStack_a0 = param_1;
  ppuStack_30 = (undefined **)(*_DAT_142689b50)(&puStack_a8,&puStack_68);
  if (ppuStack_70 != (undefined **)0x0) {
    (**(code **)(*ppuStack_70 + 0x20))
              (ppuStack_70,CONCAT71((int7)((ulonglong)&puStack_a8 >> 8),ppuStack_70 != &puStack_a8))
    ;
    ppuStack_70 = (undefined **)0x0;
  }
  ppuVar2 = *(undefined ***)(param_1 + 0x2560);
  if (ppuVar2 != (undefined **)0x0) {
    if (ppuVar2 == ppuVar1) {
      ppuStack_70 = (undefined **)(**(code **)(*ppuVar2 + 8))(ppuVar2,&puStack_a8);
      ppuVar2 = *(undefined ***)(param_1 + 0x2560);
      if (ppuVar2 != (undefined **)0x0) {
        (**(code **)(*ppuVar2 + 0x20))(ppuVar2,ppuVar2 != ppuVar1);
        *(undefined8 *)(param_1 + 0x2560) = 0;
      }
    }
    else {
      *(undefined8 *)(param_1 + 0x2560) = 0;
      ppuStack_70 = ppuVar2;
    }
  }
  FUN_140010fd0(ppuVar1,&puStack_68);
  if (ppuStack_30 != (undefined **)0x0) {
    (**(code **)(*ppuStack_30 + 0x20))
              (ppuStack_30,CONCAT71((int7)((ulonglong)&puStack_68 >> 8),ppuStack_30 != &puStack_68))
    ;
  }
  if (ppuStack_70 != (undefined **)0x0) {
    (**(code **)(*ppuStack_70 + 0x20))
              (ppuStack_70,CONCAT71((int7)((ulonglong)&puStack_a8 >> 8),ppuStack_70 != &puStack_a8))
    ;
  }
  FUN_140010830(param_1 + 0x24c8,ppuVar1);
  lVar3 = FUN_140014ed0();
  auStack_c0[0] = 0x35;
  uStack_b8 = 0;
  lStack_c8 = (**(code **)(**(longlong **)(lVar3 + 0x118) + 0x28))
                        (*(longlong **)(lVar3 + 0x118),0x22b0,auStack_c0);
  if (lStack_c8 != 0) {
    uVar4 = FUN_1417d7010(lStack_c8);
  }
  *(undefined8 *)(param_1 + 0x478) = uVar4;
  FUN_1417d7130(uVar4,param_1 + 0x480);
  plVar5 = *(longlong **)(param_1 + 0x478);
  if (plVar5[0x3b] != 0) {
    *(undefined1 *)(plVar5[0x3b] + 0x1cc) = 0;
    plVar5 = *(longlong **)(param_1 + 0x478);
  }
  (**(code **)(*plVar5 + 0x298))(plVar5,1);
  puStack_68 = &UNK_142689e58;
  ppuStack_30 = &puStack_68;
  lStack_60 = param_1;
  FUN_14000ef40(*(undefined8 *)(param_1 + 0x478),100,&puStack_68);
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_e8);
  return;
}

