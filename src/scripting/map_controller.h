#pragma once
struct ID3D11DeviceContext;

// Borrowed during StartMapView only. Commands retain their D3D resources.
// Frame constants: row-major VP, sun, view, actor XYZ/yaw, animation.
// Frame: 0 continue, 1 finish, 2 reached a city gate (the view goes on), -1 cancel.
// Callback code must stay loaded until the map view is retired.
struct MapController {
    bool (*record)(ID3D11DeviceContext*) noexcept;
    int (*frame)(float*,float,int,int,int,bool) noexcept;

    // Pick stages a destination. Only answer(true) can start the route.
    bool (*pick)(int,int) noexcept;
    bool (*answer)(bool) noexcept;
    int (*command)(int,int) noexcept; // TravelCommand, value

    // Where a tracked thing (TravelPlace, or 100 + city) is on the 1920x1080 screen. False: not shown.
    bool (*place)(int,int*,int*) noexcept;
};

enum TravelCommand { SelectCity, HomeCity, GateCity, Stop, Enter, Pause, HasCity, Walking, Requests, GameWindow, Follow,
                     TravellerId, ChosenId, EnableDistanceFare, QuoteDistanceFare, FareHudChange,
                     Rush, // 걷는 중이면 남은 길을 빨리 감고 1, 아니면 0.
                     ReleaseGraphics, SetUltraZoom, SetMapAspect }; // 지도 종료 시 장면의 D3D 참조만 해제. 도착 정보는 유지한다.

enum TravelPlace { RiderPlace, TargetPlace, MiniPlace, MovingPlace, FirstSpotPlace = 200, FirstTravellerPlace = 300 }; // MovingPlace: 움직이는 동안만 보인다
using StartControlledMap = bool (*)(int,int,const MapController*);
using PollControlledMap = int (*)();
