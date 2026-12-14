
undefined1 FUN_141bdfc90(void)

{
  int *piVar1;
  longlong lVar2;
  longlong *plVar3;
  
  lVar2 = FUN_14000f740();
  if (*(uint *)(lVar2 + 8) < 2) {
    return 0;
  }
  lVar2 = FUN_14000f740();
  if (*(int *)(lVar2 + 8) == 4) {
    plVar3 = (longlong *)FUN_14000f740();
    FUN_141d0f360(plVar3);
    FUN_141d0f2d0(plVar3);
    piVar1 = (int *)(*plVar3 + 0x1c0);
    FUN_1416291f0(*plVar3,100,piVar1);
    *(uint *)(plVar3 + 1) = 3 - (uint)(*piVar1 != 0);
    return 0;
  }
  return 1;
}

