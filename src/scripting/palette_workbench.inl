// 그리기 중에는 팔레트가 보관한 목록만 사용한다. 적용은 다음 게임 틱이 맡는다.
namespace palette_workbench {
constexpr ImVec4 lime{0.65f,0.89f,0.37f,1}, cyan{0.40f,0.84f,0.79f,1}, blue{0.46f,0.79f,0.97f,1};
constexpr ImVec4 gray{0.69f,0.70f,0.74f,1}, purple{0.78f,0.57f,0.96f,1}, dark{0.10f,0.10f,0.11f,1};

std::string label(std::wstring_view value) {
  if (value.empty())
    return {};
  std::string result(value.size() * 3, '\0');
  result.resize(WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
                                    result.data(), static_cast<int>(result.size()), nullptr, nullptr));
  return result;
}

void theme(float scale) {
  auto &style = ImGui::GetStyle();
  style = ImGuiStyle{};
  style.WindowPadding = {14,12};
  style.FramePadding = {10,6};
  style.ItemSpacing = {8,6};
  style.WindowRounding = 3;
  style.FrameRounding = 2;
  style.ScrollbarSize = 10;
  style.WindowTitleAlign = {0.04f,0.5f};
  style.ScaleAllSizes(scale);
  auto *colors = style.Colors;
  colors[ImGuiCol_WindowBg] = dark;
  colors[ImGuiCol_ChildBg] = {0.13f,0.13f,0.14f,1};
  colors[ImGuiCol_TitleBg] = colors[ImGuiCol_TitleBgActive] = {0.09f,0.09f,0.10f,1};
  colors[ImGuiCol_Border] = {0.27f,0.28f,0.30f,1};
  colors[ImGuiCol_Button] = {0.23f,0.23f,0.25f,1};
  colors[ImGuiCol_ButtonHovered] = colors[ImGuiCol_HeaderHovered] = {0.27f,0.31f,0.36f,1};
  colors[ImGuiCol_ButtonActive] = colors[ImGuiCol_Header] = {0.25f,0.33f,0.40f,1};
  colors[ImGuiCol_HeaderActive] = {0.30f,0.37f,0.42f,1};
  colors[ImGuiCol_Separator] = colors[ImGuiCol_Border];
  colors[ImGuiCol_ScrollbarGrab] = {0.38f,0.38f,0.41f,1};
  ImGui::GetIO().FontGlobalScale = 0.64f * scale;
}

// 설정창에는 별도 확인 단계를 두지 않는다. 게임 틱으로 보내는 대기열만 공유한다.
void choose(int index, PaletteItem &item, int value) {
  drop_palette_drafts();
  palette_list.selected = index;
  item.draft = value;
  commit_palette_locked();
}

void control(int index, PaletteItem &item, float width, float scale) {
  const int count = static_cast<int>(item.choices.size());
  const int active = item.draft < 0 ? item.current : item.draft;
  const float height = 32*scale;
  if (count == 1 && item.owner == standalone_editor) {
    if (ImGui::Button(label(item.choices[0]).c_str(),{width,height})) choose(index,item,0);
    return;
  }
  if (count == 1) {
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(gray,"%s",label(item.choices[0]).c_str());
    return;
  }
  if (count == 2 && (item.choices[0] == L"끔" || item.choices[0] == L"꺼짐" || item.choices[0] == L"끄기")) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX()+width-106*scale);
    const auto pos = ImGui::GetCursorScreenPos();
    const bool on = active == 1;
    if (ImGui::InvisibleButton("##toggle",{106*scale,height}))
      choose(index,item,on ? 0 : 1);
    auto *draw = ImGui::GetWindowDrawList();
    const auto color = ImGui::GetColorU32(on ? lime : gray);
    draw->AddText({pos.x,pos.y+(height-ImGui::GetFontSize())/2},color,label(item.choices[active]).c_str());
    const float x = pos.x+52*scale, y=pos.y+height/2;
    draw->AddRectFilled({x,y-11*scale},{x+50*scale,y+11*scale},
                        on ? color : IM_COL32(79,81,89,255),12*scale);
    draw->AddCircleFilled({x+(on ? 39 : 11)*scale,y},8*scale,
                          ImGui::GetColorU32(on ? dark : ImVec4{1,1,1,1}));
    if (ImGui::IsItemHovered())
      ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
    return;
  }
  const float gap = 3*scale;
  const float each = (width - gap*(count-1))/count;
  if (count <= 3 && std::ranges::all_of(item.choices,[&](const auto &v) {
        return ImGui::CalcTextSize(label(v).c_str()).x + 10*scale < each;
      })) {
    const auto start = ImGui::GetCursorScreenPos();
    for (int k=0;k<count;++k) {
      ImGui::SetCursorScreenPos({start.x+k*(each+gap),start.y});
      ImGui::PushID(k);
      if (k == active) {
        ImGui::PushStyleColor(ImGuiCol_Button,cyan);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered,cyan);
        ImGui::PushStyleColor(ImGuiCol_Text,dark);
      }
      if (ImGui::Button(label(item.choices[k]).c_str(),{each,height}) && k != active)
        choose(index,item,k);
      if (k == active) ImGui::PopStyleColor(3);
      ImGui::PopID();
    }
    return;
  }
  ImGui::SetNextItemWidth(width);
  if (ImGui::BeginCombo("##choice",label(item.choices[active]).c_str())) {
    for (int k=0;k<count;++k) {
      ImGui::PushID(k);
      if (ImGui::Selectable(label(item.choices[k]).c_str(),k==active))
        choose(index,item,k);
      if (k == active) ImGui::SetItemDefaultFocus();
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
}

#include "palette_jewels.inl"
#include "palette_traits.inl"

void paint() {
  const auto size = ImGui::GetIO().DisplaySize;
  const float scale = std::clamp(std::min(size.x/1280.f,size.y/800.f),0.65f,2.45f);
  theme(scale);
  std::lock_guard guard(palette.text_lock);
  if (!palette.expanded) return;
  const float width = std::min(size.x*.96f,1190*scale), height = std::min(size.y*.94f,740*scale);
  ImGui::SetNextWindowPos({size.x/2,size.y/2}, ImGuiCond_Always,{.5f,.5f});
  ImGui::SetNextWindowSize({width,height});
  bool visible = true;
  ImGui::Begin("게임 기능 확장", &visible, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
               ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings);
  if (!visible) close_palette();
  const auto reset = [&](std::wstring_view group) {
    if (const int page = editor_page_id(group); page && palette.group!=group)
      palette_list.pending.push_back({standalone_editor,0,page});
    palette.group = group;
    only_tavern_pins = false;
    if (group == recent_group)
      for (auto &item : palette_list.items)
        item.shown_at = item.changed_at;
    palette.query.clear();
    palette.composition.clear();
    palette_list.selected = palette_list.scroll = 0;
    drop_palette_drafts();
    ++palette.text_version;
  };
  std::vector<std::wstring_view> groups;
  groups.reserve(palette_list.items.size());
  for (const auto &item : palette_list.items)
    if (item.owner != workbench_owner)
      groups.push_back(palette_group(item));
  const auto count_group = [&](std::wstring_view group) { return std::ranges::count(groups,group); };
  const bool searching = !palette.query.empty() || !palette.composition.empty();
  ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{0.16f,0.17f,0.18f,1});
  if (ImGui::Button("빠른 설정",{134*scale,0})) reset(quick_group);
  ImGui::SameLine();
  if (ImGui::Button("최근 사용",{118*scale,0})) reset(recent_group);
  ImGui::SameLine();
  const bool local = count_group(editor_pages[0]) != 0;
  const auto editors = local ? 3 : count_group(L"편집기");
  ImGui::PushStyleColor(ImGuiCol_Button,ImVec4{.33f,.24f,.43f,1});
  if (ImGui::Button(("편집기  "+std::to_string(editors)).c_str(),{132*scale,0})) reset(local ? editor_pages[0] : L"편집기");
  if (!editors && ImGui::IsItemHovered())
    ImGui::SetTooltip("현재 실행 가능한 편집창이 없습니다.");
  ImGui::PopStyleColor(2);
  ImGui::SameLine();
  const auto pos = ImGui::GetCursorScreenPos();
  const float search_width = ImGui::GetContentRegionAvail().x-84*scale;
  ImGui::InvisibleButton("##search",{search_width,ImGui::GetFrameHeight()});
  auto *draw = ImGui::GetWindowDrawList();
  draw->AddRectFilled(pos,{pos.x+search_width,pos.y+ImGui::GetFrameHeight()},IM_COL32(32,32,35,255),3);
  draw->PushClipRect(pos,{pos.x+search_width,pos.y+ImGui::GetFrameHeight()},true);
  draw->AddText({pos.x+10*scale,pos.y+6*scale},ImGui::GetColorU32(searching ? lime : gray),
                searching ? label(palette.query + palette.composition).c_str() :
                palette.group == tavern_pin_group ? "청부 검색    이름 · 초성 · 풍운 · 원작" : "전체 검색    이름이나 초성을 입력하세요");
  draw->PopClipRect();
  ImGui::SameLine();
  if (ImGui::Button("지우기",{-1,0})) reset(std::wstring(palette.group));
  ImGui::Separator();
  const float body = ImGui::GetContentRegionAvail().y-35*scale;
  ImGui::BeginChild("groups",{205*scale,body},ImGuiChildFlags_Borders);
  const auto category = [&](std::wstring_view title, std::initializer_list<std::wstring_view> names, ImVec4 color) {
    bool first = true;
    for (auto name : names) {
      if (name == tavern_pin_group) {
        if (!std::ranges::any_of(palette_list.items,[](const auto &item){return item.name == L"주점 청부 개수";})) continue;
      } else if (!count_group(name)) continue;
      if (first) {
        ImGui::Spacing();
        ImGui::TextColored(color,"%s",label(title).c_str());
        ImGui::Separator();
        first = false;
      }
      if (ImGui::Selectable(label(name).c_str(),!searching && palette.group == name,0,{0,26*scale}))
        reset(name);
    }
  };
  category(L"게임 설정",{L"내정과 생활",tavern_pin_group,L"무장과 교류",L"평정과 관직",L"전투와 포로",L"기재와 보주",L"연출 생략",L"표시와 음악"},cyan);
  category(L"편집기",{editor_pages[0],editor_pages[1],editor_pages[2]},purple);
  category(L"인공지능",{L"출진과 전략",L"배치와 보급",L"전장 전술",L"세부 수치"},lime);
  category(L"풍운",{L"도시와 사병",L"연구와 생산",L"기법 상한",L"비책"},purple);
  category(L"환경",{L"모드 관리"},gray);
  if (ImGui::Selectable("전체 항목", !searching && palette.group.empty(),0,{0,26*scale})) reset(L"");
  ImGui::EndChild();
  ImGui::SameLine();
  if (palette.group == editor_pages[0] || palette.group == editor_pages[1]) {
    const bool jewels = palette.group == editor_pages[0];
    if (jewels) jewel_page(body,scale);
    else trait_page(body,scale);
    ImGui::Separator();
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(gray,"%s",jewels ? "왼쪽 클릭   미개방 → 개방 → 강제 → 미개방     ·     오른쪽 클릭   선택" :
        "숫자를 끌어 조절   ·   효과를 바꾸면 값과 매개변수가 0으로 초기화됩니다.");
    ImGui::SameLine(width-130*scale);
    if (ImGui::Button("닫기",{112*scale,29*scale})) close_palette();
    ImGui::End();
    return;
  }
  const bool pins = palette.group == tavern_pin_group;
  const auto found = palette_filtered();
  auto &selected = palette_list.selected;
  selected=std::clamp(selected,0,std::max(0,static_cast<int>(found.size())-1));
  const bool editor_page = !searching && palette.group == L"편집기";
  const bool detail = width > 1050*scale && !editor_page;
  ImGui::BeginChild("middle",{detail ? -270*scale : 0,body},ImGuiChildFlags_Borders);
  if (pins) {
    const auto count = std::ranges::count_if(palette_list.items,[](const auto &item) {
      return item.owner == tavern_pin_owner && item.current;
    });
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(lime,"고정  %d / 10",static_cast<int>(count));
    ImGui::SameLine();
    if (ImGui::Button(only_tavern_pins ? "전체 청부 보기" : "고정만 보기")) {
      only_tavern_pins = !only_tavern_pins;
      selected = 0;
      drop_palette_drafts();
      ++palette.text_version;
    }
  } else ImGui::TextColored(lime,"%s    %d",searching ? "검색 결과" : palette.group.empty() ? "전체 항목" :
                     label(palette.group).c_str(),static_cast<int>(found.size()));
  ImGui::Separator();
  ImGui::BeginChild("rows",{0,0});
  if (found.empty())
    ImGui::TextWrapped("%s",searching ? "다른 이름이나 초성으로 검색해 보세요." :
      pins ? (only_tavern_pins ? "고정한 청부가 없습니다." : "게임을 불러오면 청부를 선택할 수 있습니다.") :
      editor_page ? "현재 실행 가능한 편집창이 없습니다. 통합치트 연결과 게임 진행 상태를 확인하세요." :
      "이 창에서 바꾼 설정과 실행한 편집기가 여기에 표시됩니다.");
  static unsigned version = 0;
  static std::uint64_t last_change = 0;
  const bool follow = version != palette.text_version && last_change == palette_list.change_count;
  if (follow && selected == 0) ImGui::SetScrollY(0);
  last_change = palette_list.change_count;
  version = palette.text_version;
  const int columns = editor_page && width > 900*scale ? 3 : 2;
  const float card = (ImGui::GetContentRegionAvail().x - (columns-1)*ImGui::GetStyle().ItemSpacing.x)/columns;
  for (int i=0;i<static_cast<int>(found.size());++i) {
    auto &item = palette_list.items[found[i]];
    ImGui::PushID(item.owner);
    ImGui::PushID(item.action);
    const bool editor = item.owner == cheat_palette::editor_owner;
    if (editor_page) {
      if (i%columns) ImGui::SameLine();
      const auto p=ImGui::GetCursorScreenPos();
      if (ImGui::Button("##launch",{card,77*scale})) choose(i,item,0);
      auto *list = ImGui::GetWindowDrawList();
      list->AddRectFilled(p,{p.x+card,p.y+3*scale},ImGui::GetColorU32(purple));
      list->AddText({p.x+10*scale,p.y+10*scale},ImGui::GetColorU32(purple),"편집창 열기  >");
      list->AddText(ImGui::GetFont(),ImGui::GetFontSize(),{p.x+10*scale,p.y+33*scale},
                    IM_COL32_WHITE,label(item.name).c_str(),nullptr,card-16*scale);
    } else {
      const auto p=ImGui::GetCursorScreenPos();
      const float avail=ImGui::GetContentRegionAvail().x;
      const float field=std::min(260*scale,avail*.44f), h=53*scale;
      if (ImGui::Selectable("##setting",i==selected,0,{avail-field-10*scale,h})) {
        drop_palette_drafts();
        selected=i;
        if (editor) choose(i,item,0);
      }
      auto *list=ImGui::GetWindowDrawList();
      list->PushClipRect(p,{p.x+avail-field-9*scale,p.y+h},true);
      list->AddText({p.x+7*scale,p.y+4*scale},IM_COL32_WHITE,label(item.name).c_str());
      list->AddText(ImGui::GetFont(),ImGui::GetFontSize()*.82f,{p.x+7*scale,p.y+29*scale},
                    ImGui::GetColorU32(item.source==L"통합치트" ? purple : cyan),label(item.source).c_str());
      list->PopClipRect();
      if (ImGui::IsItemHovered() && (!detail || item.name.size()>17))
        ImGui::SetTooltip("%s",label(item.name+L"\n"+item.description).c_str());
      ImGui::SameLine(0,10*scale);
      ImGui::SetCursorPosY(ImGui::GetCursorPosY()+9*scale);
      if (item.owner==standalone_editor && item.source==editor_pages[2] && item.action>=20000) {
        ImGui::TextColored(item.choices.front()==L"제외" ? gray : lime,"%s",label(item.choices.front()).c_str());
      } else if (editor) {
        if (ImGui::Button("열기",{field,32*scale})) choose(i,item,0);
      } else control(i,item,field,scale);
      ImGui::SetCursorScreenPos({p.x,p.y+h+2*scale});
      ImGui::Separator();
    }
    if (follow && selected == i && i > 0) ImGui::SetScrollHereY(.5f);
    ImGui::PopID();
    ImGui::PopID();
  }
  ImGui::EndChild();
  ImGui::EndChild();
  if (detail) {
    ImGui::SameLine();
    ImGui::BeginChild("detail",{0,body},ImGuiChildFlags_Borders);
    if (!found.empty()) {
      const auto &item=palette_list.items[found[selected]];
      ImGui::PushTextWrapPos();
      ImGui::TextColored(cyan,"%s",label(item.source).c_str());
      ImGui::PopTextWrapPos();
      ImGui::TextWrapped("%s",label(item.name).c_str());
      ImGui::Separator();
      if (!item.choices.empty()) {
        ImGui::TextColored(lime,"%s",label(item.choices[item.current]).c_str());
        ImGui::Spacing();
      }
      auto desc=std::wstring_view(item.description);
      if (desc.starts_with(L"【") && desc.contains(L'\n')) desc.remove_prefix(desc.find(L'\n')+1);
      ImGui::TextWrapped("%s",desc.empty() ? "통합치트에서 처리합니다." : label(desc).c_str());
      if (follow) ImGui::SetScrollY(0);
    }
    ImGui::EndChild();
  }
  ImGui::Separator();
  const float close_x = ImGui::GetCursorPosX()+ImGui::GetContentRegionAvail().x-112*scale;
  ImGui::AlignTextToFramePadding();
  ImGui::TextColored(gray,"%s",editor_page ? "편집기를 선택하면 이 창을 닫고 해당 편집기를 엽니다." :
    "단추로 바로 변경    ·    이름을 누르면 설명 보기");
  ImGui::SameLine(close_x);
  if (ImGui::Button("닫기",{112*scale,29*scale})) close_palette();
  ImGui::End();
}
} // namespace palette_workbench
