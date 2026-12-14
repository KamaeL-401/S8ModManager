
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141865800(longlong param_1)

{
  int iVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  undefined1 uVar5;
  int iVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  longlong lStackX_8;
  
  lVar7 = FUN_140685840();
  iVar1 = *(int *)(lVar7 + 0x20cc);
  if (_DAT_142ea6858 == 0) {
    lStackX_8 = 0;
  }
  else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
    iVar6 = FUN_14125eb40();
    lStackX_8 = (longlong)iVar6;
  }
  else {
    QueryPerformanceCounter(&lStackX_8);
  }
  uVar8 = (ulonglong)(lStackX_8 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18);
  if ((((ulonglong)(uint)(iVar1 * 1000) + *(longlong *)(param_1 + 0x20) <= uVar8) &&
      (plVar2 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60), plVar2 != (longlong *)0x0))
     && (cVar4 = (**(code **)(*plVar2 + 0x48))(), cVar4 != '\0')) {
    if ((*(char *)(param_1 + 0x28) == '\0') ||
       (((plVar2 = *(longlong **)(**(longlong **)(param_1 + 0x18) + 0x60), plVar2 != (longlong *)0x0
         && (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
        (plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))) {
      uVar9 = *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x68);
    }
    else {
      uVar9 = *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x60);
    }
    FUN_1415689c0(_DAT_142e99738,0x66,uVar9,0,0xffffffff,0);
    *(ulonglong *)(param_1 + 0x20) = uVar8;
    *(bool *)(param_1 + 0x28) = *(char *)(param_1 + 0x28) == '\0';
  }
  lVar7 = *(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58);
  FUN_141875730(lVar7 + 0x18);
  if (*(char *)(**(longlong **)(param_1 + 0x18) + 0x71) == '\0') {
    lVar3 = *(longlong *)(lVar7 + 0x20);
    uVar5 = 0xff;
    if (lVar3 != 0) {
      uVar5 = *(undefined1 *)(lVar3 + 0x1a8);
    }
    switch(uVar5) {
    case 0:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),6);
      break;
    case 1:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),7);
      break;
    case 2:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),8);
      break;
    case 3:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),9);
      break;
    case 4:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),10);
      break;
    case 5:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0xb);
      break;
    case 6:
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0xc);
      break;
    default:
      if (((lVar3 != 0) && (_DAT_142e99460 != 0)) && (*(longlong *)(_DAT_142e99460 + 0x28) != 0)) {
        FUN_14163ac10();
      }
      break;
    case 8:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfaa) = *(byte *)(_DAT_142e98bc8 + 0x1ecfaa) & 0xf7;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0xd);
      break;
    case 9:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfab) = *(byte *)(_DAT_142e98bc8 + 0x1ecfab) & 0xef;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0xe);
      break;
    case 10:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfac) = *(byte *)(_DAT_142e98bc8 + 0x1ecfac) & 0xfb;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0xf);
      break;
    case 0xb:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xfe;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x10);
      break;
    case 0xc:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xfd;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x11);
      break;
    case 0xd:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xf7;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x12);
      break;
    case 0xe:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xbf;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x13);
      break;
    case 0xf:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xef;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x14);
      break;
    case 0x10:
      *(byte *)(_DAT_142e98bc8 + 0x1ecfad) = *(byte *)(_DAT_142e98bc8 + 0x1ecfad) & 0xdf;
      FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),0x15);
    }
    lVar7 = *(longlong *)(lVar7 + 0x20);
    if ((lVar7 != 0) && (*(char *)(lVar7 + 0x1a8) != -1)) {
      *(undefined1 *)(lVar7 + 0x1a8) = 0xff;
    }
    if (_DAT_142e99460 != 0) {
      FUN_141d088b0();
    }
  }
  return;
}

