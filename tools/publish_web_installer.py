import hashlib,json,os,pathlib,shutil,sys
src,dest,boardfile=map(pathlib.Path,sys.argv[1:4])
boards=json.loads(boardfile.read_text())
run=os.environ["GITHUB_RUN_ID"]+"-"+os.environ["GITHUB_RUN_ATTEMPT"]
rows=[]
for b in boards:
    base=src/("web-"+b["project"]+"-"+b["target"])
    if not (base/"metadata.json").is_file(): continue
    m=json.loads((base/"metadata.json").read_text())
    if any(m.get(k)!=v for k,v in b.items()) or m.get("status")!="build-and-layout-checked": raise ValueError("metadata mismatch")
    for n,k in [("factory.bin","factorySHA256"),("ota_update.bin","otaSHA256")]:
        if hashlib.sha256((base/n).read_bytes()).hexdigest()!=m[k]: raise ValueError("hash mismatch")
    path=pathlib.Path("builds")/run/b["project"]/b["target"]
    shutil.copytree(base,dest/path)
    rows.append({**m,"path":path.as_posix()})
if not rows: raise SystemExit("No checked images; no publication")
(dest/"index.json").write_text(json.dumps({"schema":1,"run":run,"channel":"experimental","entries":rows},indent=2)+"\n")
(dest/"README.md").write_text("# Generated experimental firmware assets\n\nBuild/layout checked; not hardware-tested.\n")
