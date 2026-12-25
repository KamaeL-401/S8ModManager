// Original FE4Model instance IDs in each regional city stage. Distances are in stage units.
constexpr u32 farm0[] = {
    0x22c7874u, 0x318d59f7u, 0x47b6d7f3u, 0x60ee3b7au, 0x7717b976u, 0x8d413772u, 0xa6789af9u, 0xbca218f5u, 0xec02fa78u
};

constexpr Patron patron0[] = {
    {0x4c6d875u, {229.463f, -0.145f, -15.709f}},
    {0x1b2d8c13u, {-229.463f, 0.145f, 15.709f}},
    {0xcd0298b3u, {160.193f, 0.161f, 165.040f}},
    {0x6335f9b3u, {35.950f, -0.258f, -227.173f}},
};

constexpr u32 farm1[] = {
    0xa08080au, 0x24cfd9efu, 0x3284e748u, 0x4d4cb92du, 0x5b01c686u, 0x75c9986bu, 0x9e4677a9u, 0xb90e498eu,
        0xc6c356e7u, 0xe18b28ccu
};

constexpr Patron patron1[] = {
    {0x1b346afcu, {-221.670f, 0.835f, -61.334f}},
    {0xef424602u, {221.670f, -0.835f, 61.334f}},
    {0x3e9526e5u, {-214.542f, -0.522f, -82.895f}},
    {0xc96ec94cu, {135.604f, 0.453f, -185.772f}},
};

constexpr u32 farm2[] = {0x3388873u, 0x329969f6u, 0x48c2e7f2u, 0x7823c975u, 0x8e4d4771u, 0xbdae28f4u};

constexpr Patron patron2[] = {
    {0x592367b0u, {7.223f, -0.514f, -229.886f}},
    {0x5f27330fu, {25.943f, 1.596f, -217.266f}},
    {0xf85ecad1u, {-25.943f, -1.596f, 217.266f}},
    {0xf23b47cfu, {229.846f, -0.386f, -8.399f}},
};

constexpr u32 farm3[] = {
    0x6258c733u, 0x650f5a2cu, 0x6596bf75u, 0x684d526eu, 0x6ec942f2u, 0x72073b34u, 0xe0b9cb12u, 0xe3f7c354u, 0xe6ae564du,
        0xe735bb96u, 0xf0683f13u, 0xf3a63755u
};

constexpr Patron patron3[] = {
    {0x75f73f33u, {213.290f, -0.292f, 86.064f}},
    {0xdda90157u, {229.898f, 0.750f, -6.800f}},
    {0x5b80bd58u, {-6.007f, -1.270f, 229.918f}},
    {0x28335630u, {6.007f, 1.270f, -229.918f}},
};

constexpr u32 farm4[] = {0x3d65dd1du, 0x65e2bc5bu, 0x8e5f9b99u, 0xa9276d7eu, 0xd1a44cbcu, 0xfa212bfau};

constexpr Patron patron4[] = {
    {0x155ecd8eu, {-172.987f, 0.549f, 134.256f}},
    {0x13e678f0u, {172.987f, -0.549f, -134.256f}},
    {0xd168f44au, {-4.226f, 0.000f, -168.000f}},
    {0x65e4cc38u, {4.226f, 0.000f, 168.000f}},
};

constexpr Population populations[] = {
    {{0x652ae9bfu, 508, 61528, 432}, farm0, patron0},
    {{0xc0d2b3b6u, 293, 37584, 432}, farm1, patron1},
    {{0xe6909da0u, 429, 50536, 432}, farm2, patron2},
    {{0xd5352090u, 536, 65048, 544}, farm3, patron3},
    {{0xe0331607u, 255, 30600, 460}, farm4, patron4},
};
