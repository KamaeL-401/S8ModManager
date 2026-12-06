
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140672b60(int *param_1,byte param_2,char param_3)

{
  int iVar1;
  longlong *plVar2;
  char cVar3;
  undefined8 uVar4;
  longlong lVar5;
  int iVar6;
  
  lVar5 = _DAT_142ea65b8;
  iVar6 = 0;
  if (_DAT_142ea65b8 != 0) {
    iVar6 = *(int *)(_DAT_142ea65b8 + 0x1600);
    *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_2;
    *(undefined4 *)(lVar5 + 0x15fc) = 1;
  }
  iVar1 = *param_1;
  if ((param_3 != '\0') && (iVar6 == 0)) {
    if (lVar5 != 0) {
      *(undefined4 *)(lVar5 + 0x15fc) = 0;
    }
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if ((plVar2 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), lVar5 = _DAT_142ea65b8, cVar3 != '\0')) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)plVar2[1];
      _DAT_142c6719a = 0;
      uVar4 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35b97);
      FUN_14064dd30(uVar4,0,0);
      lVar5 = _DAT_142ea65b8;
    }
    if ((iVar1 - 0xbU < 199) && (*(int *)(lVar5 + 0x2048) == 0)) {
      *(undefined4 *)(lVar5 + 0x2048) = 1;
    }
  }
  if (((param_2 != 0) || (iVar1 - 2000U < 1000)) || (iVar1 == 0x1869d)) {
    if (0 < param_1[1]) {
      FUN_141727260(param_1[1],0);
      lVar5 = _DAT_142ea65b8;
    }
    if ((param_2 != 0) && (0x17ae4 < iVar1 - 3000U)) {
      FUN_141565cc0(_DAT_142e99738 + 0x140,0);
      lVar5 = _DAT_142ea65b8;
    }
  }
  if (iVar6 != 0) {
    if (lVar5 == 0) goto LAB_140672cfc;
    *(undefined4 *)(lVar5 + 0x1600) = 0;
  }
  if (lVar5 != 0) {
    *(undefined4 *)(lVar5 + 0x15f8) = 0;
    *(undefined4 *)(lVar5 + 0x15fc) = 1;
  }
LAB_140672cfc:
  return param_1 + 3;
}

