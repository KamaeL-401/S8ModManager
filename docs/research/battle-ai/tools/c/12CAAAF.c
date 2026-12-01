
/* WARNING: Possible PIC construction at 0x0001412cab40: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_12CAAAF(undefined8 param_1,longlong param_2)

{
  int iVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong unaff_RBX;
  int iVar4;
  undefined8 in_stack_00000038;
  
  iVar4 = *(int *)(param_2 + 0x88);
  FUN_141b39ff0();
  if (iVar4 - 5U < 2) {
    if ((ulonglong)(longlong)*(int *)(unaff_RBX + 0x200) <
        (ulonglong)(*(longlong *)(unaff_RBX + 0x1f0) - *(longlong *)(unaff_RBX + 0x1e8) >> 2)) {
      iVar4 = *(int *)(*(longlong *)(unaff_RBX + 0x1e8) + (longlong)*(int *)(unaff_RBX + 0x200) * 4)
      ;
    }
    else {
      iVar4 = 0;
    }
    if (*(longlong *)(unaff_RBX + 0x218) != 0) {
      iVar1 = *(int *)(*(longlong *)(unaff_RBX + 0x218) + 0x18);
      if (iVar1 == 0) {
        *(int *)(*(longlong *)(_DAT_142e98bc8 + 0xe0) + 0x300) = iVar4;
      }
      else if (iVar1 == 1) {
        if (iVar4 < 0) {
          *(undefined4 *)(_DAT_142e98bc8 + 0x5bb8) = 0;
        }
        else {
          if (99999 < iVar4) {
            iVar4 = 99999;
          }
          *(int *)(_DAT_142e98bc8 + 0x5bb8) = iVar4;
        }
      }
      else if (iVar1 == 2) {
        *(short *)(_DAT_142e98bc8 + 0xf8) = (short)iVar4;
      }
      else if (iVar1 != 3) {
        return;
      }
      lVar2 = *(longlong *)(*(longlong *)(unaff_RBX + 0x218) + 0x20);
      if ((lVar2 != 0) && (lVar2 = *(longlong *)(lVar2 + 0x1a0), lVar2 != 0)) {
        *(undefined1 *)(lVar2 + 0x24c) = 1;
      }
    }
    return;
  }
  if (((iVar4 == 9) && (lVar2 = *(longlong *)(*(longlong *)(unaff_RBX + 0x218) + 0x20), lVar2 != 0))
     && (plVar3 = *(longlong **)(lVar2 + 0x1e8), plVar3 != (longlong *)0x0)) {
    (**(code **)(*plVar3 + 0x10))(plVar3,&stack0x00000038);
    return;
  }
  return;
}

