
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bc8130(longlong param_1)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  int aiStack_58 [4];
  undefined *puStack_48;
  longlong lStack_40;
  undefined **ppuStack_10;
  
  lVar3 = FUN_14000f740();
  if (*(int *)(lVar3 + 8) == 4) {
LAB_141bc8158:
    plVar4 = (longlong *)FUN_14000f740();
    FUN_141d0f360(plVar4);
    FUN_141d0f2d0(plVar4);
    piVar1 = (int *)(*plVar4 + 0x1c0);
    FUN_1416291f0(*plVar4,0,piVar1);
    *(uint *)(plVar4 + 1) = 3 - (uint)(*piVar1 != 0);
  }
  else {
    lVar3 = FUN_14000f740();
    if (*(uint *)(lVar3 + 8) < 2) goto LAB_141bc8158;
  }
  lVar3 = FUN_140127280();
  if (*(int *)(lVar3 + 8) == 5) {
LAB_141bc81ab:
    plVar4 = (longlong *)FUN_140127280();
    FUN_141d0efd0(plVar4);
    FUN_141d0f2d0(plVar4);
    piVar1 = (int *)(*plVar4 + 0x1c0);
    FUN_141629440(*plVar4,0,piVar1);
    *(uint *)(plVar4 + 1) = (uint)(*piVar1 == 0);
  }
  else {
    lVar3 = FUN_140127280();
    if (*(int *)(lVar3 + 8) - 2U < 2) goto LAB_141bc81ab;
  }
  lVar3 = FUN_14000f0b0();
  iVar2 = *(int *)(param_1 + 4);
  aiStack_58[1] = 1;
  aiStack_58[2] = 0;
  aiStack_58[3] = 0;
  lVar3 = *(longlong *)(lVar3 + 0x48);
  puStack_48 = &UNK_1426ce888;
  ppuStack_10 = &puStack_48;
  aiStack_58[0] = iVar2;
  lStack_40 = lVar3;
  uVar5 = FUN_14000f0b0();
  FUN_1400d5b00(uVar5,&UNK_14209f4e8,aiStack_58,&puStack_48);
  lVar3 = *(longlong *)(lVar3 + 0x50);
  if (lVar3 != 0) {
    LOCK();
    *(undefined4 *)(lVar3 + 0x70) = 1;
    UNLOCK();
    SetEvent(*(undefined8 *)(lVar3 + 0x60));
    WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar3 + 8) + 0x20));
  }
  if (iVar2 == 5) {
    lVar3 = FUN_140127280();
    if (*(int *)(lVar3 + 8) != 4) {
      lVar3 = FUN_140127280();
      if (1 < *(uint *)(lVar3 + 8)) goto LAB_141bc82b8;
    }
    plVar4 = (longlong *)FUN_140127280();
    FUN_141d0efd0(plVar4);
    FUN_141d0f2d0(plVar4);
    piVar1 = (int *)(*plVar4 + 0x1c0);
    FUN_1416291f0(*plVar4,0,piVar1);
    *(uint *)(plVar4 + 1) = 3 - (uint)(*piVar1 != 0);
  }
LAB_141bc82b8:
  if ((((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
      ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) && (_DAT_142ea65b8 != -0x110)) {
    *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffb;
  }
  return;
}

