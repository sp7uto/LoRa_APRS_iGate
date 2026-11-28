const assert=require("node:assert/strict"),fs=require("node:fs"),vm=require("node:vm");
const source=fs.readFileSync("data_embed/script.js","utf8");
const fn=vm.runInNewContext("("+source.match(/function callsignInputOK\([\s\S]*?\n\}/)[0]+")");
for(const s of ["SP7UTO-10","sp7uto-10","N0CALL-10","TACTICAL"])assert(fn(s));
for(const s of ["","SP7 UTO-10"," SP7UTO-10","SP7UTO-10 ","SP7UTO- 10","SP7\tUTO","SP7\nUTO","SP7\rUTO","SP7\u00a0UTO","SP7\u200bUTO","SP7\0UTO","SP7UTO,10"])assert(!fn(s),JSON.stringify(s));
assert(fn("",true));assert(!fn(" ",true));
for(const p of ["src/web_utils.cpp","src/rp2350/config_post.cpp"]){const code=fs.readFileSync(p,"utf8");assert(code.indexOf("!callsign_input::valid(newCallsign)")>=0);assert(code.indexOf("!callsign_input::valid(newCallsign)")<code.indexOf("Config.wifiAPs = {}"));}
console.log("Callsign browser helper and pre-mutation guard tests passed");
