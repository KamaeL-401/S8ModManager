
char FUN_14179dc10(longlong *param_1)

{
  longlong *plVar1;
  char cVar2;
  longlong lVar3;
  uint uVar4;
  
  if (param_1 != (longlong *)0x0) {
    cVar2 = (**(code **)(*param_1 + 0x48))();
    if ((cVar2 != '\0') && (plVar1 = (longlong *)param_1[2], plVar1 != (longlong *)0x0)) {
      cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
      if ((cVar2 != '\0') && (2 < (byte)((char)plVar1[1] - 0xcU))) {
        uVar4 = (uint)*(byte *)((longlong)param_1 + 0x119);
        lVar3 = FUN_140685840();
        if ((int)uVar4 <= *(int *)(lVar3 + 0x2d54)) {
          return '\x01';
        }
        lVar3 = FUN_140685840();
        if ((int)uVar4 <= *(int *)(lVar3 + 0x2d58)) {
          return '\x02';
        }
        lVar3 = FUN_140685840();
        return (*(int *)(lVar3 + 0x2d5c) < (int)uVar4) + '\x03';
      }
    }
  }
  return '\0';
}

