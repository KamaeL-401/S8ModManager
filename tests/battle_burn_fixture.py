"""Run in an x64 MSVC developer prompt. PK objects and callbacks are doubles."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
svc = (root / 'src/scripting/battle_stat_services.inl').read_text(encoding='utf8')
decl = svc[svc.index('struct TacticLogUnit {'):svc.index('thread_local std::wstring tactic_log_statuses')]
body = svc[svc.index('std::uint64_t apply_unit_burn('):svc.index('std::uint64_t battle_stat(void **context')]
body = body.replace('native_ui_module+0x1E27D60', '&status4')
source = decl + r"""
bool fire, gone;
int calls;
constexpr std::uintptr_t native_ui_module=0;
std::atomic_bool battle_stat_watched;
struct BattleActivations { void show() {} };
BattleActivations *burn_activations;
std::vector<TacticLogUnit> units;
auto battle_log_units(void *) { return units; }
void *battle_log_collection(void *u) { return u; }
bool status4(void *,std::uint8_t id) { assert(id==4); return fire; }
template<class T> T &native_field(void *p,int off) {
  return *reinterpret_cast<T *>(static_cast<std::byte *>(p)+off);
}
int battle_log_terrain(void *tile) { return native_field<int>(tile,0x10); }
namespace battle_journal {
bool logging=true;
bool enabled() { return logging; }
std::wstring line;
template<class F> void record(const wchar_t *kind,F fn) {
  assert(std::wstring(kind)==L"burn_tick");
  std::wostringstream out; fn(out); line=out.str();
}
}
std::uint64_t resolve(void *,void *) {
  ++calls;
  if (gone) units.clear();
  else if (fire || native_field<int>(native_field<std::byte *>(units[0].unit,8),0x60))
    units[0].soldiers-=100;
  return 7;
}
struct { decltype(&resolve) original=&resolve; } burn_unit_hook;
""" + body + r"""
int main() {
  alignas(16) std::byte u[32]{}, model[640]{}, tile[128]{};
  native_field<std::uintptr_t>(u,0)=0x2718188;
  native_field<std::byte *>(u,8)=model;
  native_field<void *>(model,0x40)=tile;
  native_field<void *>(tile,0x18)=u;
  auto run=[&](int terrain,bool raw,bool status) {
    units={{u,300,60,12,1,13,7,model,terrain}};
    native_field<int>(tile,0x10)=terrain;
    native_field<unsigned char>(tile,0x38)=raw;
    native_field<int>(model,0x60)=raw;
    fire=status; calls=0; battle_journal::line.clear();
    assert(apply_unit_burn(nullptr,u)==7 && calls==1 && !burn_activations);
    return battle_journal::line;
  };
  assert(run(16,false,false).empty());
  auto crossing=run(16,true,false);
  assert(crossing.contains(L"ground=1 unit_fire=0 ship=0") && crossing.contains(L"loss=100"));
  battle_stat_watched=true;
  for (int water:{11,12}) {
    auto ship=run(water,true,true);
    assert(ship.contains(L"ground=0 unit_fire=1 ship=1") && ship.contains(L"loss=100"));
  }
  assert(run(2,false,true).contains(L"ground=0 unit_fire=1 ship=0"));
  gone=true;
  auto missing=run(2,true,true);
  assert(missing.contains(L"observed=0") && !missing.contains(L"loss="));
  battle_journal::logging=false;
  assert(run(2,true,false).empty());
  std::puts("burn resolution OK");
}
"""

with tempfile.TemporaryDirectory() as cwd:
    headers = ("atomic", "cassert", "cstddef", "cstdint", "cstdio", "sstream", "utility", "vector", "algorithm")
    code = "".join(f"#include <{h}>\n" for h in headers) + source
    Path(cwd, "burn.cpp").write_text(code, encoding="utf-8")
    subprocess.run(["cl", "/nologo", "/EHsc", "/W4", "/utf-8", "/std:c++latest", "/O2",
                    "burn.cpp"], cwd=cwd, check=True)
    subprocess.run([str(Path(cwd, "burn.exe"))], cwd=cwd, check=True)
