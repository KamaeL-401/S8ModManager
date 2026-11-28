
byte FUN_141b13140(undefined8 param_1,longlong *param_2)

{
  longlong *plVar1;
  bool bVar2;
  char cVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  uint uVar7;
  longlong *plVar8;
  
  plVar5 = (longlong *)0x0;
  plVar4 = plVar5;
  if ((param_2 != (longlong *)0x0) &&
     (cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) {
    plVar4 = (longlong *)param_2[2];
  }
  if (param_2 == (longlong *)0x0) {
    return 2;
  }
  cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar3 == '\0') {
    return 2;
  }
  if (plVar4 == (longlong *)0x0) {
    return 2;
  }
  cVar3 = (**(code **)(*plVar4 + 0x48))(plVar4);
  if (cVar3 == '\0') {
    return 2;
  }
  if ((char)plVar4[9] == '\0') {
    return 2;
  }
  if (*(char *)((longlong)param_2 + 0xc) != '\x01') {
    return 2;
  }
  if (((longlong *)param_2[4] == (longlong *)0x0) ||
     (cVar3 = (**(code **)(*(longlong *)param_2[4] + 0x48))(), cVar3 == '\0')) {
LAB_141b13239:
    bVar2 = false;
    do {
      plVar4 = (longlong *)param_2[(longlong)plVar5 + 7];
      if (((plVar4 != (longlong *)0x0) &&
          (cVar3 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar3 != '\0')) &&
         (*(char *)((longlong)plVar4 + 0xfd) != '\0')) {
        bVar2 = true;
      }
      uVar7 = (int)plVar5 + 1;
      plVar5 = (longlong *)(ulonglong)uVar7;
    } while (uVar7 < 3);
    if ((!bVar2) && (*(char *)((longlong)param_2 + 0xfe) == '\0')) {
      return 1;
    }
  }
  else {
    bVar2 = false;
    plVar6 = (longlong *)0x1;
    plVar8 = plVar5;
    if (*(char *)((longlong)param_2 + 0x1b) == '\0') {
      do {
        plVar1 = (longlong *)param_2[(longlong)plVar8 + 4];
        if ((((plVar1 != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) &&
            (*(char *)((longlong)plVar1 + 0xfd) == '\0')) &&
           ((bVar2 = true, (char)plVar6 != '\0' && (*(char *)((longlong)plVar1 + 0xfe) == '\0')))) {
          plVar6 = plVar5;
        }
        cVar3 = (char)plVar6;
        uVar7 = (int)plVar8 + 1;
        plVar8 = (longlong *)(ulonglong)uVar7;
      } while (uVar7 < 3);
      if (!bVar2) goto LAB_141b13239;
    }
    else {
      do {
        plVar1 = (longlong *)param_2[(longlong)plVar8 + 4];
        if ((plVar1 != (longlong *)0x0) &&
           (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
          if (*(char *)((longlong)plVar1 + 0xfd) != '\0') goto LAB_141b13239;
          if (*(char *)((longlong)plVar1 + 0xfe) == '\0') {
            plVar6 = plVar5;
          }
        }
        cVar3 = (char)plVar6;
        uVar7 = (int)plVar8 + 1;
        plVar8 = (longlong *)(ulonglong)uVar7;
      } while (uVar7 < 3);
    }
    plVar4 = (longlong *)FUN_1416f2b40(plVar4);
    if (plVar4 != param_2) {
      return -(cVar3 != '\0') & 2;
    }
  }
  return 2;
}

