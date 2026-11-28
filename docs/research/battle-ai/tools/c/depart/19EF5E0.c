
void FUN_1419ef5e0(longlong param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  
  uVar2 = 0;
  if (*(int *)(param_2 + 0x88) == 4) {
    lVar1 = FUN_141d15440(param_1 + 0x140,4);
    if (lVar1 == 0) {
      lVar1 = func_0x000141d15980(param_1 + 0x140);
    }
    uVar2 = 0;
    if ((lVar1 != 0) && ((*(byte *)(lVar1 + 0x40) & 4) == 0)) {
      uVar2 = FUN_1417f4470();
      uVar2 = FUN_140014490(uVar2);
      uVar3 = FUN_14171cec0(&DAT_142c64650,0xeb99);
      FUN_141720190(uVar2,uVar3);
      (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x240))(*(longlong **)(param_1 + 0x1f0),uVar2)
      ;
      uVar2 = 1;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x0001419ef686. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(longlong **)(param_1 + 0x1f0) + 0x108))(*(longlong **)(param_1 + 0x1f0),uVar2);
  return;
}

