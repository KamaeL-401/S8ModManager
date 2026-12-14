
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b83040(longlong param_1,int param_2)

{
  short sVar1;
  int iVar2;
  ulonglong *puVar3;
  ulonglong *puVar4;
  uint uVar5;
  ulonglong auStack_118 [2];
  undefined4 auStack_108 [2];
  undefined8 uStack_100;
  undefined4 auStack_f8 [2];
  undefined8 uStack_f0;
  undefined4 uStack_e8;
  undefined8 uStack_e0;
  undefined4 uStack_d8;
  undefined8 uStack_d0;
  undefined4 uStack_c8;
  undefined8 uStack_c0;
  undefined4 uStack_b8;
  undefined8 uStack_b0;
  undefined4 uStack_a8;
  undefined8 uStack_a0;
  undefined4 uStack_98;
  undefined8 uStack_90;
  undefined4 uStack_88;
  undefined8 uStack_80;
  undefined4 uStack_78;
  undefined8 uStack_70;
  undefined4 uStack_68;
  undefined8 uStack_60;
  undefined4 uStack_58;
  undefined8 uStack_50;
  undefined4 uStack_48;
  undefined8 uStack_40;
  undefined4 uStack_38;
  undefined8 uStack_30;
  undefined4 uStack_28;
  undefined8 uStack_20;
  ulonglong auStack_18 [2];
  
  puVar4 = auStack_118;
  puVar3 = auStack_118;
  auStack_18[0] = _DAT_142c03448 ^ (ulonglong)auStack_118;
  sVar1 = *(short *)(*(longlong *)(param_1 + 0x140) + 0x504);
  if ((ushort)(sVar1 - 0x1c3U) < 0x32) {
    auStack_118[1] = 0xd52;
    auStack_118[0]._0_4_ = 460000;
    iVar2 = 460000;
    while (uVar5 = (int)puVar4[1] + 1 + iVar2, uVar5 <= (uint)(iVar2 + param_2)) {
      puVar4 = puVar4 + 2;
      param_2 = param_2 + (iVar2 - uVar5) + 1;
      if (puVar4 == (ulonglong *)auStack_108) break;
      iVar2 = (int)*puVar4;
    }
  }
  else {
    iVar2 = 460000;
    if ((ushort)(sVar1 - 0x47fU) < 0x32) {
      auStack_118[0]._0_4_ = 460000;
      auStack_118[1] = 0xd52;
      while (uVar5 = (int)puVar3[1] + 1 + iVar2, uVar5 <= (uint)(iVar2 + param_2)) {
        puVar3 = puVar3 + 2;
        param_2 = param_2 + (iVar2 - uVar5) + 1;
        if (puVar3 == (ulonglong *)auStack_108) break;
        iVar2 = (int)*puVar3;
      }
    }
    else {
      auStack_108[0] = 460000;
      puVar4 = (ulonglong *)auStack_108;
      uStack_100 = 0xd52;
      auStack_f8[0] = 480000;
      uStack_f0 = 800;
      uStack_e8 = 500000;
      uStack_e0 = 0x159;
      uStack_d8 = 520000;
      uStack_d0 = 0x1c0;
      uStack_c8 = 540000;
      uStack_c0 = 0x13e;
      uStack_b8 = 560000;
      uStack_b0 = 0x7f;
      uStack_a8 = 600000;
      uStack_a0 = 0x10a;
      uStack_98 = 620000;
      uStack_90 = 0x14c;
      uStack_88 = 640000;
      uStack_80 = 0x127;
      uStack_78 = 660000;
      uStack_70 = 100;
      uStack_68 = 680000;
      uStack_60 = 0xed;
      uStack_58 = 700000;
      uStack_50 = 0x2b;
      uStack_48 = 720000;
      uStack_40 = 0x135;
      uStack_38 = 740000;
      uStack_30 = 0x512;
      uStack_28 = 0x467ee0;
      uStack_20 = 0x4eb;
      while (uVar5 = (int)puVar4[1] + 1 + iVar2, uVar5 <= (uint)(iVar2 + param_2)) {
        puVar4 = puVar4 + 2;
        param_2 = param_2 + (iVar2 - uVar5) + 1;
        if (puVar4 == auStack_18) break;
        iVar2 = (int)*puVar4;
      }
    }
  }
  FUN_1412286e0(_DAT_142c03448 ^ (ulonglong)auStack_118 ^ (ulonglong)auStack_118);
  return;
}

