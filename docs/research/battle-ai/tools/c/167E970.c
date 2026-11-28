
void FUN_14167e970(longlong param_1,uint param_2,char param_3)

{
  longlong *plVar1;
  undefined8 uVar2;
  uint uVar3;
  longlong lVar4;
  longlong *plVar5;
  
  uVar3 = 0;
  lVar4 = 0;
  plVar5 = (longlong *)(param_1 + 0x210);
  do {
    plVar1 = (longlong *)*plVar5;
    if (plVar1 != (longlong *)0x0) {
      if (((param_3 == '\0') || (uVar3 != param_2)) || (*(char *)(lVar4 + 0x3c1 + param_1) == '\0'))
      {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
      (**(code **)(*plVar1 + 0x108))(plVar1,uVar2);
    }
    uVar3 = uVar3 + 1;
    lVar4 = lVar4 + 1;
    plVar5 = plVar5 + 1;
  } while (uVar3 < 7);
  lVar4 = FUN_14000f410();
  if (*(int *)(lVar4 + 0x550) == 1) {
    if (param_3 == '\0') {
      *(undefined4 *)(param_1 + 0x3cc) = 0xffffffff;
      *(undefined4 *)(param_1 + 0x3d0) = 0;
    }
    else {
      *(uint *)(param_1 + 0x3cc) = param_2;
      *(undefined4 *)(param_1 + 0x3d0) = 10;
      if (*(char *)((ulonglong)param_2 + 0x3c1 + param_1) != '\0') {
        plVar5 = *(longlong **)(param_1 + 0x1d8 + (longlong)(int)param_2 * 8);
        (**(code **)(*plVar5 + 0x128))(plVar5,0,1);
      }
    }
  }
  return;
}

