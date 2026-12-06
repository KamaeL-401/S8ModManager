
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140672470(int *param_1,byte param_2,char param_3)

{
  int iVar1;
  longlong *plVar2;
  char cVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined1 *puVar7;
  int iVar8;
  
  lVar4 = _DAT_142ea65b8;
  if (_DAT_142ea65b8 == 0) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)(_DAT_142ea65b8 + 0x1600);
    *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_2;
    *(undefined4 *)(lVar4 + 0x15fc) = 1;
  }
  iVar1 = *param_1;
  if ((param_3 != '\0') && (iVar8 == 0)) {
    if (lVar4 != 0) {
      *(undefined4 *)(lVar4 + 0x15fc) = 0;
    }
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if ((plVar2 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), lVar4 = _DAT_142ea65b8, cVar3 != '\0')) {
      FUN_141720240(&DAT_142c64650);
      lVar4 = FUN_141b45160(plVar2);
      puVar7 = (undefined1 *)0x142c65d98;
      for (lVar6 = 0x200; lVar6 != 0; lVar6 = lVar6 + -1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      if (lVar4 != 0) {
        FUN_140014c70();
        FUN_140014c70();
        FUN_140014510();
      }
      _DAT_142c65d70 = param_1[1] + *(int *)(_DAT_142e98bc8 + 0x5bb8);
      if (_DAT_142c65d70 < 0) {
        _DAT_142c65d70 = 0;
      }
      else if (99999 < _DAT_142c65d70) {
        _DAT_142c65d70 = 99999;
      }
      _DAT_142c65d70 = _DAT_142c65d70 - *(int *)(_DAT_142e98bc8 + 0x5bb8);
      uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35c41);
      FUN_14064dd30(uVar5,0,0);
      lVar4 = _DAT_142ea65b8;
    }
    if ((iVar1 - 0xbU < 199) && (*(int *)(lVar4 + 0x2048) == 0)) {
      *(undefined4 *)(lVar4 + 0x2048) = 1;
    }
  }
  if (((param_2 != 0) || (iVar1 - 2000U < 1000)) || (iVar1 == 0x1869d)) {
    if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
       (cVar3 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(),
       lVar4 = _DAT_142ea65b8, cVar3 != '\0')) {
      FUN_141798090(param_1[1],param_1[2] == 0,param_1[2] == 0,0,0);
      lVar4 = _DAT_142ea65b8;
    }
    if ((param_2 != 0) && (0x17ae4 < iVar1 - 3000U)) {
      FUN_141565cc0(_DAT_142e99738 + 0x140,0);
      lVar4 = _DAT_142ea65b8;
    }
  }
  if (iVar8 != 0) {
    if (lVar4 == 0) goto LAB_14067268b;
    *(undefined4 *)(lVar4 + 0x1600) = 0;
  }
  if (lVar4 != 0) {
    *(undefined4 *)(lVar4 + 0x15f8) = 0;
    *(undefined4 *)(lVar4 + 0x15fc) = 1;
  }
LAB_14067268b:
  return param_1 + 3;
}

