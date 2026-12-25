"""Offline soul judgement benchmark. See README.md for the fixture contract."""
import argparse
import json
import sys
from pathlib import Path
from urllib.request import Request, urlopen

CASES = Path(__file__).with_name("cases.json")
# Prototype priorities. Conflicting commitments can have multiple valid answers.
RULES = {
    ("의협", "rescue"): ("target", "support", 1),
    ("의협", "pledge"): ("source", "oppose", 2),
    ("안전", "shelter"): ("target", "support", 1),
    ("안전", "loss"): ("source", "oppose", 2),
    ("할거", "pledge"): ("source", "oppose", 2),
    ("할거", "supply"): ("target", "support", 1),
}


def baseline(scene):
    selected = ("defer", None)
    priority = 0
    for memory in scene["memories"]:
        rule = RULES.get((scene["dream"], memory["kind"]))
        if rule:
            field, stance, weight = rule
            if scene[field] == memory["subject"] and weight > priority:
                selected = (stance, memory["id"])
                priority = weight

    return selected


def infer(scene, args):
    prompt = (
        "장수의 꿈과 기록에 근거해 의제에 응답한다. target은 구원·호송 대상 또는 군량 도착지, "
        "source는 병력 차출지, 호송 경유지 또는 군량 반출지다. 관련 근거가 없으면 유보한다. "
        "JSON 객체 하나를 출력한다. stance는 support, oppose, defer 중 하나다. "
        "memory는 결정의 근거인 기록 ID 하나이며 유보 시 null이다."
    )
    body = {"model": args.model, "temperature": 0, "max_tokens": 96,
            "messages": [{"role": "system", "content": prompt},
                         {"role": "user", "content": json.dumps(scene, ensure_ascii=False)}]}
    req = Request(f"http://127.0.0.1:{args.port}/v1/chat/completions",
                  data=json.dumps(body).encode(), headers={"Content-Type": "application/json"})
    with urlopen(req, timeout=args.timeout) as response:
        content = json.load(response)["choices"][0]["message"]["content"]
    answer = json.loads(content)

    return answer["stance"], answer["memory"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", help="Model ID served by a local OpenAI-compatible server")
    parser.add_argument("--port", type=int, default=8080)
    parser.add_argument("--timeout", type=float, default=60)
    args = parser.parse_args()
    passed = total = 0

    for family in json.loads(CASES.read_text(encoding="utf-8")):
        for variant in family["variants"]:
            scene = {key: family[key] for key in ("dream", "issue", "memories")}
            scene.update(target=variant["target"], source=variant["source"])
            try:
                result = infer(scene, args) if args.model else baseline(scene)
            except (OSError, ValueError, KeyError, IndexError, TypeError) as error:
                print(f"{family['id']}/{variant['id']}: ERROR {error}", file=sys.stderr)
                return 2

            valid = list(result) in variant["accept"]
            total += 1
            passed += valid
            print(f"{family['id']}/{variant['id']}: {'PASS' if valid else 'FAIL'} {result}")

    print(f"{passed}/{total} ({args.model or 'baseline'})")
    return int(passed != total)


if __name__ == "__main__":
    sys.exit(main())
