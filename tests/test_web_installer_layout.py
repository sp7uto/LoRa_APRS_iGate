import hashlib,struct,unittest,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from package_web_installer import partitions,exactly
def entry(t,s,o,n): return struct.pack("<HBBII16sI",0x50aa,t,s,o,n,b"test",0)
def table(off):
    raw=entry(1,0,0xe000,0x2000)+entry(0,0x10,0x10000,0x300000)+entry(1,0x82,off,0x10000)
    return raw+b"\xeb\xeb"+b"\xff"*14+hashlib.md5(raw).digest()+b"\xff"*32
class Layout(unittest.TestCase):
    def test_offsets(self):
        for off in (0x310000,0x3d0000): self.assertEqual(exactly(partitions(table(off),0x400000),1,0x82)[2],off)
    def test_overlap(self):
        with self.assertRaises(ValueError): partitions(table(0x300000),0x400000)
    def test_capacity(self):
        with self.assertRaises(ValueError): partitions(table(0x400000),0x400000)
    def test_checksum(self):
        raw=bytearray(table(0x310000));raw[15]^=1
        with self.assertRaises(ValueError): partitions(raw,0x400000)
if __name__=="__main__": unittest.main()
