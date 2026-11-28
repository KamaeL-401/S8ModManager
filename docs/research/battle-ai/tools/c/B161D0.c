
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140b161d0(longlong param_1,undefined8 param_2,undefined4 param_3,undefined8 param_4)

{
  ulonglong *puVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  longlong lVar8;
  longlong lVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  longlong *plVar14;
  undefined8 *puVar15;
  bool bVar16;
  longlong in_stack_00000048;
  undefined1 auStack_108 [32];
  undefined8 uStack_e8;
  uint uStack_d8;
  longlong lStack_d0;
  longlong *plStack_c8;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined8 uStack_80;
  ulonglong uStack_78;
  undefined1 auStack_68 [32];
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_108;
  puVar1 = (ulonglong *)(param_1 + 0x1c8);
  uVar10 = 0;
  lStack_d0 = in_stack_00000048;
  LOCK();
  uVar13 = *puVar1;
  if (uVar13 == 0) {
    *puVar1 = 0;
    uVar13 = 0;
  }
  UNLOCK();
  do {
    LOCK();
    uVar12 = *puVar1;
    if (uVar13 == uVar12) {
      *puVar1 = uVar13 | 0x80000;
      uVar12 = uVar13;
    }
    UNLOCK();
    bVar16 = uVar12 != uVar13;
    uVar13 = uVar12;
  } while (bVar16);
  plVar2 = *(longlong **)(param_1 + 0xf0);
  LOCK();
  uVar13 = *puVar1;
  if (uVar13 == 0) {
    *puVar1 = 0;
    uVar13 = 0;
  }
  UNLOCK();
  if ((uVar13 >> 0x17 & 1) == 0) {
    LOCK();
    uVar13 = *puVar1;
    if (uVar13 == 0) {
      *puVar1 = 0;
      uVar13 = 0;
    }
    UNLOCK();
    if ((uVar13 >> 0x16 & 1) == 0) {
      LOCK();
      uVar13 = *puVar1;
      if (uVar13 == 0) {
        *puVar1 = 0;
        uVar13 = 0;
      }
      UNLOCK();
      if (((uVar13 >> 0x15 & 1) == 0) && (plVar2 != (longlong *)0x0)) {
        cVar4 = FUN_140b16d60(param_1,0,0,0);
        while (cVar4 == '\0') {
          Sleep(0);
          cVar4 = FUN_140b16d60(param_1,0,0,0);
        }
        uVar5 = FUN_140b19c70(param_1 + 0x158);
        uVar11 = uVar10;
        if ((uVar5 < *(uint *)(param_1 + 0x168)) &&
           (puVar15 = (undefined8 *)
                      ((ulonglong)(*(int *)(param_1 + 0x180) * (uVar5 / *(uint *)(param_1 + 0x17c)))
                       + ((ulonglong)uVar5 % (ulonglong)*(uint *)(param_1 + 0x17c)) * 8 +
                      *(longlong *)(param_1 + 0x160)), puVar15 != (undefined8 *)0x0)) {
          uVar11 = *puVar15;
        }
        lVar8 = FUN_140b15310(param_1,0,0xbd13a52e,uVar11);
        if (lVar8 == 0) {
LAB_140b1685d:
          func_0x000140b1bdb0(param_1);
        }
        else {
          uVar5 = FUN_140b19c70(param_1 + 0x158);
          if ((uVar5 < *(uint *)(param_1 + 0x168)) &&
             (puVar15 = (undefined8 *)
                        ((ulonglong)
                         (*(int *)(param_1 + 0x180) * (uVar5 / *(uint *)(param_1 + 0x17c))) +
                         ((ulonglong)uVar5 % (ulonglong)*(uint *)(param_1 + 0x17c)) * 8 +
                        *(longlong *)(param_1 + 0x160)), puVar15 != (undefined8 *)0x0)) {
            uVar10 = *puVar15;
          }
          lVar9 = FUN_140b15310(param_1,0,param_3,uVar10);
          if (lVar9 != 0) {
            cVar4 = FUN_140163270(lVar9,0,param_1,0);
            while (cVar4 == '\0') {
              Sleep(0);
              cVar4 = FUN_140163270(lVar9,0,param_1,0);
            }
            if (*(longlong *)(lVar9 + 0x20) != 0) {
              uVar5 = *(uint *)(param_1 + 0x1d4);
              *(uint *)(param_1 + 0x1d4) = uVar5 | 0x30000000;
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                if (uVar13 == uVar12) {
                  *puVar1 = uVar13 | 0x200000;
                  uVar12 = uVar13;
                }
                UNLOCK();
                bVar16 = uVar12 != uVar13;
                uVar13 = uVar12;
              } while (bVar16);
              uStack_98 = 0;
              uStack_b8 = 0;
              uStack_b0 = 0;
              uStack_a8 = 0;
              uStack_a0 = 0;
              uStack_90 = 0;
              uStack_88 = 0;
              uStack_84 = 0xffffffff;
              uStack_80 = 0;
              uStack_78 = 0;
              uStack_d8 = uVar5;
              FUN_1405bbb00(puVar1,0x8000000);
              *(undefined8 **)(param_1 + 0xe0) = &uStack_b8;
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                bVar16 = uVar13 == uVar12;
                if (bVar16) {
                  *puVar1 = uVar13 & 0xfffffffff7ffffff;
                  uVar12 = uVar13;
                }
                UNLOCK();
                uVar13 = uVar12;
              } while (!bVar16);
              FUN_140b18720(param_1,0,lVar9);
              FUN_14012c590(lVar9,0,param_1);
              plVar14 = *(longlong **)(param_1 + 0x110);
              plVar3 = *(longlong **)(param_1 + 0x118);
              plStack_c8 = plVar14;
              if (plVar14 != (longlong *)0x0) {
                (**(code **)(*plVar14 + 8))(plVar14,0);
              }
              cVar4 = FUN_140b2c1b0(&uStack_b8,param_1,lVar8,param_4);
              if (cVar4 != '\0') {
                if (lStack_d0 == 0) {
                  uVar10 = func_0x000140582ee0(param_1,*(undefined4 *)(param_1 + 0x308));
                  uVar11 = func_0x000140015610(0x20,auStack_68);
                  uStack_e8 = uVar10;
                  lVar9 = FUN_140b24780(uVar11,param_1);
                }
                else {
                  *(undefined4 *)(param_1 + 0x308) =
                       *(undefined4 *)(*(longlong *)(lStack_d0 + 0x10) + 0x34);
                  lVar9 = lStack_d0;
                }
                FUN_14012c590(lVar8,0,param_1);
                uVar6 = GetCurrentThreadId();
                uVar5 = 0;
                *(undefined4 *)(param_1 + 0x1e0) = uVar6;
                while( true ) {
                  LOCK();
                  uVar7 = (uint)uStack_78;
                  if ((uint)uStack_78 == 0) {
                    uStack_78 = uStack_78 & 0xffffffff00000000;
                    uVar7 = 0;
                  }
                  UNLOCK();
                  if ((uVar7 & 0xc0000000) != 0x40000000) break;
                  (**(code **)(*plVar2 + 0xa0))(plVar2,param_1);
                  cVar4 = (**(code **)(*plVar2 + 0xb8))(plVar2);
                  if (cVar4 != '\0') {
                    FUN_140b15e80(param_1,lVar9);
                    LOCK();
                    uVar13 = *puVar1;
                    if (uVar13 == 0) {
                      *puVar1 = 0;
                      uVar13 = 0;
                    }
                    UNLOCK();
                    do {
                      LOCK();
                      uVar12 = *puVar1;
                      if (uVar13 == uVar12) {
                        *puVar1 = uVar13 & 0xffffffff7fffffff;
                        uVar12 = uVar13;
                      }
                      UNLOCK();
                      bVar16 = uVar12 != uVar13;
                      uVar13 = uVar12;
                    } while (bVar16);
                  }
                  bVar16 = true;
                  cVar4 = (**(code **)(*plVar2 + 0x70))(plVar2);
                  if ((cVar4 == '\0') ||
                     (cVar4 = (**(code **)(*plVar2 + 0x28))(plVar2), cVar4 == '\0')) {
LAB_140b16601:
                    if (0xf < uVar5) goto LAB_140b16606;
                  }
                  else {
                    cVar4 = FUN_140b15db0(param_1);
                    bVar16 = cVar4 == '\0';
                    (**(code **)(*plVar2 + 0x30))(plVar2);
                    if (cVar4 == '\0') goto LAB_140b16601;
LAB_140b16606:
                    FUN_140b24890(lVar9,param_1);
                    cVar4 = (**(code **)(*plVar2 + 0x78))(plVar2);
                    if (cVar4 != '\0') {
                      FUN_140b186d0(param_1,0);
                    }
                    if (plVar3 != (longlong *)0x0) {
                      (**(code **)(*plVar3 + 0x18))(plVar3,param_1);
                    }
                    uVar5 = 0;
                  }
                  uVar5 = uVar5 + 1;
                  if (bVar16) {
                    Sleep(1);
                  }
                }
                *(undefined4 *)(param_1 + 0x1e0) = 0;
                if (lStack_d0 == 0) {
                  FUN_140b24a00(lVar9);
                }
                FUN_140b2c660(&uStack_b8,param_1);
                plVar14 = plStack_c8;
                uVar5 = uStack_d8;
              }
              if (plVar14 != (longlong *)0x0) {
                (**(code **)(*plVar14 + 0x10))(plVar14);
              }
              cVar4 = FUN_140b26cd0(param_1 + 0x1e8,param_1);
              while (cVar4 != '\0') {
                FUN_140b186d0(param_1,1);
                Sleep(1);
                cVar4 = FUN_140b26cd0(param_1 + 0x1e8,param_1);
              }
              FUN_140b186d0(param_1,1);
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                if (uVar13 == uVar12) {
                  *puVar1 = uVar13 | 0x4000000;
                  uVar12 = uVar13;
                }
                UNLOCK();
                bVar16 = uVar12 != uVar13;
                uVar13 = uVar12;
              } while (bVar16);
              *(undefined1 *)(param_1 + 0x1be) = 1;
              FUN_140b18720(param_1,0,0);
              FUN_1405bbb00(puVar1,0x10000);
              plVar14 = *(longlong **)(param_1 + 0x138);
              if (plVar14 != (longlong *)0x0) {
                (**(code **)(*plVar14 + 8))(plVar14,0,param_1);
              }
              *(undefined8 *)(param_1 + 0x138) = 0;
              FUN_14012c590(*(undefined8 *)(param_1 + 0x120),0,param_1);
              *(undefined8 *)(param_1 + 0x120) = 0;
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                bVar16 = uVar13 == uVar12;
                if (bVar16) {
                  *puVar1 = uVar13 & 0xfffffffffffeffff;
                  uVar12 = uVar13;
                }
                UNLOCK();
                uVar13 = uVar12;
              } while (!bVar16);
              (**(code **)(*plVar2 + 0x18))(plVar2,param_1);
              plVar2 = *(longlong **)(param_1 + 0xf8);
              if (plVar2 != (longlong *)0x0) {
                (**(code **)(*plVar2 + 8))(plVar2,param_1);
              }
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                if (uVar13 == uVar12) {
                  *puVar1 = uVar13 & 0xfffffffffbffffff;
                  uVar12 = uVar13;
                }
                UNLOCK();
                bVar16 = uVar12 != uVar13;
                uVar13 = uVar12;
              } while (bVar16);
              FUN_1405bbb00(puVar1,0x8000000);
              *(undefined8 *)(param_1 + 0xe0) = 0;
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                bVar16 = uVar13 == uVar12;
                if (bVar16) {
                  *puVar1 = uVar13 & 0xfffffffff7ffffff;
                  uVar12 = uVar13;
                }
                UNLOCK();
                uVar13 = uVar12;
              } while (!bVar16);
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              do {
                LOCK();
                uVar12 = *puVar1;
                if (uVar13 == uVar12) {
                  *puVar1 = uVar13 & 0xffffffffffdfffff;
                  uVar12 = uVar13;
                }
                UNLOCK();
                bVar16 = uVar12 != uVar13;
                uVar13 = uVar12;
              } while (bVar16);
              LOCK();
              uVar13 = *puVar1;
              if (uVar13 == 0) {
                *puVar1 = 0;
                uVar13 = 0;
              }
              UNLOCK();
              while ((uVar13 >> 0x14 & 1) != 0) {
                Sleep(1);
                LOCK();
                uVar13 = *puVar1;
                if (uVar13 == 0) {
                  *puVar1 = 0;
                  uVar13 = 0;
                }
                UNLOCK();
              }
              FUN_140b186d0(param_1,1);
              *(uint *)(param_1 + 0x1d4) = uVar5;
              goto LAB_140b1685d;
            }
            FUN_14012c590(lVar9,0,param_1);
          }
          FUN_14012c590(lVar8,0,param_1);
          func_0x000140b1bdb0(param_1);
        }
        goto LAB_140b16895;
      }
    }
  }
  LOCK();
  uVar13 = *puVar1;
  if (uVar13 == 0) {
    *puVar1 = 0;
    uVar13 = 0;
  }
  UNLOCK();
  if ((uVar13 >> 0x15 & 1) == 0) {
    LOCK();
    uVar13 = *puVar1;
    if (uVar13 == 0) {
      *puVar1 = 0;
      uVar13 = 0;
    }
    UNLOCK();
    do {
      LOCK();
      uVar12 = *puVar1;
      if (uVar13 == uVar12) {
        *puVar1 = uVar13 & 0xfffffffffff7ffff;
        uVar12 = uVar13;
      }
      UNLOCK();
      bVar16 = uVar12 != uVar13;
      uVar13 = uVar12;
    } while (bVar16);
  }
LAB_140b16895:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_108);
  return;
}

