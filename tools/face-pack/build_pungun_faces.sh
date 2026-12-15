#!/bin/sh
# 풍운 혼인 장수·10편 배우자 초상 16장(얼굴 추가 칸 984~999)을 얼굴 5884~5899 묶음으로 만든다.
# 사용: tools/face-pack/build_pungun_faces.sh <스팀 SAN8R 폴더> <출력 폴더>
# 그림마다 눈 위치를 따로 맞추지 않는다. 얼굴 추가 칸 그림에서 잡아 둔 자리를 그대로 살리려고 열여섯 장을
# 같은 만큼(도구의 기본 눈 위치)만 옮긴다. 그림마다 맞췄더니 견희 등이 위로 밀려 올라갔다(12-15).
T=src/scripting/managed/S8.Titles
L=$T/add-face/EDIT_KAO_L
faces=""
for slot in $(seq 984 999); do
  faces="$faces $((slot + 4900))=$L/EDIT_KAO_L_$slot.bin.zp"
done
python tools/face-pack/build_face_pack.py --game "$1" --prefix $T/files/candidate.append --out "$2" $faces
