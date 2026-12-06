
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141713db0(undefined8 param_1)

{
  char cVar1;
  int iVar2;
  undefined8 uVar3;
  short *psVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined *puVar7;
  
  uVar3 = FUN_1417f4470();
  uVar3 = FUN_140014490(uVar3);
  if ((_DAT_142e99c98 == 0) || (cVar1 = *(char *)(_DAT_142e99c98 + 0x188), cVar1 == -1)) {
    cVar1 = FUN_1416ac280();
  }
  psVar4 = (short *)FUN_1416f6790(param_1);
  if (cVar1 == '\x01') {
    FUN_140014c70();
    iVar2 = 0;
    if ((psVar4 != (short *)0x0) && (*psVar4 != 0)) {
      do {
        psVar4 = psVar4 + 1;
        iVar2 = iVar2 + 1;
      } while (*psVar4 != 0);
      if (iVar2 != 0) {
        psVar4 = (short *)FUN_1416f6790(param_1);
        uVar5 = FUN_14170bad0(param_1);
        uVar6 = FUN_140014c70();
        puVar7 = &UNK_1420824d0;
        goto LAB_141713eae;
      }
    }
    uVar5 = FUN_14170bad0(param_1);
    uVar6 = FUN_140014c70();
    FUN_140014c50(uVar6,uVar3,0x2000,&UNK_14200f2a4,uVar5);
  }
  else {
    uVar5 = FUN_14170bad0(param_1);
    uVar6 = FUN_140014c70();
    puVar7 = &UNK_142082490;
LAB_141713eae:
    FUN_140014c50(uVar6,uVar3,0x2000,puVar7,uVar5,psVar4);
  }
  return uVar3;
}

