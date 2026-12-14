
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_141be3560(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  int iVar5;
  longlong lVar6;
  uint uVar7;
  longlong *plVar8;
  
  lVar6 = FUN_14000f0b0();
  if (*(char *)(lVar6 + 0x50) != '\0') {
    plVar8 = *(longlong **)(lVar6 + 0x20);
    plVar1 = plVar8 + *(longlong *)(lVar6 + 0x10);
    for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
      iVar5 = FUN_141f3ae00(*plVar8 + 0x71,&UNK_1420a01e0);
      if (iVar5 == 0) goto LAB_141be35b9;
    }
  }
  cVar2 = FUN_141727770();
  if (cVar2 == '\0') {
    lVar6 = FUN_14000f0b0();
    if (*(char *)(lVar6 + 0x50) != '\0') {
      plVar8 = *(longlong **)(lVar6 + 0x20);
      plVar1 = plVar8 + *(longlong *)(lVar6 + 0x10);
      for (; plVar8 != plVar1; plVar8 = plVar8 + 1) {
        iVar5 = FUN_141f3ae00(*plVar8 + 0x71,&UNK_1420a01c8);
        if (iVar5 == 0) {
          uVar4 = FUN_141896ce0();
          uVar7 = *(byte *)(_DAT_142e98bc8 + 0x72d2) - 1;
          if (uVar7 < 0xc) {
            cVar2 = (char)((ulonglong)uVar7 / 3) + '\x01';
          }
          else {
            cVar2 = '\0';
          }
          uVar3 = FUN_141896610(cVar2);
          cVar2 = FUN_141bdaff0(param_1 + 0x860,uVar4,uVar3);
          return cVar2 == '\0';
        }
      }
    }
    return false;
  }
LAB_141be35b9:
  uVar4 = FUN_1416addc0();
  uVar7 = *(byte *)(_DAT_142e98bc8 + 0x72d2) - 1;
  if (uVar7 < 0xc) {
    cVar2 = (char)((ulonglong)uVar7 / 3) + '\x01';
  }
  else {
    cVar2 = '\0';
  }
  cVar2 = FUN_141bdaff0(param_1 + 0xb78,uVar4,cVar2);
  return cVar2 == '\0';
}

