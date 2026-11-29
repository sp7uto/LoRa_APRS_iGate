"""Browser tests with simulated catalog and verified bytes; never opens USB."""
import hashlib,json,threading
from pathlib import Path
from functools import partial
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from playwright.sync_api import sync_playwright
root=Path(__file__).resolve().parents[1]/"docs/web-installer"
raw="https://raw.githubusercontent.com/sp7uto/LoRa_APRS_Tracker/web-installer-assets/"
boards=json.loads((root/"boards.json").read_text())
b=boards[0]
image=b"\xe9"+b"\xff"*8191
run="123-1"
e={**b,"status":"build-and-layout-checked","commit":"a"*40,"factorySHA256":hashlib.sha256(image).hexdigest(),"otaSHA256":"b"*64,"chipFamily":"ESP32-S3","bytes":len(image),"spiffsOffset":4096,"otaSlot":True,"path":"builds/"+run+"/"+b["project"]+"/"+b["target"]}
data={"schema":1,"channel":"experimental","run":run,"entries":[e]}
server=ThreadingHTTPServer(("127.0.0.1",0),partial(SimpleHTTPRequestHandler,directory=str(root)))
threading.Thread(target=server.serve_forever,daemon=True).start()
try:
    with sync_playwright() as p:
        browser=p.chromium.launch()
        page=browser.new_page()
        errors=[]
        page.on("pageerror",lambda err:errors.append(str(err)))
        page.add_init_script("if (!('serial' in navigator)) Object.defineProperty(navigator,'serial',{value:{}})")
        page.route(raw+"index.json",lambda r:r.fulfill(json=data,headers={"Access-Control-Allow-Origin":"*"}))
        page.route(raw+e["path"]+"/factory.bin",lambda r:r.fulfill(body=image,content_type="application/octet-stream",headers={"Access-Control-Allow-Origin":"*"}))
        page.route("https://unpkg.com/esp-web-tools@10.1.0/dist/web/install-button.js?module",lambda r:r.fulfill(content_type="application/javascript",body="customElements.define('esp-web-install-button', class extends HTMLElement {});",headers={"Access-Control-Allow-Origin":"*"}))
        page.goto("http://127.0.0.1:"+str(server.server_port)+"/")
        page.wait_for_function("document.getElementById('catalogStatus').textContent.includes('1 / 16')")
        assert page.locator("#verify").is_disabled()
        for k in ["confirmBoard","confirmBackup","confirmExp"]: page.locator("#"+k).check()
        assert page.locator("#verify").is_enabled()
        page.locator("#verify").click()
        page.locator("esp-web-install-button").wait_for()
        manifest=page.locator("esp-web-install-button").get_attribute("manifest")
        m=page.evaluate("(url)=>fetch(url).then(r=>r.json())",manifest)
        assert m["builds"][0]["chipFamily"]=="ESP32-S3" and m["builds"][0]["parts"][0]["offset"]==0
        actual=page.evaluate("async url=>Array.from(new Uint8Array(await (await fetch(url)).arrayBuffer()))",m["builds"][0]["parts"][0]["path"])
        assert bytes(actual)==image
        page.locator("#project").select_option("tracker")
        assert page.locator("#verify").is_disabled()
        assert page.locator("esp-web-install-button").count()==0
        page.locator("#project").select_option("igate")
        page.locator("#firmware").select_option("ca2rxu")
        assert page.locator("#safety").is_hidden() and page.locator("#originalLink").is_visible()
        page.locator("#firmware").select_option("sp7uto")
        page.unroute(raw+e["path"]+"/factory.bin")
        page.route(raw+e["path"]+"/factory.bin",lambda r:r.fulfill(body=b"\x00"*len(image),content_type="application/octet-stream",headers={"Access-Control-Allow-Origin":"*"}))
        for k in ["confirmBoard","confirmBackup","confirmExp"]: page.locator("#"+k).check()
        page.locator("#verify").click()
        page.wait_for_function("document.getElementById('verifyStatus').textContent.includes('SHA-256 mismatch')")
        assert page.locator("esp-web-install-button").count()==0
        assert not errors,errors
        browser.close()
finally:
    server.shutdown()
print("Mocked browser catalog/hash/manifest tests passed; no USB access.")
