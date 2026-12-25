#pragma once
#include <cstdint>
#include <iosfwd>
#include <vector>

namespace s8::pungun::cities {
  // 자율 여행 장수 한 명의 왕복 여정. 진척은 0..1000 가는 길, 1000..2000 돌아오는 길.
  // 지도가 닫혀 도시 화면에 있는 동안에도 실제 시간으로 진척을 더한다.
  struct TravelPlan {
    int officer{}, home{}, goal{}, month{}, progress{};
    // 떠날 때 떼어 둔 평정 임무(+F8, 1~5)와 그때의 세력·신분·분기. 0 이면 떼어 둔 것이 없다.
    int duty{}, force{}, role{}, quarter{};
  };

  using TravelPlans = std::vector<TravelPlan>;
  TravelPlans travel_plan_snapshot();
  void restore_travel_plans(TravelPlans);
  void write_travel_plans(std::ostream &, const TravelPlans &);
  void read_travel_plans(std::istream &);

  // 이번 달 여정이 출발했고 아직 집에 돌아오지 않았다(0 < 진척 < 2000). 도시의 임무·출진·이동 후보에서 뺀다.
  bool travelling(int officer);

  // 달 넘김 처리(인공지능의 임무·출진 고르기 포함)는 날짜가 바뀐 뒤에 돈다. 그동안은 지난달에 못 마친 여정도 부재로 센다.
  // 시작은 달 처리의 첩보 정리 자리, 끝은 플레이어 도시 화면이 곡을 고를 때다.
  void begin_travel_month_turn();
  void end_travel_month_turn();
} // namespace s8::pungun::cities
