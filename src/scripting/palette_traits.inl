// 왼쪽은 기재 탐색, 오른쪽은 선택한 한 기재의 임시 편집값이다.
void trait_page(float body,float scale) {
  const auto query=palette_fold(palette.query+palette.composition);
  const PaletteItem *header=nullptr,*title=nullptr,*grade=nullptr,*voice=nullptr;
  std::array<const PaletteItem*,6> slots{};
  std::vector<const PaletteItem*> catalog, effects, files, preview;
  const PaletteItem *storage=nullptr,*bundle=nullptr;
  std::array<const PaletteItem*,3> options{};
  bool confirm=false;
  int active=0;

  for (auto &item : palette_list.items) {
    if (item.owner!=standalone_editor || item.source!=editor_pages[1]) continue;
    if (item.action==2) header=&item;
    else if (item.action==4) title=&item;
    else if (item.action==7) grade=&item;
    else if (item.action==8) voice=&item;
    else if (item.action==10) storage=&item;
    else if (item.action==13) bundle=&item;
    else if (item.action==18) options[0]=&item;
    else if (item.action==19) options[1]=&item;
    else if (item.action==23) options[2]=&item;
    else if (item.action==21) confirm=true;
    else if (item.action>=10000 && item.choices.front()==L"미리 보기") files.push_back(&item);
    else if (item.action>=500 && item.action<754) preview.push_back(&item);
    else if (item.action>=100 && item.action<106) slots[item.action-100]=&item;
    else if (item.action>=2000) effects.push_back(&item);
    else if (item.action>=1000) {
      if (item.choices.front()==L"선택") active=item.action;
      if (palette_matches(item,query) || std::to_wstring(item.action-1000)==query)
        catalog.push_back(&item);
    }
  }

  auto send=[](int action,int value=0) {
    palette_list.pending.push_back({standalone_editor,action,value});
  };

  const bool detail=options[1] && options[1]->current;
  const bool dirty=title && title->choices.front()==L"저장";
  const bool blocked=dirty || (storage && storage->choices.front()!=L"0");
  ImGui::BeginChild("trait_names",{(detail ? 244 : 188)*scale,body},ImGuiChildFlags_Borders);
  ImGui::TextColored(cyan,"기재 목록    %d",static_cast<int>(catalog.size()));

  if (options[0]) {
    ImGui::SameLine();
    if (ImGui::SmallButton("설정")) ImGui::OpenPopup("trait_options");
    if (ImGui::BeginPopup("trait_options")) {
      for (auto *option : options) {
        bool on=option->current!=0;
        ImGui::BeginDisabled(bundle || confirm || (option->action==18 && blocked));
        if (ImGui::Checkbox(label(option->name).c_str(),&on)) send(option->action,on);
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",label(option->description).c_str());
      }

      ImGui::EndPopup();
    }
  }

  ImGui::Separator();
  ImGui::BeginChild("names",{0,-(storage ? 120 : 42)*scale});

  for (auto *row : catalog) {
    ImGui::PushID(row->action);
    const auto text=std::to_string(row->action-1000)+"   "+label(row->name);
    if (ImGui::Selectable(text.c_str(),active==row->action,0,{0,28*scale}) && !bundle) send(row->action);
    if (detail && !row->description.empty()) {
      ImGui::PushStyleColor(ImGuiCol_Text,gray);
      ImGui::TextWrapped("%s",label(row->description).c_str());
      ImGui::PopStyleColor();
      ImGui::Separator();
    } else if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",label(row->description).c_str());

    ImGui::PopID();
  }

  if (!query.empty() && catalog.empty()) ImGui::TextDisabled("검색 결과 없음");
  ImGui::EndChild();
  ImGui::BeginDisabled(bundle || confirm || !title);
  if (storage && ImGui::Button("별도 파일 저장",{-1,0})) send(12);
  if (storage && ImGui::IsItemHovered()) ImGui::SetTooltip("현재 편집값과 임시 저장분을 모두 포함합니다.");

  ImGui::BeginDisabled(blocked);
  if (storage && ImGui::Button("묶음 불러오기",{-1,0})) send(13);
  if (ImGui::Button("원작 기재 복구",{-1,0})) send(20);
  ImGui::EndDisabled();
  ImGui::EndDisabled();
  ImGui::EndChild();
  ImGui::SameLine();
  ImGui::BeginChild("trait_form",{0,body},ImGuiChildFlags_Borders);

  if (!title || !grade || !voice) {
    ImGui::TextWrapped("%s",header ? label(header->name).c_str() : "기재를 불러오고 있습니다.");
    if (ImGui::Button("다시 읽기")) send(2);
  } else if (bundle) {
    ImGui::TextColored(cyan,"%s",label(bundle->name).c_str());
    if (ImGui::Button("취소")) send(16);
    if (!preview.empty()) {
      ImGui::SameLine();
      if (ImGui::Button("묶음 적용")) send(15);
      ImGui::TextWrapped("%d개 기재를 교체합니다. 기존 파일은 백업하고 별도 스크립트는 유지합니다.",
          int(preview.size()));
    } else {
      ImGui::TextWrapped("편집기 폴더의 trait-bundles 안에 저장한 파일을 선택하세요.");
    }

    ImGui::TextWrapped("%s",header ? label(header->name).c_str() : "");
    ImGui::Separator();

    for (auto *file : files) {
      ImGui::PushID(file->action);
      if (ImGui::Selectable(label(file->name).c_str())) send(14,file->action-10000);
      ImGui::PopID();
    }

    for (auto *row : preview) {
      ImGui::TextColored(lime,"%s",label(row->name).c_str());
      ImGui::TextWrapped("%s",label(row->description).c_str());
      ImGui::Separator();
    }
  } else if (confirm) {
    ImGui::TextColored(purple,"원작 기재 복구");
    ImGui::TextWrapped("원작 기재 72개의 편집값을 지웁니다. 추가 기재는 유지합니다.");
    if (ImGui::Button("취소")) send(22);
    ImGui::SameLine();
    if (ImGui::Button("복구 확정")) send(21);
  } else {
    ImGui::PushID(active);
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(lime,"%s",label(title->name).c_str());
    ImGui::SameLine();

    if (storage && dirty) {
      if (ImGui::Button("임시 저장")) send(10);
    } else if (storage && storage->current) {
      if (ImGui::Button("이어서 편집")) send(11);
      ImGui::SameLine();
      if (ImGui::Button("임시 삭제")) send(17);
    } else {
      ImGui::TextColored(gray,"%s",dirty ? "저장 전" : "편집");
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(!dirty);
    if (ImGui::Button("취소")) send(6);
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button,ImVec4{.20f,.39f,.32f,1});
    if (ImGui::Button("기재 저장")) send(4);

    ImGui::PopStyleColor();
    ImGui::EndDisabled();
    if (storage && !dirty && !storage->current) {
      ImGui::SameLine();
      if (ImGui::Button("게임값 읽기")) send(24);
      if (ImGui::IsItemHovered())
          ImGui::SetTooltip("현재 게임의 등급·음성·효과를 임시로 읽습니다. 별도 스크립트 칸은 유지합니다.");
    }

    ImGui::TextWrapped("%s",header ? label(header->name).c_str() : "");
    ImGui::Separator();
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(gray,"등급");

    for (int k=0;k<3;k++) {
      ImGui::SameLine();
      if (grade->current==k) {
        ImGui::PushStyleColor(ImGuiCol_Button,cyan);
        ImGui::PushStyleColor(ImGuiCol_Text,dark);
      }

      if (ImGui::Button(label(grade->choices[k]).c_str(),{66*scale,0}) && grade->current!=k) send(7,k);
      if (grade->current==k) ImGui::PopStyleColor(2);
    }

    ImGui::SameLine();
    ImGui::TextColored(gray,"발동 음성");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1);

    if (ImGui::BeginCombo("##voice",label(voice->name).c_str())) {
      for (int v=0;v<static_cast<int>(voice->choices.size());v++)
        if (ImGui::Selectable(label(voice->choices[v]).c_str())) send(8,v);
      ImGui::EndCombo();
    }

    ImGui::BeginChild("description",{0,67*scale});
    ImGui::TextWrapped("%s",label(title->description).c_str());
    ImGui::EndChild();
    const float width=ImGui::GetContentRegionAvail().x;
    const float number=std::min(130*scale,width*.212f);
    const float effect=width-2*number;
    ImGui::TextColored(cyan,"효과");
    ImGui::SameLine(effect+10*scale);
    ImGui::TextColored(cyan,"값");
    ImGui::SameLine(effect+number+10*scale);
    ImGui::TextColored(cyan,"매개변수");

    for (int i=0;i<6;i++) {
      const auto &item=*slots[i];
      ImGui::PushID(i);
      ImGui::Separator();
      ImGui::AlignTextToFramePadding();
      const ImVec4 colors[]{gray,cyan,lime,purple,{1,.74f,.26f,1},{1,.43f,.45f,1}};
      const int tint=item.choices.size()>3 ? int(std::wcstol(item.choices[3].c_str(),nullptr,10)) : 0;

      if (item.choices.size()>3 && item.choices[2]!=L"0") {
        if (ImGui::ColorButton("##tint",colors[tint],ImGuiColorEditFlags_NoTooltip,{17*scale,17*scale}))
          ImGui::OpenPopup("effect_color");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("효과 색상 · 같은 종류에 공통으로 적용");
        if (ImGui::BeginPopup("effect_color")) {
          ImGui::TextUnformatted("효과 색상");
          for (int k=0;k<6;++k) {
            if (k) ImGui::SameLine();
            ImGui::PushID(k);
            if (ImGui::ColorButton("##choice",colors[k],ImGuiColorEditFlags_NoTooltip)) {
              send(60+i,k);
              ImGui::CloseCurrentPopup();
            }

            ImGui::PopID();
          }

          ImGui::EndPopup();
        }
      } else ImGui::TextColored(gray,"%d",i+1);

      ImGui::SameLine();
      if (item.choices.size()==1) {
        ImGui::TextColored(purple,"스크립트 효과   ·   유지");
      } else {
        int type=static_cast<int>(std::wcstol(item.choices[2].c_str(),nullptr,10));
        ImGui::SetNextItemWidth(effect-35*scale);
        if (ImGui::BeginCombo("##effect",label(item.name).c_str(),ImGuiComboFlags_HeightLarge)) {
          if (ImGui::Selectable("효과 비우기",!type)) send(30+i);
          for (auto *option : effects) {
            int id=option->action-2000;
            ImGui::PushID(id);
            if (ImGui::Selectable(label(option->name).c_str(),id==type)) send(30+i,id);
            if (type==id) ImGui::SetItemDefaultFocus();
            ImGui::PopID();
          }

          ImGui::EndCombo();
        }

        ImGui::BeginDisabled(!type);
        for (int field=0;field<2;++field) {
          ImGui::PushID(field);
          ImGui::SameLine(effect+field*number+10*scale);
          const int original=static_cast<int>(std::wcstol(item.choices[field].c_str(),nullptr,10));
          int value=original;
          const float key=25*scale;
          if (ImGui::Button("-",{key,0})) --value;

          ImGui::SameLine(0,1);
          ImGui::SetNextItemWidth(number-2*key-12*scale);
          if (ImGui::DragInt("##value",&value,1,0,65535,"%d",ImGuiSliderFlags_NoInput))
            value=std::clamp(value,0,65535);
          ImGui::SameLine(0,1);
          if (ImGui::Button("+",{key,0})) ++value;
          if (original!=value) send(40+field*10+i,std::clamp(value,0,65535));
          ImGui::PopID();
        }

        ImGui::EndDisabled();
      }

      ImGui::Indent(25*scale);
      ImGui::TextColored(colors[tint],"%s",label(item.description).c_str());
      if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",label(item.description).c_str());
      ImGui::Unindent(25*scale);
      ImGui::PopID();
    }

    ImGui::PopID();
  }

  ImGui::EndChild();
}
