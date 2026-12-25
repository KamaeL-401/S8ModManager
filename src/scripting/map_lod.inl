// 원작 정점은 공유하고 재질별로 인덱스만 추가한다. 준비가 끝나면 그리기 인수만 바뀐다.
struct MapLod {
  struct Range { UINT first,count; };
  using Levels=std::array<Range,5>;
  struct Binding { UINT slot; Levels levels; };
  std::vector<Binding> draws;
  UINT grade{}, width{}, band{};

  void select(float scale,std::vector<std::array<UINT,5>>& args) {
    constexpr UINT steps[4][4]={{2,3,4,4},{1,2,3,4},{0,1,2,3},{0,0,1,3}};
    constexpr float thresholds[]={120,60,30};
    const float pixels=.5f*width*scale;
    while(band<3 && pixels<thresholds[band]*.95f)++band;
    while(band && pixels>thresholds[band-1]*1.05f)--band;

    const UINT level=steps[grade][band];
    for(const auto &draw:draws) {
      auto &arg=args[draw.slot];
      const auto range=draw.levels[level];
      arg[0]=range.count;
      arg[2]=range.first;
    }
  }

  template<class T>
  static Levels build(const void *vertices,UINT first,UINT count,std::vector<T>& ib) {
    Levels levels;
    levels.fill({first,count});
    if(count<96 || count%3)return levels;

    const auto src=ib.data()+first;
    const auto [lo,hi]=std::minmax_element(src,src+count);
    const UINT base=*lo,n=*hi-base+1;
    const auto data=static_cast<const std::byte*>(vertices)+24ull*base;

    // 계절별 색상과 장치에 의존하지 않는 결과만 보관한다. 원본 내용이 다르면 새로 만든다.
    struct Entry {
      std::uint64_t key;
      UINT count,n;
      std::array<std::vector<T>,4> reduced;
    };

    static std::mutex mutex;
    static std::vector<Entry> cache;
    static size_t bytes{};
    std::uint64_t key=14695981039346656037ull;

    auto hash=[&](const void *p,size_t length) {
      const auto *bytesIn=static_cast<const unsigned char*>(p);
      for(size_t i=0;i<length;++i)key=(key^bytesIn[i])*1099511628211ull;
    };

    hash(data,24ull*n);
    hash(src,sizeof(T)*count);
    std::scoped_lock guard(mutex);

    auto append=[&](const Entry &entry) {
      for(UINT j=0;j<4;++j) {
        const auto &indices=entry.reduced[j];
        levels[j+1]=levels[j];
        if(indices.empty())continue;

        levels[j+1]={static_cast<UINT>(ib.size()),static_cast<UINT>(indices.size())};
        ib.insert(ib.end(),indices.begin(),indices.end());
      }
    };

    for(const auto &entry:cache) {
      if(entry.key!=key || entry.count!=count || entry.n!=n)continue;
      append(entry);
      return levels;
    }

    Entry entry{key,count,n,{}};
    std::vector<UINT> original(count),result(count);
    for(UINT i=0;i<count;++i)original[i]=src[i]-base;
    struct Point { float xyz[3],attr[5]; };
    std::vector<Point> points(n);

    for(UINT i=0;i<n;++i) {
      auto &p=points[i];
      const auto v=data+24ull*i;
      std::memcpy(p.xyz,v,12);
      std::memcpy(p.attr,v+16,8);
      for(int k=0;k<3;++k)p.attr[2+k]=std::to_integer<std::int8_t>(v[12+k])/127.f;
    }

    constexpr float weights[]={.08f,.08f,.025f,.025f,.025f};
    constexpr float ratios[]={.50f,.20f,.07f,.02f},errors[]={.008f,.025f,.06f,.12f};
    size_t previous=count;
    size_t size=sizeof(Entry);

    for(UINT j=0;j<4;++j) {
      const UINT target=3*std::max(12u,UINT(count/3*ratios[j]));
      if(target>=previous)continue;

      const size_t written=meshopt_simplifyWithAttributes(result.data(),original.data(),previous,
        points[0].xyz,n,sizeof(Point),points[0].attr,sizeof(Point),weights,5,nullptr,target,errors[j],
        meshopt_SimplifyPermissive,nullptr);
      if(written<36 || written>=previous)continue;

      auto &indices=entry.reduced[j];
      indices.resize(written);
      for(size_t i=0;i<written;++i)indices[i]=static_cast<T>(result[i]+base);
      std::copy_n(result.begin(),written,original.begin());
      previous=written;
      size+=sizeof(T)*written;
    }

    append(entry);
    constexpr size_t limit=16*1024*1024;
    if(size<=limit) {
      if(bytes+size>limit) {
        cache.clear();
        bytes=0;
      }

      bytes+=size;
      cache.push_back(std::move(entry));
    }

    return levels;
  }
};

