
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140674170(int *param_1,byte param_2,char param_3)

{
  int iVar1;
  longlong *plVar2;
  char cVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong lVar6;
  undefined1 *puVar7;
  int iVar8;
  
  lVar6 = _DAT_142ea65b8;
  iVar8 = 0;
  if (_DAT_142ea65b8 != 0) {
    iVar8 = *(int *)(_DAT_142ea65b8 + 0x1600);
    *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_2;
    *(undefined4 *)(lVar6 + 0x15fc) = 1;
  }
  iVar1 = *param_1;
  if ((param_3 != '\0') && (iVar8 == 0)) {
    if (lVar6 != 0) {
      *(undefined4 *)(lVar6 + 0x15fc) = 0;
    }
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if ((plVar2 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), lVar6 = _DAT_142ea65b8, cVar3 != '\0')) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)plVar2[1];
      _DAT_142c6719a = 0;
      lVar6 = _DAT_142c0a268;
      if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
         ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
        lVar6 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x801 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
      puVar7 = (undefined1 *)0x142c65d98;
      for (lVar5 = 0x200; lVar5 != 0; lVar5 = lVar5 + -1) {
        *puVar7 = 0;
        puVar7 = puVar7 + 1;
      }
      if (lVar6 != 0) {
        FUN_140014c70();
        FUN_140014c70();
        FUN_140014510();
      }
      uVar4 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35b98);
      FUN_14064dd30(uVar4,0,0);
      lVar6 = _DAT_142ea65b8;
    }
    if ((iVar1 - 0xbU < 199) && (*(int *)(lVar6 + 0x2048) == 0)) {
      *(undefined4 *)(lVar6 + 0x2048) = 1;
    }
  }
  if (((param_2 != 0) || (iVar1 - 2000U < 1000)) || (iVar1 == 0x1869d)) {
    if (0 < param_1[1]) {
      FUN_141727130(param_1[1],param_1[2] == 0,1);
      lVar6 = _DAT_142ea65b8;
    }
    if ((param_2 != 0) && (0x17ae4 < iVar1 - 3000U)) {
      FUN_141565cc0(_DAT_142e99738 + 0x140,0);
      lVar6 = _DAT_142ea65b8;
    }
  }
  if (iVar8 != 0) {
    if (lVar6 == 0) goto LAB_140674383;
    *(undefined4 *)(lVar6 + 0x1600) = 0;
  }
  if (lVar6 != 0) {
    *(undefined4 *)(lVar6 + 0x15f8) = 0;
    *(undefined4 *)(lVar6 + 0x15fc) = 1;
  }
LAB_140674383:
  return param_1 + 3;
}

