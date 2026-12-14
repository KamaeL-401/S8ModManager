
void FUN_141862170(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  char cVar4;
  longlong lVar5;
  
  FUN_141856a00(*(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x68),
                *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x60),0);
  plVar3 = *(longlong **)(param_1 + 0x10);
  cVar4 = (**(code **)(*plVar3 + 0x18))();
  if (cVar4 != '\0') {
    *(undefined1 *)(plVar3 + 7) = 1;
    if (plVar3[6] != 0) {
      *(undefined4 *)((longlong)plVar3 + 0x3c) = 5;
      plVar1 = (longlong *)plVar3[6];
      plVar3[6] = 0;
      (**(code **)(*plVar1 + 0x18))(plVar1);
      FUN_1400ecd10(plVar3 + 1,plVar1);
      *(undefined4 *)((longlong)plVar3 + 0x3c) = 0;
    }
    lVar5 = (**(code **)(*plVar3 + 0x10))(plVar3,5);
    lVar2 = plVar3[6];
    plVar3[6] = lVar5;
    if (lVar2 != 0) {
      FUN_1400ecd10();
    }
    if ((longlong *)plVar3[6] != (longlong *)0x0) {
      (**(code **)(*(longlong *)plVar3[6] + 8))();
    }
    *(undefined1 *)(plVar3 + 7) = 0;
  }
  return;
}

