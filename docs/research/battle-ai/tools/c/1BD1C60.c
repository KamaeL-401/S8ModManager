
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd1c60(void)

{
  longlong lVar1;
  longlong *plVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  longlong *plVar7;
  
  lVar6 = FUN_14000f0b0();
  plVar7 = *(longlong **)(lVar6 + 0x20);
  plVar2 = plVar7 + *(longlong *)(lVar6 + 0x10);
  for (; plVar7 != plVar2; plVar7 = plVar7 + 1) {
    lVar6 = *plVar7;
    iVar3 = FUN_141f3ae00(lVar6 + 0x71,&UNK_14209fef0);
    if (iVar3 == 0) goto LAB_141bd1cb2;
  }
  lVar6 = 0;
LAB_141bd1cb2:
  lVar1 = lVar6 + 0x898;
  if (*_DAT_1435100b8 == lVar1) {
    uVar4 = FUN_14184ea80();
    uVar5 = FUN_141335760();
    FUN_1416af9d0(lVar6 + 0x9a0,uVar4);
    FUN_1416aded0(lVar1,uVar4,uVar5);
    uVar5 = FUN_141335760();
    func_0x0001416ade40(lVar1,uVar5,uVar4);
    FUN_1416ae0f0(lVar1);
  }
  return;
}

