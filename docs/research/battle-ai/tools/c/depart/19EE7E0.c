
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_1419ee7e0(longlong param_1)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  longlong lVar6;
  undefined1 auStackX_18 [8];
  undefined4 auStackX_20 [2];
  
  cVar3 = FUN_141ed9a10();
  if (cVar3 == '\0') {
    return 0;
  }
  lVar6 = FUN_14000f410();
  if (*(int *)(lVar6 + 0x578) == 0) {
    lVar6 = *(longlong *)(lVar6 + 0x558);
  }
  else {
    lVar6 = 0;
  }
  iVar5 = (**(code **)(**(longlong **)(param_1 + 0x590) + 0x118))();
  if ((iVar5 != 0) && (lVar6 == (*(longlong **)(param_1 + 0x590))[0x3c])) {
    iVar5 = (**(code **)(**(longlong **)(param_1 + 0x590) + 0x118))();
    if (iVar5 != 0) {
      FUN_14000f410();
      iVar5 = FUN_141ed9600();
      if (iVar5 != 0) {
        FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
        plVar1 = *(longlong **)(param_1 + 0x988);
        auStackX_20[0] = 0;
        auStackX_18[0] = 2;
        if (plVar1 != (longlong *)0x0) {
          (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_18,auStackX_20);
          return 0;
        }
        FUN_141227b58();
        pcVar2 = (code *)swi(3);
        uVar4 = (*pcVar2)();
        return uVar4;
      }
    }
  }
  return 1;
}

