
void FUN_1419ef470(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar5 = 0;
  for (lVar2 = *param_2; lVar2 != param_2[1]; lVar2 = lVar2 + 0x10) {
    iVar6 = iVar6 + *(int *)(lVar2 + 0xc);
    iVar5 = iVar5 + *(int *)(lVar2 + 8);
  }
  uVar3 = FUN_1417f4470();
  uVar3 = FUN_140014490(uVar3);
  uVar4 = FUN_140014c70();
  FUN_140014c50(uVar4,uVar3,0x2000,&UNK_1420a6e3c,iVar5);
  FUN_141d17190(param_1 + 0x140,8,uVar3);
  uVar3 = FUN_1417f4470();
  uVar3 = FUN_140014490(uVar3);
  uVar4 = FUN_140014c70();
  FUN_140014c50(uVar4,uVar3,0x2000,&UNK_1420a6e3c,iVar6);
  FUN_141d17190(param_1 + 0x140,9,uVar3);
  lVar2 = param_2[1];
  lVar1 = *param_2;
  uVar3 = FUN_1417f4470();
  uVar3 = FUN_140014490(uVar3);
  uVar4 = FUN_140014c70();
  FUN_140014c50(uVar4,uVar3,0x2000,&UNK_1420a6e3c,(int)(lVar2 - lVar1 >> 4));
  FUN_141d17190(param_1 + 0x140,0xc,uVar3);
                    /* WARNING: Could not recover jumptable at 0x0001419ef5c7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0x1a8) + 0x110))
            (*(longlong **)(param_1 + 0x1a8),param_2[1] - *param_2 >> 4);
  return;
}

