
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b83b10(longlong param_1)

{
  bool bVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  uint uVar5;
  ulonglong uVar6;
  int iVar7;
  ulonglong uVar8;
  short *psVar9;
  longlong lVar10;
  uint uVar11;
  longlong lVar12;
  
  cVar4 = FUN_141b83830(param_1,param_1 + 0x150 + (longlong)*(int *)(param_1 + 0x5150) * 0x50);
  if ((cVar4 == '\0') && (*(char *)(param_1 + 0x54b8) == '\0')) {
    return;
  }
  *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
  lVar3 = _DAT_142ea65b8;
  lVar2 = _DAT_142e98bc8;
  uVar8 = (ulonglong)*(int *)(param_1 + 0x5150);
  uVar6 = uVar8;
  do {
    iVar7 = (int)uVar8;
    lVar12 = param_1 + 0x150 + uVar6 * 0x50;
    if (*(char *)(param_1 + 0x54b9) == -1) {
      bVar1 = false;
      psVar9 = (short *)(lVar12 + 0x20);
      lVar10 = 0;
      do {
        switch(psVar9[-5]) {
        case 7:
          *(undefined1 *)(param_1 + 0x5154) = 1;
          return;
        default:
          goto LAB_141b83c94;
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x24:
        case 0x25:
          *(char *)(param_1 + 0x54b9) = (char)*psVar9;
          break;
        case 0x18:
          *(undefined1 *)((longlong)*psVar9 + 0x5328 + param_1) = 0;
          *(undefined1 *)((longlong)*psVar9 + 0x533c + param_1) = 0;
          *(undefined1 *)((longlong)*psVar9 + 0x5350 + param_1) = 0;
          *(undefined1 *)((longlong)*psVar9 + 0x5364 + param_1) = 0;
          *(undefined1 *)((longlong)*psVar9 + 0x5378 + param_1) = 0;
          break;
        case 0x23:
          uVar6 = 0;
          if (-1 < *psVar9) {
            uVar6 = (ulonglong)(uint)(int)*psVar9;
          }
          uVar11 = (uint)uVar6;
          if ((uVar11 < 0x14) && (*(char *)(uVar6 + 0x1ede7e + lVar2) != '\0')) {
            *(undefined1 *)((longlong)(int)uVar11 + 0x5364 + param_1) = 1;
            *(undefined1 *)(param_1 + 0x54b8) = 1;
            *(char *)(param_1 + 0x54b9) = (char)uVar6;
            *(undefined4 *)(lVar3 + 0x130 + uVar6 * 4) = 1;
          }
          else {
            uVar5 = 0;
            if (-1 < (int)uVar11) {
              uVar5 = uVar11;
            }
            *(undefined1 *)((longlong)(int)uVar5 + 0x5378 + param_1) = 1;
            *(undefined1 *)(param_1 + 0x54b8) = 1;
            *(char *)(param_1 + 0x54b9) = (char)uVar5;
            *(undefined4 *)(lVar3 + 0x130 + (ulonglong)uVar5 * 4) = 2;
          }
        }
        bVar1 = true;
LAB_141b83c94:
        lVar10 = lVar10 + 1;
        psVar9 = psVar9 + 1;
      } while (lVar10 < 5);
      if (!bVar1) {
        return;
      }
      FUN_141b83830(param_1,lVar12);
      *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
      iVar7 = *(int *)(param_1 + 0x5150);
    }
    cVar4 = FUN_141b83830(param_1,param_1 + 0x150 + (longlong)iVar7 * 0x50);
    if ((cVar4 != '\0') || (*(char *)(param_1 + 0x54b8) != '\0')) {
      *(int *)(param_1 + 0x5150) = *(int *)(param_1 + 0x5150) + 1;
    }
    uVar8 = (ulonglong)*(uint *)(param_1 + 0x5150);
    uVar6 = (ulonglong)(int)*(uint *)(param_1 + 0x5150);
  } while( true );
}

