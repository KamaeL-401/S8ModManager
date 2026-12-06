
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1418948c0(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 uStack_1e0;
  undefined4 uStack_1dc;
  undefined4 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined4 uStack_190;
  undefined4 uStack_188;
  undefined4 uStack_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined4 uStack_130;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined4 uStack_120;
  undefined4 uStack_11c;
  undefined4 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined4 uStack_d0;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined4 uStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
    cVar5 = FUN_1416ac280();
  }
  uVar4 = _DAT_142c3601c;
  uVar3 = _DAT_142c36018;
  uVar7 = _DAT_142c3436c;
  uVar6 = _DAT_142c34368;
  uStack_190 = 0xffffffff;
  uStack_1e8 = 0;
  if (cVar5 == '\x01') {
    uStack_188 = 0;
    uStack_1e4 = (undefined4)_DAT_142c34370;
    uStack_1e0 = (undefined4)((ulonglong)_DAT_142c34370 >> 0x20);
    uStack_1dc = (undefined4)_DAT_142c34378;
    uStack_1d8 = (undefined4)((ulonglong)_DAT_142c34378 >> 0x20);
    uStack_1d0 = 0;
    uStack_1c8 = 0;
    uStack_130 = 0xffffffff;
    uStack_1c0 = 0;
    uStack_1b8 = 0;
    uStack_128 = 0;
    uStack_184 = (undefined4)_DAT_142c34380;
    uStack_180 = (undefined4)((ulonglong)_DAT_142c34380 >> 0x20);
    uStack_17c = (undefined4)_DAT_142c34388;
    uStack_178 = (undefined4)((ulonglong)_DAT_142c34388 >> 0x20);
    uStack_1b0 = 0;
    uStack_1a8 = 0;
    uStack_d0 = 0xffffffff;
    uStack_1a0 = 0;
    uStack_198 = 0;
    uStack_170 = 0;
    uStack_168 = 0;
    uStack_160 = 0;
    uStack_158 = 0;
    uStack_124 = (undefined4)_DAT_142c34390;
    uStack_120 = (undefined4)((ulonglong)_DAT_142c34390 >> 0x20);
    uStack_150 = 0;
    uStack_148 = 0;
    uStack_11c = (undefined4)_DAT_142c34398;
    uStack_140 = 0;
    uStack_138 = 0;
    uStack_118 = (undefined4)((ulonglong)_DAT_142c34398 >> 0x20);
    uStack_110 = 0;
    uStack_108 = 0;
    uStack_100 = 0;
    uStack_f8 = 0;
    uStack_f0 = 0;
    uStack_e8 = 0;
    uStack_e0 = 0;
    uStack_d8 = 0;
    uStack_c4 = (undefined4)_DAT_142c343a0;
    uStack_c0 = (undefined4)((ulonglong)_DAT_142c343a0 >> 0x20);
    uStack_bc = (undefined4)_DAT_142c343a8;
    uStack_b8 = (undefined4)((ulonglong)_DAT_142c343a8 >> 0x20);
    uStack_b0 = 0;
    uStack_a8 = 0;
    uStack_a0 = 0;
    uStack_98 = 0;
    uStack_c8 = 0;
    uStack_64 = _DAT_142c343b0;
    uStack_90 = 0;
    uStack_88 = 0;
    uStack_60 = _DAT_142c343b4;
    uStack_80 = 0;
    uStack_78 = 0;
    uStack_5c = (undefined4)_DAT_142c343b8;
    uStack_50 = 0;
    uStack_48 = 0;
    uStack_68 = 0;
    uStack_40 = 0;
    uStack_38 = 0;
    uStack_58 = (undefined4)((ulonglong)_DAT_142c343b8 >> 0x20);
    uStack_70 = 0xffffffff;
    uStack_30 = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0;
    uStack_10 = 0xffffffff;
    uStack_20 = 0;
    uStack_1c = 0;
    uStack_18 = 0;
    uStack_14 = 0;
    FUN_141edf550(param_1,0,0,_DAT_142c34368,_DAT_142c3436c,param_4,0);
    if ((int)param_1[0x2a] == 0) {
      FUN_141d13e60(param_1 + 0x28,&uStack_1e8,5,param_1);
    }
    (**(code **)(*param_1 + 0x230))(param_1,0,0,uVar6,uVar7);
    (**(code **)(*param_1 + 0x1b0))(param_1);
    lVar1 = param_1[0x36];
    uVar6 = _DAT_142c343b0;
    uVar7 = _DAT_142c343b4;
  }
  else {
    uStack_188 = 0;
    uStack_1e4 = (undefined4)_DAT_142c36020;
    uStack_1e0 = (undefined4)((ulonglong)_DAT_142c36020 >> 0x20);
    uStack_1dc = (undefined4)_DAT_142c36028;
    uStack_1d8 = (undefined4)((ulonglong)_DAT_142c36028 >> 0x20);
    uStack_1d0 = 0;
    uStack_1c8 = 0;
    uStack_130 = 0xffffffff;
    uStack_1c0 = 0;
    uStack_1b8 = 0;
    uStack_128 = 0;
    uStack_184 = _DAT_142c36030;
    uStack_180 = _DAT_142c36034;
    uStack_17c = (undefined4)_DAT_142c36038;
    uStack_178 = (undefined4)((ulonglong)_DAT_142c36038 >> 0x20);
    uStack_1b0 = 0;
    uStack_1a8 = 0;
    uStack_d0 = 0xffffffff;
    uStack_1a0 = 0;
    uStack_198 = 0;
    uStack_170 = 0;
    uStack_168 = 0;
    uStack_160 = 0;
    uStack_158 = 0;
    uStack_124 = (undefined4)_DAT_142c36040;
    uStack_120 = (undefined4)((ulonglong)_DAT_142c36040 >> 0x20);
    uStack_150 = 0;
    uStack_148 = 0;
    uStack_11c = (undefined4)_DAT_142c36048;
    uStack_140 = 0;
    uStack_138 = 0;
    uStack_118 = (undefined4)((ulonglong)_DAT_142c36048 >> 0x20);
    uStack_110 = 0;
    uStack_108 = 0;
    uStack_100 = 0;
    uStack_f8 = 0;
    uStack_f0 = 0;
    uStack_e8 = 0;
    uStack_e0 = 0;
    uStack_d8 = 0;
    uStack_c4 = (undefined4)_DAT_142c36050;
    uStack_c0 = (undefined4)((ulonglong)_DAT_142c36050 >> 0x20);
    uStack_bc = (undefined4)_DAT_142c36058;
    uStack_b8 = (undefined4)((ulonglong)_DAT_142c36058 >> 0x20);
    uStack_b0 = 0;
    uStack_a8 = 0;
    uStack_a0 = 0;
    uStack_98 = 0;
    uStack_c8 = 0;
    uStack_64 = _DAT_142c36060;
    uStack_90 = 0;
    uStack_88 = 0;
    uStack_60 = _DAT_142c36064;
    uStack_80 = 0;
    uStack_78 = 0;
    uStack_5c = (undefined4)_DAT_142c36068;
    uStack_50 = 0;
    uStack_48 = 0;
    uStack_68 = 0;
    uStack_40 = 0;
    uStack_38 = 0;
    uStack_58 = (undefined4)((ulonglong)_DAT_142c36068 >> 0x20);
    uStack_70 = 0xffffffff;
    uStack_30 = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0;
    uStack_10 = 0xffffffff;
    uStack_20 = 0;
    uStack_1c = 0;
    uStack_18 = 0;
    uStack_14 = 0;
    FUN_141edf550(param_1,0,0,_DAT_142c36018,_DAT_142c3601c,param_4,0);
    if ((int)param_1[0x2a] == 0) {
      FUN_141d13e60(param_1 + 0x28,&uStack_1e8,5,param_1);
    }
    (**(code **)(*param_1 + 0x230))(param_1,0,0,uVar3,uVar4);
    (**(code **)(*param_1 + 0x1b0))(param_1);
    lVar1 = param_1[0x36];
    uVar6 = _DAT_142c36060;
    uVar7 = _DAT_142c36064;
  }
  if (lVar1 != 0) {
    FUN_1418873a0(lVar1,uVar6,uVar7,param_1);
    plVar2 = (longlong *)param_1[0x36];
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x108))(plVar2,0);
    }
  }
  if (param_1[0x37] != 0) {
    if ((_DAT_142e99c98 == 0) || (cVar5 = *(char *)(_DAT_142e99c98 + 0x188), cVar5 == -1)) {
      cVar5 = FUN_1416ac280();
    }
    uVar6 = _DAT_142c36030;
    uVar7 = _DAT_142c36034;
    if (cVar5 == '\x01') {
      uVar6 = _DAT_142c37280;
      uVar7 = _DAT_142c37284;
    }
    FUN_141876220(param_1[0x37],uVar6,uVar7,param_1);
    (**(code **)(*(longlong *)param_1[0x37] + 0x108))((longlong *)param_1[0x37],0);
    (**(code **)(*(longlong *)param_1[0x37] + 0x80))((longlong *)param_1[0x37],3);
  }
  if (param_1[0x38] != 0) {
    FUN_14188a150();
    (**(code **)(*(longlong *)param_1[0x38] + 0x108))((longlong *)param_1[0x38],0);
    *(uint *)(param_1[0x38] + 0x40) = *(uint *)(param_1[0x38] + 0x40) | 8;
  }
  FUN_14187a250(param_1);
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 8;
  (**(code **)(*param_1 + 0x120))(param_1,1);
  return 1;
}

