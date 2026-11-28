
/* WARNING: Removing unreachable block (ram,0x000141b41992) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141b41930(longlong *param_1)

{
  longlong *plVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  ulonglong uVar5;
  longlong lVar6;
  ulonglong uVar7;
  bool bVar8;
  bool bVar9;
  ulonglong uVar10;
  
  if (param_1 == (longlong *)0x0) {
    return 0;
  }
  cVar2 = (**(code **)(*param_1 + 0x48))();
  if (cVar2 == '\0') {
    return 0;
  }
  cVar2 = *(char *)((longlong)param_1 + 0xd);
  uVar7 = 0;
  uVar5 = uVar7;
  if (cVar2 == '\x01') {
    lVar6 = 0x121;
  }
  else if (cVar2 == '\x02') {
    lVar6 = 0x124;
  }
  else {
    if (cVar2 != '\x04') goto LAB_141b419b4;
    lVar6 = 0x127;
  }
  do {
    if (*(longlong **)(_DAT_142e98bc8 + 0x1ed4e0 + (uVar5 + lVar6) * 8) == param_1) {
      return 0;
    }
    uVar4 = (int)uVar5 + 1;
    uVar5 = (ulonglong)uVar4;
  } while (uVar4 < 3);
LAB_141b419b4:
  if ((*(char *)((longlong)param_1 + 0xf9) == '\0') ||
     ((*(char *)((longlong)param_1 + 0xe) != '\0' &&
      (((longlong *)param_1[2] == (longlong *)0x0 ||
       (cVar2 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar2 == '\0')))))) {
    if ((*(char *)((longlong)param_1 + 0xc) == '\x01') &&
       (((longlong *)param_1[2] != (longlong *)0x0 &&
        (cVar2 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar2 != '\0')))) {
      if (*(char *)((longlong)param_1 + 0xfe) != '\0') {
        return 0;
      }
      lVar6 = param_1[2];
      uVar5 = uVar7;
      do {
        plVar1 = *(longlong **)(lVar6 + 0x30 + uVar5 * 8);
        if (((plVar1 != (longlong *)0x0) &&
            (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
           (*(char *)((longlong)plVar1 + 0x65) != '\0')) {
          return 0;
        }
        uVar4 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar4;
        uVar10 = uVar7;
      } while (uVar4 < 3);
      do {
        plVar1 = *(longlong **)(lVar6 + 0x18 + uVar10 * 8);
        if (((plVar1 != (longlong *)0x0) &&
            (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) &&
           (*(char *)((longlong)plVar1 + 100) == '\0')) {
          return 0;
        }
        uVar4 = (int)uVar10 + 1;
        uVar10 = (ulonglong)uVar4;
      } while (uVar4 < 3);
    }
    bVar9 = false;
    uVar5 = uVar7;
    if (*(char *)((longlong)param_1 + 0x1b) == '\0') {
      do {
        plVar1 = (longlong *)param_1[uVar5 + 4];
        if ((plVar1 != (longlong *)0x0) &&
           (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) {
          if (plVar1[2] == param_1[2]) {
            if (*(char *)((longlong)plVar1 + 0xfd) == '\0') {
              bVar9 = true;
            }
          }
          else if (*(char *)((longlong)plVar1 + 0xfc) == '\0') {
            bVar9 = true;
          }
        }
        uVar4 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar4;
      } while (uVar4 < 3);
    }
    else {
      bVar8 = true;
      do {
        plVar1 = (longlong *)param_1[uVar5 + 4];
        bVar9 = bVar8;
        if ((plVar1 != (longlong *)0x0) &&
           (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) {
          if (plVar1[2] == param_1[2]) {
            bVar9 = false;
            if (*(char *)((longlong)plVar1 + 0xfd) != '\0') {
              bVar9 = bVar8;
            }
          }
          else if (*(char *)((longlong)plVar1 + 0xfc) == '\0') {
            bVar9 = false;
          }
        }
        uVar4 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar4;
        bVar8 = bVar9;
      } while (uVar4 < 3);
    }
    if (!bVar9) {
      do {
        plVar1 = (longlong *)param_1[uVar7 + 7];
        if ((plVar1 != (longlong *)0x0) &&
           (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')) {
          if (plVar1[2] == param_1[2]) {
            cVar2 = *(char *)((longlong)plVar1 + 0xfd);
          }
          else {
            cVar2 = *(char *)((longlong)plVar1 + 0xfc);
          }
          if (cVar2 != '\0') {
            return 0;
          }
        }
        uVar4 = (int)uVar7 + 1;
        uVar7 = (ulonglong)uVar4;
      } while (uVar4 < 3);
      iVar3 = FUN_141b87af0(param_1);
      if (iVar3 != -1) {
        return 1;
      }
    }
  }
  return 0;
}

