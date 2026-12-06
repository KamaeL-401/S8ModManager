
undefined8 * FUN_140867f40(undefined8 *param_1,longlong param_2)

{
  longlong lVar1;
  char cVar2;
  undefined1 uVar3;
  uint uVar4;
  uint *puVar6;
  uint uVar7;
  char *pcVar8;
  ulonglong uVar9;
  ulonglong uVar5;
  
  FUN_140825f20();
  uVar9 = 0;
  *param_1 = &UNK_14272bbc0;
  pcVar8 = "Rotation";
  param_1[0x22] = 0;
  param_1[0x24] = 0;
  cVar2 = 'R';
  *(undefined4 *)(param_1 + 0x25) = 0x3f800000;
  *(undefined8 *)((longlong)param_1 + 300) = 0x3f800000;
  *(undefined4 *)((longlong)param_1 + 0x134) = 0;
  *(undefined4 *)(param_1 + 0x27) = 0x3f800000;
  *(undefined8 *)((longlong)param_1 + 0x13c) = 0x3f800000;
  param_1[0x23] = 0;
  *(undefined4 *)((longlong)param_1 + 0x144) = 0;
  *(undefined4 *)(param_1 + 0x29) = 0x3f800000;
  *(undefined8 *)((longlong)param_1 + 0x14c) = 0x3f800000;
  *(undefined4 *)((longlong)param_1 + 0x154) = 0;
  *(undefined4 *)(param_1 + 0x2b) = 0x3f800000;
  *(undefined8 *)((longlong)param_1 + 0x15c) = 0x3f800000;
  param_1[0x2d] = 0;
  *(undefined4 *)((longlong)param_1 + 0x164) = 0;
  param_1[0x2f] = 0;
  param_1[0x2e] = 0;
  param_1[0x31] = 0;
  param_1[0x30] = 0;
  param_1[0x33] = 0;
  param_1[0x32] = 0;
  param_1[0x35] = 0;
  param_1[0x34] = 0;
  param_1[0x37] = 0;
  param_1[0x36] = 0;
  param_1[0x39] = 0;
  param_1[0x38] = 0;
  param_1[0x3b] = 0;
  param_1[0x3a] = 0;
  param_1[0x60] = 0xffffffffffffffff;
  param_1[0x5f] = 0xffffffffffffffff;
  uVar5 = uVar9;
  do {
    pcVar8 = pcVar8 + 1;
    uVar7 = (int)uVar5 * 0x1b + (int)cVar2;
    uVar5 = (ulonglong)uVar7;
    cVar2 = *pcVar8;
  } while (cVar2 != '\0');
  if (*(uint *)(param_2 + 8) != 0) {
    puVar6 = (uint *)(param_2 + 0xc);
    uVar5 = uVar9;
    do {
      if (*puVar6 == uVar7) {
        lVar1 = param_2 + 0xc + uVar5 * 8;
        if (lVar1 != 0) {
          uVar3 = *(undefined1 *)(lVar1 + 4);
          goto LAB_1408680b8;
        }
        break;
      }
      uVar4 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar4;
      puVar6 = puVar6 + 2;
    } while (uVar4 < *(uint *)(param_2 + 8));
  }
  uVar3 = 0;
LAB_1408680b8:
  *(undefined1 *)(param_1 + 0x61) = uVar3;
  pcVar8 = "ColorControl";
  cVar2 = 'C';
  uVar5 = uVar9;
  do {
    pcVar8 = pcVar8 + 1;
    uVar7 = (int)uVar5 * 0x1b + (int)cVar2;
    uVar5 = (ulonglong)uVar7;
    cVar2 = *pcVar8;
  } while (cVar2 != '\0');
  if (*(uint *)(param_2 + 8) != 0) {
    puVar6 = (uint *)(param_2 + 0xc);
    uVar5 = uVar9;
    do {
      if (*puVar6 == uVar7) {
        lVar1 = param_2 + 0xc + uVar5 * 8;
        if (lVar1 != 0) {
          uVar3 = *(undefined1 *)(lVar1 + 4);
          goto LAB_140868108;
        }
        break;
      }
      uVar4 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar4;
      puVar6 = puVar6 + 2;
    } while (uVar4 < *(uint *)(param_2 + 8));
  }
  uVar3 = 0;
LAB_140868108:
  *(undefined1 *)((longlong)param_1 + 0x309) = uVar3;
  pcVar8 = "Dynamic";
  cVar2 = 'D';
  uVar5 = uVar9;
  do {
    pcVar8 = pcVar8 + 1;
    uVar7 = (int)uVar5 * 0x1b + (int)cVar2;
    uVar5 = (ulonglong)uVar7;
    cVar2 = *pcVar8;
  } while (cVar2 != '\0');
  if (*(uint *)(param_2 + 8) != 0) {
    puVar6 = (uint *)(param_2 + 0xc);
    uVar5 = uVar9;
    do {
      if (*puVar6 == uVar7) {
        lVar1 = param_2 + 0xc + uVar5 * 8;
        if (lVar1 != 0) {
          uVar3 = *(undefined1 *)(lVar1 + 4);
          goto LAB_140868158;
        }
        break;
      }
      uVar4 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar4;
      puVar6 = puVar6 + 2;
    } while (uVar4 < *(uint *)(param_2 + 8));
  }
  uVar3 = 0;
LAB_140868158:
  *(undefined1 *)((longlong)param_1 + 0x30a) = uVar3;
  pcVar8 = "MultiArray";
  cVar2 = 'M';
  uVar5 = uVar9;
  do {
    pcVar8 = pcVar8 + 1;
    uVar7 = (int)uVar5 * 0x1b + (int)cVar2;
    uVar5 = (ulonglong)uVar7;
    cVar2 = *pcVar8;
  } while (cVar2 != '\0');
  if (*(uint *)(param_2 + 8) != 0) {
    puVar6 = (uint *)(param_2 + 0xc);
    do {
      if (*puVar6 == uVar7) {
        lVar1 = param_2 + 0xc + uVar9 * 8;
        if (lVar1 != 0) {
          *(undefined4 *)((longlong)param_1 + 0x30c) = *(undefined4 *)(lVar1 + 4);
          return param_1;
        }
        break;
      }
      uVar4 = (int)uVar9 + 1;
      uVar9 = (ulonglong)uVar4;
      puVar6 = puVar6 + 2;
    } while (uVar4 < *(uint *)(param_2 + 8));
  }
  *(undefined4 *)((longlong)param_1 + 0x30c) = 1;
  return param_1;
}

