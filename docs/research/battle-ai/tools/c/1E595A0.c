
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e595a0(longlong *param_1,byte param_2,longlong *param_3)

{
  char cVar1;
  undefined8 uVar2;
  longlong *plVar3;
  uint in_stack_ffffffffffffffc8;
  
  plVar3 = *(longlong **)((ulonglong)param_2 * 0xa8 + 0x1edf08 + _DAT_142e98bc8);
  if (param_2 == 1) {
    if (*(byte *)(_DAT_142e98bc8 + 0x1ee030) != 1) {
      plVar3 = param_3;
    }
  }
  else if (param_2 == *(byte *)(_DAT_142e98bc8 + 0x1ee030)) {
    plVar3 = *(longlong **)(_DAT_142e98bc8 + 0x1edfb0);
  }
  if (plVar3 != (longlong *)0x0) {
    cVar1 = (**(code **)(*plVar3 + 0x48))(plVar3);
    if ((cVar1 != '\0') && (plVar3 != (longlong *)param_1[4])) {
      cVar1 = (**(code **)(*param_1 + 0x48))(param_1);
      if ((cVar1 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        in_stack_ffffffffffffffc8 = 0;
        FUN_141565f40(_DAT_142e99738 + 0x140,0x38,0,0,1);
        FUN_141720240(&DAT_142c64650);
        DAT_142c671c0 = (undefined1)plVar3[1];
        _DAT_142c671c1 = 0;
        uVar2 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa67);
        FUN_14000fd60(uVar2,0,0);
      }
      FUN_1417b0ba0(param_1,plVar3,param_1[3],0,in_stack_ffffffffffffffc8 & 0xffffff00,1,1,0,0);
    }
  }
  return;
}

