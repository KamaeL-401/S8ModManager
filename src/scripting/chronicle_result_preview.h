#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "chronicle_slots.h"

namespace s8::scripting::chronicle_preview {
  // 0x64DD30 appends this by-value row to a game vector. Text is terminated
  // before word 280. The original summary operation passes zero formatting.
  struct Row {
    wchar_t text[280]{};
    std::uint8_t format[2]{};
  };

  static_assert(sizeof(Row) == 0x232 && offsetof(Row, format) == 0x230);

  struct Rows {
    Row *begin{}, *end{}, *capacity{};
  };

  static_assert(sizeof(Rows) == 24);

  using CopyPreview = bool (*)(std::uint16_t, wchar_t *, std::size_t);
  using CopyRows = Rows *(*)(Rows *, const Rows *);
  using Show = void (*)(void *, std::uint16_t, void *);

  inline bool show_authored(void *layout, std::uint16_t event, const void *input, std::uintptr_t caller,
                            CopyPreview snapshot, CopyRows copy_rows, Show show) {
    if (caller != 0x17CB690 || chronicle_slots::unit(event) == chronicle_slots::units || !input)
      return false;

    Rows received;
    std::memcpy(&received, input, sizeof(received));
    if (received.begin || received.end || received.capacity)
      return false;

    Row row;
    if (!snapshot(event, row.text, 151) || !row.text[0])
      return false;

    const Rows source{&row, &row + 1, &row + 1};
    Rows owned;

    // The game's constructor (0x5B3500) allocates and copies the source.
    // Show consumes the owned vector, including on the invalid-event branch.
    // Its caller's separate empty input needs no destruction or replacement.
    copy_rows(&owned, &source);
    show(layout, event, &owned);
    return true;
  }
}
