
int FUN_14175c040(ulonglong param_1,undefined8 param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  int iVar5;
  longlong *plStack_20;
  undefined8 uStack_18;
  
  iVar5 = 0;
  plStack_20 = (longlong *)0x0;
  uStack_18 = 0;
  plStack_20 = (longlong *)FUN_140123cc0(param_1,0,0);
  FUN_1417a78a0(param_1 & 0xffff,param_2,&plStack_20);
  plVar3 = plStack_20;
  plVar1 = (longlong *)*plStack_20;
  for (plVar2 = plVar1; plVar2 != plStack_20; plVar2 = (longlong *)*plVar2) {
    iVar5 = iVar5 + (int)((ulonglong)plVar2[2] >> 0x20);
  }
  *plStack_20 = (longlong)plStack_20;
  plStack_20[1] = (longlong)plStack_20;
  while (plVar1 != plVar3) {
    plVar2 = (longlong *)*plVar1;
    lVar4 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),plVar1);
    plVar1 = plVar2;
  }
  lVar4 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),plVar3);
  return iVar5;
}

