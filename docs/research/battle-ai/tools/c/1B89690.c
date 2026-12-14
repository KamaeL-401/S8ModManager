
void FUN_141b89690(longlong param_1,ulonglong param_2)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined4 *puVar5;
  undefined8 *puVar6;
  undefined1 *puVar7;
  uint uVar8;
  undefined4 *puVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  ulonglong uVar16;
  undefined2 *puVar17;
  int iVar18;
  ulonglong uVar19;
  longlong lVar20;
  ulonglong uVar21;
  ulonglong uVar22;
  longlong lVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  ulonglong uVar9;
  
  puVar10 = (undefined4 *)(param_1 + 0x19c);
  lVar20 = 0x100;
  uVar16 = 0;
  do {
    puVar10[-0x13] = 0xffffffff;
    *(undefined2 *)((longlong)puVar10 + -0x46) = 0xffff;
    *(undefined2 *)((longlong)puVar10 + -0x42) = 0xffff;
    *(undefined8 *)((longlong)puVar10 + -0x3e) = 0xffffffffffffffff;
    *(undefined8 *)((longlong)puVar10 + -0x36) = 0xffffffffffffffff;
    *(undefined8 *)(puVar10 + -0xb) = 0xffffffffffffffff;
    *(undefined2 *)((longlong)puVar10 + -0x2e) = 0xffff;
    *(undefined2 *)(puVar10 + -9) = 0xffff;
    puVar5 = puVar10 + -8;
    uVar9 = uVar16;
    do {
      *(undefined8 *)((longlong)puVar5 + -2) = 0xffffffffffffffff;
      uVar8 = (int)uVar9 + 4;
      uVar9 = (ulonglong)uVar8;
      puVar5 = puVar5 + 2;
    } while (uVar8 < 4);
    puVar6 = (undefined8 *)((longlong)puVar10 + -0xe);
    uVar9 = uVar16;
    do {
      *(undefined8 *)((longlong)puVar6 + -0xc) = 0xffffffffffffffff;
      *puVar6 = 0xffffffffffffffff;
      *(undefined4 *)((longlong)puVar6 + -4) = 0xffffffff;
      *(undefined4 *)(puVar6 + 1) = 0xffffffff;
      uVar8 = (int)uVar9 + 6;
      uVar9 = (ulonglong)uVar8;
      puVar6 = (undefined8 *)((longlong)puVar6 + 0xc);
    } while (uVar8 < 6);
    *puVar10 = 0;
    puVar10 = puVar10 + 0x14;
    lVar20 = lVar20 + -1;
  } while (lVar20 != 0);
  uVar9 = uVar16;
  if (param_2 != 0) {
    uVar9 = param_2;
  }
  uVar1 = *(ushort *)(uVar9 + 8);
  if (uVar1 < 0x101) {
    uVar19 = uVar16;
    uVar25 = uVar16;
    if ((ulonglong)uVar1 != 0) {
      do {
        iVar18 = (int)uVar19;
        uVar11 = 0;
        uVar12 = uVar11;
        if (*(char *)(uVar9 + 0x14) == '\x02') {
          uVar12 = *(undefined2 *)
                    ((ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                    *(uint *)(uVar9 + 0x10) + uVar9);
        }
        lVar20 = uVar25 * 0x50 + param_1;
        *(undefined2 *)(lVar20 + 0x150) = uVar12;
        uVar12 = uVar11;
        if (*(char *)(uVar9 + 0x15) == '\x02') {
          uVar19 = uVar16;
          switch(*(undefined1 *)(uVar9 + 0x14)) {
          case 0:
          case 1:
          case 4:
          case 7:
            uVar19 = 4;
            break;
          case 2:
          case 5:
            uVar19 = 2;
            break;
          case 3:
          case 6:
            uVar19 = 1;
          }
          uVar12 = *(undefined2 *)
                    ((uint)*(ushort *)(uVar9 + 10) * iVar18 + uVar19 +
                    *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(undefined2 *)(lVar20 + 0x152) = uVar12;
        uVar12 = uVar11;
        if (*(char *)(uVar9 + 0x16) == '\x02') {
          lVar23 = 2;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar13 = 0;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar13 = 4;
              break;
            case 2:
            case 5:
              iVar13 = 2;
              break;
            case 3:
            case 6:
              iVar13 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar13);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          uVar12 = *(undefined2 *)
                    (uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                              *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(undefined2 *)(lVar20 + 0x154) = uVar12;
        sVar3 = 0;
        iVar13 = 0;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x17) == '\x02') {
          lVar23 = 3;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x156) = sVar2;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x18) == '\x02') {
          lVar23 = 4;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x158) = sVar2;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x19) == '\x02') {
          lVar23 = 5;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x15a) = sVar2;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x1a) == '\x02') {
          lVar23 = 6;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x15c) = sVar2;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x1b) == '\x02') {
          lVar23 = 7;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x15e) = sVar2 + -1;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x1c) == '\x02') {
          lVar23 = 8;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x160) = sVar2;
        sVar2 = sVar3;
        if (*(char *)(uVar9 + 0x1d) == '\x02') {
          lVar23 = 9;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar2 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x162) = sVar2;
        if (*(char *)(uVar9 + 0x1e) == '\x02') {
          lVar23 = 10;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          sVar3 = *(short *)(uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                      *(uint *)(uVar9 + 0x10) + uVar9);
        }
        *(short *)(lVar20 + 0x164) = sVar3;
        puVar17 = (undefined2 *)(lVar20 + 0x170);
        uVar19 = uVar16;
        do {
          iVar14 = (int)uVar19;
          uVar8 = iVar14 * 2 + 0xb;
          uVar21 = (ulonglong)uVar8;
          uVar4 = 0;
          uVar19 = uVar16;
          uVar22 = uVar16;
          uVar12 = uVar4;
          if (*(char *)(uVar9 + 0x14 + (ulonglong)uVar8) == '\x02') {
            do {
              iVar15 = iVar13;
              switch(*(undefined1 *)(uVar19 + 0x14 + uVar9)) {
              case 0:
              case 1:
              case 4:
              case 7:
                iVar15 = 4;
                break;
              case 2:
              case 5:
                iVar15 = 2;
                break;
              case 3:
              case 6:
                iVar15 = 1;
              }
              uVar22 = (ulonglong)(uint)((int)uVar22 + iVar15);
              uVar21 = uVar21 - 1;
              uVar19 = uVar19 + 1;
            } while (uVar21 != 0);
            uVar12 = *(undefined2 *)
                      (uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                *(uint *)(uVar9 + 0x10) + uVar9);
          }
          puVar17[-5] = uVar12;
          uVar8 = iVar14 * 2 + 0xc;
          uVar19 = (ulonglong)uVar8;
          uVar12 = uVar4;
          if (*(char *)((ulonglong)uVar8 + 0x14 + uVar9) == '\x02') {
            uVar22 = uVar16;
            uVar21 = uVar16;
            if (uVar8 != 0) {
              do {
                iVar15 = iVar13;
                switch(*(undefined1 *)(uVar9 + 0x14 + uVar22)) {
                case 0:
                case 1:
                case 4:
                case 7:
                  iVar15 = 4;
                  break;
                case 2:
                case 5:
                  iVar15 = 2;
                  break;
                case 3:
                case 6:
                  iVar15 = 1;
                }
                uVar21 = (ulonglong)(uint)((int)uVar21 + iVar15);
                uVar19 = uVar19 - 1;
                uVar22 = uVar22 + 1;
              } while (uVar19 != 0);
            }
            uVar12 = *(undefined2 *)
                      (uVar21 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                *(uint *)(uVar9 + 0x10) + uVar9);
          }
          *puVar17 = uVar12;
          uVar19 = (ulonglong)(iVar14 + 1U);
          puVar17 = puVar17 + 1;
        } while ((int)(iVar14 + 1U) < 5);
        puVar17 = (undefined2 *)(lVar20 + 0x17a);
        uVar19 = uVar16;
        do {
          uVar8 = (int)uVar19 + 0x15;
          uVar22 = (ulonglong)uVar8;
          uVar12 = uVar4;
          if (*(char *)(uVar9 + 0x14 + (ulonglong)uVar8) == '\x02') {
            uVar21 = uVar16;
            uVar24 = uVar16;
            if (uVar8 != 0) {
              do {
                iVar14 = iVar13;
                switch(*(undefined1 *)(uVar9 + 0x14 + uVar21)) {
                case 0:
                case 1:
                case 4:
                case 7:
                  iVar14 = 4;
                  break;
                case 2:
                case 5:
                  iVar14 = 2;
                  break;
                case 3:
                case 6:
                  iVar14 = 1;
                }
                uVar24 = (ulonglong)(uint)((int)uVar24 + iVar14);
                uVar22 = uVar22 - 1;
                uVar21 = uVar21 + 1;
              } while (uVar22 != 0);
            }
            uVar12 = *(undefined2 *)
                      (uVar24 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                *(uint *)(uVar9 + 0x10) + uVar9);
          }
          *puVar17 = uVar12;
          uVar8 = (int)uVar19 + 1;
          uVar19 = (ulonglong)uVar8;
          puVar17 = puVar17 + 1;
        } while (uVar8 < 4);
        puVar17 = (undefined2 *)(lVar20 + 0x18e);
        uVar19 = uVar16;
        do {
          iVar14 = (int)uVar19;
          uVar8 = iVar14 * 2 + 0x19;
          uVar21 = (ulonglong)uVar8;
          uVar19 = uVar16;
          uVar22 = uVar16;
          uVar12 = uVar4;
          if (*(char *)((ulonglong)uVar8 + 0x14 + uVar9) == '\x02') {
            do {
              iVar15 = iVar13;
              switch(*(undefined1 *)(uVar9 + 0x14 + uVar19)) {
              case 0:
              case 1:
              case 4:
              case 7:
                iVar15 = 4;
                break;
              case 2:
              case 5:
                iVar15 = 2;
                break;
              case 3:
              case 6:
                iVar15 = 1;
              }
              uVar22 = (ulonglong)(uint)((int)uVar22 + iVar15);
              uVar21 = uVar21 - 1;
              uVar19 = uVar19 + 1;
            } while (uVar21 != 0);
            uVar12 = *(undefined2 *)
                      (uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                *(uint *)(uVar9 + 0x10) + uVar9);
          }
          puVar17[-6] = uVar12;
          uVar8 = iVar14 * 2 + 0x1a;
          uVar19 = (ulonglong)uVar8;
          uVar12 = uVar11;
          if (*(char *)((ulonglong)uVar8 + 0x14 + uVar9) == '\x02') {
            uVar22 = uVar16;
            uVar21 = uVar16;
            if (uVar8 != 0) {
              do {
                iVar15 = iVar13;
                switch(*(undefined1 *)(uVar9 + 0x14 + uVar22)) {
                case 0:
                case 1:
                case 4:
                case 7:
                  iVar15 = 4;
                  break;
                case 2:
                case 5:
                  iVar15 = 2;
                  break;
                case 3:
                case 6:
                  iVar15 = 1;
                }
                uVar21 = (ulonglong)(uint)((int)uVar21 + iVar15);
                uVar19 = uVar19 - 1;
                uVar22 = uVar22 + 1;
              } while (uVar19 != 0);
            }
            uVar12 = *(undefined2 *)
                      (uVar21 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                                *(uint *)(uVar9 + 0x10) + uVar9);
          }
          *puVar17 = uVar12;
          uVar19 = (ulonglong)(iVar14 + 1U);
          puVar17 = puVar17 + 1;
        } while (iVar14 + 1U < 6);
        if (*(char *)(uVar9 + 0x39) == '\x04') {
          lVar23 = 0x25;
          uVar19 = uVar16;
          uVar22 = uVar16;
          do {
            iVar14 = iVar13;
            switch(*(undefined1 *)(uVar9 + 0x14 + uVar19)) {
            case 0:
            case 1:
            case 4:
            case 7:
              iVar14 = 4;
              break;
            case 2:
            case 5:
              iVar14 = 2;
              break;
            case 3:
            case 6:
              iVar14 = 1;
            }
            uVar22 = (ulonglong)(uint)((int)uVar22 + iVar14);
            uVar19 = uVar19 + 1;
            lVar23 = lVar23 + -1;
          } while (lVar23 != 0);
          *(undefined4 *)(lVar20 + 0x19c) =
               *(undefined4 *)
                (uVar22 + (ulonglong)((uint)*(ushort *)(uVar9 + 10) * iVar18) +
                          *(uint *)(uVar9 + 0x10) + uVar9);
        }
        uVar25 = uVar25 + 1;
        uVar19 = (ulonglong)(iVar18 + 1);
      } while ((longlong)uVar25 < (longlong)(ulonglong)uVar1);
    }
    *(undefined4 *)(param_1 + 0x5150) = 0;
    puVar7 = (undefined1 *)(param_1 + 0x533c);
    puVar10 = (undefined4 *)(param_1 + 0x5418);
    do {
      puVar7[-0x14] = 0;
      *puVar7 = 0;
      puVar7[0x14] = 0;
      puVar7[100] = 0;
      puVar7[0x78] = 0;
      puVar7[0x28] = 0;
      puVar7[0x3c] = 0;
      puVar7[0x50] = 0;
      puVar10[-0x14] = 0xffffffff;
      *puVar10 = 0xffffffff;
      puVar10[0x14] = 0xffffffff;
      uVar8 = (int)uVar16 + 1;
      uVar16 = (ulonglong)uVar8;
      puVar7 = puVar7 + 1;
      puVar10 = puVar10 + 1;
    } while (uVar8 < 0x14);
    *(undefined2 *)(param_1 + 0x54b8) = 0xff00;
    *(undefined8 *)(param_1 + 0x54bc) = 0xffffffffffffffff;
    *(undefined8 *)(param_1 + 0x54c8) = 0;
    *(undefined1 *)(param_1 + 0x54d8) = 0;
    *(undefined8 *)(param_1 + 0x5158) = 0;
    *(undefined8 *)(param_1 + 0x5160) = 0;
    *(undefined8 *)(param_1 + 0x5168) = 0;
  }
  return;
}

