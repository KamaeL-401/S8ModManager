
void FUN_14168b440(longlong param_1,longlong *param_2)

{
  short sVar1;
  char cVar2;
  undefined8 uVar3;
  longlong lVar4;
  
  if (param_2 != (longlong *)0x0) {
    cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
    if ((cVar2 != '\0') && (lVar4 = *(longlong *)(param_1 + 0x1a0), lVar4 != 0)) {
      sVar1 = *(short *)((longlong)param_2 + 0x2e);
      if (sVar1 != *(short *)(lVar4 + 0x1d4)) {
        FUN_14168c8b0();
        lVar4 = *(longlong *)(param_1 + 0x1a0);
      }
      FUN_141693b50(lVar4,sVar1,1);
    }
  }
  lVar4 = *(longlong *)(param_1 + 0x1a8);
  if ((lVar4 != 0) && (param_2 != (longlong *)0x0)) {
    cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
    if (cVar2 != '\0') {
      uVar3 = FUN_141713db0(param_2);
      FUN_141d17190(lVar4 + 0x140,7,uVar3);
    }
  }
  lVar4 = *(longlong *)(param_1 + 0x1b0);
  if ((lVar4 != 0) && (param_2 != (longlong *)0x0)) {
    cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
    if (cVar2 != '\0') {
      uVar3 = FUN_141713db0(param_2);
      FUN_141d17190(lVar4 + 0x140,7,uVar3);
    }
  }
  return;
}

