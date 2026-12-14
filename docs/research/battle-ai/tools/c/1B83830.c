
ulonglong FUN_141b83830(longlong param_1,longlong param_2)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  bool bVar5;
  uint uVar6;
  ulonglong uVar7;
  uint uVar8;
  uint uVar9;
  char *pcVar10;
  short *psVar11;
  int iVar12;
  longlong lVar13;
  
  cVar1 = *(char *)(param_1 + 0x54b9);
  pcVar10 = (char *)(param_1 + 0x533c);
  uVar9 = 0;
  do {
    if ((cVar1 == -1) || (uVar7 = (ulonglong)(uint)(int)cVar1, (int)cVar1 == uVar9)) {
      psVar11 = (short *)(param_2 + 0x16);
      iVar12 = 0;
      do {
        bVar4 = false;
        bVar5 = false;
        if (pcVar10[-0x14] != '\0') {
          sVar2 = *psVar11;
          bVar5 = false;
          if ((sVar2 == 0x13) || (sVar2 == 0x18)) {
            bVar4 = true;
          }
          else {
            bVar4 = false;
            if ((ushort)(sVar2 - 0x14U) < 2) {
              bVar5 = true;
            }
          }
        }
        if (*pcVar10 != '\0') {
          if ((*psVar11 - 0x14U & 0xfffb) == 0) {
            bVar4 = true;
          }
          else if ((*psVar11 - 0x13U & 0xfffd) == 0) {
            bVar5 = true;
          }
        }
        if (pcVar10[0x14] != '\0') {
          sVar2 = *psVar11;
          if ((sVar2 == 0x15) || (sVar2 == 0x18)) {
            bVar4 = true;
          }
          else if ((ushort)(sVar2 - 0x13U) < 2) {
            bVar5 = true;
          }
        }
        sVar2 = psVar11[5];
        uVar7 = (ulonglong)(uint)(int)sVar2;
        uVar8 = 0;
        if (-1 < sVar2) {
          uVar8 = (int)sVar2;
        }
        if ((bVar4) && (uVar8 == uVar9)) goto LAB_141b839e8;
        if ((bVar5) && (uVar8 == uVar9)) goto LAB_141b839f9;
        iVar12 = iVar12 + 1;
        psVar11 = psVar11 + 1;
      } while (iVar12 < 5);
    }
    uVar9 = uVar9 + 1;
    pcVar10 = pcVar10 + 1;
  } while (uVar9 < 0x14);
  if ((*(char *)(param_1 + 0x54b8) == '\0') || (cVar1 != -1)) {
    uVar9 = 0;
    lVar13 = 0;
    do {
      if (((cVar1 == -1) || (uVar7 = (ulonglong)(uint)(int)cVar1, (int)cVar1 == uVar9)) &&
         (*(char *)(lVar13 + 0x5364 + param_1) != '\0')) {
        iVar12 = 0;
        psVar11 = (short *)(param_2 + 0x20);
        do {
          uVar3 = psVar11[-5];
          if ((uVar3 < 0x25) &&
             (uVar7 = (ulonglong)(short)uVar3, (0x1001400000U >> (uVar7 & 0x3f) & 1) != 0)) {
            sVar2 = *psVar11;
            uVar7 = (ulonglong)(uint)(int)sVar2;
            uVar8 = 0;
            if (-1 < sVar2) {
              uVar8 = (int)sVar2;
            }
            if (uVar8 == uVar9) goto LAB_141b839e8;
          }
          else if ((uVar3 == 0x17) || (uVar3 == 0x25)) {
            sVar2 = *psVar11;
            uVar7 = (ulonglong)(uint)(int)sVar2;
            uVar8 = 0;
            if (-1 < sVar2) {
              uVar8 = (int)sVar2;
            }
            if (uVar8 == uVar9) goto LAB_141b839f9;
          }
          iVar12 = iVar12 + 1;
          psVar11 = psVar11 + 1;
        } while (iVar12 < 5);
      }
      uVar9 = uVar9 + 1;
      lVar13 = lVar13 + 1;
    } while (uVar9 < 0x14);
    uVar9 = 0;
    lVar13 = 0;
    do {
      if (((cVar1 == -1) || (uVar7 = (ulonglong)(uint)(int)cVar1, (int)cVar1 == uVar9)) &&
         (*(char *)(lVar13 + 0x5378 + param_1) != '\0')) {
        iVar12 = 0;
        psVar11 = (short *)(param_2 + 0x20);
        do {
          uVar3 = psVar11[-5];
          uVar7 = (ulonglong)uVar3;
          if (((ushort)(uVar3 - 0x17) < 2) || (uVar3 == 0x25)) {
            sVar2 = *psVar11;
            uVar7 = (ulonglong)(uint)(int)sVar2;
            uVar8 = 0;
            if (-1 < sVar2) {
              uVar8 = (int)sVar2;
            }
            if (uVar8 == uVar9) {
LAB_141b839e8:
              *(undefined2 *)(param_1 + 0x54b8) = 0xff00;
              return CONCAT71((int7)(uVar7 >> 8),1);
            }
          }
          else if ((uVar3 == 0x16) || (uVar3 == 0x24)) {
            uVar6 = (uint)*psVar11;
            uVar7 = (ulonglong)uVar6;
            uVar8 = 0;
            if (-1 < *psVar11) {
              uVar8 = uVar6;
            }
            if (uVar6 == uVar9) {
LAB_141b839f9:
              *(undefined1 *)(param_1 + 0x54b8) = 1;
              *(char *)(param_1 + 0x54b9) = (char)uVar8;
              return CONCAT71((int7)(uVar7 >> 8),1);
            }
          }
          iVar12 = iVar12 + 1;
          psVar11 = psVar11 + 1;
        } while (iVar12 < 5);
      }
      uVar9 = uVar9 + 1;
      lVar13 = lVar13 + 1;
    } while (uVar9 < 0x14);
  }
  return uVar7 & 0xffffffffffffff00;
}

