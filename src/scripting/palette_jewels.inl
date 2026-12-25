// 보주 화면은 풍운의 검색창과 탐색 영역을 그대로 쓰고 가운데만 계통도로 그린다.
#include "palette_jewel_layout.inl"

void jewel_page(float body, float scale) {
  static int branch = 0, focus = 2;
  constexpr const char *names[]{"공통","재야","두령","일반","군사","태수","도독","군주","악한","무인","문인"};
  constexpr ImU32 gold = IM_COL32(255,195,74,255), red = IM_COL32(255,101,106,255);
  const auto query = palette_fold(palette.query + palette.composition);
  const PaletteItem *header = nullptr;
  std::array<const PaletteItem *,512> gems{};
  int changed = 0;

  for (const auto &item : palette_list.items) {
    if (item.owner != standalone_editor || item.source != editor_pages[0]) continue;
    if (item.action == 1) header = &item;
    if (item.action >= 100 && item.action < 612) {
      gems[item.action-100] = &item;
      if (item.description == L"변경됨") ++changed;
    }
  }

  auto send = [](int action, int value = 0) {
    palette_list.pending.push_back({standalone_editor,action,value});
  };

  if (!header || !gems[2]) {
    ImGui::BeginChild("jewel_status",{0,body},ImGuiChildFlags_Borders);
    ImGui::TextWrapped("%s",header ? label(header->name).c_str() : "보주 정보를 읽고 있습니다.");
    if (ImGui::Button("다시 읽기")) send(1);
    ImGui::EndChild();

    return;
  }

  std::array<int,11> hits{};
  for (auto &p : gem_points)
    if (gems[p.id] && (query.empty() || palette_matches(*gems[p.id],query))) ++hits[p.branch];
  static std::wstring previous;
  if (previous != query && !query.empty()) {
    for (auto &p : gem_points)
      if (gems[p.id] && palette_matches(*gems[p.id],query)) {
        branch = p.branch;
        focus = p.id;
        break;
      }
  }

  previous = query;
  ImGui::BeginChild("branches",{112*scale,body},ImGuiChildFlags_Borders);
  ImGui::TextColored(cyan,"계통");
  ImGui::Separator();

  for (int b=0;b<11;++b) {
    ImGui::PushID(b);
    if (!hits[b]) ImGui::PushStyleColor(ImGuiCol_Text,gray);
    const auto title = std::string(names[b]) + "  " + std::to_string(hits[b]);
    if (ImGui::Selectable(title.c_str(),b==branch,0,{0,35*scale})) {
      branch = b;
      focus = 0;
    }

    if (!hits[b]) ImGui::PopStyleColor();
    ImGui::PopID();
  }

  ImGui::EndChild();
  ImGui::SameLine();
  const float panel = std::min(260*scale,ImGui::GetContentRegionAvail().x*.36f);
  ImGui::BeginChild("jewels",{-panel,body},ImGuiChildFlags_Borders,ImGuiWindowFlags_NoScrollbar);
  ImGui::TextColored(lime,"%s 계통    ·    %s",names[branch],label(header->name).c_str());
  ImGui::Separator();
  auto top = ImGui::GetCursorScreenPos();
  const auto room = ImGui::GetContentRegionAvail();
  const float side = std::min(room.x,room.y);
  const float unit = side/1140.f;

  const auto point = [&](float x,float y) {
    return ImVec2{top.x+room.x*.5f+(x-540)*unit,top.y+room.y*.5f+(y-540)*unit};
  };

  auto *draw = ImGui::GetWindowDrawList();
  draw->AddRectFilled(top,{top.x+room.x,top.y+room.y},IM_COL32(26,27,30,255));
  auto &renderer = *static_cast<palette_renderer::Renderer *>(ImGui::GetIO().UserData);
  auto &back = renderer.jewels.get(renderer.device.Get(),branch);
  auto &atlas = renderer.jewels.get(renderer.device.Get(),11);
  if (back.view)
    draw->AddImage(back.id(),point(-30,-30),point(1110,1110),{0,0},{1,1},IM_COL32(195,195,200,255));

  const auto sprite = [&](ImVec2 c, ImVec2 uv, float size) {
    const float half=size*unit*.5f;
    const float w=static_cast<float>(atlas.width), h=static_cast<float>(atlas.height);
    draw->AddImage(atlas.id(),{c.x-half,c.y-half},{c.x+half,c.y+half},
                   {(uv.x+.5f)/w,(uv.y+.5f)/h},{(uv.x+size-.5f)/w,(uv.y+size-.5f)/h});
  };

  constexpr ImVec2 frames[]{{797,396},{601,396},{699,396},{1628,390},{1938,392},
                             {1938,294},{1938,196},{1628,292},{1938,0},{1938,98}};
  constexpr ImVec2 cores[]{{1581,430},{1539,430},{1497,430},{676,554},{126,551},{84,551}};
  for (auto &e : gem_edges)
    if (e.branch==branch)
      draw->AddLine(point(e.ax,e.ay),point(e.bx,e.by),IM_COL32(135,152,160,255),3*scale);
  if (branch<8 && atlas.view) sprite(point(540,540),{344,404},40);
  else if (branch<8) {
    draw->AddCircleFilled(point(540,540),26*unit,ImGui::GetColorU32(cyan));
    draw->AddCircleFilled(point(540,540),13*unit,IM_COL32(29,40,48,255));
  }

  constexpr float diameter[]{40,64,82,84,102};
  const auto mouse = ImGui::GetMousePos();
  const bool inside = ImGui::IsWindowHovered();
  int hovered = 0;

  for (const auto &p : gem_points) {
    if (p.branch != branch || !gems[p.id]) continue;

    auto &item = *gems[p.id];
    const auto c = point(p.x,p.y);
    float r = std::clamp(diameter[p.icon%5]*.42f,25.f,38.f)*unit;
    bool hit = inside && std::hypot(c.x-mouse.x,c.y-mouse.y) < r+3*scale;
    if (!focus) focus = p.id;

    if (hit) {
      hovered = p.id;
      ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
      if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        focus = p.id;
        send(item.action,item.current==0 ? 1 : item.current==1 ? 3 : 0);
      }

      if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) focus = p.id;
    }

    if (atlas.view) {
      const int kind=p.icon%5;
      sprite(c,frames[kind+(item.current ? 5 : 0)],96);
      if (item.current)
        sprite(c,cores[(item.current>=2 ? 3 : 0)+(kind==0 ? 0 : kind<=2 ? 1 : 2)],40);
    } else {
      ImU32 color = item.current>=2 ? red : item.current ? gold : IM_COL32(97,111,130,255);
      draw->AddCircleFilled(c,r+2*scale,IM_COL32(12,14,17,255));
      draw->AddCircleFilled(c,r,color);
    }

    if (item.description == L"변경됨")
      draw->AddCircleFilled({c.x+r*.8f,c.y-r*.8f},4*scale,ImGui::GetColorU32(lime));
    if (!query.empty() && !palette_matches(item,query))
      draw->AddCircleFilled(c,r+scale,IM_COL32(25,26,30,185));
    else if (hit || focus==p.id || !query.empty())
      draw->AddCircle(c,r+4*scale,hit ? IM_COL32_WHITE : ImGui::GetColorU32(cyan),0,2*scale);
  }

  if (hovered) {
    auto &item = *gems[hovered];
    ImGui::SetTooltip("%s  ·  %s",label(item.name).c_str(),label(item.choices[item.current]).c_str());
  }

  ImGui::EndChild();
  ImGui::SameLine();
  ImGui::BeginChild("gem_detail",{0,body},ImGuiChildFlags_Borders);
  if (auto *item = gems[focus]) {
    ImGui::TextColored(cyan,"%s",label(item->name).c_str());
    ImGui::Text("%s   ·   %s",label(item->choices[item->current]).c_str(),label(item->description).c_str());
    ImGui::Separator();
    ImGui::TextColored(gray,"회색   미개방");
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(gold),"금색   개방");
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(red),"빨강   강제 적용");
    ImGui::TextColored(lime,"연두 점   변경한 보주");
    ImGui::Spacing();
    if (ImGui::Button("미개방")) send(item->action,0);

    ImGui::SameLine();
    if (ImGui::Button("개방")) send(item->action,1);
    ImGui::SameLine();
    if (ImGui::Button("강제")) send(item->action,3);
  }

  ImGui::Separator();
  constexpr const char *buttons[]{"개방","잠금","강제","강제 해제"};

  for (int scope : {branch+1,0}) {
    ImGui::PushID(scope);
    ImGui::TextColored(cyan,"%s",scope ? "현재 계통" : "보주 전체");

    for (int i=0;i<4;++i) {
      if (i%2) ImGui::SameLine();
      if (ImGui::Button(buttons[i],{(panel-36*scale)*.5f,31*scale})) send(10+i,scope);
    }

    ImGui::PopID();
  }

  ImGui::Separator();
  if (ImGui::Button("보조계통 전체 강제",{-1,0})) send(14);
  if (ImGui::IsItemHovered())
      ImGui::SetTooltip(
        "개방 상태를 직접 바꾸지 않고 보주 효과 185개를 강제합니다.\n게임에서 효과가 발동하면 해당 보주가 열릴 수 있습니다.");
  ImGui::TextColored(lime,"변경한 보주   %d개",changed);
  ImGui::BeginDisabled(!changed);
  ImGui::PushStyleColor(ImGuiCol_Button,ImVec4{.20f,.39f,.32f,1});
  if (ImGui::Button("변경 적용",{-1,34*scale})) send(4);

  ImGui::PopStyleColor();
  ImGui::EndDisabled();
  if (ImGui::Button("다시 읽기",{-1,0})) send(1);
  ImGui::EndChild();
}
