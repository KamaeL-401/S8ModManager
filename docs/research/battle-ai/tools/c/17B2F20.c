
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b2f20(longlong *param_1,byte param_2,int param_3,char param_4,int param_5,int param_6,
                  int param_7,int *param_8,undefined8 *param_9,char param_10)

{
  undefined2 uVar1;
  undefined2 uVar2;
  longlong *plVar3;
  code *pcVar4;
  undefined8 *puVar5;
  char cVar6;
  int iVar7;
  longlong lVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  ulonglong uVar15;
  longlong *plVar16;
  ushort uVar17;
  undefined *puVar18;
  ushort uVar19;
  uint uVar20;
  undefined1 auStack_358 [32];
  undefined8 uStack_338;
  ushort uStack_328;
  byte bStack_326;
  char cStack_325;
  uint uStack_324;
  undefined4 uStack_320;
  undefined4 uStack_31c;
  uint uStack_318;
  undefined8 *puStack_310;
  int *piStack_308;
  undefined4 uStack_2f8;
  undefined2 uStack_2f4;
  undefined1 auStack_2f2 [130];
  undefined4 uStack_270;
  undefined1 auStack_26c [520];
  undefined4 uStack_64;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined4 uStack_38;
  ulonglong uStack_30;
  
  uStack_30 = _DAT_142c03448 ^ (ulonglong)auStack_358;
  piStack_308 = param_8;
  puStack_310 = param_9;
  bStack_326 = param_2;
  cStack_325 = param_4;
  if (((param_1 == (longlong *)0x0) || (cVar6 = (**(code **)(*param_1 + 0x48))(), cVar6 == '\0')) ||
     (param_2 == 3)) goto LAB_1417b4271;
  uStack_328 = 0;
  uVar13 = (uint)param_2;
  uStack_318 = (uint)param_2;
  if (uVar13 == 1) {
    uStack_328 = *(ushort *)((longlong)param_1 + 0x106);
  }
  else if (uVar13 == 2) {
    uStack_328 = *(ushort *)((longlong)param_1 + 0x104);
  }
  else if (uVar13 == 4) {
    uStack_328 = *(ushort *)(param_1 + 0x21);
  }
  uStack_58 = _DAT_1427b6350;
  uStack_50 = _UNK_1427b6358;
  uStack_48 = _DAT_1427b6370;
  uStack_40 = _UNK_1427b6378;
  uStack_38 = 0x70;
  lVar8 = FUN_140685840();
  uStack_324 = *(uint *)(lVar8 + 0x26c8);
  cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar6 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    plVar16 = (longlong *)param_1[3];
    if (((plVar16 == (longlong *)0x0) ||
        ((cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar6 == '\0' ||
         (plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar3 == (longlong *)0x0)))) ||
       (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 == '\0')) {
      uVar12 = 1;
    }
    else {
      uVar12 = (uint)(plVar16 != (longlong *)plVar3[3]);
    }
    iVar14 = uVar12 + 1;
  }
  else {
    iVar14 = 0;
  }
  iVar11 = 0;
  if (param_2 != 1) {
    iVar11 = (param_2 != 2) + 1;
  }
  uVar12 = iVar14 + iVar11 * 3;
  if (uVar12 < 9) {
    lVar8 = FUN_1417ea330();
    cVar6 = func_0x0001417ea420(lVar8 + 8,
                                *(undefined4 *)((longlong)&uStack_58 + (ulonglong)uVar12 * 4));
    if (cVar6 == '\0') {
      lVar8 = FUN_140685840();
      uStack_324 = *(uint *)(lVar8 + 0x26c4);
    }
    else if (cVar6 == '\x02') {
      lVar8 = FUN_140685840();
      uStack_324 = *(uint *)(lVar8 + 0x26cc);
    }
  }
  uVar12 = uStack_324;
  if (param_3 == 0) {
    param_5 = param_5 * param_6;
    if (param_8 != (int *)0x0) {
      *param_8 = param_5;
      goto LAB_1417b4271;
    }
    if (param_5 < 1) {
      if (param_5 < 0) {
        FUN_141710ba0(param_1,param_5,param_2);
      }
LAB_1417b31a0:
      uVar20 = (uint)uStack_328;
    }
    else {
      lVar8 = FUN_140685840();
      uVar20 = (uint)uStack_328;
      iVar11 = (int)(((float)uVar12 * (float)param_5) / _DAT_1427aace8);
      iVar14 = 1;
      if (1 < iVar11) {
        iVar14 = iVar11;
      }
      if ((int)*(uint *)(lVar8 + 0x26c0) < (int)(iVar14 + (uint)uStack_328)) {
        FUN_141710b00(param_1,*(uint *)(lVar8 + 0x26c0) & 0xffff);
      }
      else {
LAB_1417b3ceb:
        FUN_141710ba0(param_1,iVar14,param_2);
      }
    }
  }
  else {
    iVar14 = 0;
    switch(param_3) {
    case 1:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24d0);
      break;
    case 2:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24d4);
      break;
    case 3:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24d8);
      break;
    case 4:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24dc);
      break;
    case 5:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24e0);
      break;
    case 6:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24e4);
      break;
    case 7:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24e8);
      break;
    case 8:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24ec);
      break;
    case 9:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24f0);
      break;
    case 10:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24f4);
      break;
    case 0xb:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24f8);
      break;
    case 0xc:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x24fc);
      break;
    case 0xd:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2500);
      break;
    case 0xe:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2504);
      break;
    case 0xf:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2508);
      break;
    case 0x10:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x250c);
      break;
    case 0x11:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2510);
      break;
    case 0x12:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2514);
      break;
    case 0x13:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2518);
      break;
    case 0x14:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x251c);
      break;
    case 0x15:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2520);
      break;
    case 0x16:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2524);
      break;
    case 0x17:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2528);
      break;
    case 0x18:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x252c);
      break;
    case 0x19:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2530);
      break;
    case 0x1a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2534);
      break;
    case 0x1b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2538);
      break;
    case 0x1c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x253c);
      break;
    case 0x1d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2540);
      break;
    case 0x1e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2544);
      break;
    case 0x1f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2548);
      break;
    case 0x20:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x254c);
      break;
    case 0x21:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2550);
      break;
    case 0x22:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2554);
      break;
    case 0x23:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2558);
      break;
    case 0x24:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x255c);
      break;
    case 0x25:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2560);
      break;
    case 0x26:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2564);
      break;
    case 0x27:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2568);
      break;
    case 0x28:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x256c);
      break;
    case 0x29:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2570);
      break;
    case 0x2a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2574);
      break;
    case 0x2b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2578);
      break;
    case 0x2c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x257c);
      break;
    case 0x2d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2580);
      break;
    case 0x2e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2584);
      break;
    case 0x2f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2588);
      break;
    case 0x30:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x258c);
      break;
    case 0x31:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2590);
      break;
    case 0x32:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2594);
      break;
    case 0x33:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2598);
      break;
    case 0x34:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x259c);
      break;
    case 0x35:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25a0);
      break;
    case 0x36:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25a4);
      break;
    case 0x37:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25a8);
      break;
    case 0x38:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25ac);
      break;
    case 0x39:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25b0);
      break;
    case 0x3a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25b4);
      break;
    case 0x3b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25b8);
      break;
    case 0x3c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25bc);
      break;
    case 0x3d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25c0);
      break;
    case 0x3e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25c4);
      break;
    case 0x3f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25c8);
      break;
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x7c:
    case 0x7d:
    case 0x7e:
    case 0x7f:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x84:
    case 0x85:
    case 0x86:
      iVar14 = param_7;
      break;
    case 0x46:
    case 0x47:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25e4);
      break;
    case 0x4a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25e8);
      break;
    case 0x4b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25ec);
      break;
    case 0x4c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25f0);
      break;
    case 0x4d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25f4);
      break;
    case 0x4e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25f8);
      break;
    case 0x4f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x25fc);
      break;
    case 0x50:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2600);
      break;
    case 0x51:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2604);
      break;
    case 0x52:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2608);
      break;
    case 0x53:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x260c);
      break;
    case 0x54:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2610);
      break;
    case 0x55:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2614);
      break;
    case 0x56:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2618);
      break;
    case 0x57:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x261c);
      break;
    case 0x58:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2620);
      break;
    case 0x59:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2624);
      break;
    case 0x5a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2628);
      break;
    case 0x5b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x262c);
      break;
    case 0x5d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2630);
      break;
    case 0x5e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2634);
      break;
    case 0x5f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2638);
      break;
    case 0x60:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x263c);
      break;
    case 0x61:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2640);
      break;
    case 0x62:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2644);
      break;
    case 99:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2648);
      break;
    case 100:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x264c);
      break;
    case 0x65:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2650);
      break;
    case 0x66:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2654);
      break;
    case 0x67:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2658);
      break;
    case 0x68:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x265c);
      break;
    case 0x69:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2660);
      break;
    case 0x6a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2664);
      break;
    case 0x6b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2668);
      break;
    case 0x6c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x266c);
      break;
    case 0x6d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2670);
      break;
    case 0x6e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2674);
      break;
    case 0x6f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2678);
      break;
    case 0x70:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x267c);
      break;
    case 0x71:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2680);
      break;
    case 0x72:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2684);
      break;
    case 0x73:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2688);
      break;
    case 0x74:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x268c);
      break;
    case 0x75:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2690);
      break;
    case 0x76:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2694);
      break;
    case 0x77:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2698);
      break;
    case 0x78:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x269c);
      break;
    case 0x79:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26a0);
      break;
    case 0x7a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26a4);
      break;
    case 0x7b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26a8);
      break;
    case 0x83:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26bc);
      break;
    case 0x87:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26d4);
      break;
    case 0x88:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26d8);
      break;
    case 0x89:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26dc);
      break;
    case 0x8a:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26e0);
      break;
    case 0x8b:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26e4);
      break;
    case 0x8c:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26e8);
      break;
    case 0x8d:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26ec);
      break;
    case 0x8e:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26f0);
      break;
    case 0x8f:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26f4);
      break;
    case 0x90:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26f8);
      break;
    case 0x91:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x26fc);
      break;
    case 0x92:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2700);
      break;
    case 0x93:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2704);
      break;
    case 0x94:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x2708);
      break;
    case 0x95:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 0x270c);
      break;
    case 0x96:
      lVar8 = FUN_140685840();
      iVar14 = *(int *)(lVar8 + 10000);
    }
    cVar6 = FUN_1417b0580(param_1);
    if ((cVar6 != '\0') && (param_3 == 0x7c)) {
      uStack_31c = 0x1f5;
      uVar13 = 1;
      uStack_320 = 1;
      iVar11 = 0;
      if (param_2 == 1) {
        uVar15 = 1;
        do {
          iVar7 = FUN_1417abbf0(uVar15 & 0xffff);
          if (iVar7 != 0) {
            if ((ushort)((short)uVar15 - 1U) < 500) {
              if (500 < (uVar15 & 0xffff)) {
                FUN_140584f70();
                pcVar4 = (code *)swi(3);
                (*pcVar4)();
                return;
              }
              plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar15 & 0xffff) * 8);
            }
            else {
              plVar16 = (longlong *)0x0;
            }
            cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16);
            if (cVar6 != '\0') {
              if ((*(char *)((longlong)plVar16 + 0xe) == '\x06') && ((short)plVar16[2] == 1)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
              }
              if ((*(char *)((longlong)plVar16 + 0x14) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x16) == 1)) {
                iVar11 = iVar11 + (uint)*(ushort *)(plVar16 + 3);
              }
              if ((*(char *)((longlong)plVar16 + 0x1a) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x1c) == 1)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
              }
            }
          }
          uVar13 = uVar13 + 1;
          uVar15 = (ulonglong)uVar13;
        } while (uVar13 != 0x1f5);
      }
      else if (param_2 == 2) {
        uVar15 = 1;
        do {
          iVar7 = FUN_1417abbf0(uVar15 & 0xffff);
          if (iVar7 != 0) {
            if ((ushort)((short)uVar15 - 1U) < 500) {
              if (500 < (uVar15 & 0xffff)) {
                FUN_140584f70();
                pcVar4 = (code *)swi(3);
                (*pcVar4)();
                return;
              }
              plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar15 & 0xffff) * 8);
            }
            else {
              plVar16 = (longlong *)0x0;
            }
            cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16);
            if (cVar6 != '\0') {
              if ((*(char *)((longlong)plVar16 + 0xe) == '\x06') && ((short)plVar16[2] == 2)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
              }
              if ((*(char *)((longlong)plVar16 + 0x14) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x16) == 2)) {
                iVar11 = iVar11 + (uint)*(ushort *)(plVar16 + 3);
              }
              if ((*(char *)((longlong)plVar16 + 0x1a) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x1c) == 2)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
              }
            }
          }
          uVar13 = uVar13 + 1;
          uVar15 = (ulonglong)uVar13;
        } while (uVar13 != 0x1f5);
      }
      else {
        uVar15 = 1;
        do {
          iVar7 = FUN_1417abbf0(uVar15 & 0xffff);
          if (iVar7 != 0) {
            if ((ushort)((short)uVar15 - 1U) < 500) {
              if (500 < (uVar15 & 0xffff)) {
                FUN_140584f70();
                pcVar4 = (code *)swi(3);
                (*pcVar4)();
                return;
              }
              plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar15 & 0xffff) * 8);
            }
            else {
              plVar16 = (longlong *)0x0;
            }
            cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16);
            if (cVar6 != '\0') {
              if ((*(char *)((longlong)plVar16 + 0xe) == '\x06') && ((short)plVar16[2] == 4)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x12);
              }
              if ((*(char *)((longlong)plVar16 + 0x14) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x16) == 4)) {
                iVar11 = iVar11 + (uint)*(ushort *)(plVar16 + 3);
              }
              if ((*(char *)((longlong)plVar16 + 0x1a) == '\x06') &&
                 (*(short *)((longlong)plVar16 + 0x1c) == 4)) {
                iVar11 = iVar11 + (uint)*(ushort *)((longlong)plVar16 + 0x1e);
              }
            }
          }
          uVar13 = uVar13 + 1;
          uVar15 = (ulonglong)uVar13;
        } while (uVar13 != 0x1f5);
      }
      param_2 = bStack_326;
      lVar8 = FUN_140685840();
      iVar14 = ((*(int *)(lVar8 + 0x26d0) * iVar11 + 100) * iVar14) / 100;
      param_8 = piStack_308;
      uVar13 = uStack_318;
    }
    iVar14 = iVar14 * param_6;
    if (0 < iVar14) {
      iVar11 = (int)(((float)iVar14 * (float)uStack_324) / _DAT_1427aace8);
      iVar14 = 1;
      if (1 < iVar11) {
        iVar14 = iVar11;
      }
    }
    if (param_8 != (int *)0x0) {
      *param_8 = iVar14;
      goto LAB_1417b4271;
    }
    if (iVar14 < 1) {
      if (iVar14 != 0) {
        FUN_141710ba0(param_1,iVar14,param_2);
      }
      goto LAB_1417b31a0;
    }
    lVar8 = FUN_140685840();
    uVar20 = (uint)uStack_328;
    if ((int)(iVar14 + uVar20) <= (int)*(uint *)(lVar8 + 0x26c0)) goto LAB_1417b3ceb;
    FUN_141710b00(param_1,*(uint *)(lVar8 + 0x26c0) & 0xffff,param_2);
  }
  if (uVar13 == 1) {
    uVar17 = *(ushort *)((longlong)param_1 + 0x106);
  }
  else if (uVar13 == 2) {
    uVar17 = *(ushort *)((longlong)param_1 + 0x104);
  }
  else if (uVar13 == 4) {
    uVar17 = *(ushort *)(param_1 + 0x21);
  }
  else {
    uVar17 = 0;
  }
  uVar19 = (ushort)uVar20;
  if ((param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0)) && (cStack_325 != '\0')) {
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    lVar8 = _DAT_142c0a268;
    if (uVar13 == 1) {
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar8 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x111 +
                          (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
LAB_1417b3e3c:
      FUN_14171fea0(&DAT_142c64650,lVar8,0);
    }
    else {
      if (uVar13 == 2) {
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar8 = (ulonglong)
                  *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x112 +
                            (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                  (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
        }
        goto LAB_1417b3e3c;
      }
      if (uVar13 == 4) {
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar8 = (ulonglong)
                  *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x114 + _DAT_142c643a0 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                  (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
        }
        goto LAB_1417b3e3c;
      }
    }
    puVar5 = puStack_310;
    if (uVar19 < uVar17) {
      _DAT_142c65d70 = uVar17 - uVar20;
      if (puStack_310 == (undefined8 *)0x0) {
        cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
        if (((cVar6 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
           ((byte)(param_2 - 1) < 2)) {
          uStack_338 = CONCAT44(uStack_338._4_4_,1);
          FUN_141565f40(_DAT_142e99738 + 0x140,0x3d,0,0);
        }
        uVar9 = FUN_14171cec0(&DAT_142c64650,0x3a98d);
LAB_1417b3ee9:
        FUN_14000fd60(uVar9,0,0);
      }
      else {
        uVar9 = FUN_14171cec0(&DAT_142c64650,0x3a98d);
        FUN_141d1b4a0(*puVar5,uVar9);
      }
    }
    else if (uVar17 < uVar19) {
      _DAT_142c65d70 = uVar20 - uVar17;
      uVar9 = FUN_14171cec0(&DAT_142c64650,0x3a98e);
      if (puStack_310 == (undefined8 *)0x0) goto LAB_1417b3ee9;
      FUN_141d1b4a0(*puStack_310,uVar9);
    }
  }
  if ((param_10 != '\0') && (uVar17 != uVar19)) {
    uVar1 = (undefined2)param_1[1];
    FUN_141720240(&DAT_142c64650);
    uVar2 = (undefined2)param_1[1];
    iVar14 = uVar17 - uVar20;
    FUN_14124e4c0(auStack_2f2,0,0x80);
    uStack_270 = 0;
    FUN_14124e4c0(auStack_26c,0,0x208);
    uStack_64 = 0xffffffff;
    uStack_2f8 = 1;
    _DAT_142c65d70 = iVar14;
    _DAT_142c67198 = uVar2;
    uStack_2f4 = uVar1;
    if (param_2 == 4) {
      lVar8 = _DAT_142c0a268;
      if (uVar13 == 1) {
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar8 = (ulonglong)
                  *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x111 + _DAT_142c643a0 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                  (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
        }
LAB_1417b40a1:
        FUN_14171fea0(&DAT_142c64650,lVar8,0);
      }
      else {
        if (uVar13 == 2) {
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar8 = (ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x112 +
                              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          }
          goto LAB_1417b40a1;
        }
        if (uVar13 == 4) {
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar8 = (ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x114 +
                              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          }
          goto LAB_1417b40a1;
        }
      }
      uVar9 = 0x3a9de;
      if (uStack_328 < uVar17) {
        uVar9 = 0x3a9dc;
      }
      uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar9);
      uVar10 = FUN_140014c70();
      puVar18 = &UNK_1420110ec;
    }
    else {
      lVar8 = _DAT_142c0a268;
      if (uVar13 == 1) {
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar8 = (ulonglong)
                  *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x111 + _DAT_142c643a0 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                  (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
        }
LAB_1417b41bd:
        FUN_14171fea0(&DAT_142c64650,lVar8,0);
      }
      else {
        if (uVar13 == 2) {
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar8 = (ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x112 +
                              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          }
          goto LAB_1417b41bd;
        }
        if (uVar13 == 4) {
          if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
             (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
            lVar8 = (ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x114 + _DAT_142c643a0 +
                             (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) + _DAT_142c643a0 +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10);
          }
          goto LAB_1417b41bd;
        }
      }
      uVar9 = 0x3a9df;
      if (uStack_328 < uVar17) {
        uVar9 = 0x3a9dd;
      }
      uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,uVar9);
      uVar10 = FUN_140014c70();
      puVar18 = &UNK_14201112c;
    }
    uStack_338 = uVar9;
    FUN_140014c50(uVar10,auStack_26c,0x208,puVar18);
    FUN_141389590(0x142edbb60,&uStack_2f8,1);
  }
  cVar6 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar6 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    FUN_141726980(param_2,uVar17,0);
  }
LAB_1417b4271:
  FUN_1412286e0(uStack_30 ^ (ulonglong)auStack_358);
  return;
}

