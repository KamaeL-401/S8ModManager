
ushort FUN_1417acc70(longlong *param_1,short param_2)

{
  ushort uVar1;
  longlong *plVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar7;
  ushort uVar6;
  
  if ((param_1 != (longlong *)0x0) && (cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 != '\0')) {
    param_1 = param_1 + 0x11;
    uVar6 = 0;
    uVar4 = 0;
    uVar7 = 0;
    do {
      plVar2 = (longlong *)*param_1;
      if ((plVar2 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')) {
        uVar5 = uVar4;
        if ((*(short *)((longlong)plVar2 + 10) == param_2) &&
           (uVar1 = *(ushort *)((longlong)plVar2 + 0xc), uVar5 = uVar6, uVar4 < uVar1)) {
          uVar5 = uVar1;
          uVar6 = uVar1;
        }
        uVar4 = uVar5;
        if (((short)plVar2[2] == param_2) &&
           (uVar1 = *(ushort *)((longlong)plVar2 + 0x12), uVar4 = uVar6, uVar5 < uVar1)) {
          uVar4 = uVar1;
          uVar6 = uVar1;
        }
        uVar5 = uVar4;
        if ((*(short *)((longlong)plVar2 + 0x16) == param_2) &&
           (uVar1 = *(ushort *)(plVar2 + 3), uVar5 = uVar6, uVar4 < uVar1)) {
          uVar6 = uVar1;
          uVar5 = uVar1;
        }
        uVar4 = uVar5;
        if ((*(short *)((longlong)plVar2 + 0x1c) == param_2) &&
           (uVar1 = *(ushort *)((longlong)plVar2 + 0x1e), uVar4 = uVar6, uVar5 < uVar1)) {
          uVar4 = uVar1;
          uVar6 = uVar1;
        }
        uVar5 = uVar4;
        if ((*(short *)((longlong)plVar2 + 0x22) == param_2) &&
           (uVar1 = *(ushort *)((longlong)plVar2 + 0x24), uVar5 = uVar6, uVar4 < uVar1)) {
          uVar6 = uVar1;
          uVar5 = uVar1;
        }
        uVar4 = uVar5;
        if (((short)plVar2[5] == param_2) &&
           (uVar1 = *(ushort *)((longlong)plVar2 + 0x2a), uVar4 = uVar6, uVar5 < uVar1)) {
          uVar4 = uVar1;
          uVar6 = uVar1;
        }
      }
      uVar7 = uVar7 + 1;
      param_1 = param_1 + 1;
    } while (uVar7 < 3);
    return uVar4;
  }
  return 0;
}

