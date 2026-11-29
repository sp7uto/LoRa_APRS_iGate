const assert=require("node:assert/strict");
const fs=require("node:fs"),vm=require("node:vm");
const html=fs.readFileSync("docs/config-generator/index.html","utf8");
const ctx={module:{exports:{}},TextEncoder};vm.runInNewContext(html.match(/<script id="logic">([\s\S]*?)<\/script>/)[1],ctx);
const {buildConfig,staticOK}=ctx.module.exports;
const net={ssid:"Home",password:"example-wifi",dhcp:true,ip:"",gateway:"",subnet:"",dns1:"",dns2:""};
const v={callsign:"SP0ABC-10",lat:"51.5",lon:"18.7",passcode:"12345",server:"rotate.aprs2.net",port:"14580",radius:"50",interval:"15",networks:[net],apPassword:"example-AP-123",adminPassword:"example-WEB-123",otaPassword:"example-OTA-123",freq:"433775000",sf:"12",cr:"5",bw:"125000",confirmRadio:true,comment:"Test",tz:"0",failover:true};
let c=buildConfig(v);assert.equal(c.lora.txActive,false);assert.equal(c.digi.mode,0);assert.equal(c.aprs_is.messagesToRF,false);assert.equal(c.beacon.sendViaRF,false);assert.equal(c.beacon.symbol,"&");assert.equal(c.wifi.aprsFailover,false);assert.equal(c.webadmin.active,true);
const staticNet={...net,ssid:"Remote",dhcp:false,ip:"192.168.2.50",gateway:"192.168.2.1",subnet:"255.255.255.0",dns1:"9.9.9.9"};
assert(staticOK(staticNet));assert(!staticOK({...staticNet,subnet:"255.0.255.0"}));assert(!staticOK({...staticNet,gateway:"192.168.3.1"}));
c=buildConfig({...v,networks:[net,staticNet]});assert.equal(c.wifi.aprsFailover,true);assert.equal(c.wifi.AP[1].ip,"192.168.2.50");
for(const patch of [{callsign:"NOCALL-10"},{lat:""},{passcode:""},{confirmRadio:false},{networks:[net,net]},{networks:[{...net,ssid:"Bad "}]},{networks:[{...net,password:""}]},{networks:[{...staticNet,ip:"192.168.2.255"}]},{adminPassword:v.apPassword}])assert.throws(()=>buildConfig({...v,...patch}));
console.log("Configuration generator tests passed");

const {parseBackup,diffConfig,upgradeWiFi,applyProfile,validateEdited,safeDiffValue}=ctx.module.exports;
const legacy=JSON.parse(JSON.stringify(c));delete legacy.wifi.AP[0].dhcp;delete legacy.wifi.aprsFailover;legacy.mqtt.password="preserve-mqtt-secret";legacy.unknown={future:true};legacy.lora.txActive=false;
const imported=parseBackup(JSON.stringify(legacy));const edited=JSON.parse(JSON.stringify(imported));
assert.equal(diffConfig(imported,edited).length,0);
upgradeWiFi(edited);assert.equal(edited.wifi.AP[0].dhcp,true);assert.equal(edited.wifi.aprsFailover,false);
assert.equal(edited.mqtt.password,legacy.mqtt.password);assert.deepEqual(edited.unknown,legacy.unknown);
assert(!safeDiffValue("secret","wifi.AP.0.password").includes("secret"));
applyProfile(edited,"wide1");assert.equal(edited.digi.mode,1);assert.equal(edited.lora.txActive,true);assert.throws(()=>validateEdited(imported,edited,false));assert(validateEdited(imported,edited,true).length>0);
assert.throws(()=>parseBackup('{"__proto__":{}}'));assert.throws(()=>parseBackup('{"callsign":"SP0ABC"}'));
console.log("Import preservation and profile tests passed");

const {parseCoordinate}=ctx.module.exports;
const close=(a,b)=>assert(Math.abs(a-b)<1e-10,a+" != "+b);
for(const s of ["51.5903333333333","51,5903333333333","51°35.42′ N","N 51 35,42","51:35:25.2 N","51°35′25,2″ N","5135.42N"])close(parseCoordinate(s,"lat"),51+35.42/60);
for(const s of ["18.737","18,737","18°44.22' E","E 18 44 13.2","01844.22E"])close(parseCoordinate(s,"lon"),18.737);
close(parseCoordinate("51°35.42′ S","lat"),-(51+35.42/60));
close(parseCoordinate("W 18:44:13.2","lon"),-18.737);
assert.equal(parseCoordinate("-90","lat"),-90);assert.equal(parseCoordinate("180° E","lon"),180);
for(const s of [""," ","91","90 1","51 60","51 59 60","51E","-51N","+51S","N51N","51.5 20","51 30.5 2","51°35′25.2″ nonsense","1e1","51,2.3","5135.42","51:","--51"])assert.throws(()=>parseCoordinate(s,"lat"),s);
assert.throws(()=>parseCoordinate("180 0 0.1","lon"));assert.throws(()=>parseCoordinate("18N","lon"));
const converted=buildConfig({...v,lat:"51°35.42′ N",lon:"01844.22E"});close(converted.beacon.latitude,51+35.42/60);close(converted.beacon.longitude,18.737);
console.log("Coordinate format tests passed");

const {callsignInputOK}=ctx.module.exports;
for(const bad of ["SP7 UTO-10"," SP7UTO-10","SP7UTO-10 ","SP7UTO- 10","SP7\tUTO-10","SP7\nUTO-10","SP7\u00a0UTO-10","SP7\u200bUTO-10"]){
 assert(!callsignInputOK(bad));assert.throws(()=>buildConfig({...v,callsign:bad}));
 const broken=JSON.parse(JSON.stringify(c));broken.callsign=bad;
 assert.throws(()=>validateEdited(broken,broken,true));
 broken.callsign="SP7UTO-10";assert.doesNotThrow(()=>validateEdited(broken,broken,true));
 broken.tacticalCallsign=bad;assert.throws(()=>validateEdited(broken,broken,true));
}
assert.equal(buildConfig({...v,callsign:"sp7uto-10"}).callsign,"SP7UTO-10");
console.log("Callsign whitespace regression tests passed");

const {applyMobileTnc,mobileInfo,tncTrustNeeded}=ctx.module.exports;
assert.throws(()=>buildConfig({...v,mobileTnc:true}));
const mobile=buildConfig({...v,mobileTnc:true,mobileTrust:true});
assert.equal(mobile.tnc.enableServer,true);assert.equal(mobile.tnc.kissProtocol,true);assert.equal(mobile.tnc.aprsBridgeActive,false);assert.equal(mobile.lora.txActive,false);
assert(mobileInfo(mobile).includes("8001"));
const existing=JSON.parse(JSON.stringify(c));existing.tnc.futureKey=123;applyProfile(existing,"wide1");existing.beacon.sendViaRF=true;
const changed=JSON.parse(JSON.stringify(existing));applyMobileTnc(changed);
assert.deepEqual(changed.lora,existing.lora);assert.deepEqual(changed.digi,existing.digi);assert.deepEqual(changed.beacon,existing.beacon);assert.deepEqual(changed.wifi,existing.wifi);assert.deepEqual(changed.aprs_is,existing.aprs_is);
assert.equal(changed.tnc.futureKey,123);assert(tncTrustNeeded(existing,changed));
assert.throws(()=>validateEdited(existing,changed,true));assert.throws(()=>validateEdited(existing,changed,false,true));assert.doesNotThrow(()=>validateEdited(existing,changed,true,true));
assert.throws(()=>applyMobileTnc({...existing,digi:{...existing.digi,ecoMode:2}}));
assert.throws(()=>applyMobileTnc({...existing,lora:{...existing.lora,rxActive:false}}));
console.log("Mobile TCP KISS preset tests passed");

const {validTncList}=ctx.module.exports;
assert(validTncList("192.168.1.50 10.0.0.11"));assert(validTncList(""));
for(const bad of ["1.2.3.256","1.2.3.4/24","1.2.3.4,2.3.4.5","1.2.3.4 1.2.3.4","127.0.0.1","192.168.1.02"])assert(!validTncList(bad));
assert.equal(buildConfig({...v,mobileTnc:true,mobileTrust:true,mobileAllowlist:"192.168.1.50"}).tnc.tcpInjection,false);
const inject=JSON.parse(JSON.stringify(changed));inject.tnc.tcpInjection=true;
assert.throws(()=>validateEdited(changed,inject,true,true));inject.tnc.tcpAllowlist="192.168.1.50";assert.doesNotThrow(()=>validateEdited(changed,inject,true,true));
inject.tnc.mqttStats=true;assert.throws(()=>validateEdited(changed,inject,true,true));inject.mqtt.active=true;inject.mqtt.topic="lora";assert.doesNotThrow(()=>validateEdited(changed,inject,true,true));
console.log("TNC policy configuration tests passed");

const tc={module:{exports:{}},TextEncoder};vm.runInNewContext(html.match(/<script id="trackerLogic">([\s\S]*?)<\/script>/)[1],tc);
const {trackerBuild,trackerParse,trackerFill,trackerValidate,trackerKiss}=tc.module.exports;
for(const [role,ssid,setting] of [["bike",4,1],["runner",7,0],["car",9,2],["train",6,2]]){
 const t=trackerBuild("sp7uto",role,"local","v3gps",true,"example-password");
 assert.equal(t.beacons.length,3);assert.equal(t.lora.length,4);assert.equal(t.beacons[0].callsign,"SP7UTO-"+ssid);assert.equal(t.beacons[0].smartBeaconSetting,setting);
 assert(t.lora.every(x=>x.frequency===434855000&&x.spreadingFactor===9&&x.codingRate4===7));assert(t.bluetooth.active&&t.bluetooth.useKISS&&t.bluetooth.useBLE&&!t.bluetooth.sendNMEA);
 assert.doesNotThrow(()=>trackerValidate(t,"v3gps",true));assert.throws(()=>trackerValidate(t,"v3gps",false));
 assert.throws(()=>parseBackup(JSON.stringify(t)));
}
const t=trackerBuild("SP7UTO","bike","local","v3gps",false,"example-password");
assert.throws(()=>trackerParse(JSON.stringify(c)));assert.throws(()=>trackerBuild("SP7 UTO","bike","local","v3gps",true,"example-password"));
const old=JSON.parse(JSON.stringify(t));delete old.bluetooth.sendNMEA;old.unknown={future:true};old.winlink.password="private";const importedTracker=trackerParse(JSON.stringify(old));assert.equal(JSON.stringify(importedTracker),JSON.stringify(old));trackerFill(importedTracker);assert.equal(importedTracker.bluetooth.sendNMEA,false);assert.equal(importedTracker.winlink.password,"private");assert(importedTracker.unknown.future);
trackerKiss(importedTracker);assert.equal(importedTracker.bluetooth.active,true);
importedTracker.beacons[1].callsign="SP7 UTO-7";assert.throws(()=>trackerValidate(importedTracker,"v3gps",true));importedTracker.beacons[1].callsign="SP7UTO-7";importedTracker.lora[3].frequency=915000000;assert.throws(()=>trackerValidate(importedTracker,"v3gps",true));assert.doesNotThrow(()=>trackerValidate(importedTracker,"other",true));
assert.throws(()=>trackerParse(JSON.stringify({...t,beacons:t.beacons.slice(0,1)})));
assert(trackerBuild("SP7UTO","car","local","v3tnc",true,"example-password").other.disableGPS);
console.log("Tracker generator schema, roles, import, validation tests passed");

const train=trackerBuild("SP7UTO","train","local","v3gps",true,"example-password",["car","bike"]);assert.equal(train.beacons[0].symbol,"=");assert.equal(train.beacons[0].overlay,"/");assert.equal(train.beacons[0].callsign,"SP7UTO-6");assert.equal(train.bluetooth.deviceName,"SP7UTO-6");assert.equal(train.beacons[0].profileLabel,"Train");assert.equal(train.beacons[1].callsign,"SP7UTO-9");assert.equal(train.beacons[2].callsign,"SP7UTO-4");assert.doesNotThrow(()=>trackerValidate(train,"v3gps",true));assert.throws(()=>trackerBuild("SP7UTO","train","local","v3gps",true,"example-password",["train","bike"]));console.log("Train profile and three-slot selection tests passed");

const four=trackerBuild("SP7UTO","bike","local","v3gps",false,"example-password",["runner","car"],4);
assert.equal(four.beacons.length,4);assert.equal(four.beacons[3].callsign,"SP7UTO-6");assert.equal(four.beacons[3].symbol,"=");assert.doesNotThrow(()=>trackerValidate(four,"v3gps",true,4));assert.throws(()=>trackerValidate(four,"v3gps",true,3));assert.equal(trackerParse(JSON.stringify(four)).beacons.length,4);trackerFill(four);console.log("Four-slot target tests passed");

const {trackerFirmware,trackerAppendProfile}=tc.module.exports;
assert.equal(trackerFirmware(3).id,"ca2rxu");assert.equal(trackerFirmware(4).id,"sp7uto");assert.throws(()=>trackerFirmware(5));
const migrating=trackerBuild("SP7UTO","bike","local","v3gps",true,"example-password");migrating.unknown={future:42};migrating.winlink.password="keep";const before=JSON.stringify(migrating);trackerAppendProfile(migrating,"train");assert.equal(migrating.beacons.length,4);assert.equal(migrating.beacons[3].callsign,"SP7UTO-6");assert.equal(migrating.beacons[3].symbol,"=");const check=JSON.parse(JSON.stringify(migrating));check.beacons.pop();assert.equal(JSON.stringify(check),before);assert.throws(()=>trackerValidate(migrating,"v3gps",true,3));assert.doesNotThrow(()=>trackerValidate(migrating,"v3gps",true,4));assert.throws(()=>trackerAppendProfile(migrating,"car"));const dup=trackerBuild("SP7UTO","bike","local","v3gps",false,"example-password");assert.throws(()=>trackerAppendProfile(dup,"bike"));assert.equal(dup.beacons.length,3);
console.log("Firmware capability and explicit migration tests passed");

const {igateFirmware,igateDefaults,igateForkFields,assertIgateTarget}=ctx.module.exports;
const originalIgate=buildConfig({...v,firmware:"ca2rxu",failover:false,mobileTnc:true,mobileTrust:true});
assert.equal(igateForkFields(originalIgate).length,0);assert.equal(originalIgate.tnc.kissProtocol,true);assert.equal(originalIgate.wifi.AP[0].dhcp,undefined);assert.equal(originalIgate.lora.txActive,false);assert.equal(igateFirmware("ca2rxu").tncPolicy,false);
assert.throws(()=>buildConfig({...v,firmware:"ca2rxu",failover:false,networks:[staticNet]}));assert.throws(()=>buildConfig({...v,firmware:"ca2rxu",failover:true}));assert.throws(()=>buildConfig({...v,firmware:"ca2rxu",failover:false,mobileTnc:true,mobileTrust:true,mobileAllowlist:"192.168.1.50"}));
assert.throws(()=>assertIgateTarget(c,"ca2rxu"));assert.throws(()=>validateEdited(c,c,true,true,"ca2rxu"));
const upstreamEdited=JSON.parse(JSON.stringify(originalIgate));upstreamEdited.future={keep:true};applyProfile(upstreamEdited,"backup","ca2rxu");applyMobileTnc(upstreamEdited,"ca2rxu");assert.equal(igateForkFields(upstreamEdited).length,0);assert(upstreamEdited.future.keep);assert.throws(()=>upgradeWiFi(upstreamEdited,"ca2rxu"));
const migrated=JSON.parse(JSON.stringify(originalIgate));upgradeWiFi(migrated,"sp7uto");assert.equal(migrated.wifi.AP[0].dhcp,true);assert.equal(migrated.wifi.AP[0].password,originalIgate.wifi.AP[0].password);assert(igateForkFields(migrated).length>0);
console.log("iGate firmware variant schema and migration tests passed");

// Explicit complete upstream -> fork migration; input is immutable and repeat migration is idempotent.
{
 const {migrateIgate,igateDefaults,igateForkFields}=ctx.module.exports;
 const old=igateDefaults("ca2rxu");old.wifi.AP=[{ssid:"existing",password:"existing-password"}];old.future={keep:true};old.tnc.enableServer=true;old.lora.txActive=true;
 const snapshot=JSON.stringify(old);const next=migrateIgate(old);
 assert.equal(JSON.stringify(old),snapshot);
 assert.equal(next.wifi.AP[0].dhcp,true);assert.equal(next.wifi.AP[0].password,"existing-password");
 assert.equal(next.wifi.aprsFailover,false);assert.equal(next.tnc.enableServer,true);assert.equal(next.tnc.tcpInjection,false);assert.equal(next.tnc.tcpAllowlist,"");assert.equal(next.tnc.mqttStats,false);assert.equal(next.lora.txActive,true);assert(next.future.keep);
 assert.equal(JSON.stringify(migrateIgate(next)),JSON.stringify(next));assert.throws(()=>migrateIgate(old,"ca2rxu"));assert.throws(()=>migrateIgate({...old,tnc:[]}));
 next.tnc.tcpAllowlist="192.168.1.50";next.tnc.tcpInjection=true;next.wifi.AP[0].dhcp=false;assert.equal(JSON.stringify(migrateIgate(next)),JSON.stringify(next));
 assert(igateForkFields(next).length>0);
 console.log("Full iGate migration tests passed");
}
