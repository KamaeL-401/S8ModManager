
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141680810(longlong param_1)

{
  undefined2 uVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  undefined8 uVar5;
  longlong *plVar6;
  uint uVar7;
  longlong *plVar8;
  undefined4 *puVar9;
  undefined1 auStack_68 [32];
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined2 uStack_3c;
  undefined1 auStack_3a [18];
  
  lVar3 = _DAT_142e98bc8;
  auStack_3a._2_8_ = _DAT_142c03448 ^ (ulonglong)auStack_68;
  plVar8 = (longlong *)0x0;
  uStack_48 = 0x20001;
  uStack_44 = 0x30004;
  uStack_40 = 0x50000;
  uStack_3c = 0x2e;
  plVar6 = plVar8;
  if ((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
     (cVar4 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar4 != '\0')) {
    plVar6 = *(longlong **)(*(longlong *)(lVar3 + 0xe0) + 0x10);
  }
  puVar9 = &uStack_48;
  do {
    if ((((plVar6 == (longlong *)0x0) ||
         (cVar4 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar4 == '\0')) ||
        (8 < (byte)((char)plVar6[1] - 1U))) || (uVar7 = (uint)plVar8, 6 < (int)uVar7)) break;
    uVar1 = *(undefined2 *)puVar9;
    cVar4 = FUN_141d09d70((char)plVar6[1],uVar1,*(undefined4 *)(param_1 + 0x3d4));
    if (cVar4 != '\0') {
      if ((uVar7 < 7) &&
         (plVar2 = *(longlong **)(param_1 + 0x1d8 + (longlong)plVar8 * 8), plVar2 != (longlong *)0x0
         )) {
        if (*(uint *)(param_1 + 0x3d4) < 2) {
          *(undefined2 *)
           (_DAT_142e99460 + 0x50 +
           ((ulonglong)*(uint *)(param_1 + 0x3d4) * 7 + (longlong)plVar8) * 2) = uVar1;
        }
        (**(code **)(*plVar2 + 0x108))(plVar2,1);
        *(uint *)(plVar2 + 8) = *(uint *)(plVar2 + 8) & 0xfffffff7;
        switch(uVar1) {
        case 0:
          uVar5 = 0x610;
          break;
        default:
          uVar5 = 0x604;
          break;
        case 2:
          uVar5 = 0x60a;
          break;
        case 3:
          uVar5 = 0x5f8;
          break;
        case 4:
          uVar5 = 0x616;
          break;
        case 5:
          uVar5 = 0x5fe;
          break;
        case 0x2e:
          uVar5 = 0x5c1;
        }
        FUN_141669970(plVar2,uVar5);
      }
      plVar8 = (longlong *)(ulonglong)(uVar7 + 1);
    }
    puVar9 = (undefined4 *)((longlong)puVar9 + 2);
  } while (puVar9 != (undefined4 *)auStack_3a);
  FUN_1412286e0(auStack_3a._2_8_ ^ (ulonglong)auStack_68);
  return;
}

