"""Turn the scheme (비책) card art into the textures the scheme list shows beside its table.

The art is left as it is. Each card is copied, its name, period and description are lettered on the navy
band at the bottom of the copy, and the copy is saved (as a PNG, to look at) and turned into textures: one
as it is for the card in front, and two darker, smaller ones for the cards behind it.

The art is 1024x1536 (2:3). A G1T side is a power of two, so a card is stored 512x1024 (256x512 behind) and
the game draws it whole on a 2:3 pane, which undoes the stretch.

    python build_cards.py <card art folder> <S8.Titles assets folder> <folder for the lettered copies> [card name ...]

Card names (keys of SHIPPED) after the folders build only those cards.
"""

from pathlib import Path
import sys

from PIL import Image, ImageDraw, ImageEnhance, ImageFont

from build_titles import g1t

FONTS = Path("C:/Windows/Fonts")
NAME_FONT, TEXT_FONT = FONTS / "HANBatangB.ttf", FONTS / "KoPubBatangMedium.ttf"

# 실제로 게임에 싣는 카드: 그림 이름 → (그림 파일, 비책 이름, 기간(개월, 0 = 즉시), 설명 두 줄).
# 기간·설명은 SchemeEffects.All 과 TitleSchemeOperations 의 이간책과 같아야 한다. 이름은 원작 표기(…지책)다.
SHIPPED = {
    "alienation": ("plan-igan.png", "이간지책", 0, "인접한 적 도시권 장수들의\n충성을 낮춘다"),
    "seal": ("plan-bongin.png", "봉인지책", 2, "적 세력의 비책을 봉하고\n걸려 있던 효과를 푼다"),
    "plunder": ("plan-sutal.png", "수탈지책", 3, "이웃한 적 도시의 수입을\n빼앗아 온다"),
    "rabble": ("plan-ohap.png", "오합지책", 3, "이웃한 적 도시의\n징병을 어지럽힌다"),
    "wealth": ("plan-gujae.png", "구재지책", 3, "세력의 모든 도시가\n수입을 더 거둔다"),
    "granary": ("plan-jeomryang.png", "점량지책", 3, "봉록을 주지 않고\n군량을 더 거둔다"),
    "cutoff": ("plan-jeoldo.png", "절도지책", 3, "적 세력의 원군을\n장수당 3천으로 묶는다"),
    "throng": ("plan-yongjung.png", "용중지책", 3, "세력 장수들의\n지휘 병력을 늘린다"),
    "rally": ("plan-gomu.png", "고무지책", 2, "세력 모든 부대의\n공격과 방어를 올린다"),
    "heal": ("plan-chiyu.png", "치유지책", 0, "세력의 부상병이\n바로 병력으로 돌아온다"),
    "poison": ("plan-dokcheon.png", "독천지책", 3, "적 세력의 부상병이\n낫지 못하고 죽는다"),
    "chain": ("plan-yeonhwan.png", "연환지책", 2, "적 세력 모든 부대의\n발을 묶는다"),
    "artless": ("plan-muchaek.png", "무책지책", 2, "적 세력 모든 부대의\n전법 횟수를 줄인다"),
    # 방책: 원화는 같은 이름의 비책을 막는 장면(counter-*.png). 이름은 TitleSchemeWorkshop 의 정의 그대로이고,
    # 상대가 비책을 쓰는 순간 막으므로 기간은 「즉시」다.
    "guard-watch": ("counter-igan.png", "내부 단속", 0, "적의 이간을 당하는 순간\n확률로 막는다"),
    "guard-seal": ("counter-bongin.png", "봉인 방책", 0, "적의 봉인을 당하는 순간\n확률로 막는다"),
    "guard-plunder": ("counter-sutal.png", "수탈 방책", 0, "적의 수탈을 당하는 순간\n확률로 막는다"),
    "guard-rabble": ("counter-ohap.png", "오합 방책", 0, "적의 오합을 당하는 순간\n확률로 막는다"),
    "guard-cutoff": ("counter-jeoldo.png", "절도 방책", 0, "적의 절도를 당하는 순간\n확률로 막는다"),
    "guard-poison": ("counter-dokcheon.png", "독천 방책", 0, "적의 독천을 당하는 순간\n확률로 막는다"),
}

# 뒤에 놓이는 카드: 파일 이름에 붙는 말 → (밝기, 크기).
SHADES = {"": (1.0, (512, 1024)), "-mid": (0.6, (256, 512)), "-dim": (0.36, (256, 512))}

# 1024x1536 그림의 남색 띠: 세로 1298~1525, 가로 12~1012.
LEFT, RIGHT, CENTRE = 52, 972, 512
NAME_TOP, RULE_Y, BODY_TOP, BODY_PITCH = 1310, 1392, 1406, 56
GOLD, PALE, WHITE, RULE = (236, 200, 120), (190, 200, 220), (240, 240, 235), (120, 132, 168)


def lettered(art: Image.Image, name: str, months: int, summary: str) -> Image.Image:
    card = art.convert("RGBA").copy()
    draw = ImageDraw.Draw(card)
    name_font = ImageFont.truetype(str(NAME_FONT), 66)
    period_font = ImageFont.truetype(str(TEXT_FONT), 44)
    body_font = ImageFont.truetype(str(TEXT_FONT), 44)
    shadow = (8, 12, 28)

    def text(position, words, font, fill, anchor):
        draw.text((position[0] + 2, position[1] + 3), words, font=font, fill=shadow, anchor=anchor)
        draw.text(position, words, font=font, fill=fill, anchor=anchor)

    text((LEFT, NAME_TOP), name, name_font, GOLD, "la")
    # 기간은 이름의 밑줄에 맞춘다.
    period = f"기간 {months}개월" if months else "즉시"
    text((RIGHT, NAME_TOP + 66), period, period_font, PALE, "rd")
    draw.line([(LEFT, RULE_Y), (RIGHT, RULE_Y)], fill=RULE, width=2)
    for row, line in enumerate(summary.split("\n")):
        text((CENTRE, BODY_TOP + row * BODY_PITCH), line, body_font, WHITE, "ma")

    return card


def main() -> None:
    art, assets, copies = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    only = set(sys.argv[4:])
    copies.mkdir(parents=True, exist_ok=True)
    template = (assets / "lineage-ceremony-rim.g1t").read_bytes()

    for card_name, (file_name, name, months, summary) in SHIPPED.items():
        if only and card_name not in only:
            continue
        card = lettered(Image.open(art / file_name), name, months, summary)
        card.convert("RGB").save(copies / f"scheme-card-{card_name}.png")

        for suffix, (light, size) in SHADES.items():
            shaded = ImageEnhance.Brightness(card.convert("RGB")).enhance(light).convert("RGBA")
            picture = shaded.resize(size, Image.Resampling.LANCZOS)
            (assets / f"scheme-card-{card_name}{suffix}.g1t").write_bytes(g1t(picture, template))


if __name__ == "__main__":
    main()
