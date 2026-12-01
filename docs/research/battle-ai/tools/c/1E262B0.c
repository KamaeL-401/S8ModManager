
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141e262b0(longlong param_1,int *param_2)

{
  longlong lVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  
  uVar8 = FUN_141e25fe0();
  if ((char)uVar8 == '\0') {
    return uVar8;
  }
  uVar8 = FUN_141e25d80(param_1);
  uVar6 = (uint)uVar8;
  if (*(char *)(param_1 + 0xa8) != '\0') {
    cVar2 = *(char *)(param_1 + 0x28);
    uVar7 = _UNK_1420bf0d0;
    if (cVar2 != '\0') {
      if (cVar2 == '\x01') {
        if (*(longlong *)(param_1 + 0x30) != 0) {
          uVar7 = *(ulonglong *)(*(longlong *)(*(longlong *)(param_1 + 0x30) + 8) + 0x48);
        }
      }
      else if (cVar2 == '\x02') {
        if (*(longlong *)(param_1 + 0x38) != 0) {
          if (*(undefined8 **)(param_1 + 0x40) == (undefined8 *)0x0) {
            uVar7 = *(ulonglong *)(*(longlong *)(param_1 + 0x38) + 0x34);
          }
          else {
            uVar7 = *(ulonglong *)**(undefined8 **)(param_1 + 0x40);
          }
        }
      }
      else if ((cVar2 == '\x03') && (*(undefined8 **)(param_1 + 0x40) != (undefined8 *)0x0)) {
        uVar7 = *(ulonglong *)**(undefined8 **)(param_1 + 0x40);
      }
    }
    iVar4 = *param_2;
    uVar8 = uVar7;
    if (((((iVar4 != (int)uVar7) || (uVar8 = uVar7 >> 0x20, param_2[1] != (int)(uVar7 >> 0x20))) &&
         (-1 < iVar4)) && ((iVar4 < *(int *)(param_1 + 0x60) && (iVar5 = param_2[1], -1 < iVar5))))
       && (iVar5 < *(int *)(param_1 + 100))) {
      uVar8 = *(ulonglong *)(param_1 + 0x58);
      lVar1 = uVar8 + (ulonglong)(uint)(*(int *)(param_1 + 100) * iVar4 + iVar5) * 6;
      if (lVar1 != 0) {
        uVar3 = *(ushort *)(lVar1 + 4);
        uVar8 = (ulonglong)uVar3;
        if (((uVar3 != 0) && ((*(byte *)(lVar1 + 2) & 1) == 0)) &&
           (((*(byte *)(lVar1 + 2) & 2) == 0 &&
            ((uVar3 != 0xffff && (uVar8 = (ulonglong)uVar3, uVar3 <= uVar6)))))) {
          return CONCAT71((uint7)(byte)(uVar3 >> 8),1);
        }
      }
    }
  }
  return uVar8 & 0xffffffffffffff00;
}

