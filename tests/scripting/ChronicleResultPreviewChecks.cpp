// Standalone Windows check: cl /std:c++20 /EHsc /utf-8 ChronicleResultPreviewChecks.cpp
#include "../../src/scripting/chronicle_result_preview.h"
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

using namespace s8::scripting::chronicle_preview;

namespace {
  std::wstring text = L"전투단 획득\n★1";
  std::uint16_t registered = 1100;
  int lookups{}, allocations{}, releases{};
  Row *borrowed{};
  std::vector<Row> panel;

  bool snapshot(std::uint16_t id, wchar_t *dst, std::size_t capacity) {
    ++lookups;
    if (registered != id || text.size() >= capacity)
      return false;

    std::copy(text.c_str(), text.c_str() + text.size() + 1, dst);
    return true;
  }

  Rows *copy(Rows *out, const Rows *in) {
    assert(in->end - in->begin == 1 && in->capacity == in->end);
    borrowed = in->begin;
    auto *allocation = new Row(*in->begin);
    *out = {allocation, allocation + 1, allocation + 1};
    ++allocations;

    return out;
  }

  void show(void *, std::uint16_t id, void *rows) {
    assert(id == registered);
    auto &owned = *static_cast<Rows *>(rows);
    assert(owned.begin != borrowed && owned.begin + 1 == owned.end && owned.end == owned.capacity);
    panel.assign(owned.begin, owned.end);
    delete owned.begin;
    owned = {};
    ++releases;
  }
}

int main() {
  Rows empty;
  auto render = [&](int id, const Rows *input, std::uintptr_t caller = 0x17CB690) {
    return show_authored(nullptr, static_cast<std::uint16_t>(id), input, caller, snapshot, copy, show);
  };

  Row stock;
  wcscpy_s(stock.text, L"stock");
  Rows existing{&stock, &stock + 1, &stock + 1}, reserved{&stock, &stock, &stock + 1};
  for (int id : {501, 932, 934, 939, 1200})
    assert(!render(id, &empty));
  if (!chronicle_slots::extra)
    assert(!render(1168, &empty));
  assert(!render(1100, nullptr) && !render(1100, &empty, 0x17CCBF3));
  assert(!render(1100, &existing) && !render(1100, &reserved));
  assert(lookups == 0 && allocations == 0 && existing.begin == &stock && wcscmp(stock.text, L"stock") == 0);
  assert(!render(1101, &empty));
  assert(render(1100, &empty) && panel.size() == 1 && panel[0].text == text);
  assert(!empty.begin && !empty.end && !empty.capacity && !panel[0].format[0] && !panel[0].format[1]);
  assert(!render(546, &empty));
  registered = 1104;
  text.assign(150, L'가');
  assert(render(1104, &empty) && panel[0].text == text && panel[0].text[150] == 0);
  text.push_back(L'x');
  assert(!render(1104, &empty));
  text.clear();
  assert(!render(1104, &empty));
  assert(panel[0].text[149] == L'가' && allocations == 2 && releases == 2);
  text = L"사용자 연의전";

  for (int id : {940, 943, 1096, 1099}) {
    registered = static_cast<std::uint16_t>(id);
    assert(render(id, &empty) && panel[0].text == text);
  }

  assert(allocations == 6 && releases == 6);
  if (chronicle_slots::extra) {
    for (int id : {1168, 1195, 1196, 1199}) {
      registered = static_cast<std::uint16_t>(id);
      assert(render(id, &empty) && panel[0].text == text);
    }

    assert(allocations == 10 && releases == 10);
  }
}
