
/* WARNING: Removing unreachable block (ram,0x00014168c947) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14168c8b0(longlong param_1)

{
  short sVar1;
  int iVar2;
  longlong lVar3;
  undefined4 uVar4;
  longlong lVar5;
  int *piVar6;
  
  sVar1 = *(short *)(param_1 + 0x1d4);
  if ((sVar1 != -1) && (*(char *)(param_1 + 0x1df) == '\0')) {
    *(undefined1 *)(param_1 + 0x1df) = 1;
    if (*(char *)(param_1 + 0x1d6) == '\0') {
      FUN_141d138e0(*(undefined8 *)(*(longlong *)(param_1 + 0x148) + 0x30),0x2e,sVar1,param_1);
    }
    else {
      FUN_14153ba20(_DAT_143510570,sVar1,
                    CONCAT31((uint3)(*(uint *)(param_1 + 0x1d0) >> 9),
                             (char)(*(uint *)(param_1 + 0x1d0) >> 1)) & 0xffffff01);
      lVar5 = 0;
      piVar6 = (int *)&UNK_1425fd670;
      do {
        iVar2 = *piVar6;
        if ((((-1 < iVar2) && (iVar2 < *(int *)(param_1 + 0x150))) &&
            (lVar3 = *(longlong *)(*(longlong *)(param_1 + 0x148) + (longlong)iVar2 * 8), lVar3 != 0
            )) && ((iVar2 = *(int *)((longlong)iVar2 * 0x60 + *(longlong *)(param_1 + 0x140)),
                   1 < iVar2 && ((iVar2 < 5 || (iVar2 - 7U < 2)))))) {
          FUN_141d122d0(lVar3,0x3cb,param_1,1,1,0,1);
        }
        piVar6 = piVar6 + 1;
        lVar5 = lVar5 + 1;
      } while (lVar5 != 5);
    }
    if (*(char *)(param_1 + 0x1d7) != '\0') {
      uVar4 = 0x2e;
      if (*(char *)(param_1 + 0x1d6) != '\0') {
        uVar4 = 0x31;
      }
      FUN_141d138e0(*(undefined8 *)(*(longlong *)(param_1 + 0x148) + 0x58),uVar4,
                    *(undefined2 *)(param_1 + 0x1d4),param_1);
    }
  }
  return;
}

