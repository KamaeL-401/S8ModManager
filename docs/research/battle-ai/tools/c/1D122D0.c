
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d122d0(longlong *param_1,int param_2,longlong param_3,int param_4,int param_5,
                  undefined4 param_6,char param_7)

{
  longlong lVar1;
  undefined8 *puVar2;
  longlong lVar3;
  longlong lVar4;
  int *piVar5;
  longlong *plVar6;
  undefined4 uVar7;
  int iVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined1 auStack_498 [32];
  int iStack_478;
  uint uStack_468;
  undefined4 uStack_464;
  undefined4 uStack_460;
  undefined1 auStack_458 [1024];
  ulonglong uStack_58;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_498;
  uStack_460 = param_6;
  if ((param_3 == 0) || (lVar1 = *(longlong *)(param_3 + 0x90), lVar1 == 0)) goto LAB_141d1252e;
  uVar9 = 0;
  uVar7 = 0;
  uStack_464 = 0;
  uVar10 = 0;
  if (*(char *)((longlong)param_1 + 0x112) == '\x01') {
    uVar11 = uVar10;
    if (param_4 != 0) goto LAB_141d12370;
  }
  else {
    if (*(char *)((longlong)param_1 + 0x112) != '\x03') goto LAB_141d1252e;
    uVar7 = 5;
    param_4 = 1;
    uStack_464 = 5;
LAB_141d12370:
    lVar4 = *(longlong *)(lVar1 + 0x20);
    puVar2 = (undefined8 *)(**(code **)(*param_1 + 0x88))(param_1,param_6,uVar7);
    uVar11 = uVar9;
    if ((puVar2 != (undefined8 *)0x0) &&
       (lVar3 = (**(code **)*puVar2)(puVar2), uVar11 = uVar10, lVar3 != 0)) {
      lVar4 = *(longlong *)(lVar4 + 0x10);
      if (lVar4 != 0) {
        plVar6 = (longlong *)(lVar4 + 0xb8);
        lVar4 = (**(code **)(*plVar6 + 0x10))(plVar6,*(undefined2 *)(lVar3 + 0x18));
        uVar11 = lVar4 + 0x30;
      }
    }
  }
  iStack_478 = param_4;
  lVar4 = FUN_141ef4a70(_DAT_142ea6838,lVar1,param_2,uVar11);
  lVar1 = _DAT_142ea6838;
  if (lVar4 == 0) {
    *(uint *)((longlong)param_1 + 0x104) = *(uint *)((longlong)param_1 + 0x104) | 0x40;
    goto LAB_141d1252e;
  }
  uStack_468 = 0;
  FUN_14124e4c0(auStack_458,0,0x400);
  if (param_2 != 0) {
    lVar3 = (longlong)*(int *)(lVar1 + 0x30);
    if (0 < lVar3) {
      piVar5 = (int *)0x1434f7350;
      do {
        if (((piVar5[0x56] == 0) && (*piVar5 <= param_2)) && (param_2 <= piVar5[1])) {
          uVar9 = (ulonglong)(uint)piVar5[0x57];
          FUN_141ee5350(piVar5 + -8,auStack_458,param_2,0);
          goto LAB_141d12464;
        }
        uVar9 = uVar9 + 1;
        piVar5 = piVar5 + 100;
      } while ((longlong)uVar9 < lVar3);
    }
    FUN_141eed160(lVar1 + 0x30,0x93,&uStack_468,auStack_458);
    uVar9 = (ulonglong)uStack_468;
  }
LAB_141d12464:
  if (param_7 == '\0') {
LAB_141d12490:
    if (param_4 == 0) goto LAB_141d12495;
LAB_141d124ea:
    if (*(char *)((longlong)param_1 + 0x112) == '\x03') {
      FUN_141d0f9b0(param_1,param_2);
    }
  }
  else {
    iStack_478 = CONCAT31(iStack_478._1_3_,1);
    if (param_4 != 0) {
      FUN_141ebefd0(param_3 + 0xf8);
      goto LAB_141d12490;
    }
    FUN_141ed2100(param_3,uVar9,uVar11,0);
LAB_141d12495:
    plVar6 = (longlong *)(**(code **)(*param_1 + 0x88))(param_1,uStack_460,uStack_464);
    (**(code **)(*plVar6 + 0x20))(plVar6,lVar4);
    if (*(char *)((longlong)param_1 + 0x112) == '\x03') {
      iVar8 = 2;
      do {
        plVar6 = (longlong *)(**(code **)(*param_1 + 0x88))(param_1,0,iVar8);
        (**(code **)(*plVar6 + 0x20))(plVar6);
        iVar8 = iVar8 + 1;
      } while (iVar8 < 10);
      goto LAB_141d124ea;
    }
  }
  if (param_5 != 0) {
    *(uint *)((longlong)param_1 + 0x104) = *(uint *)((longlong)param_1 + 0x104) & 0xffffffbf;
  }
LAB_141d1252e:
  FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_498);
  return;
}

