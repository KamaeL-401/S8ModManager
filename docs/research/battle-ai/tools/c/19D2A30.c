
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419d2a30(longlong param_1,uint param_2)

{
  byte *pbVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  byte bVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined4 uVar8;
  uint uVar9;
  
  uVar9 = param_2 & 0xffff;
  if (*(char *)(param_1 + 0x1f0) != '\0') {
LAB_1419d2f28:
    return;
  }
  bVar5 = func_0x000141d08190(param_2 & 0xffff);
  lVar3 = _DAT_142e98bc8;
  if ((bVar5 != 0x24) && (bVar5 < 0x24)) {
    pbVar1 = (byte *)((ulonglong)(bVar5 >> 3) + 0x1ecfaa + _DAT_142e98bc8);
    *pbVar1 = *pbVar1 & ~('\x01' << (bVar5 & 7));
  }
  plVar7 = *(longlong **)(**(longlong **)(param_1 + 0x1a8) + 8);
  switch(uVar9 & 0xffff) {
  case 5:
    uVar8 = 0x2d;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 6:
    uVar8 = 4;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 7:
    uVar8 = 5;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 8:
    uVar8 = 6;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 9:
    uVar8 = 7;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 10:
    uVar8 = 8;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0xb:
    uVar8 = 0x14;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0xc:
    uVar8 = 0x15;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0xd:
    uVar8 = 0x16;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0xe:
    uVar8 = 0x19;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0xf:
    uVar8 = 0x17;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x10:
    uVar8 = 0x18;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x11:
    uVar8 = 0x1a;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x12:
    uVar8 = 0x1b;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x13:
    uVar8 = 0x1c;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x14:
    uVar8 = 0x1d;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x15:
    uVar8 = 0xb;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x16:
    uVar8 = 10;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x17:
    uVar8 = 0xc;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x18:
    uVar8 = 9;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x19:
    *(uint *)(lVar3 + 0x71e4) = *(uint *)(lVar3 + 0x71e4) & 0xffffffbf;
    uVar8 = 0x11;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1a:
    uVar8 = 0xd;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1b:
    uVar8 = 0xe;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1c:
    uVar8 = 0xf;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1d:
    uVar8 = 0x10;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1e:
    uVar8 = 0x12;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x1f:
    uVar8 = 0x1f;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x20:
    uVar8 = 0x20;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x21:
    uVar8 = 0x21;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x22:
    uVar8 = 0x22;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x23:
    uVar8 = 0x23;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x24:
    uVar8 = 0x24;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x25:
    uVar8 = 0x25;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x26:
    uVar8 = 0x26;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x27:
    uVar8 = 0x27;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x28:
    uVar8 = 0x28;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x29:
    uVar8 = 0x29;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x2a:
    uVar8 = 0x2a;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x2b:
    uVar8 = 0x2b;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x2c:
    uVar8 = 0x2c;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x2d:
    uVar8 = 0x2e;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  default:
    goto LAB_1419d2f28;
  case 0x2f:
    uVar8 = 0x2f;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x30:
    uVar8 = 0x30;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x31:
    uVar8 = 0x31;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x32:
    uVar8 = 0x32;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x33:
    uVar8 = 0x33;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x34:
    uVar8 = 0x34;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x35:
    uVar8 = 0x35;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x36:
    uVar8 = 0x36;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x37:
    uVar8 = 0x37;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x38:
    uVar8 = 0x38;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x39:
    uVar8 = 0x39;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x3a:
    uVar8 = 0x3a;
    plVar7 = (longlong *)(*plVar7 + 0x10);
    break;
  case 0x3b:
    uVar8 = 0x3b;
    plVar7 = (longlong *)(*plVar7 + 0x10);
  }
  cVar4 = (**(code **)(*plVar7 + 0x18))();
  if (cVar4 != '\0') {
    *(undefined1 *)(plVar7 + 7) = 1;
    if (plVar7[6] != 0) {
      *(undefined4 *)((longlong)plVar7 + 0x3c) = uVar8;
      plVar2 = (longlong *)plVar7[6];
      plVar7[6] = 0;
      (**(code **)(*plVar2 + 0x18))(plVar2);
      FUN_1400ecd10(plVar7 + 1,plVar2);
      *(undefined4 *)((longlong)plVar7 + 0x3c) = 0;
    }
    lVar6 = (**(code **)(*plVar7 + 0x10))(plVar7,uVar8);
    lVar3 = plVar7[6];
    plVar7[6] = lVar6;
    if (lVar3 != 0) {
      FUN_1400ecd10();
    }
    if ((longlong *)plVar7[6] != (longlong *)0x0) {
      (**(code **)(*(longlong *)plVar7[6] + 8))();
    }
    *(undefined1 *)(plVar7 + 7) = 0;
  }
  return;
}

