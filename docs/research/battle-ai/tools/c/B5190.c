
void FUN_1400b5190(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  longlong *plVar4;
  code *pcVar5;
  undefined8 uVar6;
  longlong *plVar7;
  
  plVar7 = *(longlong **)*param_1;
  for (; param_2 != param_3; param_2 = (undefined8 *)*param_2) {
    if (plVar7 == (longlong *)*param_1) goto LAB_1400b51f0;
    FUN_1400b59a0(param_1,plVar7,param_2 + 2);
    plVar7 = (longlong *)*plVar7;
  }
LAB_1400b5232:
  plVar3 = (longlong *)*param_1;
  if (plVar7 == (longlong *)*plVar3) {
    FUN_1400afec0(param_1);
  }
  else {
    while (plVar7 != plVar3) {
      plVar4 = (longlong *)*plVar7;
      *(longlong **)plVar7[1] = plVar4;
      lVar1 = *plVar7;
      *(longlong *)(lVar1 + 8) = plVar7[1];
      param_1[1] = param_1[1] + -1;
      FUN_1400b0010(lVar1,plVar7);
      plVar7 = plVar4;
    }
  }
  return;
LAB_1400b51f0:
  for (; param_2 != param_3; param_2 = (undefined8 *)*param_2) {
    lVar1 = *param_1;
    puVar2 = *(undefined8 **)(lVar1 + 8);
    uVar6 = FUN_1400b10a0();
    if (param_1[1] == 0x766723d83959e) {
      FUN_141227b78(&UNK_142575aa0);
      pcVar5 = (code *)swi(3);
      (*pcVar5)();
      return;
    }
    param_1[1] = param_1[1] + 1;
    *(undefined8 *)(lVar1 + 8) = uVar6;
    *puVar2 = uVar6;
  }
  goto LAB_1400b5232;
}

