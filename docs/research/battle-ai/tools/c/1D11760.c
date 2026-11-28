
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d11760(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined1 auStackX_8 [8];
  undefined *puStack_48;
  longlong lStack_40;
  undefined **ppuStack_10;
  
  if ((((_DAT_142efd528 < 1) && (_DAT_142efd534 != 0)) && (_DAT_142efd53c != 0)) &&
     (_DAT_142efd4e4 != 0)) {
    iVar3 = _DAT_142efd4e0 + 199;
    if (-1 < _DAT_142efd4e0 + -1) {
      iVar3 = _DAT_142efd4e0 + -1;
    }
    if (*(int *)((longlong)iVar3 * 0x2b0 + 0x142edbdf8) != 0) {
      bVar1 = true;
      _DAT_142efd53c = 0;
      goto LAB_141d117ca;
    }
  }
  bVar1 = false;
LAB_141d117ca:
  cVar2 = FUN_141c67f90();
  if ((cVar2 == '\0') && (_DAT_142efd4e4 != 0)) {
    iVar3 = _DAT_142efd4e0 + 199;
    if (-1 < _DAT_142efd4e0 + -1) {
      iVar3 = _DAT_142efd4e0 + -1;
    }
    if (*(int *)((longlong)iVar3 * 0x2b0 + 0x142edbdf8) != 0) {
      lVar4 = FUN_14000f0b0();
      lVar4 = *(longlong *)(lVar4 + 0x48);
      if (lVar4 != 0) {
        puStack_48 = &UNK_1427020e0;
        ppuStack_10 = &puStack_48;
        lStack_40 = lVar4;
        uVar5 = FUN_14000f0b0();
        FUN_140746360(uVar5,param_2,auStackX_8,&puStack_48);
        FUN_141be4fd0(lVar4);
      }
    }
  }
  if (bVar1) {
    _DAT_142efd53c = 1;
  }
  return;
}

