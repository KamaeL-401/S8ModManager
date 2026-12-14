
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_14067cd90(int *param_1,byte param_2,char param_3)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  
  lVar3 = _DAT_142ea65b8;
  if (_DAT_142ea65b8 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(_DAT_142ea65b8 + 0x1600);
    *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_2;
    *(undefined4 *)(lVar3 + 0x15fc) = 1;
  }
  iVar1 = *param_1;
  if ((param_3 != '\0') && (iVar2 == 0)) {
    if (lVar3 != 0) {
      *(undefined4 *)(lVar3 + 0x15fc) = 0;
    }
    if ((iVar1 - 0xbU < 199) && (*(int *)(lVar3 + 0x2048) == 0)) {
      *(undefined4 *)(lVar3 + 0x2048) = 1;
    }
  }
  if (((param_2 != 0) || (iVar1 - 2000U < 1000)) || (iVar1 == 0x1869d)) {
    if (*(char *)(_DAT_142e98bc8 + 0x1ed59f) == '\0') {
      FUN_141b42700(param_1[1]);
      lVar3 = _DAT_142ea65b8;
    }
    if ((param_2 != 0) && (0x17ae4 < iVar1 - 3000U)) {
      FUN_141565cc0(_DAT_142e99738 + 0x140,0);
      lVar3 = _DAT_142ea65b8;
    }
  }
  if (iVar2 != 0) {
    if (lVar3 == 0) goto LAB_14067cea4;
    *(undefined4 *)(lVar3 + 0x1600) = 0;
  }
  if (lVar3 != 0) {
    *(undefined4 *)(lVar3 + 0x15f8) = 0;
    *(undefined4 *)(lVar3 + 0x15fc) = 1;
  }
LAB_14067cea4:
  return param_1 + 2;
}

