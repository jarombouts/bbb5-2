"""Lossless 4-to-1 representation. First symbol is in the low two bits."""
import argparse
from pathlib import Path

N=64_665_865


def pack():
    data=Path('residues.bin').read_bytes()
    if len(data)!=N or max(data)>3:raise ValueError('bad input word')
    a=int.from_bytes(data[0::4],'little')
    b=int.from_bytes(data[1::4],'little')
    c=int.from_bytes(data[2::4],'little')
    d=int.from_bytes(data[3::4],'little')
    packed=(a|(b<<2)|(c<<4)|(d<<6)).to_bytes((N+3)//4,'little')
    Path('word.2bit').write_bytes(packed)


def unpack(name):
    packed=Path('word.2bit').read_bytes()
    if len(packed)!=(N+3)//4 or packed[-1]>3:raise ValueError('bad packed word')
    out=bytearray(4*len(packed))
    for j in range(4):
        out[j::4]=packed.translate(bytes((v>>(2*j))&3 for v in range(256)))
    Path(name).write_bytes(out[:N])


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pack',action='store_true')
    parser.add_argument('--out',default='residues.bin')
    a=parser.parse_args()
    if a.pack:pack()
    else:unpack(a.out)
