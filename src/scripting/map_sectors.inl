// 외출 카메라 전용. 지형과 해안을 구역별로 압축한다.
struct MapSectors {
  struct Block {
    std::vector<std::byte> bytes;
    UINT vertexBytes{}, offset=UINT_MAX;
    bool needed{};
  };

  std::vector<Block> blocks;
  ComPtr<ID3D11Buffer> pool;
  UINT capacity{}, used{};

  static bool terrain(const Draw &d) { return d.material==0 || d.material==1; }

  // 화면 폭 160, 높이 90, 내려다보는 각 0.4 이상. 모든 회전과 이동을 덮는 상한을
  // 구한다. 방향을 180도 안에서 32등분하고 중심은 8칸 간격으로 올림한다.
  UINT budget(const std::vector<std::array<float,6>> &boxes) const {
    float low=FLT_MAX,high=-FLT_MAX;
    for(size_t i=0;i<blocks.size();++i) if(!blocks[i].bytes.empty()) {
      low=(std::min)(low,boxes[i][2]);
      high=(std::max)(high,boxes[i][5]);
    }

    const float depth=(45.f+(high-low)*.5f)/std::sin(.4f);
    // 가장 가까운 방향으로 돌릴 때 모서리가 움직이는 거리와 중심 반올림 오차.
    const float margin=std::hypot(80.f,depth)*.05f+4.1f;
    int peak=0;
    constexpr int pitch=320;
    std::vector<int> grid(pitch*pitch);

    for(int angle=0;angle<32;++angle) {
      std::fill(grid.begin(),grid.end(),0);
      const float c=std::cos(angle*.09817477f),s=std::sin(angle*.09817477f);

      for(size_t i=0;i<blocks.size();++i) {
        const int size=static_cast<int>(blocks[i].bytes.size());
        if(!size)continue;

        auto &b=boxes[i];
        const float x=(b[0]+b[3])*.5f,y=(b[1]+b[4])*.5f;
        const float w=(b[3]-b[0])*.5f,h=(b[4]-b[1])*.5f;
        const float a=c*x-s*y,r=s*x+c*y;
        const float u=80+margin+std::abs(c)*w+s*h,v=depth+margin+s*w+std::abs(c)*h;
        const auto cell=[](float n){return int(std::floor(n/8))+pitch/2;};
        const int l=cell(a-u),t=cell(r-v),right=cell(a+u)+1,bottom=cell(r+v)+1;
        if(l<0 || t<0 || right>=pitch || bottom>=pitch)return 0;

        grid[t*pitch+l]+=size;
        grid[t*pitch+right]-=size;
        grid[bottom*pitch+l]-=size;
        grid[bottom*pitch+right]+=size;
      }

      for(int y=0;y<pitch;++y) {
        int row=0;
        for(int x=0;x<pitch;++x) {
          const int k=y*pitch+x;
          row+=grid[k];
          grid[k]=row+(y?grid[k-pitch]:0);
          peak=(std::max)(peak,grid[k]);
        }
      }
    }

    return UINT(peak);
  }

  bool prepare(ID3D11Device *device,std::vector<Draw> &draws,
               const std::vector<std::array<float,6>> &bounds,
               const std::vector<std::vector<CityTrees::Batch>> &forests,
               const std::vector<std::array<float,12>> &trees,
               const std::byte *vertices,const std::byte *indices,UINT vertexCount,bool low) {
    blocks.resize(draws.size());
    auto boxes=bounds;
    std::vector<UINT> local(vertexCount,UINT_MAX),ids;
    std::vector<std::uint16_t> compact;
    UINT original=0,reduced=0;

    for(size_t i=0;i<draws.size();++i) {
      auto &d=draws[i];
      auto &block=blocks[i];
      if(terrain(d)) {
        ids.clear();
        compact.resize(d.count);

        for(UINT j=0;j<d.count;++j) {
          UINT k;
          std::memcpy(&k,indices+4ull*(d.index+j),4);
          if(k>=vertexCount-d.vertex)return false;

          k+=d.vertex;
          if(local[k]==UINT_MAX) {
            if(ids.size()>=65536)return false;
            local[k]=static_cast<UINT>(ids.size());
            ids.push_back(k);
          }

          compact[j]=static_cast<std::uint16_t>(local[k]);
        }

        if(low) {
          if(d.count%3)return false;

          original+=d.count;
          // 닫힌 부채꼴 안에서만 모서리를 접는다. 이웃을 잠가 한 삼각형의 두 점이
          // 동시에 이동하지 않게 하고, 구역 끝과 해안의 열린 변은 그대로 둔다.
          struct Fan {
            UINT count{},edge[8]{};
            bool locked{};
          };

          std::vector<Fan> fans(ids.size());
          std::vector<std::array<float,3>> pos(ids.size());
          for(size_t j=0;j<ids.size();++j)
            std::memcpy(pos[j].data(),vertices+24ull*ids[j],12);

          for(UINT axis:{0u,1u,0u}) {
            std::fill(fans.begin(),fans.end(),Fan{});
            for(UINT j=0;j<compact.size();++j) {
              auto &f=fans[compact[j]];
              if(f.count<8)f.edge[f.count++]=j;
              else f.locked=true;
            }

            for(UINT k=0;k<fans.size();++k) {
              auto &f=fans[k];
              if(f.locked || f.count<4)continue;

              const auto &p=pos[k];
              UINT target=k,opposite=k;
              auto neighbor=[&](UINT j,UINT step){return compact[j-j%3+(j+step)%3];};
              UINT open=0;

              for(UINT t=0;t<f.count;++t) {
                const auto a=neighbor(f.edge[t],1);
                open^=a^neighbor(f.edge[t],2);
                if(pos[a][1-axis]!=p[1-axis])continue;

                if(pos[a][axis]<p[axis])target=a;
                if(pos[a][axis]>p[axis])opposite=a;
              }

              if(open || target==k || opposite==k)continue;

              const auto &q=pos[target],&r=pos[opposite];
              const float span=r[axis]-q[axis];
              if(span>.81f || std::abs(q[2]+(r[2]-q[2])*(p[axis]-q[axis])/span-p[2])>.024f)continue;

              bool safe=true;
              for(UINT t=0;t<f.count;++t) {
                const auto a=neighbor(f.edge[t],1),b=neighbor(f.edge[t],2);
                bool paired=false;
                for(UINT u=0;u<f.count;++u)if(neighbor(f.edge[u],2)==a)paired=true;
                if(!paired){
                  safe=false;
                  break;
                }

                if(a==target || b==target)continue;

                auto area=[&](const auto &v) {
                  return (pos[a][0]-v[0])*(pos[b][1]-v[1])-(pos[b][0]-v[0])*(pos[a][1]-v[1]);
                };

                if(area(p)*area(q)<=0){
                  safe=false;
                  break;
                }
              }

              if(!safe)continue;

              for(UINT t=0;t<f.count;++t) {
                const UINT j=f.edge[t];
                fans[neighbor(j,1)].locked=true;
                compact[j]=static_cast<std::uint16_t>(target);
              }
            }

            UINT end=0;
            for(UINT j=0;j<compact.size();j+=3) {
              auto a=compact[j],b=compact[j+1],c=compact[j+2];
              if(a==b || b==c || c==a)continue;

              compact[end++]=a;
              compact[end++]=b;
              compact[end++]=c;
            }

            compact.resize(end);
          }

          d.count=static_cast<UINT>(compact.size());
          reduced+=d.count;
          for(auto id:ids)local[id]=UINT_MAX;
          std::vector<UINT> kept;

          for(auto &index:compact) {
            const UINT id=ids[index];
            if(local[id]==UINT_MAX) {
              local[id]=static_cast<UINT>(kept.size());
              kept.push_back(id);
            }

            index=static_cast<std::uint16_t>(local[id]);
          }

          ids.swap(kept);
        }

        block.vertexBytes=static_cast<UINT>(ids.size())*24;
        block.bytes.resize((block.vertexBytes+compact.size()*2+47)/48*48);

        for(auto id:ids) {
          std::memcpy(block.bytes.data()+local[id]*24,vertices+id*24ull,24);
          local[id]=UINT_MAX;
        }

        std::memcpy(block.bytes.data()+block.vertexBytes,compact.data(),compact.size()*2);
      } else if(!forests[i].empty()) {
        const auto &last=forests[i].back();
        const UINT end=last.instance+last.count;
        block.bytes.resize((end-d.instance)*48ull);
        std::memcpy(block.bytes.data(),trees.data()+d.instance,block.bytes.size());

        if(d.material>=43 && d.material<=63) {
          auto &b=boxes[i];
          b[0]-=1.5f;
          b[1]-=1.5f;
          b[3]+=1.5f;
          b[4]+=1.5f;
          b[5]+=2.5f;
        }
      }
    }

    if(low)log_background(L"전국도 하 지형 삼각형 "+std::to_wstring(original/3)+L" → "+std::to_wstring(reduced/3));
    capacity=budget(boxes);
    if(!capacity)return false;

    const D3D11_BUFFER_DESC desc{capacity,D3D11_USAGE_DEFAULT,D3D11_BIND_VERTEX_BUFFER|D3D11_BIND_INDEX_BUFFER};
    return SUCCEEDED(device->CreateBuffer(&desc,nullptr,&pool));
  }

  bool update(ID3D11DeviceContext *ctx,std::vector<std::array<UINT,5>> &args,const std::vector<UINT> &parents) {
    for(auto &b:blocks)b.needed=false;
    for(size_t i=0;i<blocks.size();++i)
      blocks[i].needed=blocks[i].vertexBytes && args[i][1];
    for(size_t j=0;j<parents.size();++j)
      if(args[blocks.size()+j][1])blocks[parents[j]].needed=true;
    size_t added=0;
    for(auto &b:blocks)if(b.needed && b.offset==UINT_MAX)added+=b.bytes.size();

    // 연속 공간이 소진될 때만 현재 보이는 구역을 처음부터 다시 채운다.
    if(used+added>capacity) {
      used=0;
      for(auto &b:blocks)b.offset=UINT_MAX;
    }

    for(size_t i=0;i<blocks.size();++i) {
      auto &b=blocks[i];
      if(!b.needed)continue;

      if(b.offset==UINT_MAX) {
        const UINT size=static_cast<UINT>(b.bytes.size());
        if(size>capacity-used)return false;

        D3D11_BOX range{used,0,0,used+size,1,1};
        ctx->UpdateSubresource(pool.Get(),0,&range,b.bytes.data(),0,0);
        b.offset=used;
        used+=size;
      }

      if(b.vertexBytes) {
        args[i][2]=(b.offset+b.vertexBytes)/2;
        args[i][3]=b.offset/24;
      }
    }

    for(size_t j=0;j<parents.size();++j) {
      auto &draw=args[blocks.size()+j];
      if(draw[1])draw[4]+=blocks[parents[j]].offset/48;
    }

    return true;
  }
};
