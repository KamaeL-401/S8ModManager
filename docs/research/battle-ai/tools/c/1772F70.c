
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141772f70(longlong *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined *puVar10;
  int iVar11;
  undefined1 auStack_338 [32];
  undefined8 uStack_318;
  int aiStack_308 [2];
  char cStack_300;
  undefined8 *puStack_2f8;
  char cStack_2f0;
  undefined4 uStack_2e8;
  undefined2 uStack_2e4;
  undefined1 auStack_2e2 [130];
  undefined4 uStack_260;
  undefined1 auStack_25c [520];
  undefined4 uStack_54;
  ulonglong uStack_48;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_338;
  cVar7 = (**(code **)(*param_1 + 0x48))();
  if ((cVar7 != '\0') && (iVar1 = *param_2, iVar1 != 0)) {
    iVar2 = param_2[1];
    iVar5 = param_2[2];
    iVar6 = param_2[6];
    puVar3 = *(undefined8 **)(param_2 + 4);
    iVar11 = 0;
    if (((char)param_1[0x3c] == '\0') && ((*(byte *)(param_1 + 0x51) & 4) == 0)) {
      plVar4 = (longlong *)param_1[0x18];
      if ((plVar4 != (longlong *)0x0) &&
         (cVar7 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar7 != '\0')) {
        aiStack_308[1] = 0;
        aiStack_308[0] = iVar1;
        cStack_300 = (char)iVar5;
        puStack_2f8 = puVar3;
        cStack_2f0 = (char)iVar6;
        FUN_141785b60(plVar4[4],aiStack_308);
      }
    }
    else {
      iVar11 = *(int *)((longlong)param_1 + 500);
      func_0x0001416fce90(param_1,iVar1);
      iVar11 = *(int *)((longlong)param_1 + 500) - iVar11;
    }
    if (((char)iVar5 != '\0') &&
       ((((char)param_1[0x3c] != '\0' || ((*(byte *)(param_1 + 0x51) & 4) != 0)) &&
        (cVar7 = FUN_1417b95b0(param_1), cVar7 != '\0')))) {
      FUN_141720240(&DAT_142c64650);
      DAT_142c671ac = (undefined1)param_1[1];
      uVar9 = 0x3a9bf;
      _DAT_142c671ad = 0;
      _DAT_142c65d70 = *(int *)((longlong)param_1 + 500);
      _DAT_142c65d78 = 0;
      _DAT_142c65d80 = 0;
      if (iVar1 < 1) {
        uVar9 = 0x3a9c0;
      }
      _DAT_142c65d74 = iVar1;
      uVar9 = FUN_14171cec0(&DAT_142c64650,uVar9);
      if (puVar3 == (undefined8 *)0x0) {
        FUN_14000fd60(uVar9,0,0);
      }
      else {
        FUN_141d1b4a0(*puVar3,uVar9);
      }
    }
    if (((char)iVar6 != '\0') &&
       (((char)param_1[0x3c] != '\0' || ((*(byte *)(param_1 + 0x51) & 4) != 0)))) {
      if (iVar11 < 1) {
        if (-1 < iVar11) goto LAB_14177335a;
        FUN_14124e4c0(auStack_2e2,0,0x80);
        uStack_260 = 0;
        FUN_14124e4c0(auStack_25c,0,0x208);
        uStack_54 = 0xffffffff;
        uStack_2e8 = 1;
        uStack_2e4 = *(undefined2 *)(param_1[0x18] + 8);
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = *(undefined2 *)(param_1[0x18] + 8);
        DAT_142c671ac = (undefined1)param_1[1];
        _DAT_142c671ad = 0;
        _DAT_142c65d70 = iVar11;
        uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa19);
        uVar8 = FUN_140014c70();
        puVar10 = &UNK_142010e1c;
        uStack_318 = uVar9;
      }
      else {
        FUN_14124e4c0(auStack_2e2,0,0x80);
        uStack_260 = 0;
        FUN_14124e4c0(auStack_25c,0,0x208);
        uStack_54 = 0xffffffff;
        uStack_2e8 = 1;
        uStack_2e4 = *(undefined2 *)(param_1[0x18] + 8);
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = *(undefined2 *)(param_1[0x18] + 8);
        DAT_142c671ac = (undefined1)param_1[1];
        _DAT_142c671ad = 0;
        if (iVar2 < 1) {
          puVar10 = &UNK_142010c1c;
          uVar9 = 0x3aa18;
          _DAT_142c65d70 = iVar11;
        }
        else {
          _DAT_142c65d78 = 0;
          _DAT_142c65d80 = 0;
          puVar10 = &UNK_142010d3c;
          _DAT_142c65d70 = iVar11 - iVar2;
          if (iVar11 - iVar2 < 1) {
            _DAT_142c65d70 = 0;
          }
          uVar9 = 0x3aa9e;
          _DAT_142c65d74 = iVar2;
          if (iVar11 <= iVar2) {
            _DAT_142c65d74 = iVar11;
          }
        }
        uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar9);
        uVar8 = FUN_140014c70();
        uStack_318 = uVar9;
      }
      FUN_140014c50(uVar8,auStack_25c,0x208,puVar10);
      FUN_141389590(0x142edbb60,&uStack_2e8,1);
    }
  }
LAB_14177335a:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_338);
  return;
}

