"""Test local browser export; no connection to a live gateway."""
import json
from pathlib import Path
from tempfile import TemporaryDirectory
from playwright.sync_api import sync_playwright

root = Path(__file__).resolve().parents[1]
with sync_playwright() as p, TemporaryDirectory() as tmp:
    browser = p.chromium.launch()
    page = browser.new_page(accept_downloads=True)
    errors = []
    external = []
    page.on("pageerror", lambda err: errors.append(str(err)))
    def block(route):
        external.append(route.request.url)
        route.abort()
    page.route("http**/*", block)
    page.goto((root / "docs/config-generator/index.html").as_uri())
    for key, val in {"callsign":"SP0ABC-10","passcode":"12345","lat":"51°35.42′ N","lon":"01844.22E"}.items():
        page.locator("#"+key).fill(val)
    first = page.locator(".network").first
    first.locator('[data-field="ssid"]').fill("Example-AP")
    first.locator('[data-field="password"]').fill("example-pass")
    page.locator("#preset").select_option("local")
    page.locator("#confirmRadio").check()
    page.locator("#callsign").fill("SP7 UTO-10")
    page.locator("button[type=submit]").click()
    assert not page.locator("#download").is_enabled()
    page.locator("#callsign").fill("SP0ABC-10")
    page.locator("button[type=submit]").click()
    assert page.locator("#download").is_enabled(), page.locator("#result").inner_text()
    page.locator("#mobileTnc").check()
    page.locator("button[type=submit]").click()
    assert not page.locator("#download").is_enabled()
    page.locator("#mobileTrust").check()
    page.locator("button[type=submit]").click()
    assert page.locator("#download").is_enabled()
    page.locator("#add").click()
    assert not page.locator("#download").is_enabled()
    second = page.locator(".network").nth(1)
    second.locator('[data-field="ssid"]').fill("Backup-AP")
    second.locator('[data-field="password"]').fill("example-pass")
    second.locator('[data-field="dhcp"]').select_option("0")
    second.locator('[data-field="ip"]').fill("192.168.2.50")
    second.locator('[data-field="gateway"]').fill("192.168.2.1")
    page.locator("#failover").check()
    page.locator("button[type=submit]").click()
    assert page.locator("#download").is_enabled(), page.locator("#result").inner_text()
    with page.expect_download() as d:
        page.locator("#download").click()
    target = Path(tmp) / "config.json"
    d.value.save_as(target)
    c = json.loads(target.read_text())
    assert abs(c["beacon"]["latitude"] - (51+35.42/60)) < 1e-10
    assert abs(c["beacon"]["longitude"] - 18.737) < 1e-10
    assert c["tnc"]["enableServer"] is True
    assert c["tnc"]["kissProtocol"] is True and c["tnc"]["aprsBridgeActive"] is False
    assert c["lora"]["txActive"] is False
    assert c["digi"]["backupDigiMode"] is False
    assert c["wifi"]["aprsFailover"] is True
    assert c["wifi"]["AP"][1]["ip"] == "192.168.2.50"
    assert c["webadmin"]["active"] is True
    assert len({c["webadmin"]["password"], c["ota"]["password"], c["wifi"]["autoAP"]["password"]}) == 3
    # Existing backup: unchanged export, then explicit migration and profile change.
    legacy = json.loads(target.read_text())
    legacy["unknownFutureSection"] = {"flag": True}
    legacy["tnc"]["enableServer"] = False
    legacy["mqtt"]["password"] = "keep-this-secret"
    legacy["wifi"]["AP"][0].pop("dhcp")
    legacy["wifi"].pop("aprsFailover")
    src = Path(tmp) / "legacy.json"
    src.write_text(json.dumps(legacy))
    page.locator("#importFile").set_input_files(str(src))
    page.locator("#editPanel").wait_for(state="visible")
    page.locator("#reviewEdit").click()
    assert page.locator("#downloadEdit").is_enabled(), page.locator("#editResult").inner_text()
    with page.expect_download() as d:
        page.locator("#downloadEdit").click()
    result = Path(tmp) / "unchanged.json"
    d.value.save_as(result)
    assert json.loads(result.read_text()) == legacy
    broken = json.loads(src.read_text())
    broken["callsign"] = "SP7 UTO-10"
    bad = Path(tmp) / "bad-callsign.json"
    bad.write_text(json.dumps(broken))
    page.locator("#importFile").set_input_files(str(bad))
    page.locator('[data-path="callsign"]').wait_for()
    page.wait_for_function("document.querySelector('[data-path=callsign]').value === 'SP7 UTO-10'")
    page.locator("#reviewEdit").click()
    assert not page.locator("#downloadEdit").is_enabled()
    page.locator('[data-path="callsign"]').fill("SP0ABC-10")
    page.locator("#reviewEdit").click()
    assert page.locator("#downloadEdit").is_enabled(), page.locator("#editResult").inner_text()
    page.locator("#upgradeWifi").click()
    page.locator('[data-path="wifi.AP.0.dhcp"]').select_option("true")
    page.locator('[data-path="beacon.comment"]').fill("Modified beacon")
    page.locator('[data-path="beacon.latitude"]').fill("52°15′30″ N")
    page.locator('[data-path="beacon.longitude"]').fill("18,75")
    page.locator("#editProfile").select_option("wide1")
    page.locator("#applyProfile").click()
    page.locator("#reviewEdit").click()
    assert not page.locator("#downloadEdit").is_enabled()
    page.locator("#applyMobile").click()
    assert "8001" in page.locator("#editMobileInfo").inner_text()
    page.locator("#editConfirmRF").check()
    page.locator("#reviewEdit").click()
    assert not page.locator("#downloadEdit").is_enabled()
    page.locator("#editTncTrust").check()
    page.locator("#reviewEdit").click()
    assert page.locator("#downloadEdit").is_enabled(), page.locator("#editResult").inner_text()
    with page.expect_download() as d:
        page.locator("#downloadEdit").click()
    result = Path(tmp) / "modified.json"
    d.value.save_as(result)
    mod = json.loads(result.read_text())
    assert mod["unknownFutureSection"] == legacy["unknownFutureSection"]
    assert mod["mqtt"]["password"] == legacy["mqtt"]["password"]
    assert mod["wifi"]["AP"][0]["password"] == legacy["wifi"]["AP"][0]["password"]
    assert mod["beacon"]["comment"] == "Modified beacon"
    assert abs(mod["beacon"]["latitude"] - (52+15/60+30/3600)) < 1e-10
    assert mod["beacon"]["longitude"] == 18.75
    assert mod["digi"]["mode"] == 1 and mod["lora"]["txActive"] is True
    assert mod["tnc"]["enableServer"] is True and mod["tnc"]["kissProtocol"] is True
    assert mod["tnc"]["aprsBridgeActive"] is False
    assert "keep-this-secret" not in page.locator("#editDiff").inner_text()
    page.locator("#deviceType").select_option("tracker")
    assert page.locator("#igateWorkspace").is_hidden()
    page.locator("#trackerBase").fill("SP7UTO")
    page.locator("#trackerRole").select_option("bike")
    page.locator("#trackerBuild").click()
    page.locator("#trackerReview").click()
    assert not page.locator("#trackerDownload").is_enabled()
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert page.locator("#trackerDownload").is_enabled(), page.locator("#trackerResult").inner_text()
    with page.expect_download() as d:
        page.locator("#trackerDownload").click()
    tracker_path = Path(tmp) / "tracker.json"
    d.value.save_as(tracker_path)
    tracker = json.loads(tracker_path.read_text())
    assert tracker["beacons"][0]["callsign"] == "SP7UTO-4"
    assert len(tracker["beacons"]) == 3 and len(tracker["lora"]) == 4
    assert tracker["bluetooth"]["useBLE"] and tracker["bluetooth"]["useKISS"]
    tracker["unknownFuture"] = {"x": True}
    tracker["winlink"]["password"] = "private-tracker"
    tracker_path.write_text(json.dumps(tracker))
    page.locator("#trackerFile").set_input_files(str(tracker_path))
    page.wait_for_function("document.getElementById('trackerSource').textContent === 'tracker.json'")
    page.locator('[data-tracker-path="beacons.0.callsign"]').fill("SP7 UTO-4")
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert not page.locator("#trackerDownload").is_enabled()
    page.locator('[data-tracker-path="beacons.0.callsign"]').fill("SP7UTO-4")
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert page.locator("#trackerDownload").is_enabled()
    with page.expect_download() as d:
        page.locator("#trackerDownload").click()
    tr_result = Path(tmp) / "tracker-modified.json"
    d.value.save_as(tr_result)
    assert json.loads(tr_result.read_text()) == tracker
    page.locator("#trackerRole").select_option("train")
    page.locator("#trackerRole2").select_option("car")
    page.locator("#trackerRole3").select_option("bike")
    page.locator("#trackerBuild").click()
    assert page.locator('[data-tracker-path="beacons.0.callsign"]').input_value() == "SP7UTO-6"
    assert page.locator('[data-tracker-path="beacons.0.symbol"]').input_value() == "="
    assert page.locator('[data-tracker-path="beacons.0.overlay"]').input_value() == "/"
    assert page.locator('[data-tracker-path="beacons.1.callsign"]').input_value() == "SP7UTO-9"
    assert page.locator('[data-tracker-path="beacons.2.callsign"]').input_value() == "SP7UTO-4"
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert page.locator("#trackerDownload").is_enabled()
    page.locator("#trackerFile").set_input_files(str(tracker_path))
    page.wait_for_function("document.getElementById('trackerSource').textContent === 'tracker.json'")
    page.locator("#trackerFirmware").select_option("4")
    assert page.locator("#trackerRole4Label").is_visible()
    assert page.locator("#trackerMigration").is_visible()
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert not page.locator("#trackerDownload").is_enabled()
    page.locator("#trackerAppendRole").select_option("train")
    page.locator("#trackerAppend").click()
    assert page.locator('[data-tracker-path="beacons.3.callsign"]').input_value() == "SP7UTO-6"
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert page.locator("#trackerDownload").is_enabled()
    with page.expect_download() as d:
        page.locator("#trackerDownload").click()
    assert "SP7UTO" in d.value.suggested_filename
    four_path = Path(tmp) / "four.json"
    d.value.save_as(four_path)
    four = json.loads(four_path.read_text())
    assert four["beacons"][:3] == tracker["beacons"]
    assert four["unknownFuture"] == tracker["unknownFuture"]
    assert four["winlink"] == tracker["winlink"]
    page.locator("#trackerFirmware").select_option("3")
    page.locator("#trackerConfirm").check()
    page.locator("#trackerReview").click()
    assert not page.locator("#trackerDownload").is_enabled()
    assert page.locator('[data-tracker-path="beacons.3.callsign"]').input_value() == "SP7UTO-6"
    page.locator("#deviceType").select_option("igate")
    assert page.locator("#editPanel").is_visible()
    # Existing fork config must never be exported to upstream.
    page.locator("#igateFirmware").select_option("ca2rxu")
    assert page.locator("#upgradeWifi").is_hidden()
    assert page.locator('[data-path="tnc.tcpInjection"]').count() == 0
    page.locator("#editConfirmRF").check()
    page.locator("#reviewEdit").click()
    assert not page.locator("#downloadEdit").is_enabled()
    page.locator("#igateFirmware").select_option("sp7uto")
    assert page.locator('[data-path="tnc.tcpInjection"]').count() == 1
    # Build fresh original config from an isolated page.
    upstream_page = browser.new_page(accept_downloads=True)
    upstream_page.on("pageerror", lambda err: errors.append(str(err)))
    upstream_page.route("http**/*", block)
    upstream_page.goto((root / "docs/config-generator/index.html").as_uri())
    upstream_page.locator("#igateFirmware").select_option("ca2rxu")
    assert upstream_page.locator("#igateFailoverLabel").is_hidden()
    assert upstream_page.locator("#igateAllowlistLabel").is_hidden()
    for key, val in {"callsign":"SP0ABC-10","passcode":"12345","lat":"51.5","lon":"18.7"}.items():
        upstream_page.locator("#"+key).fill(val)
    upstream_page.locator('[data-field="ssid"]').fill("Example-AP")
    upstream_page.locator('[data-field="password"]').fill("example-pass")
    upstream_page.locator("#preset").select_option("standard")
    upstream_page.locator("#confirmRadio").check()
    upstream_page.locator("button[type=submit]").click()
    assert upstream_page.locator("#download").is_enabled(), upstream_page.locator("#result").inner_text()
    with upstream_page.expect_download() as d:
        upstream_page.locator("#download").click()
    assert "CA2RXU" in d.value.suggested_filename
    upfile = Path(tmp) / "upstream.json"
    d.value.save_as(upfile)
    upstream_config = json.loads(upfile.read_text())
    assert set(upstream_config["wifi"]["AP"][0]) == {"ssid","password"}
    assert "aprsFailover" not in upstream_config["wifi"]
    assert not {"tcpInjection","tcpAllowlist","mqttStats"}.intersection(upstream_config["tnc"])
    upstream_page.locator("#importFile").set_input_files(str(upfile))
    upstream_page.locator("#editPanel").wait_for(state="visible")
    upstream_page.locator("#reviewEdit").click()
    assert upstream_page.locator("#downloadEdit").is_enabled()
    upstream_page.locator("#igateFirmware").select_option("sp7uto")
    upstream_page.locator("#upgradeWifi").click()
    assert upstream_page.locator('[data-path="wifi.AP.0.dhcp"]').input_value() == "true"
    upstream_page.close()
    assert not errors, errors
    assert not external, external
    browser.close()
print("Browser export passed; no external requests")
