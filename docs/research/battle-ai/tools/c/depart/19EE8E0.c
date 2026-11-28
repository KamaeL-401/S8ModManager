
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419ee8e0(longlong *param_1,undefined8 param_2)

{
  uint uVar1;
  longlong *plVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  uint *puVar8;
  undefined1 auStackX_8 [8];
  undefined4 auStackX_18 [4];
  
  if ((char)param_1[0x34] != '\0') {
    (**(code **)(*param_1 + 0x238))(param_1,0);
    *(undefined1 *)(param_1 + 0x34) = 0;
  }
  FUN_141edfbc0(param_1,param_2);
  lVar6 = FUN_14000f410();
  if (*(char *)(lVar6 + 0x604) != '\0') goto LAB_1419eea26;
  lVar6 = FUN_14000f410();
  if (*(int *)(lVar6 + 0x578) != 0) goto LAB_1419eea26;
  lVar6 = FUN_14000f410();
  if (*(int *)(lVar6 + 0x550) == 1) {
    FUN_14000f410();
    goto LAB_1419eea26;
  }
  uVar7 = FUN_1400cfca0();
  lVar6 = FUN_14000f410();
  cVar4 = func_0x0001417ed510(uVar7,5 - (uint)(*(int *)(lVar6 + 0x5f8) != 0));
  if (cVar4 == '\0') {
    iVar5 = FUN_1417eddc0(1);
    if (iVar5 == 0) {
      puVar8 = (uint *)FUN_1400d4d40();
      uVar1 = puVar8[((ulonglong)*puVar8 + 1) * 3];
      if (puVar8[((ulonglong)puVar8[1] + 1) * 3] == 2) {
        if (uVar1 != 0) goto LAB_1419ee9bb;
LAB_1419eea54:
        bVar3 = true;
      }
      else {
        if ((puVar8[((ulonglong)puVar8[1] + 1) * 3] == 3) && (uVar1 == 0)) goto LAB_1419eea54;
LAB_1419ee9bb:
        bVar3 = false;
      }
      if ((uVar1 != 1) && (!bVar3)) goto LAB_1419eea26;
      iVar5 = FUN_1417ed920(puVar8);
      if (iVar5 != 0) goto LAB_1419eea26;
    }
  }
  FUN_141565f40(_DAT_142e99738 + 0x140,0x3b,0,0,1);
  FUN_1417ee130();
  plVar2 = (longlong *)param_1[0x131];
  if (plVar2 != (longlong *)0x0) {
    auStackX_18[0] = 0;
    auStackX_8[0] = 7;
    (**(code **)(*plVar2 + 0x10))(plVar2,auStackX_8,auStackX_18);
  }
LAB_1419eea26:
  if ((longlong *)param_1[0xb5] != (longlong *)0x0) {
    (**(code **)(*(longlong *)param_1[0xb5] + 8))();
  }
  return;
}

