
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b840d0(longlong param_1,short param_2,short param_3)

{
  longlong lVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  longlong *plVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 uVar10;
  longlong lVar11;
  undefined2 uVar12;
  short sVar13;
  short sVar14;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  longlong lStack_68;
  undefined4 uStack_60;
  int iStack_5c;
  longlong lStack_58;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined1 uStack_48;
  undefined4 uStack_44;
  undefined1 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  
  lVar9 = _DAT_142ea65b8;
  uVar3 = _UNK_1427aada0;
  uVar2 = _DAT_142756574;
  if (param_2 == 0) {
    return;
  }
  if (((_DAT_142ea65b8 != 0) && (_DAT_142ea65b8 != -0x110)) &&
     ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) != 0)) {
    return;
  }
  switch(param_2) {
  case 2:
    if (0 < param_3) {
      *(int *)(param_1 + 0x5170) = (int)param_3;
    }
    break;
  case 3:
    if ((0 < param_3) &&
       (((_DAT_142ea65b8 == 0 || (_DAT_142ea65b8 == -0x110)) ||
        ((*(uint *)(_DAT_142ea65b8 + 300) >> 2 & 1) == 0)))) {
      FUN_141565f40(_DAT_142e99738 + 0x140,*(undefined4 *)(&UNK_14209f19c + (longlong)param_3 * 4),0
                    ,0,1);
    }
    break;
  case 4:
    *(undefined4 *)(param_1 + 0x5170) = 0xffffffff;
    FUN_1415684e0(_DAT_142e99738 + 0x50,uVar3);
    break;
  case 5:
    if ((ushort)(param_3 - 1U) < 0x5e) {
      uVar6 = 0;
      lVar9 = 8;
      do {
        iVar5 = FUN_141568920(_DAT_142e99738 + 0x140,uVar6);
        if (iVar5 != 0) {
          iVar5 = -1;
          if ((*(int *)(_DAT_142e99738 + 0x1b8) != 0) && (uVar6 < 0x17)) {
            iVar5 = *(int *)(_DAT_142e99738 + 0x140 + lVar9);
          }
          if (*(int *)(&UNK_14209f19c + (longlong)param_3 * 4) == iVar5) {
            FUN_141568230(_DAT_142e99738 + 0x140,uVar6,uVar2);
          }
        }
        uVar6 = uVar6 + 1;
        lVar9 = lVar9 + 4;
      } while ((int)uVar6 < 0x17);
    }
    else {
      FUN_141565cc0(_DAT_142e99738 + 0x140,_DAT_142756574);
    }
    break;
  case 6:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
    break;
  case 7:
    DAT_142e99c87 = param_3 == 0;
    *(undefined1 *)(param_1 + 0x5154) = 1;
    break;
  case 0x10:
    if (1 < (ushort)(param_3 - 0x5fU)) {
      if (((ushort)(param_3 - 0x54U) < 7) || ((ushort)(param_3 - 0x61U) < 5)) {
        FUN_1417c1440(*(undefined8 *)(param_1 + 0x140),(int)param_3);
      }
      else {
        lVar9 = *(longlong *)(param_1 + 0x140);
        if (param_3 < 1) {
          FUN_1417c2e80(lVar9);
        }
        else {
          uVar10 = *(undefined8 *)(lVar9 + 0x488);
          uVar8 = FUN_14000f410();
          iVar5 = FUN_141ec1f90(uVar8,uVar10);
          if (iVar5 == 0) {
            (**(code **)(**(longlong **)(lVar9 + 0x488) + 0x48))();
          }
          lVar9 = *(longlong *)(lVar9 + 0x488);
          FUN_1417c59a0(lVar9);
          (**(code **)(**(longlong **)(lVar9 + 0x1c8) + 0x268))
                    (*(longlong **)(lVar9 + 0x1c8),0x34,(int)param_3);
          (**(code **)(**(longlong **)(lVar9 + 0x1c8) + 0x240))();
          *(undefined4 *)(lVar9 + 0x2c0) = 1;
        }
      }
    }
    break;
  case 0x11:
    if (param_3 < 1) {
      lVar9 = *(longlong *)(*(longlong *)(param_1 + 0x140) + 0x488);
      if (*(int *)(lVar9 + 0x2c8) != 0) {
        FUN_1417c58e0(lVar9,0x38);
        FUN_1417d8c50(*(undefined8 *)(lVar9 + 0x1d0));
        *(undefined4 *)(lVar9 + 0x2c8) = 0;
      }
    }
    else {
      plVar7 = (longlong *)FUN_1416e7760(_DAT_142e98bc8,param_3);
      if ((plVar7 == (longlong *)0x0) ||
         (cVar4 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar4 == '\0')) {
        uVar12 = 0;
      }
      else {
        uVar12 = (undefined2)plVar7[2];
      }
      lVar9 = *(longlong *)(param_1 + 0x140);
      uVar10 = *(undefined8 *)(lVar9 + 0x488);
      uVar8 = FUN_14000f410();
      iVar5 = FUN_141ec1f90(uVar8,uVar10);
      if (iVar5 == 0) {
        (**(code **)(**(longlong **)(lVar9 + 0x488) + 0x48))();
      }
      lVar9 = *(longlong *)(lVar9 + 0x488);
      FUN_1417c59a0(lVar9);
      FUN_1417d8950(*(undefined8 *)(lVar9 + 0x1d0),0x38,uVar12);
      lVar11 = *(longlong *)(lVar9 + 0x1d0);
      iVar5 = FUN_141ed1040(lVar11 + 0xa8,_DAT_142115ea8);
      if (iVar5 == 0) {
        FUN_141ede800(lVar11);
        FUN_141ed4880(lVar11 + 0xa8,_DAT_142115ea8,0,_DAT_142756574);
      }
      *(undefined4 *)(lVar9 + 0x2c8) = 1;
    }
    break;
  case 0x12:
    lVar9 = *(longlong *)(param_1 + 0x140);
    lVar11 = *(longlong *)(lVar9 + 0x488);
    if (param_3 < 1) {
      if (*(int *)(lVar11 + 0x2c4) != 0) {
        FUN_1417c58e0(lVar11,0x35);
        lVar9 = *(longlong *)(lVar11 + 0x1d8);
        iVar5 = FUN_141ed1040(lVar9 + 0xa8,_DAT_142115ed0);
        if (iVar5 == 0) {
          FUN_141ede800(lVar9);
          FUN_141ed4880(lVar9 + 0xa8,_DAT_142115ed0,0,_DAT_142756574);
        }
        *(undefined4 *)(lVar11 + 0x2c4) = 0;
      }
    }
    else {
      uVar10 = FUN_14000f410();
      iVar5 = FUN_141ec1f90(uVar10,lVar11);
      if (iVar5 == 0) {
        (**(code **)(**(longlong **)(lVar9 + 0x488) + 0x48))();
      }
      lVar9 = *(longlong *)(lVar9 + 0x488);
      FUN_1417c59a0(lVar9);
      lVar11 = *(longlong *)(lVar9 + 0x1d8);
      if (((3 < *(int *)(lVar11 + 0x150)) &&
          (lVar1 = *(longlong *)(*(longlong *)(lVar11 + 0x148) + 0x18), lVar1 != 0)) &&
         (*(int *)(*(longlong *)(lVar11 + 0x140) + 0x120) - 2U < 5)) {
        uStack_38 = 0;
        uStack_30 = 0;
        uStack_4c = 0;
        uStack_44 = 0;
        uStack_40 = 0;
        uStack_60 = 0x35;
        uStack_50 = 0x101;
        uStack_48 = 1;
        lStack_68 = lVar1;
        iStack_5c = (int)param_3;
        lStack_58 = lVar11;
        FUN_141d10530(&lStack_68);
      }
      uVar10 = _UNK_142115ec0;
      *(int *)(lVar11 + 0x1a0) = (int)param_3;
      lVar11 = *(longlong *)(lVar9 + 0x1d8);
      iVar5 = FUN_141ed1040(lVar11 + 0xa8,uVar10);
      if (iVar5 == 0) {
        FUN_141ede800(lVar11);
        FUN_141ed4880(lVar11 + 0xa8,_UNK_142115ec0,0,_DAT_142756574);
      }
      *(undefined4 *)(lVar9 + 0x2c4) = 1;
    }
    break;
  case 0x18:
    sVar13 = 0;
    if (-1 < param_3) {
      sVar13 = param_3;
    }
    lVar9 = (longlong)sVar13;
    *(undefined1 *)(lVar9 + 0x5328 + param_1) = 0;
    *(undefined1 *)(lVar9 + 0x533c + param_1) = 0;
    *(undefined1 *)(lVar9 + 0x5350 + param_1) = 0;
    *(undefined1 *)(lVar9 + 0x5364 + param_1) = 0;
    *(undefined1 *)(lVar9 + 0x5378 + param_1) = 0;
    break;
  case 0x19:
    sVar13 = 0;
    if (-1 < param_3) {
      sVar13 = param_3;
    }
    *(undefined1 *)((longlong)sVar13 + 0x53a0 + param_1) = 1;
    FUN_141b83da0(param_1,2,sVar13);
    break;
  case 0x1a:
    sVar13 = 0;
    if (-1 < param_3) {
      sVar13 = param_3;
    }
    *(undefined1 *)((longlong)sVar13 + 0x53b4 + param_1) = 1;
    FUN_141b83da0(param_1,3,sVar13);
    break;
  case 0x1b:
    sVar13 = 0;
    if (-1 < param_3) {
      sVar13 = param_3;
    }
    *(undefined1 *)((longlong)sVar13 + 0x538c + param_1) = 1;
    break;
  case 0x1c:
    if (-1 < param_3) {
      *(int *)(param_1 + 0x54c8) = (int)param_3;
    }
    break;
  case 0x1d:
    lVar9 = *(longlong *)(param_1 + 0x5158);
    if ((lVar9 != 0) && (FUN_1400cd3b0(), lVar9 != 0)) {
      lVar11 = *(longlong *)(lVar9 + 0x10);
      if (lVar11 != 0) {
        if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
          FUN_141635fc0(lVar9);
          lVar11 = *(longlong *)(lVar9 + 0x10);
        }
        if (lVar11 != 0) goto code_r0x000141b84712;
      }
      if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
         (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
         (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
        FUN_1416350e0(lVar9);
      }
    }
code_r0x000141b84712:
    uStack_78 = _UNK_1421a3710;
    uStack_74 = _UNK_1421a3714;
    uStack_70 = _UNK_1421a3718;
    uStack_6c = _UNK_1421a371c;
    uVar10 = FUN_1400cd3b0();
    uStack_88 = _UNK_14279f3e0;
    uStack_84 = _UNK_14279f3e4;
    uStack_80 = _UNK_14279f3e8;
    uStack_7c = _UNK_14279f3ec;
    uVar10 = FUN_141635ac0(uVar10,param_3 + 0xd8,&uStack_78,&uStack_88,param_1,2);
    *(undefined8 *)(param_1 + 0x5158) = uVar10;
    break;
  case 0x1e:
    lVar9 = *(longlong *)(param_1 + 0x5160);
    if ((lVar9 != 0) && (FUN_1400cd3b0(), lVar9 != 0)) {
      lVar11 = *(longlong *)(lVar9 + 0x10);
      if (lVar11 != 0) {
        if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
          FUN_141635fc0(lVar9);
          lVar11 = *(longlong *)(lVar9 + 0x10);
        }
        if (lVar11 != 0) goto code_r0x000141b847b4;
      }
      if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
         (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
         (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
        FUN_1416350e0(lVar9);
      }
    }
code_r0x000141b847b4:
    uStack_88 = _UNK_1421a3710;
    uStack_84 = _UNK_1421a3714;
    uStack_80 = _UNK_1421a3718;
    uStack_7c = _UNK_1421a371c;
    uVar10 = FUN_1400cd3b0();
    uStack_78 = _UNK_14279f3e0;
    uStack_74 = _UNK_14279f3e4;
    uStack_70 = _UNK_14279f3e8;
    uStack_6c = _UNK_14279f3ec;
    uVar10 = FUN_141635ac0(uVar10,param_3 + 0xd8,&uStack_88,&uStack_78,param_1,2);
    *(undefined8 *)(param_1 + 0x5160) = uVar10;
    break;
  case 0x1f:
    lVar9 = *(longlong *)(param_1 + 0x5168);
    if ((lVar9 != 0) && (FUN_1400cd3b0(), lVar9 != 0)) {
      lVar11 = *(longlong *)(lVar9 + 0x10);
      if (lVar11 != 0) {
        if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
          FUN_141635fc0(lVar9);
          lVar11 = *(longlong *)(lVar9 + 0x10);
        }
        if (lVar11 != 0) goto code_r0x000141b84856;
      }
      if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
         (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
         (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
        FUN_1416350e0(lVar9);
      }
    }
code_r0x000141b84856:
    uStack_88 = _UNK_1421a3710;
    uStack_84 = _UNK_1421a3714;
    uStack_80 = _UNK_1421a3718;
    uStack_7c = _UNK_1421a371c;
    uVar10 = FUN_1400cd3b0();
    uStack_78 = _UNK_14279f3e0;
    uStack_74 = _UNK_14279f3e4;
    uStack_70 = _UNK_14279f3e8;
    uStack_6c = _UNK_14279f3ec;
    uVar10 = FUN_141635ac0(uVar10,param_3 + 0xd8,&uStack_88,&uStack_78,param_1,2);
    *(undefined8 *)(param_1 + 0x5168) = uVar10;
    break;
  case 0x20:
    lVar9 = *(longlong *)(param_1 + 0x5158);
    if (lVar9 != 0) {
      FUN_1400cd3b0();
      if (lVar9 != 0) {
        lVar11 = *(longlong *)(lVar9 + 0x10);
        if (lVar11 != 0) {
          if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
            FUN_141635fc0(lVar9);
            lVar11 = *(longlong *)(lVar9 + 0x10);
          }
          if (lVar11 != 0) goto code_r0x000141b848fc;
        }
        if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
           (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
           (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
          FUN_1416350e0(lVar9);
        }
      }
code_r0x000141b848fc:
      *(undefined8 *)(param_1 + 0x5158) = 0;
    }
    break;
  case 0x21:
    lVar9 = *(longlong *)(param_1 + 0x5160);
    if (lVar9 != 0) {
      FUN_1400cd3b0();
      if (lVar9 != 0) {
        lVar11 = *(longlong *)(lVar9 + 0x10);
        if (lVar11 != 0) {
          if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
            FUN_141635fc0(lVar9);
            lVar11 = *(longlong *)(lVar9 + 0x10);
          }
          if (lVar11 != 0) goto code_r0x000141b84962;
        }
        if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
           (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
           (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
          FUN_1416350e0(lVar9);
        }
      }
code_r0x000141b84962:
      *(undefined8 *)(param_1 + 0x5160) = 0;
    }
    break;
  case 0x22:
    lVar9 = *(longlong *)(param_1 + 0x5168);
    if (lVar9 != 0) {
      FUN_1400cd3b0();
      if (lVar9 != 0) {
        lVar11 = *(longlong *)(lVar9 + 0x10);
        if (lVar11 != 0) {
          if (*(uint *)(lVar9 + 0x1c) < 0x10e) {
            FUN_141635fc0(lVar9);
            lVar11 = *(longlong *)(lVar9 + 0x10);
          }
          if (lVar11 != 0) goto code_r0x000141b849c8;
        }
        if ((*(uint *)(lVar9 + 0x1c) < 0x10e) &&
           (*(uint *)(lVar9 + 0x70) = *(uint *)(lVar9 + 0x70) & 0xfffffffe,
           (*(byte *)(lVar9 + 0x70) & 4) == 0)) {
          FUN_1416350e0(lVar9);
        }
      }
code_r0x000141b849c8:
      *(undefined8 *)(param_1 + 0x5168) = 0;
    }
    break;
  case 0x23:
    sVar13 = 0;
    if (-1 < param_3) {
      sVar13 = param_3;
    }
    uVar6 = (uint)sVar13;
    if ((uVar6 < 0x14) && (*(char *)((ulonglong)uVar6 + 0x1ede7e + _DAT_142e98bc8) != '\0')) {
      *(undefined1 *)((longlong)sVar13 + 0x5364 + param_1) = 1;
      *(undefined1 *)(param_1 + 0x54b8) = 1;
      *(char *)(param_1 + 0x54b9) = (char)sVar13;
      *(undefined4 *)(lVar9 + 0x130 + (ulonglong)uVar6 * 4) = 1;
    }
    else {
      sVar14 = 0;
      if (-1 < sVar13) {
        sVar14 = sVar13;
      }
      *(undefined1 *)((longlong)sVar14 + 0x5378 + param_1) = 1;
      *(undefined1 *)(param_1 + 0x54b8) = 1;
      *(char *)(param_1 + 0x54b9) = (char)sVar14;
      *(undefined4 *)(lVar9 + 0x130 + (ulonglong)(uint)(int)sVar14 * 4) = 2;
    }
    break;
  default:
    goto LAB_141b84a63;
  }
LAB_141b84a63:
  return;
}

