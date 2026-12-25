#include "../src/scripting/officer_tab_owners.h"

#include <cassert>

// 무장정보 탭 사건이 등록한 모드에게만 가는지 본다(개발자 저장소 이슈 1).
void officer_tabs() {
  s8::scripting::OfficerTabOwners tabs;
  assert(tabs.find("s8.pungun") == 0);

  const int titles = tabs.claim("s8.pungun"), family = tabs.claim("family");
  assert(titles > 0 && family > 0 && titles != family);
  assert(tabs.claim("s8.pungun") == titles && tabs.find("family") == family);

  assert(tabs.owner_of(titles << 8) == "s8.pungun");
  assert(tabs.owner_of(family << 8 | 3) == "family");
  assert(tabs.owner_of(0).empty() && tabs.owner_of(3 << 8).empty());
}
