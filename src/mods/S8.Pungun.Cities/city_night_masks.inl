struct Fingerprint { UINT width, height, family, hash, atlas; };

constexpr Fingerprint fingerprints[] = {
    // 성도 사당 창호와 석등, 시장 등롱. 평시와 겨울의 각 해상도.
    {4096,4096,7,0xd42e9c21u,33},
    {2048,2048,7,0xe7a4dc02u,33},
    {1024,1024,7,0x2f84e030u,33},
    {512,512,7,0xa1eaaaafu,33},
    {256,256,7,0xc13f03f6u,33},
    {128,128,7,0x05a8985au,33},
    {64,64,7,0xe688d9a0u,33},
    {32,32,7,0x4ce0f40cu,33},
    {4096,4096,7,0x61535ffau,33},
    {2048,2048,7,0x5940c1f3u,33},
    {1024,1024,7,0x4b92df61u,33},
    {512,512,7,0x39b9ea4fu,33},
    {256,256,7,0xf8433de8u,33},
    {128,128,7,0x1690d69au,33},
    {64,64,7,0x93066099u,33},
    {32,32,7,0x319a803bu,33},
    // 장안 팔각탑과 격자창, 등롱
    {1024,1024,0,0xf9b7dd53u,32},
    {512,512,0,0xfc59e444u,32},
    {256,256,0,0xed032fe4u,32},
    {128,128,0,0x8441a062u,32},
    {64,64,0,0xabe47093u,32},
    {32,32,0,0x98b63504u,32},
    {1024,1024,0,0x18cdfc45u,32},
    {512,512,0,0xe4f606eeu,32},
    {256,256,0,0xeb4eab11u,32},
    {128,128,0,0xd6366562u,32},
    {64,64,0,0x0bd284cdu,32},
    {32,32,0,0xf45aad03u,32},
    // 장안 시장과 수리청
    {1024,1024,0,0xbe3eb455u,31},
    {512,512,0,0x533006ecu,31},
    {256,256,0,0xcae79a4fu,31},
    {128,128,0,0x71307a9du,31},
    {64,64,0,0x63e458bau,31},
    {32,32,0,0xc80c47fau,31},
    {1024,1024,0,0x2319fb8fu,31},
    {512,512,0,0x91e6493bu,31},
    {256,256,0,0x1e46bf6fu,31},
    {128,128,0,0xb1c7c92au,31},
    {64,64,0,0x9bc8f7fdu,31},
    {32,32,0,0xa5a4f8eau,31},
    {512,256,0,0x0898f61bu,30},
    {256,128,0,0xcac988b3u,30},
    {128,64,0,0x8ffcf154u,30},
    {64,32,0,0x26b14fc4u,30},
    {1024,1024,0,0x373cf0d7u,28},
    {512,512,0,0x028fbcecu,28},
    {256,256,0,0x9a57e054u,28},
    {128,128,0,0x54c812aeu,28},
    {64,64,0,0xd816aafeu,28},
    {32,32,0,0xcddbc431u,28},
    {1024,1024,0,0xca7c6aa1u,28},
    {512,512,0,0x9c6a6e2cu,28},
    {256,256,0,0xb36497e8u,28},
    {128,128,0,0xd096ea75u,28},
    {64,64,0,0xf9994142u,28},
    {32,32,0,0xf54d7d3fu,28},
    {1024,1024,0,0xd11fcd55u,29},
    {512,512,0,0x4aa3531cu,29},
    {256,256,0,0xea6fa0a1u,29},
    {128,128,0,0xf200e14du,29},
    {64,64,0,0x9da85603u,29},
    {32,32,0,0x57bbac1au,29},
    {1024,1024,0,0xc7202b8au,28},
    {512,512,0,0xfdf0007au,28},
    {256,256,0,0xbef36953u,28},
    {128,128,0,0x36760240u,28},
    {64,64,0,0xdc27d713u,28},
    {32,32,0,0x98e0f49bu,28},
    {1024,1024,0,0xe13eedeau,29},
    {512,512,0,0xa1403b0eu,29},
    {256,256,0,0x3632bda7u,29},
    {128,128,0,0x00cf8941u,29},
    {64,64,0,0x3b68d23du,29},
    {32,32,0,0x4baf967fu,29},
    {1024,1024,0,0x4eea13f2u,28},
    {512,512,0,0x31ba9a3cu,28},
    {256,256,0,0x0061727fu,28},
    {128,128,0,0xf766cf7du,28},
    {64,64,0,0x017ab504u,28},
    {32,32,0,0x3ceecb5bu,28},
    {1024,1024,0,0xacad92c3u,29},
    {512,512,0,0x4baf8995u,29},
    {256,256,0,0x99bde460u,29},
    {128,128,0,0x34e7371du,29},
    {64,64,0,0x6960efaeu,29},
    {32,32,0,0x59b8463fu,29},
    {1024,1024,0,0xa209ee6cu,28},
    {512,512,0,0x8351cd18u,28},
    {256,256,0,0x3787fef6u,28},
    {128,128,0,0xf88473edu,28},
    {64,64,0,0xa89a7cc6u,28},
    {32,32,0,0xbf611995u,28},
    {1024,1024,0,0x2d9afab1u,29},
    {512,512,0,0x27541a14u,29},
    {256,256,0,0x909d5be9u,29},
    {128,128,0,0x8cb9f653u,29},
    {64,64,0,0x679e460eu,29},
    {32,32,0,0x253a6bf1u,29},
    {512,512,0,0x5773e91au,28},
    {256,256,0,0x25e7d4c7u,28},
    {128,128,0,0x2591cdd7u,28},
    {64,64,0,0x5f765feau,28},
    {32,32,0,0x4179a2d8u,28},
    {512,512,0,0xd0c21923u,29},
    {256,256,0,0x233b1776u,29},
    {128,128,0,0x25433644u,29},
    {64,64,0,0x87d2c87eu,29},
    {32,32,0,0xb31cffbbu,29},
    {512,512,0,0xc140bc4du,28},
    {256,256,0,0xd4d0a14eu,28},
    {128,128,0,0xec1fbbd6u,28},
    {64,64,0,0x9ae16b3au,28},
    {32,32,0,0xfb190a08u,28},
    {512,512,0,0x7bd6a883u,29},
    {256,256,0,0xdd8ed92fu,29},
    {128,128,0,0x0115f67cu,29},
    {64,64,0,0xc7edb30eu,29},
    {32,32,0,0xdfd0a254u,29},
#include "city_night_atlases.inl"
};

int identify(const D3D11_TEXTURE2D_DESC& desc, const void* data, UINT stride) {
    // These particular native city atlases are all BC7, including the lower mips.
    if (!data || desc.Format < DXGI_FORMAT_BC7_TYPELESS || desc.Format > DXGI_FORMAT_BC7_UNORM_SRGB ||
        desc.ArraySize != 1 || desc.Width < 32 || desc.Height < 32 || desc.Width > 4096) return -1;

    const UINT pitch = ((desc.Width+3)/4)*16, rows = (desc.Height+3)/4;
    if (stride < pitch) return -1;

    const auto* bytes = static_cast<const BYTE*>(data);
    UINT hash = 2166136261u;
    UINT seed=2135587861u;

    for (unsigned sample=0; sample<256; ++sample) {
        seed=1664525u*seed+1013904223u;
        const UINT row=(seed>>8)%rows;
        seed=1664525u*seed+1013904223u;
        const UINT col=((seed>>8)%(pitch/8))*8;
        for (UINT i=0;i<8;++i) hash=(hash^bytes[size_t(row)*stride+col+i])*16777619u;
    }

    for (auto& f : fingerprints)
        if (f.width == desc.Width && f.height == desc.Height && f.hash == hash) return f.atlas;
    return -1;
}

struct Pane {
    int atlas; float left,top,right,bottom; int columns,rows; float slopeY{}; bool paleShutter{};
};

// UV rectangles inside window frames, measured on a 768-square reference atlas.
constexpr Pane panes[] = {
    // Northern packed facades. city000 and test_city000_noopa share building UVs.
    {0,285,12,312,27,3,2},{0,321,12,346,27,3,2},{0,437,7,449,21,2,2},
    {0,468,7,480,22,2,2},{0,160,74,172,87,2,2},{0,284,53,302,65,3,2},
    {0,312,53,329,65,3,2},{0,597,78,620,91,3,2},{0,679,78,702,91,3,2},
    {0,728,78,749,91,3,2},{0,564,110,580,123,3,2},{0,635,110,653,123,3,2},
    {0,668,110,685,123,3,2},{0,743,110,759,123,3,2},{0,652,336,664,350,2,2},
    {0,737,336,749,350,2,2},{0,648,592,664,603,3,2},{0,722,592,737,603,3,2},
    // Brick vents beside the double door and small lattice inserts in plaster walls.
    {0,432,69,440,75,1,1},{0,460,69,468,75,1,1},{0,635,145,639,150,1,1},
    {0,222,294,225,299,1,1},
    // Northern palace and its two annexes share the city000 sheet with the town.
    // Fit the pale inserts inside individual red posts and below the dark transoms.
    {0,395.8f,213.0f,398.8f,216.1f,2,1,0,true},{0,401.4f,213.0f,404.4f,216.1f,2,1,0,true},
    {0,406.1f,213.0f,409.0f,216.1f,2,1,0,true},{0,411.4f,213.0f,413.6f,216.1f,2,1,0,true},
    {0,415.9f,213.0f,419.3f,216.1f,2,1,0,true},{0,421.7f,213.0f,425.4f,216.1f,2,1,0,true},
    {0,395.8f,225.4f,398.8f,228.6f,2,1,0,true},{0,401.4f,225.4f,404.4f,228.6f,2,1,0,true},
    {0,406.1f,225.4f,409.0f,228.6f,2,1,0,true},{0,411.4f,225.4f,413.6f,228.6f,2,1,0,true},
    {0,415.9f,225.4f,419.3f,228.6f,2,1,0,true},{0,421.7f,225.4f,425.4f,228.6f,2,1,0,true},
    {0,394.1f,238.2f,397.2f,241.6f,2,1,0,true},{0,400.2f,238.2f,403.5f,241.6f,2,1,0,true},
    {0,415.9f,238.2f,419.9f,241.6f,2,1,0,true},{0,422.7f,238.2f,426.0f,239.2f,2,1,0,true},
    {0,272.9f,214.15f,275.7f,215.9f,2,1,0,true},{0,278.1f,214.15f,281.2f,215.9f,2,1,0,true},
    {0,282.9f,214.15f,286.2f,215.9f,2,1,0,true},{0,288.6f,214.15f,291.0f,215.9f,2,1,0,true},
    {0,292.9f,214.15f,296.2f,215.9f,2,1,0,true},{0,298.7f,214.15f,302.1f,215.9f,2,1,0,true},
    {0,270.9f,225.6f,274.6f,229.4f,2,1,0,true},{0,277.3f,225.6f,280.7f,229.4f,2,1,0,true},
    {0,294.1f,225.6f,297.6f,229.4f,2,1,0,true},{0,300.0f,225.6f,303.7f,229.4f,2,1,0,true},
    {0,334.3f,214.15f,337.1f,215.9f,2,1,0,true},{0,339.5f,214.15f,342.6f,215.9f,2,1,0,true},
    {0,344.3f,214.15f,347.6f,215.9f,2,1,0,true},{0,350.0f,214.15f,352.4f,215.9f,2,1,0,true},
    {0,354.3f,214.15f,357.6f,215.9f,2,1,0,true},{0,360.1f,214.15f,363.5f,215.9f,2,1,0,true},
    {0,332.3f,225.6f,336.0f,229.4f,2,1,0,true},{0,338.7f,225.6f,342.1f,229.4f,2,1,0,true},
    {0,355.5f,225.6f,359.0f,229.4f,2,1,0,true},{0,361.4f,225.6f,365.1f,229.4f,2,1,0,true},
    // Central atlas contains perspective views of whole buildings. slopeY is
    // the vertical offset of the right edge, in reference atlas texels.
    // Gate towers and the street-facing upper storeys on the packed central sheet.
    {1,38,22,52,25,3,1,1},{1,39,31,50,34,2,1,1},{1,255,36,271,39,3,1,1},
    {1,255,45,267,48,2,1,1},{1,9,72,23,75,3,1,1},{1,9,81,22,84,2,1,1},
    {1,234,87,274,91,6,1,3},
    {1,640,525,655,530,4,1,3},
    {1,607,637,627,643,5,1,3},{1,425,666,444,672,4,1,-8},
    // The ground-floor front uses a mirrored, separate texture island; the
    // perspective side below the roof does not cover these pixels.
    {1,222,5,226.5f,9.5f,1,1,.3f},{1,229.8f,5.4f,234,10.1f,1,1,.4f},
    {1,237,6,240.8f,10.7f,1,1,.3f},{1,244,6.5f,247.8f,11.2f,1,1,.3f},
    {1,531,184,535.8f,188.6f,1,1,.3f},{1,539,184.5f,542.8f,189.1f,1,1,.3f},
    {1,546,185,549.7f,189.6f,1,1,.3f},{1,553,185.5f,556.8f,190.1f,1,1,.3f},
    {1,102,24,190,26,14,1,4},{1,98,36,131,42,5,2,2},{1,157,40,191,46,5,2,2},
    {1,411,202,497,204,14,1,4},
    {1,407,215,439,221,5,2,2},{1,466,219,497,225,5,2,2},
    {1,79,178,122,182,7,1,4},{1,71,187,122,190,9,1,4},{1,202,184,261,188,8,1,5},
    {1,72,380,116,383,6,1,5},{1,58,401,78,404,4,1,3},{1,98,407,111,410,3,1,2},
    {1,102,439,122,444,4,2,2},
    {1,160,539,228,544,9,2,12},{1,192,624,273,630,10,2,15},
    {1,118,603,147,609,4,2,5},{1,279,564,304,570,4,2,5},
    {1,16,635,52,640,5,1,8},{1,555,699,585,705,4,2,6},
    {1,534,736,562,742,4,2,6},{1,584,584,600,589,3,1,2},
    {1,605,586,623,591,3,2,3},{1,698,740,730,746,5,2,5},
    // Luoyang palace sheet (big city scenery mod). The hall, its annexes and the gatehouse keep the central
    // UVs; the lattice doors, screens and the paper under the eaves are on the facades added below them.
    {27,98,36,131,42,5,2,2},{27,157,40,191,46,5,2,2},{27,102,24,190,26,14,1,4},{27,234,87,274,91,6,1,3},
    {27,222,5,226.5f,9.5f,1,1,.3f},{27,229.8f,5.4f,234,10.1f,1,1,.4f},
    {27,237,6,240.8f,10.7f,1,1,.3f},{27,244,6.5f,247.8f,11.2f,1,1,.3f},
    {27,531,184,535.8f,188.6f,1,1,.3f},{27,539,184.5f,542.8f,189.1f,1,1,.3f},
    {27,546,185,549.7f,189.6f,1,1,.3f},{27,553,185.5f,556.8f,190.1f,1,1,.3f},
    {27,20,127,26,132,3,1},{27,35.5f,128,43,133,3,1},
    {27,49.5f,477,64.5f,488,1,1},{27,68,477,87,488,1,1},{27,90,477,104,488,1,1},{27,128,477,143,488,1,1},
    {27,168,477,183,488,1,1},{27,5,527.5f,17,541,1,1},{27,25.5f,527.5f,38,541,1,1},
    {27,47.5f,527.5f,60,541,1,1},{27,67,527.5f,80,541,1,1},{27,88,527.5f,101,541,1,1},
    {27,110,527.5f,123,541,1,1},{27,128.5f,527.5f,142,541,1,1},{27,149.5f,527.5f,163,541,1,1},
    {27,171.5f,527.5f,184.5f,541,1,1},{27,50,580,68,586,1,1},{27,70.5f,580,88.5f,586,1,1},
    {27,91,580,109,586,1,1},{27,112,580,129,586,1,1},{27,131.5f,580,150,586,1,1},
    {27,152.5f,580,170.5f,586,1,1},{27,173,580,191.5f,586,1,1},{27,300,360,317.5f,366,1,1},
    {27,320,360,338,366,1,1},{27,340.5f,360,358.5f,366,1,1},{27,361,360,379,366,1,1},{27,382,360,399,366,1,1},
    {27,402,360,420,366,1,1},{27,422.5f,360,440,366,1,1},{27,443,360,461,366,1,1},
    // Jiangnan shops, canal houses, palace and residential wall modules.
    // Open bays between the hinged shutters on the canal house. The two floors
    // have different spacing. The tavern below has both open bays and carved screens.
    {2,76,240,92,265,1,1,1},{2,103,242,117,267,1,1,1},{2,134,244,145,269,1,1,1},
    {2,165,246,180,272,1,1,1},{2,190,248,203,273,1,1,1},
    {2,254,259,313,277,1,1,3},{2,51,315,62,340,1,1,1},{2,70,317,82,343,1,1,1},
    {2,90,319,103,345,1,1,1},{2,111,321,119,347,1,1,1},{2,136,323,149,349,1,1,1},
    {2,158,325,172,351,1,1,1},{2,181,327,196,354,1,1,1},{2,255,330,317,356,1,1,5},
    {2,68,572,74,599,1,1,1},{2,87,574,93,601,1,1,1},{2,103,577,134,602,1,1,2},
    {2,148,578,154,605,1,1,1},{2,167,579,173,606,1,1,1},{2,186,581,201,604,1,1,1},
    {17,518,409,551,435,3,2,-3},{17,553,404,575,431,2,2,-2},
    {17,671,390,691,421,2,2,-4},{17,350,445,370,473,2,2,-2},
    {17,540,198,559,230,2,2,-1},{17,679,197,694,225,2,2,-1},
    {18,130,145,144,170,2,2,2},{18,154,148,168,175,2,2,2},
    {18,147,217,199,237,5,2,4},{18,224,152,271,175,4,2,-13},
    {18,143,555,201,618,5,3,-22},{18,210,530,257,584,4,3,-19},
    // Palace screen banks. Single leaves between the column pairs have their own UVs.
    {19,1,103,48,128,1,1},{19,80,103,138,128,1,1},{19,173,103,230,128,1,1},
    {19,262,103,320,128,1,1},{19,351,103,408,128,1,1},{19,439,103,501,128,1,1},
    {19,532,103,589,128,1,1},{19,621,103,680,128,1,1},{19,711,103,766,128,1,1},
    {19,189,31,245,55,4,1},{19,262,31,334,55,5,1},{19,349,31,404,55,4,1},
    {19,502,31,558,55,4,1},{19,662,31,717,55,4,1},{19,11,229,62,273,5,1},
    {19,75,229,82,273,1,1},{19,95,229,145,273,5,1},{19,162,229,169,273,1,1},
    {19,183,229,234,273,5,1},{19,260,229,311,273,5,1},{19,325,229,332,273,1,1},
    {19,345,229,395,273,5,1},{19,411,229,418,273,1,1},{19,431,229,484,273,5,1},
    {19,506,229,559,273,5,1},{19,574,229,581,273,1,1},{19,592,229,643,273,5,1},
    {19,660,229,667,273,1,1},{19,680,229,732,273,5,1},
    {20,15,18,99,46,7,2},{20,120,18,203,45,6,2},{20,276,22,352,48,6,2},
    {20,378,24,452,49,6,2},{20,477,23,548,49,6,2},{20,282,108,351,135,6,2},
    {20,477,109,548,136,6,2},{20,325,365,381,391,4,2},
    {21,181,565,246,608,4,2},{21,296,566,358,609,4,2},{21,389,566,475,611,5,2},
    {21,536,566,612,607,5,2},{21,669,566,748,608,5,2},
    // Western Shu courtyard and timber house window recesses.
    {3,189,31,245,55,4,1},{3,262,31,334,55,5,1},
    // Shu plaster houses use a separate sheet. The three solid upper shutters stay dark.
    {26,519,582,585,619,6,3},{26,655,582,719,619,6,3},
    {26,193,683,221,713,3,3},{26,304,683,329,713,3,3},{26,412,683,437,713,3,3},
    {26,529,701,552,725,3,2},{26,697,702,716,725,3,2},
    {3,171,116,197,139,2,2},{3,237,116,290,139,4,2},{3,329,116,350,138,2,2},
    {3,398,116,477,139,6,2},{3,550,116,572,138,2,2},{3,617,116,666,140,4,2},
    {3,706,116,728,138,2,2},{22,22,128,50,155,3,2},{22,73,117,130,151,4,2},
    {22,202,117,253,151,4,2},{22,517,46,552,75,3,2},{22,616,46,650,75,3,2},
    {22,669,46,703,75,3,2},{22,535,123,603,154,5,2},{22,620,123,690,154,5,2},
    {4,67,630,183,698,7,4},{4,318,626,373,693,4,3},{4,429,626,477,691,3,3},
    {5,474,25,529,63,4,2},{5,407,300,453,337,3,2},
    // Open windows between the timber uprights and the lower grille of the Nanman facade.
    {16,52,510,65,548,1,1},{16,418,519,439,569,1,1},
    {7,55,710,106,745,7,1},{7,125,710,164,745,6,1},
    {7,77,510,102,546,2,2},{7,197,508,225,544,2,2},
    {7,565,514,604,568,4,2},{7,638,515,691,567,4,2},
    {8,1,24,48,49,1,1},{8,80,24,138,49,1,1},{8,173,24,230,49,1,1},
    {8,262,24,320,49,1,1},{8,351,24,408,49,1,1},{8,439,24,501,49,1,1},
    {8,532,24,589,49,1,1},{8,621,24,680,49,1,1},{8,711,24,766,49,1,1},
    {8,11,149,62,193,5,1},{8,75,149,82,193,1,1},{8,95,149,145,193,5,1},
    {8,162,149,169,193,1,1},{8,183,149,234,193,5,1},{8,260,149,311,193,5,1},
    {8,325,149,332,193,1,1},{8,345,149,395,193,5,1},{8,411,149,418,193,1,1},
    {8,431,149,484,193,5,1},{8,506,149,559,193,5,1},{8,574,149,581,193,1,1},
    {8,592,149,643,193,5,1},{8,660,149,667,193,1,1},{8,680,149,732,193,5,1}
};

// These materials have strong color casts. Calibrate each recess against its
// own timber and paper before filtering, so distant mips keep its open area.
struct WindowStencil { int atlas; float left, top; int width, height; const char* transmission; };

constexpr WindowStencil windowStencils[] = {
#include "city_night_window_stencils.inl"
};

const WindowStencil* window_stencil(int atlas,const Pane& pane) {
    for (const auto& stencil:windowStencils)
        if (stencil.atlas==atlas && stencil.left==pane.left && stencil.top==pane.top)
            return &stencil;
    return nullptr;
}

float stencil_transmission(const WindowStencil& s,float u,float v) {
    const float x=std::clamp(u*s.width-.5f,0.f,float(s.width-1));
    const float y=std::clamp(v*s.height-.5f,0.f,float(s.height-1));
    const int x0=int(x),y0=int(y),x1=std::min(x0+1,s.width-1),y1=std::min(y0+1,s.height-1);
    auto sample=[&](int col,int row){return (s.transmission[row*s.width+col]-'0')/9.f;};

    return std::lerp(std::lerp(sample(x0,y0),sample(x1,y0),x-x0),
                     std::lerp(sample(x0,y1),sample(x1,y1),x-x0),y-y0);
}

using Pixel = std::array<BYTE,4>;
// R is emitted light, G is bronze/paper tint multiplied by coverage,
// B is pigment coverage and A adds a silhouette to the cutout.
struct FixtureInk { float light{}, tint{}, cover{}, alpha{}; };

template<class Shape>
Pixel sample_fixture(float x,float y,Shape shape,float texel=1.f) {
    FixtureInk sum{};
    for (int j=0;j<4;++j) for (int i=0;i<4;++i) {
        const auto p=shape(x+texel*((i+.5f)/4-.5f),y+texel*((j+.5f)/4-.5f));
        sum.light+=p.light;
        sum.tint+=p.tint*p.cover;
        sum.cover+=p.cover;
        sum.alpha+=p.alpha;
    }

    auto byte=[](float v){return BYTE(std::clamp(std::round(v*(255.f/16)),0.f,255.f));};
    return {byte(sum.light),byte(sum.tint),byte(sum.cover),byte(sum.alpha)};
}

FixtureInk resident_lantern(float x,float y) {
    const float side=std::abs(x);
    // The wire bail leaves the gap between the hand and the bronze lid open.
    if (y>=0 && y<3.6f && std::abs(side-(.35f+.48f*y))<.48f) return {0,.24f,1,1};
    if (y>=3.1f && y<4.6f && side<2.5f) return {0,.38f,1,1};

    const float ny=(y-8.f)/4.3f;
    const float radius=1.f-ny*ny;
    if (radius>0) {
        const float nx=side/(4.65f*std::sqrt(radius));
        if (nx<1) {
            // Oiled paper over curved ribs, with the flame brightest below the equator.
            const float ribs=std::min(1.f,std::abs(nx-.59f)*8.f+.27f);
            const float volume=std::max(0.f,1-nx*nx);
            const float flame=std::exp(-.36f*x*x-.35f*(y-8.9f)*(y-8.9f));
            const float light=(.07f+.46f*volume*ribs)*(1-.48f*ny*ny)+.28f*flame;

            return {light,.55f+.36f*volume,1,1};
        }
    }

    if (y>=11.5f && y<12.9f && side<2.2f) return {0,.32f,1,1};
    if (y>=12.9f && y<14.3f && side<.65f) return {0,.46f,1,1};

    return {};
}

// The fixtures are attached to existing faces of the five regional meshes.
// Columns are centre UV in the 768 reference atlas, then the UV differential
// for one unit right and down on the mounted fixture. Some gateposts share UVs.
struct TorchMount { int atlas; float u,v, rightU,rightV, downU,downV; };

constexpr TorchMount mounts[]={
    // Northern kiln mouth and training compound entrance (opaque city000 facade sheet).
    {13,486.7f,210,.55f,-.08f,0,.70f}, {13,501,210,.55f,.08f,0,.70f},
    {13,260.2f,174.7f,.44f,.02f,0,.49f}, {13,300.6f,176.3f,.44f,.02f,0,.49f},
    // Central workshop's two gate pillars reuse this patch; training gate has separate faces.
    {1,79.5f,253.5f,.33f,.02f,0,.51f},
    {1,59.6f,315.4f,.50f,.07f,0,.53f}, {1,92,319.7f,.50f,.07f,0,.53f},
    // Jiangnan workshop and barracks timber gatehouses.
    {14,65.2f,409.2f,4.8f,0,0,5.3f}, {14,560,409.3f,4.8f,0,0,5.3f},
    {14,187.2f,410.1f,5.9f,0,0,5.3f}, {14,474.8f,410.1f,5.9f,0,0,5.3f},
    // Shu furnace front and drilling-yard gateway.
    {15,375.4f,687.2f,5.9f,0,0,5.5f}, {15,720.6f,687.3f,5,0,0,5.5f},
    {15,174.2f,420.4f,4.3f,0,0,4.7f}, {15,462.2f,420.4f,4.3f,0,0,4.7f},
    // Nanman workshop front and the shared wooden posts of the palisade entrance.
    {16,710.7f,179.9f,1.8f,0,0,3.5f}, {16,751.3f,179.9f,1.8f,0,0,3.5f},
    {16,469,309,2.45f,-.15f,.10f,3.49f}
};

FixtureInk wall_torch(float x,float y) {
    // Pitch flame with an off-centre tip, an ember bed and a lower yellow core.
    const float t=(y+7.4f)/7.4f;
    if (t>0 && t<1) {
        const float centre=.95f*(1-t)*(1-2*t);
        const float radius=2.75f*t*(1.55f-t)+.55f*std::sin(t*3.14159f);
        const float d=std::abs(x-centre)/radius;
        if (d<1) return {.18f+.78f*(1-d*d)*(.4f+.6f*t),.9f,1,0};
        if (x<-.8f && x>-2.6f && y> -4.1f && std::abs(x+1.7f)<.26f*(y+4.1f))
            return {.38f,.75f,1,0};
    }

    const float side=std::abs(x);
    if (y>=-.3f && y<.65f && side<2.55f) return {.11f,.34f,1,0};
    if (y>=.65f && y<2.5f && side<2.5f-.55f*y) return {0,.27f,1,0};
    if (y>=2.2f && y<7 && side<.68f) return {0,.42f,1,0};
    if (y>=4.4f && y<5.4f && x>=-.9f && x<1.9f) return {0,.22f,1,0};

    return {};
}

void add_torches(std::vector<Pixel>& pixels,int atlas,UINT w) {
    const float scale=w/768.f;
    for (const auto& m:mounts) {
        if (m.atlas!=atlas) continue;

        const float du=3*std::abs(m.rightU)+8*std::abs(m.downU);
        const float dv=3*std::abs(m.rightV)+8*std::abs(m.downV);
        const float det=m.rightU*m.downV-m.rightV*m.downU;

        auto ink=[&](float u,float v){
            u-=m.u;
            v-=m.v;
            return wall_torch((u*m.downV-v*m.downU)/det,(v*m.rightU-u*m.rightV)/det);
        };

        for (int y=std::max(0,int((m.v-dv)*scale)); y<std::min(int(w),int((m.v+dv)*scale)+1);++y)
            for (int x=std::max(0,int((m.u-du)*scale));x<std::min(int(w),int((m.u+du)*scale)+1);++x) {
                const auto sample=sample_fixture((x+.5f)/scale,(y+.5f)/scale,ink,1/scale);
                if (sample[2]) pixels[y*w+x]=sample;
            }
    }
}

bool lantern_atlas(int atlas) { return atlas == 6 || (atlas >= 9 && atlas <= 12); }

std::vector<Pixel> mask_pixels(int atlas, UINT w, UINT h) {
    std::vector<Pixel> pixels(w*h);
    if (atlas==30 || atlas==31) return pixels;
    if (atlas==32 || atlas==33) {
        // 장안과 성도는 창호지와 등불의 UV가 같다. 창틀, 살대, 문짝은 제외한다.
        for (UINT y=16;y<112;++y) {
            for (UINT x=16;x<112;++x) {
                if ((x-16)%12>=3 && (y-16)%24>=3 && (x<=60 || x>=68) && (y<=61 || y>=67))
                    pixels[y*w+896+x]={BYTE(19+y/10),0,0,255};
                if (y%24>=3)
                    pixels[(128+y)*w+896+x]={82,0,0,255};
            }
        }
        return pixels;
    }
    if (atlas==28 || atlas==29) {
        // 회랑 양끝의 횃불에서 갑판 안쪽으로 옅어지는 빛.
        for (UINT y=h*15/16;y<h;++y)
            for (UINT x=w*5/16;x<w*11/16;++x) {
                float dx=(std::abs((x+.5f)/w-.5f)-.132f)*18;
                float dy=(std::abs((y+.5f)/h-.96875f)-.02f)*96;
                pixels[y*w+x]={BYTE(19*std::exp(-dx*dx-dy*dy)),0,0,255};
            }
        if (atlas==29) {
            for (UINT y=h*10/16;y<h*11/16;++y)
                for (UINT x=w/2;x<w;++x)
                    pixels[y*w+x]={92,0,0,255};
        }
        // 건업의 등롱 종이를 밝힌다. 왼쪽 열두 칸은 선원의 옷과 피부 색이다.
        for (UINT y=h*15/16;y<h;++y)
            for (UINT x=w*3/4;x<w;++x)
                pixels[y*w+x]={68,0,0,255};
        return pixels;
    }
    if (lantern_atlas(atlas)) {
        // The two walking cycles swing in opposite phases. Each 64x64 frame has its own wrist.
        constexpr int hands[8][2]={{26,34},{28,34},{32,34},{38,36},{38,36},{34,35},{28,34},{25,34}};
        for (int f=0;f<8;++f) {
            const int hand=atlas==10?37:atlas==11?34:atlas==12?23:hands[f][0];
            const int cx=(f%4)*64+hand, wrist=(f/4)*64+hands[f][1];
            for (int y=-1;y<=15;++y) for (int x=-7;x<=7;++x)
                pixels[(wrist+y)*w+cx+x]=sample_fixture(float(x),float(y),resident_lantern);
        }
    } else {
        const float scale=w/768.f;
        // Northern opaque/cutout sheets share their facades. The secondary Jiangnan
        // palace sheet shares only the upper window strip with its main sheet.
        const int facade = atlas == 13 ? 0 : atlas == 24 ? 1 :
                           (atlas == 23 || atlas == 25) ? 19 : atlas;

        // Window paper transmits less light than the street lamps. The pierced
        // palace screens need more headroom because much of each panel is timber.
        const float strength=(facade==19 || facade==8 || facade==1 || facade==27) ? .32f :
                             (facade==2 || facade==17 || facade==18 ||
                              facade==20 || facade==21) ? .22f : .40f;
        for (const auto& p : panes) {
            if (p.atlas!=facade || (atlas==23 && p.top>=80)) continue;

            // The central facades include balcony rails in front of upper rooms.
            // Restrict those masks to the upper band behind the rail.
            const bool balcony=facade==1 && (p.top==603 || p.top==564 || p.top==635 ||
                                             p.top==699 || p.top==736 || p.top==586);
            const float height=(p.bottom-p.top)*(balcony ? .60f : 1.f);
            const float width=p.right-p.left;
            const bool paper=facade==0 && (p.left==285 || p.left==321 || p.left==284 ||
                p.left==312 || (p.top==78 && p.left>=597));

            // Green / red identifies the material while both channels filter with coverage.
            const auto* stencil=window_stencil(facade,p);
            const float style=(stencil || facade==2) ? .125f : p.paleShutter ? .85f : facade==0 ? (paper?.6f:.25f)
                : (facade==1 || facade==27) ? .85f :
                              (facade==3 || facade==22) ? .6f : 1.f;

            for (int y=int((p.top+std::min(0.f,p.slopeY))*scale);
                y<int(std::ceil((p.bottom+std::max(0.f,p.slopeY))*scale));++y)
                for (int x=int(p.left*scale);x<int(p.right*scale);++x) {
                    const float u=((x+.5f)/scale-p.left)/width;
                    const float v=((y+.5f)/scale-p.top-p.slopeY*u)/height;
                    if (u<0 || u>=1 || v<0 || v>=1) continue;

                    // Limit the edge fade to a fraction of the opening: some distant
                    // upper floors are only two reference texels tall.
                    const float edge=std::min({u*width,(1-u)*width,v*height,(1-v)*height});
                    const float coverage=std::clamp(edge/std::min(.9f,height*.16f),0.f,1.f);
                    const float transmission=stencil ? stencil_transmission(*stencil,u,v) : 1.f;
                    const float intensity=coverage*(.82f+.18f*v)*transmission*strength;
                    pixels[y*w+x]={BYTE(std::round(255*intensity)),BYTE(std::round(255*intensity*style)),0,0};
                }
        }

        add_torches(pixels,atlas==24 ? 1 : atlas,w);
    }

    return pixels;
}

ComPtr<ID3D11ShaderResourceView> make_mask(ID3D11Device* dev, int atlas) {
    // The northern and central compounds occupy a small part of a 4096px composite.
    UINT w=lantern_atlas(atlas)?256:(atlas==0 || atlas==1 || atlas==13 || atlas==24 || atlas==27)?1536:768;
    if (atlas==30) w=512;
    if (atlas==32 || atlas==33) w=1024;
    UINT h=lantern_atlas(atlas)?128:atlas==30?256:w;
    D3D11_TEXTURE2D_DESC d{};
    d.Width=w;
    d.Height=h;
    d.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
    d.ArraySize=1;
    d.SampleDesc.Count=1;
    d.Usage=D3D11_USAGE_IMMUTABLE;
    d.BindFlags=D3D11_BIND_SHADER_RESOURCE;

    std::vector<std::vector<Pixel>> mips;
    std::vector<D3D11_SUBRESOURCE_DATA> levels;
    mips.push_back(mask_pixels(atlas,w,h));

    for (;;) {
        const auto& src=mips.back();
        levels.push_back({src.data(),w*4,0});
        if (w==1 && h==1) break;

        UINT nw=std::max(1u,w/2),nh=std::max(1u,h/2);
        std::vector<Pixel> dest(nw*nh);

        for (UINT y=0;y<nh;++y) for (UINT x=0;x<nw;++x) for (int c=0;c<4;++c) {
            UINT sum=0;
            for (UINT j=0;j<2;++j) for (UINT i=0;i<2;++i)
                sum+=src[std::min(y*2+j,h-1)*w+std::min(x*2+i,w-1)][c];
            dest[y*nw+x][c]=BYTE((sum+2)/4);
        }

        mips.push_back(std::move(dest));
        w=nw;
        h=nh;
    }

    d.MipLevels=static_cast<UINT>(levels.size());
    ComPtr<ID3D11Texture2D> tex;
    ComPtr<ID3D11ShaderResourceView> view;
    if (SUCCEEDED(dev->CreateTexture2D(&d,levels.data(),&tex)))
        dev->CreateShaderResourceView(tex.Get(),nullptr,&view);

    return view;
}
