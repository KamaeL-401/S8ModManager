
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141bd5410(longlong param_1)

{
  undefined8 uVar1;
  int iVar2;
  
  iVar2 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1;
  *(uint *)(param_1 + 0x478) =
       -(uint)(iVar2 + (iVar2 / 3 + (iVar2 >> 0x1f) +
                       (int)(((longlong)iVar2 / 3 + ((longlong)iVar2 >> 0x3f) & 0xffffffffU) >> 0x1f
                            )) * -3 != 0) & 10;
  _DAT_1434c8750 = _DAT_1434c8748;
  uVar1 = FUN_140185ed0();
  FUN_141eedbd0(uVar1);
  FUN_141388f50(0x142edbb60);
  _DAT_142efd524 = 0;
  _DAT_142efd53c = 1;
  FUN_141ef55a0(param_1 + 0x4b8,7);
  FUN_141ef55a0(param_1 + 0x4b8,8);
  FUN_141ef55a0(param_1 + 0x4b8,0xf);
  FUN_141ef55a0(param_1 + 0x4b8,0x10);
  FUN_141ef5640(param_1 + 0x4b8);
  *(undefined4 *)(param_1 + 0x4e8) = 0;
  return 1;
}

