
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141611780(longlong *param_1,undefined4 param_2,undefined4 param_3,longlong param_4)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined4 *puVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  longlong lVar8;
  undefined1 auStack_168 [32];
  undefined4 uStack_148;
  undefined8 uStack_140;
  undefined8 *puStack_138;
  undefined4 uStack_130;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined8 *puStack_120;
  undefined4 auStack_118 [2];
  undefined8 uStack_110;
  undefined *puStack_108;
  longlong *plStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined **ppuStack_d0;
  undefined8 uStack_c8;
  undefined **ppuStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined4 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  ulonglong uStack_58;
  
  uStack_c8 = 0xfffffffffffffffe;
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_168;
  param_1[0x40] = param_4;
  ppuStack_c0 = &puStack_108;
  plVar7 = param_1 + 0x42;
  puVar6 = (undefined8 *)0x0;
  lVar8 = 10;
  uStack_128 = param_3;
  uStack_124 = param_2;
  do {
    lVar2 = FUN_140014ed0();
    auStack_118[0] = 0x35;
    uStack_110 = 0;
    puVar3 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar2 + 0x118) + 0x28))
                       (*(longlong **)(lVar2 + 0x118),0x2b0,auStack_118);
    puVar4 = puVar6;
    puStack_120 = puVar3;
    if (puVar3 != (undefined8 *)0x0) {
      lVar2 = param_1[0x40];
      FUN_141ede250(puVar3);
      *(undefined1 *)(puVar3 + 0x34) = 0;
      puVar3[0x35] = 0;
      puVar3[0x36] = 0;
      puVar3[0x37] = 0;
      puVar3[0x38] = 0;
      *(undefined2 *)(puVar3 + 0x39) = 0;
      *puVar3 = &UNK_1425e5250;
      puVar3[0x3a] = lVar2;
      puVar3[0x3b] = 0;
      puVar3[0x3c] = 0;
      puVar3[0x4e] = 0;
      puVar3[0x4f] = 0;
      puVar3[0x50] = 0;
      *(undefined4 *)(puVar3 + 0x51) = 4;
      *(undefined8 *)((longlong)puVar3 + 0x28c) = 0xffffffffffffffff;
      *(undefined1 *)((longlong)puVar3 + 0x294) = 0;
      *(undefined4 *)(puVar3 + 0x53) = 0;
      puVar3[0x3d] = 0;
      puVar3[0x3e] = 0;
      puVar3[0x3f] = 0;
      puVar3[0x40] = 0;
      puVar3[0x41] = 0;
      puVar4 = puVar3;
    }
    *plVar7 = (longlong)puVar4;
    FUN_141601600(puVar4);
    puStack_108 = &UNK_1425dd100;
    ppuStack_d0 = &puStack_108;
    plStack_100 = param_1;
    FUN_140010830(*plVar7 + 0x238,&puStack_108);
    if (ppuStack_d0 != (undefined **)0x0) {
      (**(code **)(*ppuStack_d0 + 0x20))
                (ppuStack_d0,
                 CONCAT71((int7)((ulonglong)&puStack_108 >> 8),ppuStack_d0 != &puStack_108));
    }
    plVar7 = plVar7 + 1;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  lVar8 = FUN_140014ed0();
  auStack_118[0] = 0x35;
  uStack_110 = 0;
  puVar4 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar8 + 0x118) + 0x28))
                     (*(longlong **)(lVar8 + 0x118),0x1b0,auStack_118);
  puStack_120 = puVar4;
  if (puVar4 != (undefined8 *)0x0) {
    FUN_141ede250(puVar4);
    *puVar4 = &UNK_1425e5fe8;
    puVar4[0x34] = 0;
    puVar6 = puVar4;
  }
  param_1[0x41] = (longlong)puVar6;
  FUN_14160d060(puVar6);
  puStack_108 = (undefined *)0x0;
  plStack_100 = (longlong *)0x0;
  uStack_f8 = 0;
  uStack_f0 = 0;
  uStack_e8 = 0;
  uStack_e0 = 0;
  uStack_d8 = 0;
  ppuStack_d0 = (undefined **)0x0;
  uStack_b8 = 0;
  uStack_b0 = 0;
  uStack_a8 = 0;
  uStack_a0 = 0;
  uStack_98 = 0;
  uStack_90 = 0;
  uStack_88 = 0;
  uStack_80 = 0;
  uStack_7c = 0;
  uStack_78 = 0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_6c = 0;
  uStack_68 = 0;
  uStack_64 = 0;
  uStack_60 = 0xffffffff;
  puVar5 = (undefined4 *)func_0x00014000f060(0x142c47c10,&puStack_120);
  uStack_130 = 1;
  puStack_138 = &uStack_b8;
  uStack_140 = 0;
  uStack_148 = puVar5[1];
  iVar1 = (**(code **)(*param_1 + 0x228))(param_1,uStack_124,uStack_128,*puVar5);
  (**(code **)(*param_1 + 0x80))(param_1,1);
  *(bool *)(param_1 + 0x4c) = iVar1 != 0;
  *(undefined4 *)(param_1 + 0x4d) = 0xffffffff;
  FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_168);
  return;
}

