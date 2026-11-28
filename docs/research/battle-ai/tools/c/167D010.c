
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14167d010(longlong *param_1,char param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong lVar4;
  uint uVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  int iStackX_8;
  int iStackX_c;
  longlong alStack_30 [3];
  undefined2 uStack_18;
  undefined1 uStack_16;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  plVar6 = (longlong *)0x0;
  alStack_30[0] = 0;
  alStack_30[2] = 0;
  alStack_30[1] = 0;
  uStack_18 = 0x101;
  uStack_14 = 0x40a00000;
  uStack_10 = 0x40a00000;
  uStack_16 = 1;
  (**(code **)(*param_1 + 0x278))(param_1,alStack_30,param_3,param_4,0xfffffffffffffffe);
  (**(code **)(*param_1 + 600))(param_1,alStack_30);
  lVar2 = (**(code **)(*param_1 + 0x248))(param_1);
  if (param_2 != '\0') {
    param_1[0x38] = lVar2;
  }
  uVar3 = FUN_14000f410();
  FUN_141ed4c90(uVar3,param_1);
  lVar2 = FUN_14000f410();
  if (*(longlong **)(lVar2 + 0x5c0) == param_1) {
    if ((param_1[0x38] != 0) && (iVar1 = FUN_141ede760(), iVar1 == 0)) {
      plVar7 = plVar6;
      if (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0) {
        lVar2 = param_1[1];
        plVar8 = plVar6;
        if (lVar2 != 0) {
          plVar8 = *(longlong **)(lVar2 + 0x1a0 + (longlong)*(int *)(lVar2 + 0x21c) * 8);
          plVar7 = *(longlong **)(lVar2 + 0x1b8);
        }
        if ((((plVar7 == (longlong *)0x0) || (iVar1 = FUN_141ede760(plVar7), iVar1 == 0)) &&
            (plVar7 = plVar6, plVar8 != (longlong *)0x0)) &&
           (plVar8 = param_1 + 0x3b, param_1 != param_1 + 7)) {
          do {
            plVar7 = (longlong *)*plVar8;
            plVar9 = plVar8;
            if ((plVar7 != (longlong *)0x0) && (((byte)(int)plVar7[8] & 3) == 3)) {
              if (plVar7[1] == 0) break;
              uVar5 = *(uint *)(plVar7 + 2);
              if (uVar5 == 0xffffffff) {
                iVar1 = FUN_141ede760();
                uVar5 = (uint)(iVar1 != 0);
                *(uint *)(plVar7 + 2) = uVar5;
              }
              if (uVar5 != 0) break;
            }
            plVar8 = plVar8 + 1;
            plVar7 = plVar6;
          } while (plVar9 != param_1 + 0x41);
        }
      }
      param_1[0x38] = (longlong)plVar7;
    }
    lVar2 = param_1[0x38];
    lVar4 = FUN_14000f410();
    if (lVar2 != 0) {
      func_0x000141edeca0(lVar2,&iStackX_8);
      iStackX_8 = iStackX_8 + (int)*(undefined8 *)(lVar2 + 0x28) / 2;
      iStackX_c = iStackX_c + (int)((ulonglong)*(undefined8 *)(lVar2 + 0x28) >> 0x20) / 2;
      *(ulonglong *)(lVar4 + 0x588) = CONCAT44(iStackX_c,iStackX_8);
    }
    (**(code **)(*param_1 + 0x120))(param_1,1);
    *(undefined1 *)(param_1 + 0x39) = 1;
    if (*(longlong *)(param_1[1] + 8) != 0) {
      plVar6 = *(longlong **)(*(longlong *)(param_1[1] + 8) + 0x1b8);
    }
    if (plVar6 != (longlong *)0x0) {
      (**(code **)(*plVar6 + 0x2c8))(plVar6,4);
    }
  }
  lVar2 = alStack_30[0];
  if (alStack_30[0] != 0) {
    lVar4 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),lVar2);
  }
  return;
}

