
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b833e0(longlong param_1,short *param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  code *pcVar4;
  char cVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  longlong lVar9;
  longlong *plVar10;
  byte bVar11;
  
  sVar1 = *param_2;
  if (((sVar1 < 1) || ((int)sVar1 == *(int *)(param_1 + 0x54cc))) &&
     (*(char *)(param_1 + 0x5174) == '\0')) {
    return;
  }
  plVar10 = (longlong *)0x0;
  if (sVar1 < 1) {
    return;
  }
  if (*(char *)(param_1 + 0x14c) != '\0') {
    return;
  }
  iVar3 = *(int *)(param_1 + 0x54cc);
  if ((_DAT_142ea65b8 == 0) || (_DAT_142ea65b8 == -0x110)) {
    bVar11 = 0;
  }
  else {
    bVar11 = (byte)(*(uint *)(_DAT_142ea65b8 + 300) >> 2) & 1;
  }
  *(int *)(param_1 + 0x54cc) = (int)sVar1;
  if (bVar11 == 0) {
    FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),3,0,param_4,0);
    FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),4);
    FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),0,0);
    FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),1);
    FUN_1417c24c0(*(undefined8 *)(param_1 + 0x140),2);
  }
  FUN_1417c3190(*(undefined8 *)(param_1 + 0x140));
  if (iVar3 == 0) {
    FUN_1417d69d0(*(undefined8 *)(*(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488) + 0x1e8));
  }
  uVar2 = *(ushort *)(*(longlong *)(param_1 + 0x140) + 0x504);
  if ((ushort)(uVar2 - 1) < 0x4b0) {
    if (0x4b0 < (ulonglong)uVar2) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
    plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar2 * 8);
  }
  uVar6 = FUN_1417f4470();
  uVar6 = FUN_140014490(uVar6);
  if ((plVar10 != (longlong *)0x0) &&
     (cVar5 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar5 != '\0')) {
    uVar7 = func_0x0001417101f0(plVar10);
    uVar8 = FUN_140014c70();
    FUN_140014c50(uVar8,uVar6,0x2000,uVar7);
    lVar9 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
    FUN_141d17190(*(longlong *)(lVar9 + 0x218) + 0x140,5,uVar6);
    FUN_1417d9b50(*(undefined8 *)(lVar9 + 0x218));
  }
  if (bVar11 == 0) {
    lVar9 = FUN_14000f740();
    if ((*(int *)(lVar9 + 8) != 4) && (lVar9 = FUN_14000f740(), 1 < *(uint *)(lVar9 + 8)))
    goto LAB_141b8362f;
    if (0 < *param_2) {
      FUN_141d11920();
    }
  }
  lVar9 = FUN_140127280();
  if ((*(int *)(lVar9 + 8) == 4) || (lVar9 = FUN_140127280(), *(uint *)(lVar9 + 8) < 2)) {
    uVar6 = FUN_140127280();
    FUN_141d12ff0(uVar6);
  }
  *(undefined4 *)(param_1 + 0x148) = 0;
  *(undefined1 *)(param_1 + 0x14c) = 0;
LAB_141b8362f:
  if (*(char *)(param_1 + 0x54d8) == '\0') {
    FUN_141b826f0(param_1);
  }
  if ((*(char *)(param_1 + 0x149) == '\0') && (*(char *)(param_1 + 0x148) != '\0')) {
    *(undefined1 *)(param_1 + 0x149) = 1;
  }
  return;
}

