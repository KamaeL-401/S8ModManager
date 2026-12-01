
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1414593c0(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong uVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 uVar8;
  ushort uVar9;
  ushort uVar10;
  bool bVar11;
  undefined8 uStackX_8;
  
  uStackX_8 = param_1;
  if ((*(longlong **)(param_2 + 0x90) == (longlong *)0x0) ||
     (cVar2 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar2 == '\0')) {
    uVar8 = 0;
  }
  else {
    uVar8 = *(undefined8 *)(*(longlong *)(param_2 + 0x90) + 0x10);
  }
  lVar6 = FUN_1417ea330();
  cVar2 = FUN_1417b95b0(uVar8);
  cVar2 = func_0x0001417ea420(lVar6 + 8,0x5b - (uint)(cVar2 != '\0'));
  if (cVar2 != '\0') {
    if ((*(longlong **)(param_2 + 0x90) == (longlong *)0x0) ||
       (cVar2 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar2 == '\0')) {
      uVar8 = 0;
    }
    else {
      uVar8 = *(undefined8 *)(*(longlong *)(param_2 + 0x90) + 0x10);
    }
    iVar4 = FUN_141464ac0(uVar8);
    bVar11 = iVar4 == 0;
    goto LAB_1414594f6;
  }
  uVar9 = *(ushort *)(_DAT_142e98bc8 + 0x72d0);
  uVar3 = *(undefined4 *)(_DAT_142e98bc8 + 0x72e6);
  uVar10 = (ushort)uVar3;
  if (uVar9 < uVar10) {
LAB_1414594a6:
    uVar3 = *(undefined4 *)(_DAT_142e98bc8 + 0x72d0);
  }
  else {
    if ((uVar9 <= uVar10) && (*(byte *)(_DAT_142e98bc8 + 0x72d2) < (byte)((uint)uVar3 >> 0x10)))
    goto LAB_1414594a6;
    uVar9 = ((uVar9 - uVar10) * 0xc - ((ushort)((uint)uVar3 >> 0x10) & 0xff)) +
            (ushort)*(byte *)(_DAT_142e98bc8 + 0x72d2);
    uVar1 = (ulonglong)uVar9 / 0xc;
    uStackX_8._0_3_ = CONCAT12((char)uVar9 + (char)uVar1 * -0xc + '\x01',(short)uVar1);
    uVar3 = (undefined4)uStackX_8;
  }
  bVar11 = (ushort)(((ushort)((uint)uVar3 >> 0x10) & 0xff) + (short)uVar3 * 0xc) == 1;
LAB_1414594f6:
  if ((((!bVar11) &&
       (plVar7 = (longlong *)FUN_141461470(param_3,*(undefined8 *)(param_2 + 0x98),param_4,0x1d),
       plVar7 != (longlong *)0x0)) && (cVar2 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar2 != '\0')
      ) && (iVar4 = FUN_1417a5ef0(param_2), 0 < iVar4)) {
    iVar5 = FUN_1419465c0(plVar7,param_2);
    lVar6 = FUN_140685840();
    if (*(int *)(lVar6 + 0x3abc) <= iVar5) {
      if (iVar5 < iVar4) {
        iVar4 = iVar5;
      }
      cVar2 = FUN_141934510(param_2,iVar4,&uStackX_8);
      if ((cVar2 != '\0') && (cVar2 = FUN_141946ad0(plVar7), cVar2 == '\0')) {
        uVar8 = FUN_14145c5a0();
        FUN_141946bd0(iVar4,plVar7,uVar8,0,0,0,0,0);
      }
    }
  }
  return;
}

