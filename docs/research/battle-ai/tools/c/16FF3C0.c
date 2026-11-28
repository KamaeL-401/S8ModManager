
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416ff3c0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  undefined1 uVar4;
  longlong *plVar5;
  longlong lVar6;
  uint uVar7;
  uint uVar8;
  ushort auStackX_8 [4];
  
  FUN_140015510(param_2,param_1 + 8,2);
  FUN_140015510(param_2,param_1 + 10,2);
  FUN_140015510(param_2,param_1 + 0xc,1);
  FUN_140015510(param_2,param_1 + 0xd,1);
  FUN_140015510(param_2,param_1 + 0xe,1);
  uVar8 = 0;
  auStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (*(longlong *)(param_1 + 0x10) != 0) {
      auStackX_8[0] = *(ushort *)(*(longlong *)(param_1 + 0x10) + 8);
    }
    FUN_140015510(param_2,auStackX_8,2);
  }
  else {
    FUN_140015510(param_2,auStackX_8,2);
    if (auStackX_8[0] == 0) {
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
    else if ((ushort)(auStackX_8[0] - 1) < 300) {
      if (300 < (ulonglong)auStackX_8[0]) {
        FUN_140584f70();
        pcVar2 = (code *)swi(3);
        uVar4 = (*pcVar2)();
        return (bool)uVar4;
      }
      *(undefined8 *)(param_1 + 0x10) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x583038 + (ulonglong)auStackX_8[0] * 8);
    }
    else {
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
  }
  FUN_140015510(param_2,param_1 + 0x18,2);
  FUN_140015510(param_2,param_1 + 0x1a,1);
  FUN_140015510(param_2,param_1 + 0x1b,1);
  FUN_140015510(param_2,param_1 + 0x1c,1);
  plVar5 = (longlong *)(param_1 + 0x20);
  uVar7 = uVar8;
  do {
    auStackX_8[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      plVar1 = (longlong *)*plVar5;
      if ((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), auStackX_8[0] = 0, cVar3 != '\0')) {
        auStackX_8[0] = *(ushort *)(plVar1 + 1);
      }
      FUN_140015510(param_2,auStackX_8,2);
    }
    else {
      FUN_140015510(param_2,auStackX_8,2);
      if (auStackX_8[0] == 0) {
        *plVar5 = 0;
      }
      else if ((ushort)(auStackX_8[0] - 1) < 0x4b0) {
        if (0x4b0 < (ulonglong)auStackX_8[0]) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar4 = (*pcVar2)();
          return (bool)uVar4;
        }
        *plVar5 = *(longlong *)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)auStackX_8[0] * 8);
      }
      else {
        *plVar5 = 0;
      }
    }
    uVar7 = uVar7 + 1;
    plVar5 = plVar5 + 1;
  } while (uVar7 < 3);
  plVar5 = (longlong *)(param_1 + 0x38);
  do {
    auStackX_8[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      plVar1 = (longlong *)*plVar5;
      if (plVar1 != (longlong *)0x0) {
        cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1);
        auStackX_8[0] = 0;
        if (cVar3 != '\0') {
          auStackX_8[0] = *(ushort *)(plVar1 + 1);
        }
      }
      FUN_140015510(param_2,auStackX_8,2);
    }
    else {
      FUN_140015510(param_2,auStackX_8,2);
      if (auStackX_8[0] == 0) {
        *plVar5 = 0;
      }
      else if ((ushort)(auStackX_8[0] - 1) < 0x4b0) {
        if (0x4b0 < (ulonglong)auStackX_8[0]) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar4 = (*pcVar2)();
          return (bool)uVar4;
        }
        *plVar5 = *(longlong *)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)auStackX_8[0] * 8);
      }
      else {
        *plVar5 = 0;
      }
    }
    uVar8 = uVar8 + 1;
    plVar5 = plVar5 + 1;
  } while (uVar8 < 3);
  FUN_140015510(param_2,param_1 + 0x68,1);
  FUN_140015510(param_2,param_1 + 0x69,1);
  auStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (*(longlong *)(param_1 + 0x70) != 0) {
      auStackX_8[0] = *(ushort *)(*(longlong *)(param_1 + 0x70) + 8);
    }
    FUN_140015510(param_2,auStackX_8,2);
  }
  else {
    FUN_140015510(param_2,auStackX_8,2);
    if (auStackX_8[0] == 0) {
      *(undefined8 *)(param_1 + 0x70) = 0;
    }
    else if ((ushort)(auStackX_8[0] - 1) < 600) {
      if (600 < (ulonglong)auStackX_8[0]) {
        FUN_140584f70();
        pcVar2 = (code *)swi(3);
        uVar4 = (*pcVar2)();
        return (bool)uVar4;
      }
      *(undefined8 *)(param_1 + 0x70) =
           *(undefined8 *)(_DAT_142e98bc8 + 0x5759c0 + (ulonglong)auStackX_8[0] * 8);
    }
    else {
      *(undefined8 *)(param_1 + 0x70) = 0;
    }
  }
  plVar5 = (longlong *)(param_1 + 0x78);
  lVar6 = 3;
  do {
    auStackX_8[0] = 0;
    if (*(int *)(param_2 + 0x20) == 0) {
      if (*plVar5 != 0) {
        auStackX_8[0] = *(ushort *)(*plVar5 + 8);
      }
      FUN_140015510(param_2,auStackX_8,2);
    }
    else {
      FUN_140015510(param_2,auStackX_8,2);
      if (auStackX_8[0] == 0) {
        *plVar5 = 0;
      }
      else if ((ushort)(auStackX_8[0] - 1) < 0x1450) {
        *plVar5 = *(longlong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)auStackX_8[0] * 8);
      }
      else {
        *plVar5 = 0;
      }
    }
    plVar5 = plVar5 + 1;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  *(undefined4 *)(param_1 + 0x90) = 0;
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0;
  return *(int *)(param_2 + 0x50) == 0;
}

