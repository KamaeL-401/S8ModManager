
/* WARNING: Removing unreachable block (ram,0x000141693cf5) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_141693b50(longlong *param_1,uint param_2,byte param_3)

{
  char cVar1;
  undefined4 uVar2;
  longlong lVar3;
  char cVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  undefined8 uVar8;
  int *piVar9;
  longlong lVar10;
  longlong lStack_68;
  undefined4 uStack_60;
  uint uStack_5c;
  longlong *plStack_58;
  undefined2 uStack_50;
  undefined4 uStack_4c;
  undefined1 uStack_48;
  undefined4 uStack_44;
  undefined1 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  
  param_2 = param_2 & 0xffff;
  if (((param_2 - 5000 < 500) || (param_2 - 0x157c < 500)) &&
     (iVar6 = FUN_14012e830(param_2), iVar6 == 0)) {
    param_2 = 0x877;
  }
  uVar5 = FUN_141795970(0x2e,param_2);
  if (((uVar5 != *(ushort *)((longlong)param_1 + 0x1d4)) ||
      (*(char *)((longlong)param_1 + 0x1df) != '\0')) ||
     ((*(char *)((longlong)param_1 + 0x1d6) != '\0' &&
      (((byte)(*(uint *)(param_1 + 0x3a) >> 1) & 1) != param_3)))) {
    cVar4 = *(char *)((longlong)param_1 + 0x1d6);
    if ((cVar4 != '\0') && (*(char *)((longlong)param_1 + 0x1df) == '\0')) {
      FUN_14153ba20(_DAT_143510570,*(ushort *)((longlong)param_1 + 0x1d4),
                    (byte)(*(uint *)(param_1 + 0x3a) >> 1) & 1);
      cVar4 = *(char *)((longlong)param_1 + 0x1d6);
    }
    cVar1 = *(char *)((longlong)param_1 + 0x1df);
    *(undefined1 *)((longlong)param_1 + 0x1df) = 0;
    if ((cVar4 == '\0') && (*(char *)((longlong)param_1 + 0x1de) != '\0')) {
      FUN_14168c8b0(param_1);
      *(undefined1 *)((longlong)param_1 + 0x1df) = 0;
    }
    uVar2 = *(undefined4 *)((longlong)param_1 + 0x1d4);
    *(undefined4 *)(param_1 + 0x3b) = uVar2;
    cVar4 = FUN_141795b40(uVar5);
    if (((((char)((uint)uVar2 >> 0x10) != '\0') && (cVar4 == '\0')) &&
        (*(char *)((longlong)param_1 + 0x1db) != '\0')) && (cVar1 == '\0')) {
      *(undefined1 *)(param_1 + 0x3c) = 1;
    }
    lVar10 = 0;
    (**(code **)(*param_1 + 0x108))(param_1,uVar5 != 0xffff);
    *(ushort *)((longlong)param_1 + 0x1d4) = uVar5;
    *(char *)((longlong)param_1 + 0x1d6) = cVar4;
    if (uVar5 != 0xffff) {
      *(undefined1 *)((longlong)param_1 + 0x1de) = 1;
      if (cVar4 == '\0') {
        piVar9 = (int *)&UNK_1425fd670;
        do {
          iVar6 = *piVar9;
          if (((-1 < iVar6) && (iVar6 < (int)param_1[0x2a])) &&
             ((lVar3 = *(longlong *)(param_1[0x29] + (longlong)iVar6 * 8), lVar3 != 0 &&
              (*(int *)((longlong)iVar6 * 0x60 + param_1[0x28]) - 2U < 5)))) {
            uStack_5c = (uint)uVar5;
            uStack_38 = 0;
            uStack_30 = 0;
            uStack_60 = 0x2e;
            uStack_50 = 0x101;
            uStack_4c = 0;
            uStack_48 = 1;
            uStack_44 = 0;
            uStack_40 = 0;
            lStack_68 = lVar3;
            plStack_58 = param_1;
            FUN_141d10530(&lStack_68);
          }
          piVar9 = piVar9 + 1;
          lVar10 = lVar10 + 1;
        } while (lVar10 != 5);
      }
      else {
        FUN_14153bb20(_DAT_143510570,uVar5,param_3,param_1 + 0x3d);
      }
      if (param_3 == 0) {
        uVar7 = *(uint *)(param_1 + 0x3a);
        uVar8 = _DAT_142116f88;
        if ((((uVar7 & 0x10) == 0) && ((uVar7 & 4) == 0)) && ((uVar7 & 8) == 0)) {
          if ((uVar7 & 0x20) == 0) {
            uVar8 = func_0x000141660f10(param_1);
          }
          else {
            uVar8 = func_0x000141660e90();
          }
        }
        FUN_141ed6fd0(param_1,uVar8);
        uVar7 = *(uint *)(param_1 + 0x3a);
        if ((uVar7 & 1) != 0) {
          uVar8 = func_0x000141660f50(param_1);
          FUN_141ed1830(param_1 + 0x15,uVar8,0);
          uVar7 = *(uint *)(param_1 + 0x3a) & 0xfffffffe;
          *(uint *)(param_1 + 0x3a) = uVar7;
        }
        if ((uVar7 & 0x10) == 0) {
          if ((uVar7 & 0x20) != 0) {
            FUN_1416617e0(param_1);
          }
        }
        else {
          uVar8 = func_0x000141660f50(param_1);
          FUN_141ed1830(param_1 + 0x15,uVar8,0);
          *(uint *)(param_1 + 0x3a) = *(uint *)(param_1 + 0x3a) & 0xffffffef;
        }
        if ((*(char *)((longlong)param_1 + 0x1d6) != '\0') && ((*(uint *)(param_1 + 0x3a) & 2) != 0)
           ) {
          *(uint *)(param_1 + 0x3a) = *(uint *)(param_1 + 0x3a) & 0xfffffffd;
        }
      }
      else {
        FUN_141661a60(param_1);
      }
    }
  }
  return;
}

