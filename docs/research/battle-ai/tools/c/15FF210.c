
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415ff210(longlong *param_1,longlong *param_2)

{
  char cVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *aplStackX_10 [3];
  
  aplStackX_10[0] = param_2;
  plVar3 = (longlong *)FUN_1400b1bc0();
  lVar5 = *plVar3;
  lVar4 = FUN_1417ea330();
  cVar1 = func_0x0001417ea420(lVar4 + 8,10);
  if ((cVar1 != '\x01') && (*(int *)(lVar5 + 8) != 0)) {
    return;
  }
  if (param_1[0x3b] != 0) {
    lVar5 = param_1[0x3b] + 0xa8;
    iVar2 = FUN_141ed1040(lVar5,_DAT_142115b10);
    if (iVar2 != 0) {
      return;
    }
    iVar2 = FUN_141ed1040(lVar5,_DAT_142115b08);
    if (iVar2 != 0) {
      return;
    }
  }
  plVar3 = (longlong *)FUN_1400b1bc0();
  lVar5 = *plVar3;
  lVar4 = FUN_1417ea330();
  cVar1 = func_0x0001417ea420(lVar4 + 8,10);
  if ((cVar1 == '\x01') || (*(int *)(lVar5 + 8) == 0)) {
    plVar3 = (longlong *)param_1[0x4e];
    if (plVar3 != (longlong *)0x0) {
      aplStackX_10[0] = param_1;
      (**(code **)(*plVar3 + 0x10))(plVar3,aplStackX_10);
    }
    if (param_1[0x3b] != 0) {
      if (*(int *)(param_1[0x3c] + 0x1c8) == 0) {
        FUN_141605d20();
        (**(code **)(*(longlong *)param_1[0x3c] + 0x110))((longlong *)param_1[0x3c],0);
        *(undefined1 *)((longlong)param_1 + 0x29c) = 1;
        if ((-1 < *(int *)((longlong)param_1 + 0x28c)) && (1 < *(uint *)(param_1 + 0x51))) {
          FUN_141600110(param_1);
          FUN_141d174b0(param_1 + 0x28,*(undefined4 *)((longlong)param_1 + 0x28c),1);
          FUN_141ed4880(param_1 + 0x15,_DAT_142115ab0,0,_DAT_142756574);
          *(undefined4 *)(param_1 + 0x51) = 1;
          return;
        }
      }
      else {
        (**(code **)(*param_1 + 0x240))(param_1);
        *(undefined1 *)((longlong)param_1 + 0x29c) = 0;
        FUN_141605c20(param_1[0x3b]);
        (**(code **)(*(longlong *)param_1[0x3c] + 0x110))((longlong *)param_1[0x3c],0);
        if ((((*(int *)(param_1[0x3c] + 0x1a0) != 1) &&
             (lVar5 = FUN_14000f410(), *(int *)(lVar5 + 0x550) != 1)) &&
            (*(char *)(param_1[0x3c] + 0x2b0) == '\0')) &&
           ((-1 < *(int *)((longlong)param_1 + 0x28c) && (1 < (int)param_1[0x51] - 2U)))) {
          FUN_141ed4880(param_1 + 0x15,_DAT_142115ab8,0,_DAT_142756574);
          *(undefined4 *)(param_1 + 0x51) = 3;
        }
      }
    }
  }
  return;
}

