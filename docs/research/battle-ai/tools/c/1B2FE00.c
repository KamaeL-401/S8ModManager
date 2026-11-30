
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b2fe00(longlong *param_1,undefined4 *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  bool bVar3;
  undefined1 uVar4;
  char cVar5;
  short sVar6;
  int iVar7;
  undefined4 uVar8;
  undefined8 uVar9;
  longlong lVar10;
  longlong lVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  int iVar15;
  float fVar16;
  undefined1 auStack_a8 [32];
  undefined4 uStack_88;
  undefined4 uStack_80;
  uint auStack_78 [2];
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  ulonglong uStack_30;
  
  uStack_40 = 0xfffffffffffffffe;
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_a8;
  uVar14 = 0;
  (**(code **)(*param_1 + 0x108))(param_1,param_2 != (undefined4 *)0x0);
  if (param_2 == (undefined4 *)0x0) goto LAB_141b35515;
  param_1[0x43] = (longlong)param_2;
  *(undefined1 *)((longlong)param_1 + 0x20e) = 1;
  iVar7 = param_2[1];
  iVar15 = 1;
  if (iVar7 != -1) {
    if (iVar7 == 0) {
      (**(code **)(*param_1 + 0x278))(param_1,3);
      uVar12 = 0x476;
    }
    else if (iVar7 == 1) {
      (**(code **)(*param_1 + 0x278))(param_1,3);
      uVar12 = 0x7d1;
    }
    else if (iVar7 == 2) {
      (**(code **)(*param_1 + 0x278))(param_1,3);
      uVar12 = 0x7d3;
    }
    else if (iVar7 == 3) {
      (**(code **)(*param_1 + 0x278))(param_1,3);
      uVar12 = 0x2a9;
    }
    else {
      if (iVar7 != 4) goto LAB_141b353a6;
      (**(code **)(*param_1 + 0x278))(param_1,3);
      uVar12 = 0x128;
    }
    uVar12 = func_0x000141716570(0x142c64340,uVar12);
    (**(code **)(*param_1 + 0x268))(param_1,uVar12);
    goto LAB_141b353a6;
  }
  switch(*param_2) {
  case 0:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = FUN_1417ea330();
    uVar8 = *(undefined4 *)(lVar11 + 0x74);
    lVar11 = FUN_1417ea330();
    uVar2 = *(undefined4 *)(lVar11 + 0x78);
    uVar12 = FUN_1417f4470();
    uVar12 = FUN_140014490(uVar12);
    uVar9 = FUN_140014c70();
    uStack_88 = uVar8;
    uStack_80 = uVar2;
    FUN_140014c50(uVar9,uVar12,0x2000,&UNK_14209d770);
    (**(code **)(*param_1 + 0x240))(param_1,uVar12);
    uVar12 = func_0x000141716570(0x142c64340,699);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
    if ((_DAT_1435100b8 == 0) ||
       (uVar13 = uVar14,
       *(longlong *)(_DAT_1435100b8 + 0x80) == *(longlong *)(_DAT_1435100b8 + 0x88))) {
      uVar13 = 1;
    }
    (**(code **)(*param_1 + 0x248))(param_1,uVar13);
    break;
  case 3:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    uStack_58 = 0;
    uStack_50 = 0;
    uStack_48 = 0;
    uStack_70 = 0;
    uStack_68 = 0;
    uStack_60 = 0;
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417e0150(uVar13 & 0xff);
      func_0x00014001af40(&uStack_58,&uStack_38);
      func_0x00014001c8a0(&uStack_70,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_58,&uStack_70,uVar8);
    uVar12 = func_0x000141716570(0x142c64340,0x2bd);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
    FUN_14001d6f0(&uStack_70);
    FUN_14001d6f0(&uStack_58);
    break;
  case 5:
    func_0x000140017400(param_1,0);
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfba0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 5);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x16a);
    (**(code **)(lVar11 + 0x260))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 6:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    uVar13 = uVar14;
    do {
      bVar1 = (&UNK_1426cc600)[uVar13];
      uStack_38 = func_0x0001417dfb30(bVar1);
      func_0x00014001af40(&uStack_70,&uStack_38);
      auStack_78[0] = (uint)bVar1;
      func_0x00014001c8a0(&uStack_58,auStack_78);
      uVar13 = uVar13 + 1;
    } while ((longlong)uVar13 < 4);
    uVar12 = func_0x0001400160b0();
    uVar12 = func_0x0001416e7750(uVar12);
    uVar12 = func_0x000141712ca0(uVar12);
    sVar6 = func_0x000141712c90(uVar12);
    if (sVar6 == 2) {
code_r0x000141b30cc7:
      uVar4 = 2;
    }
    else {
      uVar12 = func_0x0001400160b0();
      uVar12 = func_0x0001416e7750(uVar12);
      uVar12 = func_0x000141712ca0(uVar12);
      cVar5 = func_0x000141712cb0(uVar12);
      if (cVar5 == '\x03') goto code_r0x000141b30cc7;
      uVar4 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    }
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar4);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x16c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 7:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfa50(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x16b);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 8:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfeb0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2c5);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 10:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df8f0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2b7);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0xb:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df8f0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x592);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0xc:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfcf0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2c7);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0xd:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfc80(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x471);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0xe:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfe40(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2c6);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0xf:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfc10(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x329);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x10:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfac0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x825);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x11:
    (**(code **)(*param_1 + 0x278))(param_1,2);
    lVar11 = FUN_1417ea330();
    iVar7 = func_0x0001417ea420(lVar11 + 8,0x17);
    if (iVar7 == 0) {
      fVar16 = 0.0;
    }
    else {
      fVar16 = *(float *)(_DAT_142e99738 + 0x124);
    }
    uStack_88 = 10;
    (**(code **)(*param_1 + 600))(param_1,0,100,(int)fVar16);
    uVar12 = 0x2bf;
    goto code_r0x000141b30306;
  case 0x12:
    (**(code **)(*param_1 + 0x278))(param_1,2);
    lVar11 = FUN_1417ea330();
    iVar7 = func_0x0001417ea420(lVar11 + 8,0x18);
    if (iVar7 == 0) {
      fVar16 = 0.0;
    }
    else {
      fVar16 = *(float *)(_DAT_142e99738 + 0x1c0);
    }
    uStack_88 = 10;
    (**(code **)(*param_1 + 600))(param_1,0,100,(int)fVar16);
    uVar12 = 0x2c0;
code_r0x000141b30306:
    uVar12 = func_0x000141716570(0x142c64340,uVar12);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
code_r0x000141b30324:
    (**(code **)(*(longlong *)param_1[0x38] + 0x110))((longlong *)param_1[0x38],iVar7);
    break;
  case 0x13:
    (**(code **)(*param_1 + 0x278))(param_1,2);
    lVar11 = FUN_1417ea330();
    iVar7 = func_0x0001417ea420(lVar11 + 8,0x19);
    if (iVar7 == 0) {
      fVar16 = 0.0;
    }
    else {
      uVar12 = func_0x000140127920(_DAT_142e99738);
      fVar16 = (float)func_0x000140162850(uVar12);
    }
    uStack_88 = 10;
    (**(code **)(*param_1 + 600))(param_1,0,100,(int)fVar16);
    uVar12 = 0x2c1;
    goto code_r0x000141b30407;
  case 0x14:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    uStack_70 = 0;
    uStack_68 = 0;
    uStack_60 = 0;
    uStack_58 = 0;
    uStack_50 = 0;
    uStack_48 = 0;
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417e0070(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    uVar12 = func_0x000141716570(0x142c64340,0x2ba);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
    FUN_14001d6f0(&uStack_58);
    FUN_14001d6f0(&uStack_70);
    break;
  case 0x16:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df9d0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2b5);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x1b:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar10 = FUN_1417ea330();
    lVar11 = *param_1;
    uVar12 = func_0x0001417e0000(*(undefined1 *)(lVar10 + 0x6b));
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = func_0x000141716570(0x142c64340,700);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
    break;
  case 0x1c:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dff90(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2c3);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x1d:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df960(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2b6);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x1f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dff20(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x2c4);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x20:
    (**(code **)(*param_1 + 0x278))(param_1,2);
    uVar12 = FUN_1417ea330();
    uVar12 = func_0x0001417eaca0(uVar12);
    iVar7 = func_0x0001417ea420(uVar12,0x1a);
    if (iVar7 == 0) {
      fVar16 = 0.0;
    }
    else {
      fVar16 = (float)func_0x000141547030(_DAT_142e99738);
    }
    uStack_88 = 10;
    (**(code **)(*param_1 + 600))(param_1,0,100,(int)fVar16);
    uVar12 = 0x2c2;
code_r0x000141b30407:
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(uVar12);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    goto code_r0x000141b30324;
  case 0x21:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    uStack_70 = 0;
    uStack_68 = 0;
    uStack_60 = 0;
    uStack_58 = 0;
    uStack_50 = 0;
    uStack_48 = 0;
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417e00e0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    uVar12 = func_0x000141716570(0x142c64340,0x329);
    (**(code **)(*param_1 + 0x270))(param_1,uVar12);
    FUN_14001d6f0(&uStack_58);
    FUN_14001d6f0(&uStack_70);
    break;
  case 0x24:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df880(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x312);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x26:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfdd0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x367);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x27:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dfd60(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x368);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x28:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df810(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x369);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x29:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df7a0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x36e);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x2e:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df730(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x46f);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x2f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df6c0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x473);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x30:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    iVar7 = func_0x000140162860(_DAT_142e99738);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df490(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,iVar7 == 1);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x530);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x31:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df420(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x536);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x32:
    (**(code **)(*param_1 + 0x278))(param_1,2);
    uVar12 = FUN_1417ea330();
    uVar12 = func_0x0001417eaca0(uVar12);
    uVar8 = func_0x0001417ea420(uVar12,0x32);
    uStack_88 = 1;
    (**(code **)(*param_1 + 600))(param_1,0,10,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5bd);
    goto code_r0x000141b3539a;
  case 0x33:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de960(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    uVar12 = FUN_1417ea330();
    uVar12 = func_0x0001417eaca0(uVar12);
    uVar8 = func_0x0001417ea420(uVar12,0x33);
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5be);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x34:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de8f0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    uVar8 = func_0x0001417ea420(param_1[0x42],0x34);
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5fd);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x35:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de880(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    uVar8 = func_0x0001417ea420(param_1[0x42],0x35);
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5fb);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x36:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df650(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x499);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x37:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df5e0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x49a);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x38:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df570(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    uVar12 = func_0x0001400160b0();
    uVar12 = func_0x0001416e7750(uVar12);
    uVar12 = func_0x000141712ca0(uVar12);
    cVar5 = func_0x000141712cb0(uVar12);
    if (cVar5 == '\x02') {
code_r0x000141b31b78:
      iVar7 = iVar15;
    }
    else {
      uVar12 = func_0x0001400160b0();
      uVar12 = func_0x0001416e7750(uVar12);
      uVar12 = func_0x000141712ca0(uVar12);
      cVar5 = func_0x000141712cb0(uVar12);
      iVar7 = 0;
      if (cVar5 == '\x03') goto code_r0x000141b31b78;
    }
    uVar12 = func_0x0001417b8190();
    cVar5 = FUN_1416e7940(uVar12);
    if (((cVar5 == '\0') || (cVar5 = func_0x00014170e4f0(uVar12), cVar5 != '\0')) ||
       (cVar5 = FUN_14175eee0(uVar12), cVar5 != '\0')) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    uVar12 = func_0x0001400160b0();
    uVar12 = func_0x0001416e7750(uVar12);
    cVar5 = func_0x0001417101e0(uVar12);
    if (((iVar7 != 0) || (bVar3)) || (cVar5 != '\0')) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    }
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar4);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x535);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x39:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df500(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    uVar4 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(*param_1 + 0x238))(param_1,&uStack_70,&uStack_58,uVar4);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x534);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x3b:
    uStack_38 = func_0x0001417df3e0();
    uVar12 = 0x598;
    goto code_r0x000141b31cfd;
  case 0x3c:
    uStack_38 = func_0x0001417df400();
    uVar12 = 0x537;
    goto code_r0x000141b31cfd;
  case 0x3d:
    uStack_38 = func_0x0001417df400();
    uVar12 = 0x538;
code_r0x000141b31cfd:
    FUN_141b2fc00(param_1,uVar12,4,&uStack_38);
    break;
  case 0x3e:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df370(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5cf);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x3f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df300(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x5fe);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x40:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df290(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x603);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x41:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df220(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x606);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x42:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df1b0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x60c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x43:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df140(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x60d);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x44:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df0d0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x60e);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x45:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417df060(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x60f);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x46:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417deff0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x610);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x47:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417def80(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x611);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x48:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417def10(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x612);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x49:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417deea0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x613);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4a:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dee30(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x614);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4b:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dedc0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x615);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4c:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ded50(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x616);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4d:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dece0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x617);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4e:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dec70(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x618);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x4f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dec00(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x619);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x50:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417deb90(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x61a);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x51:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417deb20(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x61b);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x52:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417deab0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x61c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x53:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dea40(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x61d);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x54:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de9d0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 2);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x624);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x55:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de810(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x477);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x56:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de7a0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x478);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x57:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de730(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x479);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x58:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de6c0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47a);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x59:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de650(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47b);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5a:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de5e0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5b:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de570(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47d);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5c:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de500(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47e);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5d:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de490(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x47f);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5e:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de420(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x480);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x5f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de3b0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x481);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x60:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de340(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x482);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x61:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de2d0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x483);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x62:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de260(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x484);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 99:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de1f0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x485);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 100:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 1;
    do {
      uStack_38 = func_0x0001417de180(auStack_78[0] & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x486);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x65:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 1;
    do {
      uStack_38 = func_0x0001417de110(auStack_78[0] & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x487);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x66:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de0a0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x488);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x67:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417de030(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x489);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x68:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddfc0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48a);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x69:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddf50(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48b);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6a:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddf50(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6b:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddee0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48d);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6c:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dde70(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48e);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6d:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dde00(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x48f);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6e:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddd90(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x490);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x6f:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddd20(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x491);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x70:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddcb0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x492);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x71:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddc40(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x493);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x72:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddbd0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x494);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x73:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417ddb60(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x495);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x74:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 1;
    do {
      uStack_38 = func_0x0001417ddaf0(auStack_78[0] & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x496);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x75:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dda80(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x497);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x76:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dda10(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x498);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x77:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dd9a0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x529);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x78:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dd930(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x52a);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x79:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dd8c0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 3);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x52b);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x7a:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dd850(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x52c);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x7b:
    (**(code **)(*param_1 + 0x278))(param_1,0);
    func_0x00014001af60(&uStack_70);
    func_0x00014001af60(&uStack_58);
    auStack_78[0] = 0;
    uVar13 = uVar14;
    do {
      uStack_38 = func_0x0001417dd7e0(uVar13 & 0xff);
      func_0x00014001af40(&uStack_70,&uStack_38);
      func_0x00014001c8a0(&uStack_58,auStack_78);
      auStack_78[0] = auStack_78[0] + 1;
      uVar13 = (ulonglong)auStack_78[0];
    } while ((int)auStack_78[0] < 4);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    (**(code **)(lVar11 + 0x238))(param_1,&uStack_70,&uStack_58,uVar8);
    lVar11 = *param_1;
    uVar12 = func_0x000141720460(0x52d);
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
    FUN_140010740(&uStack_58);
    FUN_140010740(&uStack_70);
    break;
  case 0x7c:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 1;
    goto code_r0x000141b35392;
  case 0x7d:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 2;
    goto code_r0x000141b35392;
  case 0x7e:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 3;
    goto code_r0x000141b35392;
  case 0x7f:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 4;
    goto code_r0x000141b35392;
  case 0x80:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 5;
    goto code_r0x000141b35392;
  case 0x81:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 6;
    goto code_r0x000141b35392;
  case 0x82:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 7;
    goto code_r0x000141b35392;
  case 0x83:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 8;
    goto code_r0x000141b35392;
  case 0x84:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 9;
    goto code_r0x000141b35392;
  case 0x85:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 10;
    goto code_r0x000141b35392;
  case 0x86:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0xb;
    goto code_r0x000141b35392;
  case 0x87:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0xc;
    goto code_r0x000141b35392;
  case 0x88:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0xd;
    goto code_r0x000141b35392;
  case 0x89:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0xe;
    goto code_r0x000141b35392;
  case 0x8a:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0xf;
    goto code_r0x000141b35392;
  case 0x8b:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x10;
    goto code_r0x000141b35392;
  case 0x8c:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x11;
    goto code_r0x000141b35392;
  case 0x8d:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x12;
    goto code_r0x000141b35392;
  case 0x8e:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x13;
    goto code_r0x000141b35392;
  case 0x8f:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x14;
    goto code_r0x000141b35392;
  case 0x90:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x15;
    goto code_r0x000141b35392;
  case 0x91:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x16;
    goto code_r0x000141b35392;
  case 0x92:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x17;
    goto code_r0x000141b35392;
  case 0x93:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x18;
    goto code_r0x000141b35392;
  case 0x94:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x19;
    goto code_r0x000141b35392;
  case 0x95:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x1a;
    goto code_r0x000141b35392;
  case 0x96:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x1b;
    goto code_r0x000141b35392;
  case 0x97:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x1c;
    goto code_r0x000141b35392;
  case 0x98:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x1d;
    goto code_r0x000141b35392;
  case 0x99:
    (**(code **)(*param_1 + 0x278))(param_1,1);
    lVar11 = *param_1;
    uVar8 = func_0x0001417ea420(param_1[0x42],*(undefined4 *)param_1[0x43]);
    uVar12 = FUN_1417dceb0(uVar8);
    (**(code **)(lVar11 + 0x240))(param_1,uVar12);
    uVar12 = 0x1e;
code_r0x000141b35392:
    lVar11 = *param_1;
    uVar12 = func_0x0001417dd630(uVar12);
code_r0x000141b3539a:
    (**(code **)(lVar11 + 0x270))(param_1,uVar12);
  }
LAB_141b353a6:
  if (*(char *)((longlong)param_1 + 0x20d) != '\0') goto LAB_141b35515;
  (**(code **)(*param_1 + 0x250))(param_1,1);
  iVar7 = *(int *)param_1[0x43];
  if (iVar7 == 6) {
    uVar12 = func_0x0001400160b0();
    uVar12 = func_0x0001416e7750(uVar12);
    uVar12 = func_0x000141712ca0(uVar12);
    sVar6 = func_0x000141712c90(uVar12);
    if (sVar6 == 2) {
LAB_141b35424:
      uVar13 = uVar14;
    }
    else {
      uVar12 = func_0x0001400160b0();
      uVar12 = func_0x0001416e7750(uVar12);
      uVar12 = func_0x000141712ca0(uVar12);
      cVar5 = func_0x000141712cb0(uVar12);
      uVar13 = 1;
      if (cVar5 == '\x03') goto LAB_141b35424;
    }
    (**(code **)(*param_1 + 0x250))(param_1,uVar13);
    iVar7 = *(int *)param_1[0x43];
  }
  if (iVar7 != 0x38) goto LAB_141b35515;
  uVar12 = func_0x0001400160b0();
  uVar12 = func_0x0001416e7750(uVar12);
  uVar12 = func_0x000141712ca0(uVar12);
  cVar5 = func_0x000141712cb0(uVar12);
  if (cVar5 == '\x02') {
LAB_141b35492:
    iVar7 = iVar15;
  }
  else {
    uVar12 = func_0x0001400160b0();
    uVar12 = func_0x0001416e7750(uVar12);
    uVar12 = func_0x000141712ca0(uVar12);
    cVar5 = func_0x000141712cb0(uVar12);
    iVar7 = 0;
    if (cVar5 == '\x03') goto LAB_141b35492;
  }
  uVar12 = func_0x0001417b8190();
  cVar5 = FUN_1416e7940(uVar12);
  if (((cVar5 == '\0') || (cVar5 = func_0x00014170e4f0(uVar12), cVar5 != '\0')) ||
     (cVar5 = FUN_14175eee0(uVar12), cVar5 != '\0')) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  uVar12 = func_0x0001400160b0();
  uVar12 = func_0x0001416e7750(uVar12);
  cVar5 = func_0x0001417101e0(uVar12);
  if (((iVar7 != 0) || (bVar3)) || (cVar5 != '\0')) {
    iVar15 = 0;
  }
  (**(code **)(*param_1 + 0x250))(param_1,iVar15);
LAB_141b35515:
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_a8);
  return;
}

