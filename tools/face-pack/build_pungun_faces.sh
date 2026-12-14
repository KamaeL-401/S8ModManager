#!/bin/sh
# 풍운 혼인 장수·10편 배우자 초상 16장(얼굴 추가 칸 984~999)을 얼굴 5884~5899 묶음으로 만든다.
# 사용: tools/face-pack/build_pungun_faces.sh <스팀 SAN8R 폴더> <출력 폴더>
# 눈 위치는 그림마다 눈 사이 가운데 점(1024 칸 기준)을 확대 눈금 위에서 재어 적었다.
T=src/scripting/managed/S8.Titles
L=$T/add-face/EDIT_KAO_L
EYES="984=520,231 985=535,230 986=533,224 987=477,244 988=522,257 989=508,253 990=461,230 991=520,208
992=553,343 993=540,248 994=502,226 995=479,253 996=511,294 997=553,230 998=497,280 999=479,343"
eyes=""; faces=""
for e in $EYES; do
  slot=${e%%=*}; num=$((slot + 4900))
  eyes="$eyes --eyes $num=${e#*=}"; faces="$faces $num=$L/EDIT_KAO_L_$slot.bin.zp"
done
python tools/face-pack/build_face_pack.py --game "$1" --prefix $T/files/candidate.append --out "$2" $eyes $faces
