"""Validate real partition table and package exact supported board."""
import hashlib,json,pathlib,struct,subprocess,shutil,argparse
def require(ok,msg):
    if not ok: raise ValueError(msg)
def partitions(raw,capacity):
    result=[]
    for pos in range(0,len(raw)-31,32):
        row=raw[pos:pos+32]
        magic=struct.unpack_from("<H",row)[0]
        if magic==0xffff: break
        if magic==0xebeb:
            require(hashlib.md5(raw[:pos]).digest()==row[16:32],"partition MD5 mismatch")
            break
        require(magic==0x50aa,"invalid partition magic")
        _,typ,sub,off,size,label,flags=struct.unpack("<HBBII16sI",row)
        require(size>0 and off>=0x9000 and off+size<=capacity and off%4096==size%4096==0,"partition outside flash or unaligned")
        result.append((typ,sub,off,size,flags))
    require(result,"missing partitions")
    ordered=sorted(result,key=lambda e:e[2])
    require(all(a[2]+a[3]<=b[2] for a,b in zip(ordered,ordered[1:])),"overlap")
    return result
def exactly(entries,typ,sub):
    found=[e for e in entries if e[:2]==(typ,sub)]
    require(len(found)==1,"missing or ambiguous partition")
    return found[0]
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def package(board,source,out,commit):
    cap=board["flashMB"]*1048576
    build=source/".pio/build"/board["target"]
    boot,table,app,fs=[build/n for n in ("bootloader.bin","partitions.bin","firmware.bin","spiffs.bin")]
    bootapp=pathlib.Path.home()/".platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin"
    for p in (boot,table,app,fs,bootapp):
        require(p.is_file() and p.stat().st_size>0,"missing "+p.name)
    entries=partitions(table.read_bytes(),cap)
    a=exactly(entries,0,0x10);d=exactly(entries,1,0);s=exactly(entries,1,0x82)
    require(a[2]==0x10000 and d[2]==0xe000,"unexpected app/otadata offset")
    require(a[4]==d[4]==s[4]==0,"unexpected partition flags")
    require(app.stat().st_size<=a[3] and fs.stat().st_size==s[3] and bootapp.stat().st_size<=d[3],"partition size mismatch")
    bo=0 if board["chip"]=="esp32s3" else 0x1000
    require(bo+boot.stat().st_size<=0x8000 and table.stat().st_size<=0x1000,"boot overlap")
    expected=9 if board["chip"]=="esp32s3" else 0
    for p in (boot,app):
        raw=p.read_bytes()
        require(len(raw)>=24 and raw[0]==0xe9 and struct.unpack_from("<H",raw,12)[0]==expected,"ESP image/chip mismatch")
    out.mkdir(parents=True,exist_ok=True)
    merged=out/"factory.bin"
    subprocess.run(["esptool","--chip",board["chip"],"merge-bin","-o",str(merged),"--flash-mode","dio","--flash-freq","40m","--flash-size",str(board["flashMB"])+"MB",hex(bo),str(boot),"0x8000",str(table),hex(d[2]),str(bootapp),hex(a[2]),str(app),hex(s[2]),str(fs)],check=True)
    image=merged.read_bytes()
    require(len(image)<=cap,"merged image too large")
    for p,offset in [(table,0x8000),(bootapp,d[2]),(app,a[2]),(fs,s[2])]:
        require(image[offset:offset+p.stat().st_size]==p.read_bytes(),"merge mismatch "+p.name)
    ota=any(e[:2]==(0,0x11) and e[3]>=app.stat().st_size for e in entries)
    shutil.copyfile(app,out/"ota_update.bin")
    meta={**board,"commit":commit,"factorySHA256":sha(merged),"otaSHA256":sha(out/"ota_update.bin"),"bytes":len(image),"spiffsOffset":s[2],"otaSlot":ota,"status":"build-and-layout-checked","chipFamily":"ESP32-S3" if board["chip"]=="esp32s3" else "ESP32"}
    (out/"metadata.json").write_text(json.dumps(meta,indent=2)+"\n")
    (out/"SHA256SUMS.txt").write_text(meta["factorySHA256"]+"  factory.bin\n"+meta["otaSHA256"]+"  ota_update.bin\n")
    (out/"WARNING.txt").write_text("EXPERIMENTAL. Factory installation may erase ALL flash. Verified full backup required. No hardware validation implied.\n")
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--board",required=True);p.add_argument("--source",type=pathlib.Path,required=True);p.add_argument("--output",type=pathlib.Path,required=True);p.add_argument("--commit",required=True)
    a=p.parse_args();package(json.loads(a.board),a.source.resolve(),a.output.resolve(),a.commit)
