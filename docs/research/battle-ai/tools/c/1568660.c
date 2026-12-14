
undefined8 FUN_141568660(longlong *param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  bool bVar5;
  byte abStack_68 [96];
  
  if (*param_1 != 0) {
    puVar1 = *(undefined8 **)(*param_1 + 0x38);
    if (puVar1 == (undefined8 *)0x0) {
      bVar5 = false;
    }
    else {
      iVar3 = (**(code **)*puVar1)();
      bVar5 = iVar3 == 0;
    }
    iVar3 = 0;
    if (bVar5) {
      plVar4 = param_1 + 0x18;
      do {
        if ((int)*plVar4 != 0) {
          plVar2 = *(longlong **)(*param_1 + 0x38);
          if (plVar2 != (longlong *)0x0) {
            (**(code **)(*plVar2 + 0x3d8))(plVar2,(int)*plVar4,abStack_68);
          }
          if ((abStack_68[0] & 3) != 0) {
            return 1;
          }
        }
        iVar3 = iVar3 + 1;
        plVar4 = (longlong *)((longlong)plVar4 + 4);
      } while (iVar3 < 2);
    }
  }
  return 0;
}

