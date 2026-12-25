#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>

namespace s8::official_scene {
using Word = std::uint16_t;
using Byte = std::uint8_t;
constexpr int line_offset = 0x108, line_stride = 0x13c, max_lines = 5;
constexpr Word hero = 9051;

inline Word word(const Byte *p) {
  Word n;
  std::memcpy(&n,p,2);
  return n;
}

// SetOfficialScenes payload. Keep the packed game record to check the live object
// as well as the file: a different scenario may reuse the same event ID.
struct Record {
  Byte place, music, layout, reserved;
  std::array<Byte,1850> data;
  Word id() const { return word(data.data()+64); }
  Word slot() const { return word(data.data()); }
  const Byte *line(int i) const { return data.data()+280+314*i; }

  int first() const {
    for (int i=0;i<max_lines;++i) if (word(line(i))) return i;
    return max_lines;
  }

  bool valid() const {
    if (!slot() || slot()>100 || !id() || !place || place>65 || layout>15 || reserved ||
        !((music>=20 && music<=26) || music==33)) return false;
    for (int i=0;i<max_lines;++i) if (word(line(i))>5) return false;
    return true;
  }

  // 0x17104C0 widens the three sets of rows. Skip the runtime condition
  // flag and cooldown. PK can cap the title at 15 and spoken text at 64.
  bool matches(const Byte *obj) const {
    auto *raw=data.data();
    if (word(obj+8)!=slot() || std::memcmp(obj+0x86,raw+64,6) ||
        std::memcmp(obj+10,raw+2,30)) return false;

    for (int i=0;i<max_lines;++i) {
      auto *c=obj+0x90+24*i, *r=obj+0x734+20*i, *l=obj+line_offset+line_stride*i;
      auto *condition=raw+70+22*i, *result=raw+180+20*i, *speech=line(i);
      if (std::memcmp(c,condition,4) || std::memcmp(c+8,condition+4,16) ||
          word(r)!=word(result) || std::memcmp(r+4,result+2,16) ||
          word(l)!=word(speech) || std::memcmp(l+4,speech+2,8)) return false;

      for (int j=0;j<150;++j) {
        auto actual=word(l+12+2*j);
        if (j==64 && word(l)!=1 && !actual) break;
        if (actual!=word(speech+10+2*j)) return false;
        if (!actual) break;
      }
    }

    return true;
  }
};

static_assert(sizeof(Record)==1854);

inline bool text(std::vector<Word> &out,const Byte *src,int limit) {
  auto at=out.size();
  out.push_back(0);

  for(int i=0;i<limit;++i) {
    Word ch=word(src+i*2);
    if(!ch)break;
    out.push_back(ch);
  }

  out[at]=static_cast<Word>(out.size()-at-1);
  return out[at]!=0;
}

// Build one XL scene. A hidden speaker gets a caption without a portrait.
// Only the live resolver supplies identities. Preview IDs are never used.
template<class Resolve>
std::vector<Word> compose(const Record &record,Resolve resolve) {
  std::array<Word,max_lines> actors{};
  Word guest=0;

  for(int i=0;i<max_lines;++i) {
    auto *row=record.line(i);
    if(word(row)<2)continue;

    Word actor=resolve(i,word(row),word(row+2));
    if(!actor || (actor>5199 && actor!=hero))return {};

    actors[i]=actor;
    if(actor!=hero && !guest)guest=actor;
  }

  std::vector<Word> out{0xffff};
  if(!text(out,record.data.data()+2,30))return {};

  auto count=out.size();
  for(int i=0;i<max_lines;++i) {
    auto *row=record.line(i);
    if(!word(row))continue;

    Word who=actors[i],left=0,right=0,side=0;
    const bool lead=who==hero,reverse=(record.layout&8)!=0;
    if(!who || !(record.layout & (lead?1:2)))who=0;
    else if(record.layout&4)side=2;
    else {
      left=(record.layout&1)?hero:0;
      right=(record.layout&2)?(lead?guest:who):0;
      if(reverse)std::swap(left,right);
      side=lead!=reverse?1:3;
    }
    out.insert(out.end(),{left,right,side,who,0xffff});
    if(!text(out,row+10,150))return {};
  }

  if(out.size()==count)return {};

  return out;
}
} // namespace s8::official_scene
