
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1412ff7d0(longlong param_1)

{
  ushort uVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  plVar5 = (longlong *)0x0;
  plVar6 = plVar5;
  if ((ushort)(*(ushort *)(param_1 + 4) - 1) < 0x1450) {
    plVar6 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)*(ushort *)(param_1 + 4) * 8);
  }
  uVar1 = *(ushort *)(param_1 + 8);
  if ((ushort)(uVar1 - 1) < 400) {
    if (400 < (ulonglong)uVar1) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    plVar5 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (ulonglong)uVar1 * 8);
  }
  if (((((plVar6 != (longlong *)0x0) &&
        (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 != '\0')) &&
       (plVar5 != (longlong *)0x0)) &&
      ((cVar4 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar4 != '\0' &&
       (*(char *)((longlong)plVar5 + 0x29) != '\0')))) &&
     ((plVar2 = (longlong *)plVar6[2], plVar2 != (longlong *)0x0 &&
      ((cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0' &&
       (2 < (byte)((char)plVar2[1] - 0xcU))))))) {
    plVar2 = (longlong *)plVar5[6];
    if ((plVar2 != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) {
      if (plVar2 == plVar6) {
        return;
      }
      FUN_1417b8fa0(0,plVar5,0);
    }
    FUN_1417b8fa0(plVar6,plVar5,0);
  }
  return;
}

