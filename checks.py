"""Small literal and algebraic cross-checks, plus an opt-in rejection test."""
from pathlib import Path
import subprocess
import sys
import tempfile

from record_clock import TABLE, advance, check, raw

ALT = '1RB1RE_0RC0RB_0LD0LA_1LD1LE_1LB0RA'
A, B, C = (22,28,32,28), (17,27,40,31), (5,7,9,8)


def blanking():
    # The reflected D-start machine is the same computation from t=3.
    names = "DBCEA"
    encoded = []
    for old in names:
        row=TABLE.split('_')[ord(old)-65]
        codes=[]
        for i in [0,3]:
            w,d,q=row[i:i+3]
            codes.append(w+('L' if d=='R' else 'R')+chr(65+names.index(q)))
        encoded.append(''.join(codes))
    check('_'.join(encoded)==ALT,'renaming')
    check(raw(3)[:3]==('D',1,set()),'D on blank')
    check(raw(3,'D')[:3]==('E',-1,{0}),'restart')
    for n in range(32):
        for m in range(1,9):
            state='E'
            head=0
            tape=set(range(n+1,n+1+m))
            x,y,t=advance(n,m)
            first=None
            for i in range(1,t+1):
                slot=int(head in tape)*3
                w,d,state=TABLE.split('_')[ord(state)-65][slot:slot+3]
                if w=='1':tape.add(head)
                else:tape.discard(head)
                head+=1 if d=='R' else -1
                if not tape and first is None:first=i
            check(first==(None if y else t-2),(n,m,first,t))
    print("reflection and 256 blanking checks passed")


def formulas():
    for r in range(4):
        for j in (0,1,2,3,100,10**70):
            n=4*j+r
            x,y,t=advance(n,5)
            check(x==5*j+C[r] and 5-y==(2,3,3,2)[r],'recurrence')
            check(t==5*j*j+A[r]*j+B[r],'direct cost')
            check(4*x-5*n==(20,23,26,17)[r],'affine')
            check(36*t-20*(x*x-n*n)==(-52,-58,-82,-28)[r]*n+(112,70,64,100)[r],'telescope')
    print("residue and time polynomial checks passed")


def negative():
    w=bytearray(Path('word.2bit').read_bytes())
    # Complement one digit. This leaves its budget cost unchanged, so the
    # checker must detect the invalid itinerary even though counts still fit.
    w[len(w)//2]^=3
    with tempfile.TemporaryDirectory() as d:
        path=Path(d)/'invalid'
        path.write_bytes(w)
        result=subprocess.run(['./lower',str(path)])
        check(result.returncode==1,'corrupted certificate not rejected')
    print("one cost-preserving residue change rejected")


if __name__=='__main__':
    if sys.argv[1:]==['--negative']:negative()
    else:blanking();formulas()
