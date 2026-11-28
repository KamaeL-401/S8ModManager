
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd47f0(longlong param_1)

{
  uint *puVar1;
  uint uVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong *plVar9;
  int iVar10;
  longlong *plVar11;
  longlong *plVar12;
  int iVar13;
  longlong *plVar14;
  undefined4 extraout_XMM0_Da;
  undefined4 auStack_b0 [2];
  undefined8 uStack_a8;
  undefined4 auStack_a0 [2];
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined **ppuStack_30;
  
  uStack_70 = 0xfffffffffffffffe;
  lVar5 = FUN_14000f0b0();
  if (((*(longlong *)(lVar5 + 0x10) != 0) &&
      (*(longlong *)(*(longlong *)(lVar5 + 0x20) + -8 + *(longlong *)(lVar5 + 0x10) * 8) == param_1)
      ) && (cVar3 = FUN_141ef5420(param_1 + 0x4b8), cVar3 != '\0')) {
    if ((_DAT_142e98bc8 != 0) && (*(int *)(_DAT_142e98bc8 + 0xd0) != 9)) {
      iVar10 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1;
      if (iVar10 == (iVar10 / 3 + (iVar10 >> 0x1f) +
                    (int)(((longlong)iVar10 / 3 + ((longlong)iVar10 >> 0x3f) & 0xffffffffU) >> 0x1f)
                    ) * 3) {
        plVar14 = (longlong *)0x0;
        iVar13 = 1;
        iVar10 = iVar13;
        if (((*(int *)(_DAT_142e98bc8 + 0x1ed4ac) != 0) &&
            (*(int *)(_DAT_142e98bc8 + 0x1ed4b0) != 0)) && (*(int *)(param_1 + 0x478) - 2U < 10)) {
          *(undefined4 *)(_DAT_142e98bc8 + 0x1ed4b0) = 0;
          lVar5 = FUN_14000f0b0();
          plVar11 = *(longlong **)(lVar5 + 0x20);
          plVar9 = plVar11 + *(longlong *)(lVar5 + 0x10);
          for (; plVar11 != plVar9; plVar11 = plVar11 + 1) {
            lVar5 = *plVar11;
            iVar4 = FUN_141f3ae00(lVar5 + 0x71,&UNK_14209fed0);
            if (iVar4 == 0) {
              if ((lVar5 != 0) && (lVar5 = *(longlong *)(lVar5 + 0xbe0), lVar5 != 0)) {
                if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) != 0) {
                  *(undefined4 *)(lVar5 + 0x1b0) = 2;
                  FUN_14168ac10(lVar5);
                  lVar7 = FUN_14000f410();
                  iVar4 = *(int *)(lVar7 + 0x550);
                  uVar6 = FUN_141be2f00(*(undefined4 *)(lVar5 + 0x1b0));
                  uVar8 = 0xc;
                  if (iVar4 == 0) {
                    uVar8 = 0x27;
                  }
                  FUN_14168ad40(lVar5,uVar8,uVar6);
                }
                FUN_141565f40(_DAT_142e99738 + 0x140,0x14e,0,0,1);
              }
              break;
            }
          }
          lVar5 = FUN_14000f0b0();
          uVar6 = *(undefined8 *)(lVar5 + 0x48);
          puStack_68 = &UNK_1426cef80;
          ppuStack_30 = &puStack_68;
          uStack_60 = uVar6;
          uVar8 = FUN_14000f0b0();
          FUN_140683880(uVar8);
          FUN_141be4fd0(uVar6);
          lVar5 = FUN_14000f0b0();
          if (*(char *)(lVar5 + 0x51) != '\0') {
            return;
          }
        }
        while (((lVar5 = FUN_14000f0b0(), *(longlong *)(lVar5 + 0x30) == 0 &&
                (cVar3 = func_0x0001416f3e70(), cVar3 == '\0')) &&
               (cVar3 = FUN_141c67f90(), lVar7 = _DAT_142ea65b8, lVar5 = _DAT_142e99c98,
               cVar3 == '\0'))) {
          switch(*(undefined4 *)(param_1 + 0x478)) {
          case 0:
            FUN_141bd3ec0(param_1);
            break;
          case 1:
            FUN_141bd4520();
            lVar5 = FUN_14000f0b0();
            plVar11 = *(longlong **)(lVar5 + 0x20);
            plVar9 = plVar11 + *(longlong *)(lVar5 + 0x10);
            for (; plVar12 = plVar14, plVar11 != plVar9; plVar11 = plVar11 + 1) {
              plVar12 = (longlong *)*plVar11;
              iVar4 = FUN_141f3ae00((longlong)plVar12 + 0x71);
              if (iVar4 == 0) break;
            }
            if ((*(byte *)(plVar12 + 0x181) & 2) == 0) {
              if ((ushort)(*(short *)(_DAT_1435100b8 + 0xa2) - 1U) < 100) {
                FUN_1400e9d10();
                *(float *)(_DAT_142e99c98 + 0x1c8) =
                     (_UNK_1427aade4 / (float)*(uint *)(_DAT_142e99c98 + 0x1b8)) * _UNK_1427aacb0;
              }
              lVar5 = FUN_14000f740();
              if ((*(int *)(lVar5 + 8) == 4) || (lVar5 = FUN_14000f740(), *(uint *)(lVar5 + 8) < 2))
              {
                plVar9 = (longlong *)FUN_14000f740();
                FUN_141d0f360(plVar9);
                FUN_141d0f2d0(plVar9);
                lVar5 = *plVar9;
                FUN_1416291f0();
                *(uint *)(plVar9 + 1) = 3 - (uint)(*(int *)(lVar5 + 0x1c0) != 0);
              }
            }
            *(undefined4 *)(param_1 + 0x478) = 2;
            break;
          case 2:
            if ((ulonglong)*(byte *)(_DAT_142e98bc8 + 0x73a8) <
                (ulonglong)
                (*(longlong *)(_DAT_142e98bc8 + 0x7368) - *(longlong *)(_DAT_142e98bc8 + 0x7360) >>
                3)) {
              plVar9 = *(longlong **)
                        (*(longlong *)(_DAT_142e98bc8 + 0x7360) +
                        (ulonglong)*(byte *)(_DAT_142e98bc8 + 0x73a8) * 8);
              *(longlong **)(param_1 + 0x480) = plVar9;
              *(undefined8 *)(param_1 + 0x488) = 0;
              if ((plVar9 != (longlong *)0x0) &&
                 (cVar3 = (**(code **)(*plVar9 + 0x48))(), cVar3 != '\0')) {
                if ((*(int *)(param_1 + 0x4a4) == 0) &&
                   ((*(byte *)(_DAT_142e98bc8 + 0x1ed318) & 1) == 0)) {
                  FUN_14144c0d0(0x142efd548);
                }
                lVar5 = *(longlong *)(param_1 + 0x480);
                if ((*(char *)(lVar5 + 0x1e0) == '\0') && ((*(byte *)(lVar5 + 0x288) & 4) == 0)) {
                  FUN_141464c10(lVar5,lVar5,0);
                  *(undefined4 *)(param_1 + 0x478) = 3;
                }
                else {
                  cVar3 = FUN_1417b9540();
                  if (cVar3 == '\0') {
                    FUN_14145c270(extraout_XMM0_Da,*(undefined8 *)(param_1 + 0x480),
                                  *(undefined4 *)(param_1 + 0x4a4));
                    *(undefined4 *)(param_1 + 0x4a4) = 0;
                  }
                  *(undefined4 *)(param_1 + 0x478) = 4;
                }
              }
            }
            else {
              *(undefined8 *)(param_1 + 0x480) = 0;
              *(undefined8 *)(param_1 + 0x488) = 0;
              *(undefined4 *)(param_1 + 0x478) = 4;
            }
            break;
          case 3:
            FUN_141bd3a60(param_1);
            break;
          case 4:
            FUN_141bd2c30(param_1);
            break;
          case 5:
            FUN_141333710(*(undefined8 *)(_DAT_142e98bc8 + 0x1ebe00));
            FUN_1413384b0();
            func_0x00014132fd80(_DAT_142e98bc8 + 0x1ecbe0);
            *(undefined4 *)(param_1 + 0x478) = 6;
            break;
          case 6:
            FUN_141779d20(*(undefined8 *)(_DAT_142e98bc8 + 0xe0));
            FUN_141bd2900(param_1);
            plVar9 = (longlong *)(_DAT_142e98bc8 + 0x557390);
            plVar11 = (longlong *)
                      ((ulonglong)(_DAT_142e98bc8 + 0x557758 + (7 - (longlong)plVar9)) >> 3);
            if ((longlong *)(_DAT_142e98bc8 + 0x557758) < plVar9) {
              plVar11 = plVar14;
            }
            plVar12 = plVar14;
            if (plVar11 != (longlong *)0x0) {
              do {
                if ((*(byte *)((longlong *)*plVar9 + 0x51) & 2) != 0) {
                  (**(code **)(*(longlong *)*plVar9 + 0x50))();
                }
                plVar9 = plVar9 + 1;
                plVar12 = (longlong *)((longlong)plVar12 + 1);
              } while (plVar12 != plVar11);
            }
            break;
          case 7:
            if (*(longlong *)(param_1 + 0x4e0) != 0) {
              _DAT_142efd53c = 0;
              if (iRam0000000142efd4e4 != 0) {
                iVar4 = iRam0000000142efd4e0 + 199;
                if (-1 < iRam0000000142efd4e0 + -1) {
                  iVar4 = iRam0000000142efd4e0 + -1;
                }
                if (*(int *)((longlong)iVar4 * 0x2b0 + 0x142edbdf8) != 0) {
                  iVar10 = FUN_1417edad0();
                  if (iVar10 != 0) {
                    iRam0000000142efd538 = iVar13;
                  }
                  lVar5 = FUN_1400cfca0();
                  if (*(longlong *)(lVar5 + 0x90) == 0) {
                    return;
                  }
                  if ((*(byte *)(*(longlong *)(lVar5 + 0x90) + 0x50) & 0x11) == 0) {
                    return;
                  }
                  iRam0000000142efd538 = 1;
                  return;
                }
              }
              iRam0000000142efd538 = 0;
              FUN_140596410(param_1 + 0x4d8);
              FUN_140010c50(param_1 + 0x4d8);
              _DAT_142efd53c = 1;
            }
            FUN_141bd2670(param_1);
            break;
          case 8:
            uVar6 = *(undefined8 *)(_DAT_142e99c98 + 400);
            plVar9 = *(longlong **)(param_1 + 0x498);
            do {
              if (plVar9 == (longlong *)0x0) {
                iVar4 = FUN_141bd22f0(param_1);
                if (iVar4 == 0) {
                  *(undefined4 *)(param_1 + 0x478) = 10;
                  break;
                }
                uStack_90 = *(undefined8 *)(param_1 + 0x488);
                uStack_88 = *(undefined8 *)(param_1 + 0x480);
                lVar7 = FUN_140014ed0();
                auStack_b0[0] = 0x37;
                uStack_a8 = 0;
                lVar7 = (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                                  (*(longlong **)(lVar7 + 0x28),0x490,auStack_b0);
                plVar9 = plVar14;
                if (lVar7 != 0) {
                  plVar9 = (longlong *)FUN_141bcdcb0(lVar7,&uStack_90);
                }
                *(longlong **)(param_1 + 0x498) = plVar9;
                (**(code **)(*plVar9 + 0x10))(plVar9,uVar6,lVar5);
                plVar9 = *(longlong **)(param_1 + 0x498);
              }
              (**(code **)(*plVar9 + 0x30))(plVar9,0,uVar6,lVar5);
              plVar9 = *(longlong **)(param_1 + 0x498);
              if ((int)plVar9[1] != 0x7ffffffd) break;
              (**(code **)(*plVar9 + 0x18))(plVar9,uVar6,lVar5);
              if (*(undefined8 **)(param_1 + 0x498) != (undefined8 *)0x0) {
                (**(code **)**(undefined8 **)(param_1 + 0x498))();
              }
              *(undefined8 *)(param_1 + 0x498) = 0;
              plVar9 = plVar14;
            } while( true );
          case 9:
            uVar6 = *(undefined8 *)(_DAT_142e99c98 + 400);
            plVar9 = *(longlong **)(param_1 + 0x498);
            if (plVar9 == (longlong *)0x0) {
              uStack_80 = *(undefined8 *)(param_1 + 0x488);
              uStack_78 = *(undefined8 *)(param_1 + 0x480);
              lVar7 = FUN_140014ed0();
              auStack_a0[0] = 0x37;
              uStack_98 = 0;
              lVar7 = (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                                (*(longlong **)(lVar7 + 0x28),0x490,auStack_a0);
              plVar9 = plVar14;
              if (lVar7 != 0) {
                plVar9 = (longlong *)FUN_141bcdcb0(lVar7,&uStack_80);
              }
              *(longlong **)(param_1 + 0x498) = plVar9;
              (**(code **)(*plVar9 + 0x10))(plVar9,uVar6,lVar5);
              plVar9 = *(longlong **)(param_1 + 0x498);
            }
            (**(code **)(*plVar9 + 0x30))(plVar9,0,uVar6,lVar5);
            plVar9 = *(longlong **)(param_1 + 0x498);
            if ((int)plVar9[1] == 0x7ffffffd) {
              (**(code **)(*plVar9 + 0x18))(plVar9,uVar6,lVar5);
              if (*(undefined8 **)(param_1 + 0x498) != (undefined8 *)0x0) {
                (**(code **)**(undefined8 **)(param_1 + 0x498))();
              }
              *(undefined8 *)(param_1 + 0x498) = 0;
              FUN_141bd2070(param_1);
            }
            break;
          case 10:
            uRam0000000142ea6684 = 0;
            if (_DAT_142ea65b8 != 0) {
              if ((_DAT_142ea65b8 != -0x110) && ((*(uint *)(_DAT_142ea65b8 + 300) & 8) == 0)) {
                *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffd;
              }
              if (lVar7 != -0x110) {
                puVar1 = (uint *)(lVar7 + 300);
                *puVar1 = *puVar1 & 0xfffffffb;
              }
            }
            *(undefined4 *)(param_1 + 0x478) = 0xb;
            _DAT_1434c8750 = _DAT_1434c8748;
            plVar9 = plVar14;
            if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              uVar2 = **(uint **)(_DAT_142e98bc8 + 0x10);
              if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
                plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
              }
            }
            for (; plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
              plVar11 = (longlong *)*plVar9;
              if ((plVar11 != (longlong *)0x0) &&
                 (cVar3 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar3 != '\0')) {
                *(ushort *)(plVar11 + 0x24) = *(ushort *)(plVar11 + 0x24) & 0xff7f;
              }
            }
            if (*(int *)(_DAT_142e98bc8 + 0xd0) != 9) {
              *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 6;
            }
            uVar6 = FUN_14000f0b0();
            FUN_14000f150(uVar6);
            iVar10 = 0;
          }
          if ((*(int *)(param_1 + 0x478) - 8U < 2) || (iVar10 == 0)) break;
        }
        if (_DAT_142e99460 == 0) {
          return;
        }
        FUN_141d088b0();
        return;
      }
      if (*(int *)(_DAT_142e98bc8 + 0xd0) != 9) {
        *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 6;
      }
      *(undefined4 *)(param_1 + 8) = 0x7ffffffd;
    }
    uVar6 = FUN_14000f0b0();
    FUN_14000f150(uVar6);
  }
  return;
}

