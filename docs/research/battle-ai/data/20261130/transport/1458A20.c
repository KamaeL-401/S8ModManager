
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141458a20(longlong param_1,longlong param_2,longlong param_3)

{
  longlong *plVar1;
  char cVar2;
  ulonglong uVar3;
  longlong lVar4;
  longlong lVar5;
  
  if ((param_2 != 0) && (param_1 != param_2)) {
    lVar4 = 0;
    lVar5 = lVar4;
    if ((*(longlong **)(param_1 + 0x90) != (longlong *)0x0) &&
       (cVar2 = (**(code **)(**(longlong **)(param_1 + 0x90) + 0x48))(), cVar2 != '\0')) {
      lVar5 = *(longlong *)(*(longlong *)(param_1 + 0x90) + 0x10);
    }
    if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
       (cVar2 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar2 != '\0')) {
      lVar4 = *(longlong *)(*(longlong *)(param_2 + 0x90) + 0x10);
    }
    if (lVar5 == lVar4) {
      if (*(uint **)(param_3 + 8) == (uint *)0x0) {
        uVar3 = 0x14000;
      }
      else {
        uVar3 = (ulonglong)**(uint **)(param_3 + 8);
      }
      if ((_DAT_1434c8630 != 0) && ((uint)uVar3 < _DAT_1434c8660)) {
        for (plVar1 = *(longlong **)(_DAT_1434c8630 + uVar3 * 8); plVar1 != (longlong *)0x0;
            plVar1 = (longlong *)plVar1[1]) {
          if (*plVar1 == param_2) {
            if (plVar1 == (longlong *)0x0) {
              return 0;
            }
            return param_2;
          }
        }
      }
    }
  }
  return 0;
}

