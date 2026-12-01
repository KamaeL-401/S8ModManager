
ulonglong FUN_141e25fe0(longlong *param_1)

{
  uint uVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  ulonglong in_RAX;
  
  if (((int)param_1[0x2c] == 0) && ((char)param_1[3] == '\0')) {
    if (*(char *)((longlong)param_1 + 0x19) != '\0') {
      in_RAX = (**(code **)(*param_1 + 0x18))();
      if ((char)in_RAX != '\0') goto LAB_141e26091;
    }
    in_RAX = FUN_141e3d000(param_1[1]);
    if ((char)in_RAX != '\0') {
      plVar2 = (longlong *)param_1[1];
      if (plVar2 != (longlong *)0x0) {
        cVar4 = (**(code **)(*plVar2 + 0x70))(plVar2);
        if (cVar4 != '\0') {
          lVar3 = plVar2[1];
          in_RAX = FUN_141e27d60(lVar3 + 0x228,2);
          if ((char)in_RAX != '\0') goto LAB_141e26091;
          in_RAX = FUN_141e27d60(lVar3 + 0x228,0);
          if ((char)in_RAX != '\0') goto LAB_141e26091;
        }
      }
      uVar1 = *(uint *)((longlong)param_1 + 0x164);
      in_RAX = (ulonglong)uVar1;
      if (uVar1 < 2) {
        if (uVar1 != 1) {
          return CONCAT71((uint7)(uint3)(uVar1 >> 8),1);
        }
        if (*(char *)((longlong)param_1 + 0x19) != '\0') {
          return (ulonglong)*(byte *)(param_1 + 0x38);
        }
      }
    }
  }
LAB_141e26091:
  return in_RAX & 0xffffffffffffff00;
}

