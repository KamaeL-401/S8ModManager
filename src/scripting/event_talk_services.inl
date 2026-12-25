// Backwards-compatible PlayEventTalk payload. Render each line in a manager-owned
// message frame. The process-wide archive accessor is also used by the original
// game's message decoder and must never be replaced to serve private dialogue.
struct ModTalkPage {
  std::wstring speaker;
  std::wstring text;
};

struct ModTalkSequence {
  std::vector<ModTalkPage> pages;
  std::size_t next = 0;
  std::uint64_t epoch = 0;
};

std::optional<std::int64_t> invoke_world_service(Operation operation, std::uint64_t target, std::int64_t argument,
                                                 void *data, std::uint32_t bytes);

bool open_mod_talk_page(const std::shared_ptr<ModTalkSequence> &sequence) {
  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready || game_publication.epoch != sequence->epoch)
      return false;
  }

  const auto &page = sequence->pages[sequence->next++];
  const scripting::UiRow row{0, 110, L"", page.text.c_str()};
  scripting::DialogSpec spec{};

  // A negative owner is private to this native sequence. SDK dialog IDs are positive.
  spec.owner = -1;
  spec.kind = scripting::DialogKind::Message;
  spec.confirm_closes = 1;
  spec.title = page.speaker.c_str();
  spec.caption = L"";
  spec.rows = &row;
  spec.count = 1;
  show_native_dialog(NativeDialogStyle::Message, spec);

  if (sequence->next < sequence->pages.size()) {
    native_ui_session.frame().after_close = [sequence](bool accepted) {
      if (accepted)
        open_mod_talk_page(sequence);
    };
  }

  return true;
}

std::optional<std::int64_t> invoke_event_talk_service(Operation operation, std::uint64_t argument, const void *data,
                                                      std::size_t bytes) {
  if (operation != Operation::PlayEventTalk)
    return std::nullopt;
  if (!data || !bytes || bytes % sizeof(std::uint16_t) || argument >> 32)
    return static_cast<int>(Status::InvalidApi);

  // PlayerReady runs on the logic thread. Only the UI callbacks which own a
  // chronicle entry or a modal transition may start (or defer) this sequence.
  const bool closing = script_callback_event == Event::Closing;
  if ((!closing && script_callback_event != Event::ChronicleEventRun && script_callback_event != Event::Resume) ||
      !native_ui_active.load(std::memory_order_acquire) || native_ui_session.text_input_open ||
      (closing && (native_ui_session.frames.empty() || native_ui_session.frame().after_close)) ||
      (!closing && (native_ui_session.frames.size() >= 16 ||
                    (!native_ui_session.frames.empty() && !native_ui_session.frame().dialog))))
    return static_cast<int>(Status::InvalidBinding);

  auto sequence = std::make_shared<ModTalkSequence>();
  std::uint16_t protagonist = 0;

  {
    std::lock_guard lock(native_ui_mutex);
    if (!game_publication.ready)
      return static_cast<int>(Status::InvalidBinding);

    sequence->epoch = game_publication.epoch;
    protagonist = game_publication.protagonist_id;
  }

  const auto *words = static_cast<const std::uint16_t *>(data);
  const auto count = bytes / sizeof(std::uint16_t);

  for (std::size_t at = 0; at < count;) {
    if (count - at < 6 || sequence->pages.size() == 64)
      return static_cast<int>(Status::InvalidApi);

    const auto side = words[at + 2], speaker = words[at + 3], length = words[at + 5];
    if ((side != 1 && side != 3) || speaker != words[at + (side == 1 ? 0 : 1)] ||
        !length || length > 150 || count - at - 6 < length)
      return static_cast<int>(Status::InvalidApi);

    at += 6;
    std::wstring text(reinterpret_cast<const wchar_t *>(words + at), length);
    if (text.find(L'\0') != std::wstring::npos)
      return static_cast<int>(Status::InvalidApi);

    std::array<wchar_t, 128> name{};
    const auto result = invoke_world_service(Operation::ReadOfficerName, speaker == 9051 ? protagonist : speaker,
                                             sequence->epoch, name.data(), sizeof(name));
    if (!result || *result <= 0)
      return result && *result < 0 ? *result : static_cast<int>(Status::InvalidBinding);

    sequence->pages.push_back({name.data(), std::move(text)});
    at += length;
  }

  if (closing)
    native_ui_session.frame().after_close = [sequence](bool) { open_mod_talk_page(sequence); };
  else if (!open_mod_talk_page(sequence))
    return static_cast<int>(Status::StaleSession);
  return 0;
}
