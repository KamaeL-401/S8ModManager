
void f_13620(longlong param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(*(longlong *)(param_1 + 8) + 0x50);
  if (lVar1 != 0) {
    *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x70) = 0;
    LOCK();
    *(undefined4 *)(lVar1 + 0x70) = 0;
    UNLOCK();
                    /* WARNING: Could not recover jumptable at 0x00014001363a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    ResetEvent(*(undefined8 *)(lVar1 + 0x60));
    return;
  }
  return;
}

