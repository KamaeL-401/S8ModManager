
void FUN_1419ee2f0(longlong param_1)

{
  undefined4 uVar1;
  longlong *plVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  longlong lVar5;
  
  lVar5 = param_1 + 600;
  if (*(uint *)(param_1 + 0x250) < 10) {
    lVar5 = lVar5 + (ulonglong)*(uint *)(param_1 + 0x250) * 0x48;
  }
  plVar2 = (longlong *)FUN_141d15440(param_1 + 0x140,0x84);
  if (plVar2 == (longlong *)0x0) {
    plVar2 = (longlong *)func_0x000141d15980(param_1 + 0x140);
  }
  uVar1 = *(undefined4 *)(lVar5 + 0x58);
  uVar3 = FUN_1417f4470();
  uVar3 = FUN_140014490(uVar3);
  uVar4 = FUN_140014c70();
  FUN_140014c50(uVar4,uVar3,0x2000,&UNK_1420a6e3c,uVar1);
                    /* WARNING: Could not recover jumptable at 0x0001419ee38f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*plVar2 + 0x298))(plVar2,uVar3);
  return;
}

