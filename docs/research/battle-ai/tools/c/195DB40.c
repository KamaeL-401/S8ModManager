
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14195db40(longlong param_1,int param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  char cVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 uVar7;
  bool bVar8;
  undefined1 auStack_468 [32];
  longlong **pplStack_448;
  undefined1 uStack_440;
  undefined1 uStack_438;
  undefined1 uStack_430;
  undefined1 uStack_428;
  undefined1 uStack_420;
  undefined8 uStack_418;
  undefined8 uStack_410;
  undefined8 uStack_408;
  undefined8 uStack_400;
  undefined8 uStack_3f8;
  undefined1 uStack_3f0;
  longlong *plStack_3d8;
  longlong lStack_3d0;
  undefined1 uStack_3c8;
  undefined1 auStack_3c7 [7];
  int aiStack_3c0 [2];
  undefined1 uStack_3b8;
  undefined8 uStack_3b0;
  undefined1 uStack_3a8;
  undefined8 uStack_3a0;
  longlong lStack_398;
  longlong lStack_390;
  undefined8 uStack_388;
  undefined8 uStack_380;
  longlong *plStack_378;
  undefined8 uStack_370;
  undefined8 uStack_368;
  undefined8 uStack_360;
  undefined8 uStack_358;
  undefined1 auStack_350 [33];
  undefined1 uStack_32f;
  undefined1 uStack_32e;
  undefined1 auStack_318 [736];
  ulonglong uStack_38;
  
  uStack_3a0 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_468;
  uVar7 = 0;
  plStack_3d8 = (longlong *)0x0;
  lStack_3d0 = 0;
  plStack_3d8 = (longlong *)FUN_1400b4a00(param_1,0,0);
  FUN_1405dfd30(&lStack_398);
  lStack_398 = *(longlong *)(param_1 + 0x40);
  bVar8 = param_2 != 0;
  uStack_360 = *(undefined8 *)(param_1 + 0x38);
  uStack_32e = 0x24;
  pplStack_448 = &plStack_3d8;
  lStack_390 = lStack_398;
  uStack_32f = bVar8;
  FUN_141921420(&lStack_398,auStack_3c7,auStack_318,&uStack_3c8);
  FUN_1405e8df0(&lStack_398);
  uStack_3f0 = 0;
  uStack_3f8 = 0;
  uStack_400 = 0;
  uStack_408 = 0;
  uStack_410 = 0;
  uStack_418 = 0;
  uStack_420 = 0;
  uStack_428 = 0;
  uStack_430 = 0;
  uStack_438 = 0;
  uStack_440 = 0;
  pplStack_448 = (longlong **)((ulonglong)pplStack_448 & 0xffffffff00000000);
  cVar3 = FUN_141929990(*(undefined8 *)(param_1 + 0x40),0,bVar8,&plStack_3d8);
  if (lStack_3d0 != 0) {
    pplStack_448 = (longlong **)((ulonglong)pplStack_448 & 0xffffffffffffff00);
    FUN_1400b3e80(&plStack_3d8,0,1);
    plVar6 = (longlong *)*plStack_3d8;
    *plStack_3d8 = (longlong)plStack_3d8;
    plStack_3d8[1] = (longlong)plStack_3d8;
    lStack_3d0 = 0;
    if (plVar6 != plStack_3d8) {
      do {
        plVar1 = (longlong *)*plVar6;
        FUN_1400b3de0(plVar6 + 0x40e);
        lVar4 = FUN_140014ed0();
        (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),plVar6);
        plVar6 = plVar1;
      } while (plVar1 != plStack_3d8);
    }
  }
  if (cVar3 != '\x01') {
    FUN_14195d4b0(param_1);
    lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x40) + 0x18);
    uVar2 = *(undefined8 *)(*(longlong *)(param_1 + 0x40) + 0x20);
    lVar5 = FUN_140685840();
    aiStack_3c0[0] = -*(int *)(lVar5 + 0xab4);
    if ((*(char *)(lVar4 + 0x1e0) == '\0') && ((*(byte *)(lVar4 + 0x288) & 4) == 0)) {
      aiStack_3c0[1] = 0;
      uStack_3b8 = 0;
      uStack_3b0 = 0;
      uStack_3a8 = 0;
      FUN_141785b60(uVar2,aiStack_3c0);
    }
    else {
      aiStack_3c0[1] = 0;
      uStack_3b8 = 0;
      uStack_3b0 = 0;
      uStack_3a8 = 0;
      FUN_141772f70(lVar4,aiStack_3c0);
    }
    plVar6 = (longlong *)FUN_1417ab410(*(undefined8 *)(param_1 + 0x38));
    if ((plVar6 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar3 != '\0')) {
      FUN_1400ea4a0(&lStack_398);
      lStack_398 = plVar6[0x18];
      lVar4 = *(longlong *)(param_1 + 0x38);
      lStack_390 = lVar4;
      if ((*(longlong **)(lVar4 + 0x90) != (longlong *)0x0) &&
         (cVar3 = (**(code **)(**(longlong **)(lVar4 + 0x90) + 0x48))(), cVar3 != '\0')) {
        uVar7 = *(undefined8 *)(*(longlong *)(lVar4 + 0x90) + 0x10);
      }
      uStack_370 = *(undefined8 *)(param_1 + 0x38);
      uStack_380 = 0;
      uStack_368 = 0;
      uStack_388 = uVar7;
      plStack_378 = plVar6;
      func_0x000141899d10(&uStack_380,1);
      uStack_358 = 0;
      FUN_141899e30(&uStack_380);
      FUN_14189b9d0(&uStack_380);
      FUN_14194a050(&lStack_398);
      cVar3 = (**(code **)(*plVar6 + 0x48))(plVar6);
      if (cVar3 != '\0') {
        FUN_1417ab740(plVar6);
      }
      FUN_141228da4(auStack_350,0x48,10,&UNK_14189e780);
    }
  }
  FUN_14192a140(*(undefined8 *)(param_1 + 0x40),*(undefined8 *)(param_1 + 0x40),bVar8,0);
  pplStack_448 = (longlong **)((ulonglong)pplStack_448 & 0xffffffffffffff00);
  FUN_141902dc0(*(undefined8 *)(param_1 + 0x40),*(undefined8 *)(param_1 + 0x40),0,0);
  plVar6 = (longlong *)*plStack_3d8;
  *plStack_3d8 = (longlong)plStack_3d8;
  plStack_3d8[1] = (longlong)plStack_3d8;
  lStack_3d0 = 0;
  if (plVar6 != plStack_3d8) {
    do {
      plVar1 = (longlong *)*plVar6;
      FUN_1400b3de0(plVar6 + 0x40e);
      lVar4 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),plVar6);
      plVar6 = plVar1;
    } while (plVar1 != plStack_3d8);
  }
  plVar6 = plStack_3d8;
  lVar4 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),plVar6);
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_468);
  return;
}

