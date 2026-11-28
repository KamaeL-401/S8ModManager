
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140aadba0(longlong param_1,longlong param_2,undefined8 *param_3,undefined8 *param_4,
                  char param_5)

{
  longlong *plVar1;
  undefined8 uVar2;
  short sVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  ulonglong uVar7;
  undefined8 *puVar8;
  undefined4 *puVar9;
  ulonglong uVar10;
  int iVar11;
  ulonglong uVar12;
  int *piVar13;
  undefined1 auStack_f8 [32];
  undefined4 auStack_d8 [2];
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  short sStack_c0;
  undefined1 auStack_b8 [112];
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_f8;
  uVar12 = 0xffffffffffffffff;
  do {
    uVar12 = uVar12 + 1;
  } while (*(char *)(param_2 + uVar12) != '\0');
  plVar1 = (longlong *)(param_1 + 0xb8);
  iVar11 = 0;
  iVar4 = (**(code **)(*plVar1 + 0x18))(plVar1);
  if (iVar4 != 0) {
    do {
      lVar6 = (**(code **)(*plVar1 + 8))(plVar1,iVar11);
      uVar7 = 0xffffffffffffffff;
      do {
        uVar7 = uVar7 + 1;
      } while (*(char *)(lVar6 + 0x30 + uVar7) != '\0');
      uVar10 = uVar12;
      if (uVar12 < uVar7) {
        lVar6 = (**(code **)(*plVar1 + 8))(plVar1,iVar11);
        uVar10 = 0xffffffffffffffff;
        do {
          uVar10 = uVar10 + 1;
        } while (*(char *)(lVar6 + 0x30 + uVar10) != '\0');
      }
      lVar6 = (**(code **)(*plVar1 + 8))(plVar1,iVar11);
      iVar4 = FUN_141256110(lVar6 + 0x30,param_2,uVar10);
      if (iVar4 == 0) {
        puVar8 = (undefined8 *)(**(code **)(*plVar1 + 8))(plVar1,iVar11);
        if (puVar8 != (undefined8 *)0x0) {
          if ((((*(char *)(param_3 + 1) != '\0') || (*(char *)((longlong)param_3 + 10) != '\0')) ||
              (*(char *)((longlong)param_3 + 9) != '\0')) &&
             ((param_5 != '\0' || (*(int *)*puVar8 == -1)))) {
            piVar13 = (int *)*puVar8;
            if (*piVar13 == -1) {
              if (*(char *)(param_3 + 1) == '\0') {
                if (*(char *)((longlong)param_3 + 10) != '\0') {
                  *piVar13 = 0;
                  goto LAB_140aaddba;
                }
                if (*(char *)((longlong)param_3 + 9) != '\0') {
                  *piVar13 = 2;
                  goto LAB_140aaddba;
                }
              }
              else {
                *piVar13 = 1;
LAB_140aaddba:
                *(undefined8 *)(piVar13 + 2) = *param_3;
              }
              *(longlong *)(piVar13 + 4) = param_1;
              *puVar8 = piVar13;
              piVar13 = (int *)(param_1 + 0x2f4);
              *piVar13 = *piVar13 + -1;
              if (*piVar13 == 0) {
                for (lVar6 = *(longlong *)(param_1 + 0x28); param_1 + 0x48 != lVar6;
                    lVar6 = *(longlong *)(lVar6 + 8)) {
                  (**(code **)(**(longlong **)(lVar6 + 0x10) + 0x218))();
                }
              }
              *(int *)(param_1 + 0x2f0) = *(int *)(param_1 + 0x2f0) + 1;
            }
            else {
              iVar4 = *(int *)(param_1 + 0x2f4);
              lVar6 = *(longlong *)(param_1 + 0x28);
              if (param_1 + 0x48 != lVar6) {
                do {
                  (**(code **)(**(longlong **)(lVar6 + 0x10) + 0x228))
                            (*(longlong **)(lVar6 + 0x10),*puVar8,param_3,iVar4 != 0);
                  lVar6 = *(longlong *)(lVar6 + 8);
                } while (param_1 + 0x48 != lVar6);
                piVar13 = (int *)*puVar8;
              }
              iVar4 = piVar13[6];
              *(undefined2 *)(piVar13 + 6) = 0xffff;
              *piVar13 = -1;
              piVar13[4] = 0;
              piVar13[5] = 0;
              piVar13[2] = 0;
              piVar13[3] = 0;
              puVar9 = (undefined4 *)*puVar8;
              if (*(char *)(param_3 + 1) == '\0') {
                if (*(char *)((longlong)param_3 + 10) != '\0') {
                  *puVar9 = 0;
                  goto LAB_140aadd7b;
                }
                if (*(char *)((longlong)param_3 + 9) != '\0') {
                  *puVar9 = 2;
                  goto LAB_140aadd7b;
                }
              }
              else {
                *puVar9 = 1;
LAB_140aadd7b:
                *(undefined8 *)(puVar9 + 2) = *param_3;
              }
              *(longlong *)(puVar9 + 4) = param_1;
              *puVar8 = puVar9;
              *(short *)(puVar9 + 6) = (short)iVar4;
            }
            if (param_4 != (undefined8 *)0x0) {
              uVar2 = param_4[1];
              puVar8[1] = *param_4;
              puVar8[2] = uVar2;
              uVar2 = param_4[3];
              puVar8[3] = param_4[2];
              puVar8[4] = uVar2;
              puVar8[5] = param_4[4];
            }
          }
          goto LAB_140aadf42;
        }
        break;
      }
      iVar11 = iVar11 + 1;
      iVar4 = (**(code **)(*plVar1 + 0x18))();
    } while (iVar4 != iVar11);
  }
  uVar5 = (**(code **)(*plVar1 + 0x18))(plVar1);
  uVar12 = (**(code **)(*plVar1 + 0x20))(plVar1);
  if (uVar12 <= uVar5) goto LAB_140aadf42;
  sVar3 = (**(code **)(*plVar1 + 0x18))(plVar1);
  auStack_d8[0] = 0xffffffff;
  uStack_d0 = 0;
  uStack_c8 = 0;
  sStack_c0 = sVar3;
  (**(code **)(*(longlong *)(param_1 + 0xf0) + 0x50))(param_1 + 0xf0,auStack_d8);
  FUN_14124e4c0(auStack_b8,0,0x70);
  (**(code **)(*plVar1 + 0x50))(plVar1,auStack_b8);
  lVar6 = *plVar1;
  iVar4 = (**(code **)(lVar6 + 0x18))(plVar1);
  puVar8 = (undefined8 *)(**(code **)(lVar6 + 8))(plVar1,iVar4 + -1);
  FUN_1412544d4(puVar8 + 6,0x40,param_2);
  puVar9 = (undefined4 *)(**(code **)(*(longlong *)(param_1 + 0xf0) + 8))(param_1 + 0xf0,(int)sVar3)
  ;
  *puVar8 = puVar9;
  if (param_4 != (undefined8 *)0x0) {
    uVar2 = param_4[1];
    puVar8[1] = *param_4;
    puVar8[2] = uVar2;
    uVar2 = param_4[3];
    puVar8[3] = param_4[2];
    puVar8[4] = uVar2;
    puVar8[5] = param_4[4];
  }
  if (*(char *)(param_3 + 1) != '\0') {
    *puVar9 = 1;
    goto LAB_140aadf28;
  }
  if ((*(char *)((longlong)param_3 + 10) == '\0') && (*(char *)((longlong)param_3 + 9) == '\0')) {
    *(int *)(param_1 + 0x2f4) = *(int *)(param_1 + 0x2f4) + 1;
    goto LAB_140aadf42;
  }
  if (*(char *)((longlong)param_3 + 10) == '\0') {
    if (*(char *)((longlong)param_3 + 9) != '\0') {
      *puVar9 = 2;
      goto LAB_140aadf28;
    }
  }
  else {
    *puVar9 = 0;
LAB_140aadf28:
    *(undefined8 *)(puVar9 + 2) = *param_3;
  }
  *(longlong *)(puVar9 + 4) = param_1;
  *puVar8 = puVar9;
  *(int *)(param_1 + 0x2f0) = *(int *)(param_1 + 0x2f0) + 1;
LAB_140aadf42:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_f8);
  return;
}

