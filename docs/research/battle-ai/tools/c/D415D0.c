
void FUN_140d415d0(int *param_1,longlong param_2)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  longlong *plVar4;
  ulonglong *puVar5;
  ulonglong uVar6;
  longlong lVar7;
  uint uVar8;
  ulonglong uVar9;
  int iVar10;
  undefined1 auStackX_8 [8];
  
  uVar2 = *(undefined8 *)(param_1 + 4);
  uVar9 = 0;
  uVar3 = *(undefined8 *)(param_2 + 0x20);
  iVar10 = param_1[6];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_1 + 8);
  param_1[6] = param_1[10];
  LOCK();
  iVar1 = *param_1;
  *param_1 = 0;
  UNLOCK();
  uVar6 = uVar9;
  if (iVar1 != 0) {
    puVar5 = (ulonglong *)FUN_14079a170(uVar3,auStackX_8);
    uVar6 = *puVar5;
  }
  *(ulonglong *)(param_1 + 8) = uVar6;
  param_1[10] = iVar1;
  if (iVar10 == 0) {
    do {
      FUN_1405829f0(uVar3,4,uVar9);
      uVar8 = (int)uVar9 + 1;
      uVar9 = (ulonglong)uVar8;
    } while (uVar8 < 0x10);
  }
  else {
    plVar4 = *(longlong **)(param_1 + 2);
    FUN_14079a440(uVar3,uVar2);
    do {
      lVar7 = (longlong)iVar10;
      (**(code **)(*(longlong *)(param_1 + param_1[iVar10]) + 0x10))(param_1 + param_1[iVar10]);
      iVar10 = (param_1 + lVar7)[1];
      (**(code **)(*plVar4 + 0x58))(plVar4,param_1 + lVar7);
    } while (iVar10 != 0);
    FUN_14079a570(uVar3);
  }
  return;
}

