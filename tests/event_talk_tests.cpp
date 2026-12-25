#include "../src/scripting/script_api.h"
#include <array>
#include <atomic>
#include <stdexcept>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

// Exercise operation 143 with the same implementation as the proxy. Only the
// game's modal renderer and officer-name service are replaced in this test.
namespace {
  void check(bool ok) {
    if (!ok)
      throw std::runtime_error("EventTalk modal lifecycle regression");
  }

  namespace scripting = s8::scripting;
  using namespace scripting;
  enum class NativeDialogStyle { Message };

  struct Frame {
    void *dialog = nullptr;
    std::function<void(bool)> after_close;
  };

  struct {
    std::vector<Frame> frames;
    bool text_input_open = false;
    Frame &frame() { return frames.back(); }
  } native_ui_session;

  struct {
    bool ready = true;
    std::uint64_t epoch = 10;
    std::uint16_t protagonist_id = 656;
  } game_publication;

  Event script_callback_event = Event::ChronicleEventRun;
  std::mutex native_ui_mutex;
  std::atomic<bool> native_ui_active{true};
  std::vector<std::pair<std::wstring, std::wstring>> shown;

  void show_native_dialog(NativeDialogStyle, const DialogSpec &spec) {
    check(spec.kind == DialogKind::Message && spec.count == 1 && spec.owner < 0);
    shown.emplace_back(spec.title, spec.rows->text);
    native_ui_session.frames.emplace_back();
  }

  std::optional<std::int64_t> invoke_world_service(Operation operation, std::uint64_t target, std::int64_t epoch,
                                                   void *data, std::uint32_t bytes) {
    check(operation == Operation::ReadOfficerName && epoch == 10 && bytes >= 10);
    const auto *name = target == 656 ? L"장비" : L"문관";
    wcscpy_s(static_cast<wchar_t *>(data), bytes / sizeof(wchar_t), name);

    return 2;
  }
#include "../src/scripting/event_talk_services.inl"

  void finish(bool accepted) {
    auto next = std::move(native_ui_session.frame().after_close);
    native_ui_session.frames.pop_back();
    if (next)
      next(accepted);
  }
}

void event_talk() {
  std::uint16_t lines[]{9051, 5014, 3, 5014, 65535, 2, L'하', L'나',
                        9051, 5014, 1, 9051, 65535, 1, L'둘'};
  auto play = [&] { return invoke_event_talk_service(Operation::PlayEventTalk, 2 | (24 << 16), lines, sizeof(lines)); };
  script_callback_event = Event::PlayerReady;
  check(play() == static_cast<int>(Status::InvalidBinding) && shown.empty());
  script_callback_event = Event::ChronicleEventRun;
  check(play() == 0 && shown.size() == 1 && shown.back().first == L"문관");
  check(play() == static_cast<int>(Status::InvalidBinding)); // the layout is still being constructed
  lines[14] = L'셋'; // queued pages own their input after the call returns
  finish(true);
  check(shown.size() == 2 && shown.back().first == L"장비" && shown.back().second == L"둘");
  finish(true);
  check(native_ui_session.frames.empty());

  native_ui_session.frames.emplace_back();
  script_callback_event = Event::Closing;
  check(play() == 0 && shown.size() == 2);
  finish(true);
  check(shown.size() == 3);
  finish(false);
  check(shown.size() == 3 && native_ui_session.frames.empty());

  script_callback_event = Event::Resume;
  check(play() == 0);
  ++game_publication.epoch;
  finish(true);
  check(shown.size() == 4 && native_ui_session.frames.empty());
}
