
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bcb6d0(longlong param_1,uint param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong *plVar7;
  uint uVar8;
  longlong *plVar9;
  bool bVar10;
  undefined4 auStack_68 [2];
  undefined1 *puStack_60;
  undefined4 uStack_58;
  undefined *puStack_50;
  longlong lStack_48;
  undefined8 uStack_40;
  
  uStack_40 = 0x141bcb6f9;
  lVar6 = FUN_14000f740();
  bVar10 = *(int *)(lVar6 + 8) == 4;
  plVar9 = (longlong *)0x0;
  plVar4 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  plVar7 = plVar9;
  if (plVar4 != (longlong *)0x0) {
    uStack_40 = 0x141bcb71f;
    cVar2 = (**(code **)(*plVar4 + 0x48))(plVar4);
    if (cVar2 != '\0') {
      plVar7 = (longlong *)plVar4[4];
    }
  }
  uVar8 = param_2 - *(uint *)(param_1 + 0x1628);
  if (param_2 < *(uint *)(param_1 + 0x1628)) {
    uVar8 = param_2;
  }
  uStack_40 = 0x141bcb744;
  FUN_141b95110(param_1,uVar8);
  if (plVar4 != (longlong *)0x0) {
    uStack_40 = 0x141bcb75c;
    cVar2 = (**(code **)(*plVar4 + 0x48))(plVar4);
    if ((cVar2 != '\0') && (plVar7 != (longlong *)plVar4[4])) {
      bVar10 = true;
      goto LAB_141bcb80a;
    }
    uStack_40 = 0x141bcb777;
    cVar2 = (**(code **)(*plVar4 + 0x48))(plVar4);
    if (cVar2 != '\0') {
      plVar9 = (longlong *)plVar4[3];
    }
  }
  if (plVar7 != (longlong *)0x0) {
    uStack_40 = 0x141bcb78d;
    cVar2 = (**(code **)(*plVar7 + 0x48))(plVar7);
    if ((cVar2 != '\0') && (plVar9 != (longlong *)0x0)) {
      uStack_40 = 0x141bcb79f;
      cVar2 = (**(code **)(*plVar9 + 0x48))(plVar9);
      if ((cVar2 != '\0') && (((char)plVar9[0x3c] == '\0' && ((*(byte *)(plVar9 + 0x51) & 4) == 0)))
         ) {
        uStack_40 = 0x141bcb7bd;
        plVar7 = (longlong *)FUN_1417121d0(plVar7);
        if (plVar7 != plVar9) {
          uStack_40 = 0x141bcb7ca;
          iVar3 = FUN_141712d70(plVar9);
          if (0 < iVar3) {
            bVar10 = true;
            goto LAB_141bcb80a;
          }
        }
      }
    }
  }
  if (*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) {
    uStack_40 = 0x141bcb7ec;
    cVar2 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))();
    if ((cVar2 != '\0') && (plVar4 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      bVar10 = true;
    }
  }
LAB_141bcb80a:
  uStack_40 = 0x141bcb80f;
  cVar2 = FUN_141c67f90();
  if ((cVar2 == '\0') && (!bVar10)) {
    uStack_40 = 0x141bcb82c;
    lVar6 = FUN_14000f740();
    if (1 < *(uint *)(lVar6 + 8)) {
      uStack_40 = 0x141bcb837;
      lVar6 = FUN_14000f740();
      if (*(int *)(lVar6 + 8) != 4) {
        return;
      }
    }
    plVar4 = (longlong *)FUN_14000f740();
    FUN_141d0f360(plVar4);
    FUN_141d0f2d0(plVar4);
    piVar1 = (int *)(*plVar4 + 0x1c0);
    FUN_1416291f0(*plVar4,200,piVar1);
    iVar3 = *piVar1;
    *(uint *)(plVar4 + 1) = 3 - (uint)(iVar3 != 0);
    cVar2 = FUN_141c67f90(-iVar3);
    if (cVar2 == '\0') {
      lVar6 = FUN_14000f0b0();
      lVar6 = *(longlong *)(lVar6 + 0x48);
      if (lVar6 != 0) {
        puStack_60 = &stack0x00000008;
        auStack_68[0] = 200;
        puStack_50 = &UNK_1425c3930;
        uStack_58 = 0;
        lStack_48 = lVar6;
        uVar5 = FUN_14000f0b0();
        FUN_140127690(uVar5,&UNK_1425c3ad0,auStack_68,&puStack_50);
        lVar6 = *(longlong *)(lVar6 + 0x50);
        if (lVar6 != 0) {
          LOCK();
          *(undefined4 *)(lVar6 + 0x70) = 1;
          UNLOCK();
          SetEvent(*(undefined8 *)(lVar6 + 0x60));
          WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x20),0xffffffff);
        }
      }
    }
    return;
  }
  return;
}

