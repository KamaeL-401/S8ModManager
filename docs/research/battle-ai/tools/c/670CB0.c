
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140670cb0(int *param_1,byte param_2,char param_3)

{
  int iVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  ushort uVar5;
  undefined8 uVar6;
  longlong lVar7;
  int iVar8;
  
  lVar7 = _DAT_142ea65b8;
  iVar8 = 0;
  if (_DAT_142ea65b8 != 0) {
    iVar8 = *(int *)(_DAT_142ea65b8 + 0x1600);
    *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_2;
    *(undefined4 *)(lVar7 + 0x15fc) = 1;
  }
  iVar1 = *param_1;
  if ((param_3 != '\0') && (iVar8 == 0)) {
    if (lVar7 != 0) {
      *(undefined4 *)(lVar7 + 0x15fc) = 0;
    }
    uVar5 = FUN_141b45c10(param_1[1],0);
    if ((((((ushort)(uVar5 - 1) < 0x1450) &&
          (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar5 * 8),
          plVar2 != (longlong *)0x0)) &&
         (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
        ((plVar3 = (longlong *)plVar2[2], plVar3 != (longlong *)0x0 &&
         (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 != '\0')))) &&
       (2 < (byte)((char)plVar3[1] - 0xcU))) {
      FUN_141720240(&DAT_142c64650);
      _DAT_142c67198 = (undefined2)plVar2[1];
      _DAT_142c6719a = 0;
      uVar6 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35ba9);
      FUN_14064dd30(uVar6,0,0);
    }
    lVar7 = _DAT_142ea65b8;
    if ((iVar1 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
      *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
    }
  }
  if (((param_2 != 0) || (iVar1 - 2000U < 1000)) || (iVar1 == 0x1869d)) {
    uVar5 = FUN_141b45c10(param_1[1],0);
    if ((((ushort)(uVar5 - 1) < 0x1450) &&
        (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar5 * 8),
        plVar2 != (longlong *)0x0)) &&
       (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) {
      *(undefined1 *)((longlong)plVar2 + 0x309) = 1;
    }
    lVar7 = _DAT_142ea65b8;
    if ((param_2 != 0) && (0x17ae4 < iVar1 - 3000U)) {
      FUN_141565cc0(_DAT_142e99738 + 0x140,0);
      lVar7 = _DAT_142ea65b8;
    }
  }
  if (iVar8 != 0) {
    if (lVar7 == 0) goto LAB_140670ec4;
    *(undefined4 *)(lVar7 + 0x1600) = 0;
  }
  if (lVar7 != 0) {
    *(undefined4 *)(lVar7 + 0x15f8) = 0;
    *(undefined4 *)(lVar7 + 0x15fc) = 1;
  }
LAB_140670ec4:
  return param_1 + 2;
}

