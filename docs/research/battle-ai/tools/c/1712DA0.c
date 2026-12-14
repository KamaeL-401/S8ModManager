
int FUN_141712da0(undefined8 param_1)

{
  char cVar1;
  longlong lVar2;
  int iVar3;
  undefined *puStack_e8;
  longlong lStack_e0;
  longlong lStack_d8;
  undefined1 uStack_d0;
  undefined1 uStack_cf;
  undefined *puStack_c8;
  longlong lStack_c0;
  undefined8 uStack_b8;
  undefined1 uStack_b0;
  undefined1 uStack_af;
  undefined *puStack_a8;
  longlong lStack_a0;
  undefined8 uStack_98;
  undefined1 uStack_90;
  undefined1 uStack_8f;
  undefined *puStack_88;
  longlong lStack_80;
  longlong lStack_78;
  undefined1 uStack_70;
  undefined1 uStack_6f;
  undefined8 uStack_68;
  undefined **ppuStack_60;
  undefined1 auStack_58 [64];
  
  uStack_68 = 0xfffffffffffffffe;
  lVar2 = FUN_14170ffd0(param_1,auStack_58);
  lStack_c0 = *(longlong *)(lVar2 + 0x28);
  uStack_b8 = *(undefined8 *)(lVar2 + 0x30);
  puStack_a8 = &UNK_1425955f8;
  uStack_b0 = *(undefined1 *)(lVar2 + 0x38);
  uStack_af = *(undefined1 *)(lVar2 + 0x39);
  lStack_e0 = *(longlong *)(lVar2 + 8);
  lStack_d8 = *(longlong *)(lVar2 + 0x10);
  puStack_88 = &UNK_1425955f8;
  uStack_d0 = *(undefined1 *)(lVar2 + 0x18);
  uStack_cf = *(undefined1 *)(lVar2 + 0x19);
  puStack_c8 = &UNK_1425955f8;
  puStack_e8 = &UNK_1425955f8;
  ppuStack_60 = &puStack_e8;
  iVar3 = 0;
  lStack_a0 = lStack_c0;
  uStack_98 = uStack_b8;
  uStack_90 = uStack_b0;
  uStack_8f = uStack_af;
  lStack_80 = lStack_e0;
  lStack_78 = lStack_d8;
  uStack_70 = uStack_d0;
  uStack_6f = uStack_cf;
  if (lStack_e0 != lStack_c0) {
    do {
      iVar3 = iVar3 + 1;
      do {
        lStack_e0 = *(longlong *)(lStack_e0 + 8);
        if (lStack_e0 == lStack_d8) break;
        cVar1 = (**(code **)(puStack_e8 + 8))(&puStack_e8,lStack_e0);
      } while (cVar1 == '\0');
    } while (lStack_e0 != lStack_c0);
  }
  return iVar3;
}

