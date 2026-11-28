
void f_1D0C4D6(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  
  lVar1 = FUN_14000f0b0();
  lVar1 = *(longlong *)(lVar1 + 0x48);
  if (lVar1 != 0) {
    puVar3 = &UNK_1427020e0;
    uVar2 = FUN_14000f0b0();
    FUN_140746360(uVar2,param_2,&stack0x00000078,&stack0x00000020,puVar3);
    FUN_141be4fd0(lVar1);
  }
  return;
}

