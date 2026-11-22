"""pdata 에서 진짜 함수 머리(이어 붙인 조각 제외)를 고른다. 사용: python heads.py <시작> <끝>  또는  python heads.py @rva ..."""
import re, struct, sys
from r8 import *


def chained(rva):
    for e in pe.DIRECTORY_ENTRY_EXCEPTION:
        if e.struct.BeginAddress == rva:
            return (img[e.struct.UnwindData] >> 3) & 4
    return 0


unwind = {e.struct.BeginAddress: e.struct.UnwindData for e in pe.DIRECTORY_ENTRY_EXCEPTION}


def is_head(rva):
    return rva in unwind and not ((img[unwind[rva]] >> 3) & 4)


def head_of(rva):
    """rva 를 품는 함수의 머리. 조각이면 앞으로 거슬러 올라간다."""
    f = func_of(rva)
    if not f:
        return None
    a = f[0]
    while not is_head(a):
        i = bisect.bisect_left(starts, a) - 1
        if i < 0:
            return None
        a = starts[i]
    return a


if __name__ == '__main__':
    out = []
    if sys.argv[1].startswith('@'):
        for a in sys.argv[1:]:
            h = head_of(int(a[1:], 16))
            out.append('%X' % h if h else '?' + a)
    else:
        lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
        out = ['%X' % a for a in starts if lo <= a < hi and is_head(a)]
    print(' '.join(dict.fromkeys(out)))
