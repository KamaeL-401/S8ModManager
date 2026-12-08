#pragma once
#include <cstdint>
#include <iosfwd>
#include <vector>

namespace s8::pungun::cities {
  // 자율 여행 장수 한 명의 왕복 여정. 진척은 0..1000 가는 길, 1000..2000 돌아오는 길.
  // 지도가 닫혀 도시 화면에 있는 동안에도 실제 시간으로 진척을 더한다.
  struct TravelPlan {
    int officer{}, home{}, goal{}, month{}, progress{};
  };
  using TravelPlans = std::vector<TravelPlan>;
  TravelPlans travel_plan_snapshot();
  void restore_travel_plans(TravelPlans);
  void write_travel_plans(std::ostream &, const TravelPlans &);
  void read_travel_plans(std::istream &);
} // namespace s8::pungun::cities
