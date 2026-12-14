
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b6b40(longlong *param_1,longlong param_2,char param_3)

{
  uint uVar1;
  longlong *plVar2;
  char cVar3;
  longlong *plVar4;
  undefined4 uVar5;
  longlong *plVar6;
  
  FUN_140010a20(param_2);
  if (param_1 == (longlong *)0x0) {
    return;
  }
  cVar3 = (**(code **)(*param_1 + 0x48))(param_1);
  if (cVar3 == '\0') {
    return;
  }
  if (((uint *)param_1[0x6c] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar1 = *(uint *)param_1[0x6c];
    if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
      plVar6 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
      goto joined_r0x0001417b6bb2;
    }
  }
  plVar6 = (longlong *)0x0;
joined_r0x0001417b6bb2:
  for (; plVar6 != (longlong *)0x0; plVar6 = (longlong *)plVar6[1]) {
    plVar2 = (longlong *)*plVar6;
    if (((plVar2 != (longlong *)0x0) &&
        (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')) &&
       ((param_3 == '\0' || (*(char *)((longlong)plVar2 + 0x29) != '\0')))) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (*(undefined4 **)(param_2 + 8) == (undefined4 *)0x0) {
        uVar5 = 0x14000;
      }
      else {
        uVar5 = **(undefined4 **)(param_2 + 8);
      }
      plVar4 = (longlong *)FUN_140011050(0x1434c8620,uVar5,1);
      if (plVar4 != (longlong *)0x0) {
        *plVar4 = (longlong)plVar2;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return;
}

