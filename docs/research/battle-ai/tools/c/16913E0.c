
void FUN_1416913e0(longlong *param_1,int param_2)

{
  longlong *plVar1;
  longlong lVar2;
  ulonglong uVar3;
  
  if ((*param_1 != 0) && (plVar1 = (longlong *)param_1[1], plVar1 != (longlong *)0x0)) {
    lVar2 = param_1[2];
    if (lVar2 != param_1[3]) {
      if ((param_2 == 0) && (uVar3 = param_1[3] - lVar2 >> 2, 1 < uVar3)) {
        if (*(int *)(*param_1 + 0x1b0) != *(int *)(lVar2 + -8 + uVar3 * 4)) {
          (**(code **)(*plVar1 + 0x108))(plVar1,1);
          FUN_141683cb0(param_1[1],*(undefined4 *)(param_1[3] + -4));
          FUN_141683b90(param_1[1]);
          (**(code **)(*(longlong *)*param_1 + 0x108))((longlong *)*param_1,1);
          FUN_141683320(*param_1,*(undefined4 *)
                                  (param_1[2] + -8 + (param_1[3] - param_1[2] >> 2) * 4));
          FUN_141683550(*param_1,*(int *)(param_1[2] + -8 + (param_1[3] - param_1[2] >> 2) * 4) != 0
                       );
          *(undefined1 *)(param_1 + 5) = 1;
          param_1[3] = param_1[3] + -4;
          return;
        }
      }
      else {
        FUN_1416834b0();
        *(undefined1 *)(param_1 + 5) = 1;
      }
      param_1[3] = param_1[3] + -4;
    }
  }
  return;
}

