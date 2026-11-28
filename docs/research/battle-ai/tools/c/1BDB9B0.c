
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bdb9b0(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  char cVar3;
  undefined8 uVar4;
  int iVar5;
  longlong *plStackX_10;
  undefined1 *puStackX_18;
  undefined1 auStack_a8 [56];
  undefined8 uStack_70;
  longlong alStack_68 [7];
  longlong *plStack_30;
  undefined8 uStack_28;
  
  lVar2 = _DAT_142e98bc8;
  uStack_28 = 0xfffffffffffffffe;
  iVar5 = *(int *)(_DAT_142e98bc8 + 0xd0);
  switch(iVar5) {
  case 1:
    FUN_141bdcd60();
    break;
  case 2:
  case 4:
    plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    if ((((plVar1 == (longlong *)0x0) ||
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 == '\0')) ||
        ((longlong *)plVar1[2] == (longlong *)0x0)) ||
       ((cVar3 = (**(code **)(*(longlong *)plVar1[2] + 0x48))(), cVar3 == '\0' ||
        (*(char *)(plVar1[2] + 8) != '\n')))) {
      if (*(char *)(param_1 + 0x4ad) == '\0') {
        *(uint *)(param_1 + 0xc08) = *(uint *)(param_1 + 0xc08) & 0xfffffff9;
        FUN_141be3470(param_1,0);
        *(undefined1 *)(param_1 + 0x4ad) = 1;
        uVar4 = FUN_1400cd3b0();
        FUN_141633e10(uVar4,0);
        return;
      }
      if (*(char *)(param_1 + 0x4ad) != '\x01') {
        return;
      }
      cVar3 = FUN_141bdb0a0(param_1 + 0x860);
      if ((cVar3 == '\0') && (*(int *)(param_1 + 0xbd8) == 0)) {
        return;
      }
      *(undefined1 *)(param_1 + 0x4ad) = 0;
      if (iVar5 != 2) {
        if (*(int *)(_DAT_142e98bc8 + 0xd0) == 9) {
          return;
        }
        *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 5;
        return;
      }
      if (*(int *)(_DAT_142e98bc8 + 0xd0) == 9) {
        return;
      }
      *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 3;
      return;
    }
  case 6:
    FUN_141bdb7c0(param_1,iVar5);
    break;
  case 3:
    if (*(char *)(param_1 + 0x498) == '\0') {
      *(undefined1 *)(param_1 + 0x498) = 1;
      *(undefined4 *)(param_1 + 0x494) = 0;
      *(undefined4 *)(lVar2 + 0xd0) = 0;
    }
    FUN_141c7aeb0(param_1 + 0x480);
    if ((*(int *)(param_1 + 0x494) == 0x7fffffff) || (*(int *)(param_1 + 0x494) == 5)) {
      *(undefined1 *)(param_1 + 0x498) = 0;
      *(undefined4 *)(param_1 + 0x494) = 0x7fffffff;
      FUN_141c7f8c0();
      FUN_141c7fbf0();
      FUN_141c802d0();
      iVar5 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1;
      if (iVar5 == (iVar5 / 3 + (iVar5 >> 0x1f) +
                   (int)(((longlong)iVar5 / 3 + ((longlong)iVar5 >> 0x3f) & 0xffffffffU) >> 0x1f)) *
                   3) {
        if (*(int *)(lVar2 + 0xd0) != 9) {
          *(undefined4 *)(lVar2 + 0xd0) = 4;
        }
      }
      else if (*(int *)(lVar2 + 0xd0) != 9) {
        *(undefined4 *)(lVar2 + 0xd0) = 6;
      }
    }
    else if (*(int *)(lVar2 + 0xd0) != 9) {
      *(undefined4 *)(lVar2 + 0xd0) = 3;
    }
    break;
  case 5:
    plStack_30 = (longlong *)0x0;
    plStackX_10 = alStack_68;
    puStackX_18 = auStack_a8;
    uStack_70 = 0;
    uVar4 = FUN_14000f0b0();
    FUN_1406841e0(uVar4,&UNK_1426cebe8);
    if (plStack_30 != (longlong *)0x0) {
      (**(code **)(*plStack_30 + 0x20))
                (plStack_30,CONCAT71((int7)((ulonglong)alStack_68 >> 8),plStack_30 != alStack_68));
    }
    break;
  case 7:
    plStack_30 = (longlong *)0x0;
    plStackX_10 = alStack_68;
    puStackX_18 = auStack_a8;
    uStack_70 = 0;
    uVar4 = FUN_14000f0b0();
    FUN_140684470(uVar4,&UNK_1426cec10);
    if (plStack_30 != (longlong *)0x0) {
      (**(code **)(*plStack_30 + 0x20))
                (plStack_30,CONCAT71((int7)((ulonglong)alStack_68 >> 8),plStack_30 != alStack_68));
    }
    break;
  case 8:
    FUN_141bdc950(param_1);
    break;
  case 9:
    uVar4 = FUN_14000f0b0();
    FUN_140684660(uVar4,&UNK_1426cec00);
    break;
  case 10:
    FUN_141e0d5d0(*(undefined8 *)(param_1 + 0xbd0));
    plStackX_10 = *(longlong **)(param_1 + 0xbd0);
    uStack_70 = 0;
    FUN_140683580(&plStackX_10,auStack_a8);
    goto code_r0x000141bdbcd7;
  case 0xb:
    plStackX_10 = *(longlong **)(param_1 + 0xbd0);
    uStack_70 = 0;
    FUN_140683610(&plStackX_10,auStack_a8);
code_r0x000141bdbcd7:
    if (*(int *)(lVar2 + 0xd0) != 9) {
      *(undefined4 *)(lVar2 + 0xd0) = 5;
    }
    break;
  default:
    uVar4 = FUN_14000f0b0();
    FUN_14000f150(uVar4);
  }
  return;
}

