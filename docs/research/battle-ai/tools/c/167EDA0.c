
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14167eda0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  longlong lVar2;
  byte bVar3;
  longlong *plVar4;
  uint uVar5;
  uint auStackX_18 [2];
  uint auStackX_20 [2];
  
  uVar5 = 0;
  plVar4 = (longlong *)(param_1 + 0x1d8);
  do {
    if ((param_2 == 0) || (plVar1 = *(longlong **)(param_2 + 0xf8), plVar1 == (longlong *)0x0)) {
      *(undefined4 *)(*plVar4 + 0x1d8) = 0;
    }
    else {
      auStackX_18[0] = (uint)(*(int *)(param_1 + 0x3d4) != 0);
      auStackX_20[0] = uVar5;
      bVar3 = (**(code **)(*plVar1 + 0x10))(plVar1,auStackX_20,auStackX_18);
      lVar2 = *plVar4;
      *(uint *)(lVar2 + 0x1d8) = (uint)bVar3;
      if (bVar3 != 0) {
        lVar2 = *(longlong *)(lVar2 + 0x1d0);
        if (*(char *)(lVar2 + 0x1a0) == '\0') {
          FUN_141d17320(lVar2,_DAT_1421a1cb8,0x37a);
          FUN_141d17320(lVar2,_DAT_1421a1cc0,0x37d);
        }
        else {
          FUN_141d17320(lVar2,_DAT_1421a1cd0,0x37a);
          FUN_141d17320(lVar2,_DAT_1421a1cc8,0x37d);
        }
      }
    }
    uVar5 = uVar5 + 1;
    plVar4 = plVar4 + 1;
  } while (uVar5 < 7);
  return;
}

