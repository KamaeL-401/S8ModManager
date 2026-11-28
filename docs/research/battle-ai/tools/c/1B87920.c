
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_141b87920(longlong *param_1,int param_2)

{
  undefined4 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  longlong lVar6;
  uint uVar7;
  uint uVar8;
  
  uVar4 = 0;
  uVar3 = uVar4;
  if ((param_1 != (longlong *)0x0) && (cVar2 = (**(code **)(*param_1 + 0x48))(), cVar2 != '\0')) {
    uVar3 = *(ushort *)(param_1 + 1);
  }
  if ((0x1c2 < uVar3) && (uVar3 < 0x1f5)) {
    uVar3 = uVar4;
    if ((param_1 != (longlong *)0x0) &&
       (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) {
      uVar3 = *(ushort *)(param_1 + 1);
    }
    uVar8 = uVar3 - 0x1c3;
    lVar6 = FUN_1405b14a0();
    if ((uVar8 < 0x7fffffff) &&
       (uVar7 = (int)uVar8 >> 0x1f & 0x3f, iVar5 = uVar8 + uVar7,
       (*(ulonglong *)(lVar6 + 0x510 + (ulonglong)(uint)(iVar5 >> 6) * 8) &
       1L << (((byte)iVar5 & 0x3f) - (char)uVar7 & 0x3f)) == 0)) {
      return 2;
    }
  }
  uVar3 = uVar4;
  if ((param_1 != (longlong *)0x0) &&
     (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) {
    uVar3 = *(ushort *)(param_1 + 1);
  }
  if ((0x47e < uVar3) && (uVar3 < 0x4b1)) {
    if ((param_1 != (longlong *)0x0) &&
       (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) {
      uVar4 = *(ushort *)(param_1 + 1);
    }
    uVar8 = uVar4 - 0x47f;
    lVar6 = FUN_1405b14a0();
    if ((uVar8 < 0x7fffffff) &&
       (uVar7 = (int)uVar8 >> 0x1f & 0x3f, iVar5 = uVar8 + uVar7,
       (*(ulonglong *)(lVar6 + 0x518 + (ulonglong)(uint)(iVar5 >> 6) * 8) &
       1L << (((byte)iVar5 & 0x3f) - (char)uVar7 & 0x3f)) == 0)) {
      return 2;
    }
  }
  if (((*(char *)((longlong)param_1 + 0xc) == '\x01') && ((longlong *)param_1[2] != (longlong *)0x0)
      ) && (cVar2 = (**(code **)(*(longlong *)param_1[2] + 0x48))(), cVar2 != '\0')) {
    if (*(char *)((longlong)param_1 + 0xfe) == '\0') {
      if ((param_2 == 0) || (cVar2 = FUN_141b41bb0(param_1), cVar2 != '\0')) goto LAB_141b87abb;
      FUN_141b41e00(param_1,0);
      lVar6 = _DAT_142e98bc8;
      *(undefined1 *)((longlong)param_1 + 0xf9) = 1;
      uVar1 = *(undefined4 *)(lVar6 + 0x72d0);
      *(short *)(param_1 + 0x20) = (short)uVar1;
      *(char *)((longlong)param_1 + 0x102) = (char)((uint)uVar1 >> 0x10);
    }
    return 2;
  }
LAB_141b87abb:
  cVar2 = FUN_141b41930(param_1);
  return cVar2 != '\0';
}

