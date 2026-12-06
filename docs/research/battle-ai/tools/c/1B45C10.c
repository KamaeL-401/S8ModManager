
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141b45c10(uint param_1,ulonglong param_2)

{
  undefined8 *puVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  longlong *plVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint uVar9;
  longlong *plVar10;
  longlong *plVar11;
  longlong *plVar12;
  int iVar13;
  longlong *plVar14;
  
  plVar6 = (longlong *)0x0;
  plVar10 = (longlong *)0x0;
  plVar5 = plVar6;
  if (param_1 == 0) goto LAB_141b45d7f;
  if ((((param_1 - 1 < 1000) || (param_1 - 0x7d1 < 100)) || (param_1 - 0xbb9 < 300)) ||
     ((param_1 - 0x1389 < 200 || (param_1 - 0xfa1 < 0x14)))) goto LAB_141b46028;
  if ((short)param_2 == 0) {
    param_2 = (ulonglong)*(ushort *)(_DAT_142e9c960 + 0x76);
  }
  plVar5 = (longlong *)FUN_1416e5fd0(_DAT_142e98bc8,param_2);
  plVar11 = plVar6;
  if ((plVar5 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar2 != '\0'))
  {
    plVar11 = (longlong *)plVar5[2];
  }
  lVar8 = _DAT_142e98bc8;
  plVar5 = (longlong *)FUN_1416ec880(_DAT_142e98bc8 + 0xd8);
  plVar14 = plVar6;
  if ((plVar5 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar2 != '\0'))
  {
    plVar14 = (longlong *)plVar5[0x18];
  }
  iVar13 = -0x2329;
  if ((int)param_1 < 0x2329) {
    iVar13 = -0x579;
  }
  uVar9 = iVar13 + param_1;
  plVar5 = plVar10;
  plVar12 = *(longlong **)(lVar8 + 0xe0);
  if ((int)param_1 < 0x2333) {
    if ((int)param_1 < 0x2329) {
      switch(param_1) {
      case 0x519:
        return 0x138d;
      default:
        goto LAB_141b46028;
      case 0x579:
      case 0x57a:
      case 0x57b:
      case 0x57c:
      case 0x57d:
        break;
      case 0x583:
      case 0x584:
      case 0x585:
      case 0x586:
        goto code_r0x000141b45df5;
      case 0x588:
        goto code_r0x000141b45e7b;
      case 0x589:
        goto code_r0x000141b45f2e;
      case 0x58a:
        goto code_r0x000141b45fd1;
      case 0x58b:
        goto code_r0x000141b46040;
      case 0x58c:
        goto code_r0x000141b4604f;
      case 0x58d:
        goto code_r0x000141b4605e;
      case 0x58e:
        goto code_r0x000141b45ddc;
      case 0x58f:
        goto code_r0x000141b45d69;
      }
    }
    if (plVar11 == (longlong *)0x0) {
      if (uVar9 < 0xc) {
        uVar4 = func_0x00014064dd00(uVar9);
        plVar5 = (longlong *)(ulonglong)uVar4;
      }
      goto LAB_141b45d7f;
    }
    plVar5 = plVar6;
    if (4 < uVar9) goto LAB_141b45d7f;
    plVar12 = (longlong *)plVar11[(ulonglong)uVar9 + 0xf];
  }
  else {
    switch(param_1) {
    case 0x2333:
    case 0x2334:
    case 0x2335:
    case 0x2336:
    case 0x2337:
    case 0x2338:
    case 0x2339:
    case 0x233a:
    case 0x233b:
    case 0x233c:
code_r0x000141b45df5:
      iVar13 = -0x2333;
      if ((int)param_1 < 0x2333) {
        iVar13 = -0x583;
      }
      iVar13 = iVar13 + param_1;
      if (_DAT_142e9c960[0x75] == 0) {
        if ((uint *)*_DAT_142e9c960 != (uint *)0x0) {
          plVar6 = _DAT_142e9c960 + (ulonglong)*(uint *)*_DAT_142e9c960 * 0xb + 0x44;
        }
      }
      else {
        plVar6 = (longlong *)func_0x00014064e100(_DAT_142e9c960);
      }
      if (plVar6 != (longlong *)0x0) {
        for (puVar1 = *(undefined8 **)plVar6[2]; puVar1 != (undefined8 *)plVar6[2];
            puVar1 = (undefined8 *)*puVar1) {
          if (iVar13 == *(int *)((longlong)puVar1 + 0x14)) {
            plVar5 = (longlong *)(ulonglong)*(uint *)(puVar1 + 3);
            break;
          }
        }
      }
      goto LAB_141b45d7f;
    default:
      goto LAB_141b46028;
    case 0x2349:
code_r0x000141b45e7b:
      uVar3 = FUN_14176c560();
      plVar5 = (longlong *)FUN_1416e72d0(_DAT_142e98bc8,uVar3);
      plVar12 = plVar6;
      if ((plVar5 != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*plVar5 + 0x48))(plVar5), cVar2 != '\0')) {
        plVar12 = (longlong *)plVar5[0x18];
      }
      if ((((plVar12 == (longlong *)0x0) ||
           (cVar2 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar2 == '\0')) ||
          (cVar2 = FUN_1400153e0(plVar12), cVar2 == '\0')) &&
         (((_DAT_142ea65b8 == 0 || (0x144f < (ushort)(*(ushort *)(_DAT_142ea65b8 + 0x110) - 1))) ||
          ((plVar12 = *(longlong **)
                       (_DAT_142e98bc8 + 0x21bdf0 +
                       (ulonglong)*(ushort *)(_DAT_142ea65b8 + 0x110) * 8),
           plVar12 == (longlong *)0x0 ||
           ((cVar2 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar2 == '\0' ||
            (cVar2 = FUN_1400153e0(plVar12), cVar2 == '\0')))))))) {
        plVar12 = plVar14;
      }
      break;
    case 0x234a:
code_r0x000141b45f2e:
      plVar6 = (longlong *)FUN_1417260b0();
      if ((plVar6 != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar2 != '\0')) {
        return (ulonglong)*(ushort *)(plVar6 + 1);
      }
      cVar2 = FUN_1400b5a50(*(undefined8 *)(_DAT_142e98bc8 + 0x225a48));
      if (cVar2 == '\0') {
        return (ulonglong)*(ushort *)(*(longlong *)(_DAT_142e98bc8 + 0x225a48) + 8);
      }
      cVar2 = FUN_1400b5a50(*(undefined8 *)(_DAT_142e98bc8 + 0x225a40));
      if (cVar2 == '\0') {
        return (ulonglong)*(ushort *)(*(longlong *)(_DAT_142e98bc8 + 0x225a40) + 8);
      }
      cVar2 = FUN_1400b5a50(*(undefined8 *)(_DAT_142e98bc8 + 0x225a38));
      if (cVar2 == '\0') {
        return (ulonglong)*(ushort *)(*(longlong *)(_DAT_142e98bc8 + 0x225a38) + 8);
      }
      goto LAB_141b45d7f;
    case 0x234b:
code_r0x000141b45fd1:
      plVar5 = (longlong *)(_DAT_142e98bc8 + 0x557390);
      lVar8 = _DAT_142e98bc8;
      if (plVar5 != (longlong *)(_DAT_142e98bc8 + 0x557758)) {
        do {
          plVar6 = (longlong *)*plVar5;
          plVar5 = plVar5 + 1;
          if (((plVar6 != (longlong *)0x0) &&
              (cVar2 = (**(code **)(*plVar6 + 0x48))(plVar6), lVar8 = _DAT_142e98bc8, cVar2 != '\0')
              ) && (cVar2 = FUN_141773400(plVar6), lVar8 = _DAT_142e98bc8, cVar2 != '\0')) {
            return (ulonglong)*(ushort *)(plVar6[0x18] + 8);
          }
        } while (plVar5 != (longlong *)(lVar8 + 0x557758));
      }
LAB_141b46028:
      return (ulonglong)param_1 & 0xffff;
    case 0x2350:
code_r0x000141b46040:
      uVar7 = FUN_141b45b30(0x209);
      return uVar7;
    case 0x2351:
code_r0x000141b4604f:
      uVar7 = FUN_141b45b30(0x3b8);
      return uVar7;
    case 0x2352:
code_r0x000141b4605e:
      uVar7 = FUN_141b45b30(0x227);
      return uVar7;
    case 0x235a:
code_r0x000141b45ddc:
      if ((plVar14 != (longlong *)0x0) &&
         (cVar2 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar2 != '\0')) {
        plVar5 = (longlong *)(ulonglong)*(ushort *)(plVar14 + 1);
      }
      goto LAB_141b45d7f;
    case 0x235b:
      break;
    }
  }
code_r0x000141b45d69:
  plVar5 = plVar6;
  if ((plVar12 != (longlong *)0x0) &&
     (cVar2 = (**(code **)(*plVar12 + 0x48))(plVar12), plVar5 = plVar10, cVar2 != '\0')) {
    plVar5 = (longlong *)(ulonglong)*(ushort *)(plVar12 + 1);
  }
LAB_141b45d7f:
  return (ulonglong)plVar5 & 0xffff;
}

