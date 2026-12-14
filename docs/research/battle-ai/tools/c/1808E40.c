
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141808e40(longlong param_1,undefined8 param_2)

{
  int iVar1;
  longlong *plVar2;
  uint uVar3;
  longlong lVar4;
  longlong lVar5;
  uint uVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint *puStackX_18;
  undefined8 uStackX_20;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 auStack_48 [6];
  
  lVar4 = FUN_141804ef0(*(undefined8 *)(_DAT_142e99c98 + 400),param_2,0x7376a8be,0);
  if (lVar4 != 0) {
    FUN_140582750(lVar4,&uStack_50,0x91a41ad2);
    FUN_140582750(lVar4,auStack_48,0x1416ee72);
    FUN_140582750(lVar4,&puStackX_18);
    uVar7 = 0;
    uStackX_20 = uStack_50;
    uVar3 = func_0x000140520c10(lVar4,&uStackX_20);
    if (((*(longlong *)(param_1 + 8) != 0) &&
        (lVar8 = *(longlong *)(*(longlong *)(param_1 + 8) + 0x20), lVar8 != 0)) &&
       (iVar1 = *(int *)(lVar8 + 0x2c), lVar8 = 0, uVar3 != 0)) {
      do {
        if ((*puStackX_18 >> 0x1e & 1) == 0) {
          lVar5 = *(longlong *)(puStackX_18 + 4) + *(longlong *)(lVar4 + 0x20);
        }
        else {
          LOCK();
          uVar6 = *(uint *)(lVar4 + 0x10);
          if (uVar6 == 0) {
            *(uint *)(lVar4 + 0x10) = 0;
            uVar6 = 0;
          }
          UNLOCK();
          if ((uVar6 >> 0x1c & 1) == 0) {
            lVar5 = *(longlong *)(puStackX_18 + 4) + lVar4;
          }
          else {
            lVar5 = 0;
            if (*(longlong *)(lVar4 + 0x38) != 0) {
              lVar5 = *(longlong *)(puStackX_18 + 4) + *(longlong *)(lVar4 + 0x38);
            }
          }
        }
        if (iVar1 == *(int *)(lVar8 + lVar5)) {
          uStack_58 = auStack_48[0];
          func_0x000140582620(lVar4,&uStack_58);
          break;
        }
        uVar6 = (int)uVar7 + 1;
        uVar7 = (ulonglong)uVar6;
        lVar8 = lVar8 + 4;
      } while (uVar6 < uVar3);
    }
  }
  plVar2 = _DAT_1435100b8;
  if ((char)param_2 == '\0') {
    if (*_DAT_1435100b8 == param_1) {
      *_DAT_1435100b8 = 0;
      plVar2[1] = param_1;
    }
    return;
  }
  *_DAT_1435100b8 = param_1;
  return;
}

