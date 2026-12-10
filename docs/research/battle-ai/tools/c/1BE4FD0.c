
void FUN_141be4fd0(longlong param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x50);
  if (lVar1 != 0) {
    LOCK();
    *(undefined4 *)(lVar1 + 0x70) = 1;
    UNLOCK();
    SetEvent(*(undefined8 *)(lVar1 + 0x60));
                    /* WARNING: Could not recover jumptable at 0x000141be5003. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar1 + 8) + 0x20),0xffffffff);
    return;
  }
  return;
}

