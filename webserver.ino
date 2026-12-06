void handleRoot() { 
if (!MEP){
server.setContentLength(CONTENT_LENGTH_UNKNOWN);  
SendHTMLString("");
server.sendContent(RootHTMLString_1());
server.sendContent(RootHTMLString_2());
server.sendContent(RootHTMLString_4());
server.sendContent(RootHTMLString_3());
server.sendContent(RootHTMLString_5());
server.sendContent(RootHTMLString_6());
server.sendContent(RootHTMLString_7());
server.sendContent(RootHTMLString_11());
server.client().flush();
MyWaitLoop(100); // short pause so that the memory can be emptied
server.client().stop();
if (RebootNow) {
if (!Display) {
printStringWithShift("           ",ScrollTextTime);
sendCmdAll(CMD_SHUTDOWN,1);
}
printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime); 
ESP.restart();}
if (littleFSInit && ResetNow) {ResetClock();}}} // Settings to Standard - WLAN Access Data will be deleted


String RootHTMLString_1(){
/* &nbsp = Space | <meta http-equiv=\"refresh\" content=\"60\">\ = Refresh all 60 sec*/ 
String RefreshTime = F("60"); // Refresh Website after X seconds
  String HTMLString = F("");
  HTMLString = F("<!DOCTYPE html><html lang='en-GB'>"); 
  HTMLString += F("<head>");
  HTMLString += F("<title>LED hodiny</title>");
  HTMLString += F("<meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">");
  HTMLString += F("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
  HTMLString += "<meta http-equiv=\"refresh\" content=\""+RefreshTime+"\">";
  HTMLString += F("<style>");
  HTMLString += F("*{box-sizing:border-box}body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}h1{margin:8px 0 2px;color:#f0b35b;font-size:30px;font-weight:600}h2{margin:20px 0 10px;color:#f3eee6;font-size:16px;font-weight:600}h3{font-size:16px}h4,h6{color:#b9c3c6;font-size:14px}h5{font-size:20px}hr{border:0;border-top:1px solid #35414a!important;margin:18px 0!important}a{display:inline-block;margin:3px 4px 3px 0}button{border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;width:auto!important;min-width:88px;min-height:34px;height:auto!important;padding:6px 11px!important;white-space:nowrap;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer;transition:background .15s,border-color .15s}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}.footer-actions{display:flex;justify-content:flex-end;gap:10px;clear:both;margin:18px 0 0;padding-top:0}.footer-actions a{margin:0}.footer-actions button{min-width:110px!important;min-height:44px}button.danger{color:#ff7373!important;border-color:#713f43!important}button:disabled{opacity:.5}body>hr{margin-top:14px!important}p{margin:10px 0}");
  HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
  HTMLString += F("</head>");
  HTMLString += F("<body>");
  HTMLString += F("<h1>LED hodiny</h1>");
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}


String RootHTMLString_2(){ 
  String HTMLString = F("");
  HTMLString = F("<h2>Displej:</h2>");
  if (!Display) { 
  HTMLString += CreateButton("Display ZAP","mon","","110","10","");
  HTMLString += CreateButton("Display VYP","moff","","110","20","");} else {
  HTMLString += CreateButton("Display ZAP","mon","","110","10","");
  HTMLString += CreateButton("Display VYP","moff","","110","20","");}

  bool AutoScheduleEnabled = DisplayOnTime != "" || DisplayOffTime != "";
  if (!Display) {
  HTMLString += CreateButton("Display TEST","","","110","20","disabled");
  } else {
  HTMLString += CreateButton("Display TEST","mdt","","110","20","");
  }
  String AutoScheduleClass = AutoScheduleEnabled ? " selected" : "";
  HTMLString += "<a href=\"/cdof\"><button class=\"button" + AutoScheduleClass + "\">Auto ZAP/VYP</button></a>";
  HTMLString += F("<p></p>");
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}


String RootHTMLString_3(){
String HTMLString = F("<h2>Úroveň jasu:</h2>");
  if (!Display) {
  HTMLString += CreateButton("Úroveň",""," 1","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 2","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 3","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 4","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 5","80","10","disabled");}
  else {
  HTMLString += CreateButton("Úroveň","mb1"," 1","80","10","");
  HTMLString += CreateButton("Úroveň","mb2"," 2","80","10","");
  HTMLString += CreateButton("Uroven","mb3"," 3","80","10","");
  HTMLString += CreateButton("Úroveň","mb4"," 4","80","10","");
  HTMLString += CreateButton("Úroveň","mb5"," 5","80","10","");}
  HTMLString += F("<p></p>");
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}


String RootHTMLString_4(){ // Status Doublepoint
  String HTMLString = F("");
  HTMLString = F("<h2>Dvojtečka v hodinách:</h2>");
  if (!Display) {
  if (DoublePointStatus == 2){
  HTMLString += CreateButton("Blikání","","","80","10","disabled");} else {
  HTMLString += CreateButton("Blikání","","","80","10","disabled");}
  if (DoublePointStatus == 1){
  HTMLString += CreateButton("Trvale ZAP","","","130","10","disabled");} else {
  HTMLString += CreateButton("Trvale ZAP","","","130","10","disabled");}
  if (DoublePointStatus == 0){
  HTMLString += CreateButton("Trvale VYP","","","130","10","disabled");} else {
  HTMLString += CreateButton("Trvale VYP","","","130","10","disabled");}
  } else {
  if (DoublePointStatus == 2){
  HTMLString += CreateButton("Blikání","sdflash","","80","10","");} else {
  HTMLString += CreateButton("Blikání","sdflash","","80","10","");}
  if (DoublePointStatus == 1){
  HTMLString += CreateButton("Trvale ZAP","sdon","","130","10","");} else {
  HTMLString += CreateButton("Trvale ZAP","sdon","","130","10","");}
  if (DoublePointStatus == 0){
  HTMLString += CreateButton("Trvale VYP","sdoff","","130","10","");} else {
  HTMLString += CreateButton("Trvale VYP","sdoff","","130","10","");}}
  HTMLString += F("<p></p>");
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}


String RootHTMLString_5(){ // ScrollText Speedlevel
String HTMLString = F("");
  HTMLString = F("<h2>Rychlost posouvání textu:</h2>"); 
  if (!Display) { 
  HTMLString += CreateButton("Úroveň",""," 1","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 2","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 3","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 4","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 5","80","10","disabled");
  } else { 
  HTMLString += CreateButton("Úroveň","vlt1"," 1","80","10","");
  HTMLString += CreateButton("Úroveň","vlt2"," 2","80","10","");
  HTMLString += CreateButton("Úroveň","vlt3"," 3","80","10","");
  HTMLString += CreateButton("Úroveň","vlt4"," 4","80","10","");
  HTMLString += CreateButton("Úroveň","vlt5"," 5","80","10","");}
  HTMLString += F("<p></p>"); 
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}


String RootHTMLString_6(){ // Additional functions
String HTMLString = F("");
String EF = F("");
if (EnhancedFunctions) {
EF =  CreateButton("ZAP","zfon","","80","10","");
EF += CreateButton("VYP","zfoff","","80","10","");} else {
EF =  CreateButton("ZAP","zfon","","80","10","");
EF += CreateButton("VYP","zfoff","","80","10","");}
HTMLString = F("<h2>Datum a Narozeniny:</h2>");
HTMLString += EF;
if (EnhancedFunctions && GreetingsToday && GT1 != "") {
HTMLString += "<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\">ToDay: &nbsp;&nbsp;"+GT1+"</a>";} else {
if (EnhancedFunctions) {
HTMLString += "<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\">&nbsp;&nbsp;"+DateString+"</a>";} else {
HTMLString += F("<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\"></a>");}}
HTMLString += F("<p></p>");
HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
return HTMLString;}


String RootHTMLString_7() { // Display Weather Data from OpenWeatherMap
String HTMLString = F("");
String OWMA = F("");
if (AccessOpenWeatherMap) {
if (WeatherFunctions) {
OWMA =  CreateButton("ZAP","owmfon","","80","10","");
OWMA += CreateButton("VYP","owmfoff","","80","10","");} else {
OWMA =  CreateButton("ZAP","owmfon","","80","10","");
OWMA += CreateButton("VYP","owmfoff","","80","10","");}

if (WeatherFunctions && StatusOpenWeatherMap != "enabled" && Display) {
OWMA += CreateButton("POČASÍ","aowmn","","80","10","");} else {
OWMA += CreateButton("POČASÍ","aowmn","","80","10","disabled");}

if (!WeatherFunctions) {StatusOpenWeatherMap = F("disable");} else {
if (OWMAdjustChange) {StatusOpenWeatherMap = F("enabled"); OWMAdjustChange = false;}}
if (WeatherFunctions && StatusOpenWeatherMap == "enabled" && Display) {
OWMA += F("<a style=\"font-family:arial;color:aqua; font-size: 16px; font-weight: bold; margin-left: 40px;\">Stav: &nbsp;enabled</a>");} 
if (WeatherFunctions && StatusOpenWeatherMap == "OK" && Display) {
String WSTemp = String(temp, 0); WSTemp.trim();
if (IsNumeric(WSTemp) && IsNumeric(String(humidity))) {
OWMA += "<a style=\"font-family:arial;color:#27e835; font-size: 16px; font-weight: bold; margin-left: 40px;\">Stav: &nbsp;OK - "+OWMLastConnectionDateTime+"";
OWMA += "&nbsp;&nbsp;&nbsp;&nbsp;(OT=&nbsp;"+WSTemp+"°C &nbsp;/&nbsp; OH=&nbsp;"+String(humidity)+"%)</a>";} else {
OWMA += "<a style=\"font-family:arial;color:#ff525a; font-size: 16px; font-weight: bold; margin-left: 40px;\">Stav: &nbsp;Error - "+OWMLastConnectionDateTime+"</a>";}} 
if (WeatherFunctions && StatusOpenWeatherMap == "Error" && Display) {
OWMA += "<a style=\"font-family:arial;color:#ff525a; font-size: 16px; font-weight: bold; margin-left: 40px;\">Stav: &nbsp;Error - "+OWMLastConnectionDateTime+"</a>";}
if (WeatherFunctions && !Display) {
OWMA += F("<a style=\"font-family:arial;color:#ffcc00; font-size: 16px; margin-left: 40px;\">Stav: &nbsp;+++ Stahování údajů o počasí nepobíhá, když je displej vypnutý +++</a>");}
} else {
OWMA =  CreateButton("ZAP","owmfon","","80","10","disabled");
OWMA += CreateButton("VYP","owmfoff","","80","10","disabled");
OWMA += CreateButton("POČASÍ","aowmn","","80","10","disabled");
OWMA += F("<a style=\"font-family:arial;color:#ff525a;font-size: 16px; font-weight: bold; margin-left: 40px;\">OpenWeatherMap není aktivní !</a>");}
HTMLString =  F("<h2>Aktuální počasí z OpenWeatherMAP:</h2>");
HTMLString += OWMA;
HTMLString += F("<p></p>");
HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
return HTMLString;}


String RootHTMLString_11() { // Softwareversion
String HTMLString = F("");
HTMLString += F("<div class=\"footer-actions\"><a href=\"/reset\"><button class=\"button danger\">Reset !</button></a><a href=\"/reboot\"><button class=\"button\">Restart</button></a></div>");
HTMLString += F("</body>");
HTMLString += F("</html>");
return HTMLString;}


void HTMLAnswer(String WebFunction) {
server.sendHeader("Location", "/", true);
server.send(303, "text/plain", "");
}


void ActualWeather() {
String HTMLString = F(""); 
if (!await) {  
HTMLString = F("<!DOCTYPE html> <html lang='en-GB'>");
HTMLString += F("<head>");
HTMLString += F("<title>LED hodiny</title>");
HTMLString += F("<meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">");
HTMLString += F("<style>");
HTMLString += F("body { background-color: #585858; font-size: 36px; font-family: Arial, Helvetica, Sans-Serif; color: #F2F2F2; margin-left: 30px; }");
HTMLString += F("h1 { color: #2ECCFA; margin-top: 30px; margin-bottom: 0px; }");
HTMLString += F("h2 { font-size: 22px; margin-top: 0px; margin-bottom: 50px; }");
HTMLString += F("h3 { font-size: 16px; margin-top: 0px; margin-bottom: 50px; }");
HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
HTMLString += F("</head>");
HTMLString += F("<body>");
HTMLString += F("<h1>LED hodiny</h1>");
HTMLString += F("<a><br /></a>");
HTMLString += "<h2>Údaje o počasí z: "+OWMLastConnectionDateTime+"</h2>";
HTMLString += "<h3>"+WPweatherString+"</h3>";
HTMLString += F("<a href =\"/\"><button class=\"button\" style=\"margin-left: 10px;height: 48px; width: 180px;font-size: 16px;\">zpět na domovskou stránku</button></a>");
HTMLString += F("</body>");
HTMLString += F("</html>"); 
SendHTMLString(HTMLString);
HTMLString = F("");} else {PleaseWait();}}


void MatrixOn() {
if (!MEP) {  
if (!await){  
if (!Display) {
await = true;
MEP = true;    
if (SerialMonitor) {Serial.println(F("LED displej byl zapnut."));}  
printStringWithShift("           ",1);
sendCmdAll(CMD_SHUTDOWN,1);
ClockScrollIn(); // Clock scroll in
MyWaitLoop(100); // short wait
HTMLAnswer("MatrixOn");
Display = true; MEP = false; await = false;} else {HTMLAnswer("MatrixIsOn");}
} else {PleaseWait();}}}


void MatrixOff() { 
if (!await){  
if (Display) { 
await = true;   
dots = 1; // Doublepoint on  
Display = false;
if (WeatherFunctions) {StatusOpenWeatherMap = F("enabled");}  
HTMLAnswer("MatrixOff");
if (SerialMonitor) {Serial.println(F("LED displej byl vypnut."));} 
if (OwnerFirstName != "") { 
SText = Politeness(true);} else {SText = Politeness(false);}
printStringWithShift(SText.c_str(),ScrollTextTime);
printStringWithShift("           ",ScrollTextTime);  
sendCmdAll(CMD_SHUTDOWN,0); await = false;} else {HTMLAnswer("MatrixIsOff");}
} else {PleaseWait();}}


void DoublePointFlash() {
if (!await){      
DoublePointStatus = 2; // Make the Doublepoint of the clock flash
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointFlash");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin blika."));}
} else {PleaseWait();}}


void DoublePointOn() {
if (!await){  
DoublePointStatus = 1; // The Doublepoint of the clock is permanently ON
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointOn");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin je pernamentne zapnuta"));}
} else {PleaseWait();}}



void DoublePointOff() {
if (!await){  
DoublePointStatus = 0; // The Doublepoint of the clock is permanently OFF
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointOff");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin je pernamentne vypnuta"));}
} else {PleaseWait();}}


void BrightnessLevel1() {SetBrightnessLevel("L1", 1);}


void BrightnessLevel2() {SetBrightnessLevel("L2", 2);}


void BrightnessLevel3() {SetBrightnessLevel("L3", 3);}


void BrightnessLevel4() {SetBrightnessLevel("L4", 4);}


void BrightnessLevel5() {SetBrightnessLevel("L5", 5);}


void SetBrightnessLevel(String BLText, int BLInt) {
if (!await){
sendCmdAll(CMD_INTENSITY, BLInt-1);
Brightness = BLText;
if (littleFSInit) {
SetupSave("matrix_brightness.txt", Brightness);}
HTMLAnswer("BrightnessLevel"+String(BLInt));
if (SerialMonitor) {Serial.println("Uroven jasu "+String(BLInt)+" enabled");}
} else {PleaseWait();}}


void ScrollTextTimeLevel1() {
SetScrollTimeAndLevel(50,1);}


void ScrollTextTimeLevel2() { 
SetScrollTimeAndLevel(45,2); }


void ScrollTextTimeLevel3() { 
SetScrollTimeAndLevel(40,3);}


void ScrollTextTimeLevel4() {
SetScrollTimeAndLevel(35,4);}


void ScrollTextTimeLevel5() {  
SetScrollTimeAndLevel(30,5);}


void SetScrollTimeAndLevel(int STTime, int STLevel){
if (!await) {
await = true;   
ScrollTextTime = STTime; // Scrolling Text Speed  
if (littleFSInit) {
SetupSave("status_scrolltexttime.txt", String(STTime));}
HTMLAnswer("ScrollTextTimeLevel"+String(STLevel)+"");
if (SerialMonitor) {Serial.println("Uroven rychlosti posouvani textu "+String(STLevel)+" aktivovana");}
if (!Display) {sendCmdAll(CMD_SHUTDOWN, 1);
printStringWithShift("        +++  Toto je test rychlosti posouvani textu  +++           ",ScrollTextTime);
sendCmdAll(CMD_SHUTDOWN, 0);} else {
printStringWithShift("        +++  Toto je test rychlosti posouvani textu  +++           ",ScrollTextTime);
ClockScrollIn();} // Scroll the Time in the Display 
await = false;} else {PleaseWait();}}


void WeatherFunctionsOn() {
if (!await) {  
if (!WeatherFunctions) {
WeatherFunctions = true;
LastWeatherUpdate = 0;
OWMAdjustChange = true;
StatusOpenWeatherMap = F("enabled");
if (littleFSInit) {
SetupSave("status_weatherfunctions.txt", "On");} 
HTMLAnswer("WeatherFunctionsON1");
if (SerialMonitor) {Serial.println(F("OpenWeatherMap - Udaje o pocasi jsou zapnute"));}}
else {
HTMLAnswer("WeatherFunctionsON2");
if (SerialMonitor) {Serial.println(F("OpenWeatherMap - Udaje o pocasi jsou vypnute"));}}   
} else {PleaseWait();}}


void WeatherFunctionsOff() {
if (!await) {   
WeatherFunctions = false;
StatusOpenWeatherMap = F("disabled");
if (littleFSInit) {
SetupSave("status_weatherfunctions.txt", "Off");} 
HTMLAnswer("WeatherFunctionsOFF");
if (SerialMonitor) {Serial.println(F("OpenWeatherMap - Udaje o pocasi jsou vypnute"));}
} else {PleaseWait();}}


void EnhancedFunctionsOn() {
if (!await) {   
if (!EnhancedFunctions) {
EnhancedFunctions = true;
if (littleFSInit) {
SetupSave("status_enhancedfunctions.txt", "On");} 
HTMLAnswer("EnhancedFunctionsON1");} else {
HTMLAnswer("EnhancedFunctionsON2");}  
if (SerialMonitor) {Serial.println(F("Doplnkove funkce jsou zapnuty - (Datum, Narozeniny)"));} 
} else {PleaseWait();}}


void EnhancedFunctionsOff() {
if (!await) {   
EnhancedFunctions = false;
if (littleFSInit) {
SetupSave("status_enhancedfunctions.txt", "Off");} 
HTMLAnswer("EnhancedFunctionsOFF");
if (SerialMonitor) {Serial.println(F("Doplnkove funkce jsou vypnuty - (Datum, Narozeniny)"));}
} else {PleaseWait();}}


void GetAdjustments() {
String OWMAPI = F("");
String OWMCID = F("");
String CheckIP = F(""); 
String HTMLString = F("");
if (!await) { 
if (cip.length() > 15 || cip.length() < 7) {CheckIP = F("n/a");} else {CheckIP = cip;} // Check IP-Adresse
if (AccessOpenWeatherMap){OWMAPI = weatherKey; OWMCID = cityID;} else {OWMAPI = F("n/a");OWMCID = F("n/a");}
HTMLString = F("<!DOCTYPE html><html lang='en-GB'>");
HTMLString += F("<head>");
HTMLString += F("<title>LED hodiny</title>");
HTMLString += F("<meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">");
HTMLString += F("<style>");
HTMLString += F("body { background-color: #585858; font-size: 32px; font-family: Arial, Helvetica, Sans-Serif; color: #F2F2F2; margin-left: 30px; }");
HTMLString += F("h1 { color: #2ECCFA; margin-top: 30px; margin-bottom: 0px; }");
HTMLString += F("h2 { font-size: 18px; margin-top: 0px; margin-bottom: 10px; }");
HTMLString += F("h3 { font-size: 24px; margin-top: 0px; margin-bottom: 10px; }");
HTMLString += F("h4 { font-size: 14px; margin-top: 0px; margin-bottom: 1px; color: #ffcc00; float: right;}");
HTMLString += F("h5 { color: white; font-size: 16px; margin-top: 0px; margin-bottom: 10px; }");
HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
HTMLString += F("</head>");
HTMLString += F("<body>");
HTMLString += F("<h1>LED hodiny</h1>");
if (OwnerFirstName != "" && OwnerLastName != "") {
HTMLString += "<h2>( Majitel hodin:&nbsp;&nbsp;"+OwnerFirstName+" "+OwnerLastName+" )</h2>";}
HTMLString += F("<a><br /></a>");
HTMLString += F("<h3>Nastavení z captivního portálu</h3>");
HTMLString += F("<a><br /></a>");
HTMLString += "<h2>WLAN SSID:&nbsp;&nbsp;"+String(ssid)+"</h2>";
HTMLString += "<h2>IP-Adresa:&nbsp;&nbsp;&nbsp;"+CheckIP+"</h2>";
HTMLString += F("<a><br /></a>");
HTMLString += "<h2>OpenWeatherMap API-Key:&nbsp;&nbsp;"+OWMAPI+"</h2>";
if (WeatherFunctions && String(WeatherLocation) != "" && StatusOpenWeatherMap == "OK") {
HTMLString += "<h2>OpenWeatherMap City-ID:&nbsp;&nbsp;&nbsp;&nbsp;"+OWMCID+" ( "+String(WeatherLocation)+" )</h2>";} else {  
HTMLString += "<h2>OpenWeatherMap City-ID:&nbsp;&nbsp;&nbsp;&nbsp;"+OWMCID+"</h2>";}
HTMLString += F("<a><br /></a>");
HTMLString += F("<a href =\"/\"><button class=\"button\" style=\"margin-left: 1px; height: 48px; width: 160px\">zpět na domovskou stránku</button></a>");
HTMLString += F("<a><br /></a>");
HTMLString += F("<a><br /></a>");
HTMLString += F("</body>");
HTMLString += F("</html>");
SendHTMLString(HTMLString);
HTMLString = F("");
if (SerialMonitor) {Serial.println(F("Vyvola se nastaveni z pristupoveho bodu (Captivni portal)."));}}
else {PleaseWait();}}


String CreateButton(String BMark, String BHRef, String Blevel, String Bwidth, String BRmargin, String Bdisable) {
String HTMLString = F("");
bool selected = false;
if (BHRef == "mon") selected = Display;
else if (BHRef == "moff") selected = !Display;
else if (BHRef == "mb1") selected = Brightness == "L1";
else if (BHRef == "mb2") selected = Brightness == "L2";
else if (BHRef == "mb3") selected = Brightness == "L3";
else if (BHRef == "mb4") selected = Brightness == "L4";
else if (BHRef == "mb5") selected = Brightness == "L5";
else if (BHRef == "sdflash") selected = DoublePointStatus == 2;
else if (BHRef == "sdon") selected = DoublePointStatus == 1;
else if (BHRef == "sdoff") selected = DoublePointStatus == 0;
else if (BHRef == "vlt1") selected = ScrollTextTime == 50;
else if (BHRef == "vlt2") selected = ScrollTextTime == 45;
else if (BHRef == "vlt3") selected = ScrollTextTime == 40;
else if (BHRef == "vlt4") selected = ScrollTextTime == 35;
else if (BHRef == "vlt5") selected = ScrollTextTime == 30;
else if (BHRef == "zfon") selected = EnhancedFunctions;
else if (BHRef == "zfoff") selected = !EnhancedFunctions;
else if (BHRef == "owmfon") selected = WeatherFunctions;
else if (BHRef == "owmfoff") selected = !WeatherFunctions;
String selectionClass = selected ? " selected" : "";
HTMLString = "<a href=\"/"+BHRef+"\"><button class=\"button"+selectionClass+"\" style=\"margin-right: "+BRmargin+"px; height: 26px; width: "+Bwidth+"px;\" "+Bdisable+">"+BMark+Blevel+"</button></a>";
return HTMLString;}


void ResetClockSettings() {
if (!await) {   
String HTMLString = F("");
HTMLString = F("<!DOCTYPE html> <html lang='en-GB'>\
  <head>\
  <title>LED hodiny</title>\
  <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\
  <style>\
   body { background-color: #585858; font-size: 32px; font-family: Arial, Helvetica, Sans-Serif; color: #F2F2F2; margin-left: 30px; }\
   h1 { color: #2ECCFA; margin-top: 30px; margin-bottom: 0px; }\
   h2 { font-size: 22px; margin-top: 0px; margin-bottom: 10px; margin-left: 10px;}\
  </style>\
  </head>\
    <body>\
    <h1>LED hodiny</h1>\
     <h2>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;LED Hodiny Reset !</h2>\
     <h2>(Přístupová data WLAN budou vymazána)</h2>\
     <a><br /></a>\
     <h2>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nyní resetujte maticové hodiny LED ?</h2>\
     <a><br /></a>\
     <a href =\"/goreset\"><button class=\"button\" style=\"margin-left: 70px;height: 48px; width: 110px; font-size: 22px; color: red\">Ano</button></a>\
     <a href =\"/\"><button class=\"button\" style=\"margin-left: 80px;height: 48px; width: 110px; font-size: 22px;\">Ne</button></a>\
  </body>\
    </html>");  
SendHTMLString(HTMLString);
HTMLString = F("");
} else {PleaseWait();}}


void ResetClockYes() { 
if (!await) { 
HTMLAnswer("ResetClockYes");
ResetNow = true; // Reset - Default Settings 
} else {PleaseWait();}}


void RebootClock()
{
if (!await) {   
HTMLAnswer("RebootClock");
RebootNow = true;
} else {PleaseWait();}}


void SiteNotFound(){
String HTMLString = F("");
HTMLString = F("<!DOCTYPE html> <html lang='en-GB'>\
  <head>\
  <title>LED hodiny</title>\
  <meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">\
  <style>\
   body { background-color: #585858; font-size: 36px; font-family: Arial, Helvetica, Sans-Serif; color: #F2F2F2; margin-left: 30px; }\
   h1 { color: #2ECCFA; margin-top: 30px; margin-bottom: 0px; }\
   h2 { font-size: 26px; margin-top: 0px; margin-bottom: 50px; }\
  </style>\
  </head>\
    <body>\
    <h1>LED hodiny</h1>\
    <a><br /></a>\
    <h2>Tato stránka nebyla nalezena !</h2>\
    <a href =\"/\"><button class=\"button\" style=\"margin-left: 10px;height: 48px; width: 180px;font-size: 16px;\">zpět na domovskou stránku</button></a>\
  </body>\
    </html>"); 
SendHTMLString(HTMLString);
HTMLString = F("");}


String EscapeHTMLAttribute(String value) {
  value.replace("&", "&amp;");
  value.replace("\"", "&quot;");
  value.replace("<", "&lt;");
  value.replace(">", "&gt;");
  value.replace("'", "&#39;");
  return value;
}

bool NormalizeDisplayTime(String &value) {
  value.trim();
  if (value == "") {return true;}
  if (value.length() == 4 && value.charAt(1) == ':') {value = "0" + value;}
  if (value.length() != 5 || value.charAt(2) != ':') {return false;}
  if (!isDigit(value.charAt(0)) || !isDigit(value.charAt(1)) ||
      !isDigit(value.charAt(3)) || !isDigit(value.charAt(4))) {return false;}
  int hour = value.substring(0, 2).toInt();
  int minute = value.substring(3, 5).toInt();
  return hour < 24 && minute < 60;
}

void SendDisplayAutoOnOffForm(String onTime, String offTime, String errorMessage) {
  String HTMLString = F("<!doctype html><html lang='cs'><head><meta charset='utf-8'>");
  HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'><title>LED hodiny</title>");
  HTMLString += F("<style>*,*::before,*::after{box-sizing:border-box}body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 6px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}label{display:block;margin:12px 0 5px;color:#c6cecb}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}.form-actions{display:flex;gap:12px;margin:12px 0}.form-actions>button{flex:1;min-width:0}button{width:auto;min-height:38px;padding:8px 14px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 14px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{border-color:#f0b35b}.form-note{text-align:center;color:#f0b35b;font-size:12px}.form-error{margin:12px 0 0;color:#ff7373;font-weight:600}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:20px 16px}}</style></head>");
  HTMLString += F("<body><main class='form-signin'><form action='/cdof' method='post'>");
  HTMLString += F("<h1>LED hodiny</h1><h5>(Automatické zapínání LED displeje)</h5>");
  HTMLString += "<label for='DOnT'>Displej zapnut v čase:</label><input type='text' maxlength='5' name='DOnT' id='DOnT' value='" + EscapeHTMLAttribute(onTime) + "'>";
  HTMLString += "<label for='DOffT'>Displej vypnut v čase:</label><input type='text' maxlength='5' name='DOffT' id='DOffT' value='" + EscapeHTMLAttribute(offTime) + "'>";
  HTMLString += F("<p class='form-note'>Prázdný formulář deaktivuje funkci</p><div class='form-actions'>");
  HTMLString += F("<button type='submit'>Uložit</button><button type='button' onclick=\"window.location.href='/'\">Zrušit</button></div>");
  if (errorMessage != "") {HTMLString += "<p class='form-error' role='alert'>" + errorMessage + "</p>";}
  HTMLString += F("</form></main></body></html>");
  SendHTMLString(HTMLString);
}

void ChangeDisplayAutoOnOff() {
  if (await) {PleaseWait(); return;}

  if (server.method() != HTTP_POST) {
    SendDisplayAutoOnOffForm(FDOnTime, FDOffTime, "");
    return;
  }

  String newOnTime = server.arg("DOnT");
  String newOffTime = server.arg("DOffT");
  bool validOnTime = NormalizeDisplayTime(newOnTime);
  bool validOffTime = NormalizeDisplayTime(newOffTime);
  if (!validOnTime || !validOffTime || (newOnTime != "" && newOnTime == newOffTime)) {
    SendDisplayAutoOnOffForm(newOnTime, newOffTime, "Zadejte čas ve formátu HH:MM v rozsahu 00:00–23:59. Časy zapnutí a vypnutí musí být rozdílné.");
    return;
  }

  if (!littleFSInit) {
    SendDisplayAutoOnOffForm(newOnTime, newOffTime, "Nastavení se nepodařilo uložit do LittleFS.");
    return;
  }

  bool saved = true;
  if (newOnTime != "") {saved = SetupSave("display-on-time.txt", newOnTime) && saved;}
  else if (LittleFS.exists("/display-on-time.txt")) {saved = LittleFS.remove("/display-on-time.txt") && saved;}

  if (newOffTime != "") {saved = SetupSave("display-off-time.txt", newOffTime) && saved;}
  else if (LittleFS.exists("/display-off-time.txt")) {saved = LittleFS.remove("/display-off-time.txt") && saved;}

  if (saved) {saved = SetupSave("display-change-time.txt", "True");}
  if (!saved) {
    SendDisplayAutoOnOffForm(newOnTime, newOffTime, "Nastavení se nepodařilo uložit do LittleFS.");
    return;
  }

  DisplayOnTime = newOnTime;
  DisplayOffTime = newOffTime;
  FDOnTime = newOnTime;
  FDOffTime = newOffTime;
  RebootNow = true;
  server.sendHeader("Location", "/", true);
  server.send(303, "text/plain", "");
}


void DisplayCheck() {
if (!await) {
await = true; 
char  MDC   = '9' + 2; // Full Display ON
String MDCShow = "      "+String(MDC)+String(MDC)+String(MDC)+String(MDC);
HTMLAnswer("DisplayCheck");
printStringWithShift3(MDCShow.c_str(),ScrollTextTime);
HandleOTAandWebServer();
MyWaitLoop(8000); // Short wait (8 seconds)
HandleOTAandWebServer();
printStringWithShift3("      ",ScrollTextTime);
HandleOTAandWebServer();
ClockScrollIn(); // Scroll the time in the Display 
await = false; 
} else {HTMLAnswer("NoDisplayCheck");}}


void PleaseWait() {
String HTMLString;
HTMLString = F("<!DOCTYPE html><html lang='en-GB'>");
HTMLString += F("<head>");
HTMLString += F("<title>LED hodiny</title>");
HTMLString += F("<meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">");
HTMLString += F("<style>");
HTMLString += F("body { background-color: #585858; font-size: 32px; font-family: Arial, Helvetica, Sans-Serif; color: #F2F2F2; text-align: center;}");
HTMLString += F("h1 { font-size: 64px; color: #2ECCFA; margin-top: 30px; margin-bottom: 0px; text-align: center;}");
HTMLString += F("h2 { font-size: 48px; margin-top: 0px; margin-bottom: 10px; text-align: center;}");
HTMLString += F("h3 { font-size: 36px; margin-top: 0px; margin-bottom: 10px; text-align: center;}");
HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
HTMLString += F("</head>");
HTMLString += F("<body>");
HTMLString += F("<h1>LED hodiny</h1>");
HTMLString += F("<a><br /></a>");
HTMLString += F("<h2>Čekejte prosím ...</h2>");
if (Display) {
HTMLString += F("<h3>(Dokud se čas znovu nezobrazí LED displeji)</h3>");}
HTMLString += F("<a><br /></a>");
HTMLString += F("<a href =\"/\"><button class=\"button\" style=\"margin-left: 10px;height: 48px; width: 180px;font-size: 16px;\">zpět na domovskou stránku</button></a>");
HTMLString += F("</body>");
HTMLString += F("</html>");
server.send(200, "text/html", HTMLString); 
Serial.println(F("Čekejte prosím ..."));}


String HTTPCodeText(int httpcode) {
String TempHTTPCodeText = F("k.A.");  
if (httpcode == -1) {TempHTTPCodeText = F("ERROR_CONNECTION_REFUSED");}  
if (httpcode == -2) {TempHTTPCodeText = F("ERROR_SEND_HEADER_FAILED");} 
if (httpcode == -3) {TempHTTPCodeText = F("ERROR_SEND_PAYLOAD_FAILED");} 
if (httpcode == -4) {TempHTTPCodeText = F("ERROR_NOT_CONNECTED");} 
if (httpcode == -5) {TempHTTPCodeText = F("ERROR_CONNECTION_LOST");} 
if (httpcode == -6) {TempHTTPCodeText = F("ERROR_NO_STREAM");} 
if (httpcode == -7) {TempHTTPCodeText = F("ERROR_NO_HTTP_SERVER");} 
if (httpcode == -8) {TempHTTPCodeText = F("ERROR_TOO_LESS_RAM");} 
if (httpcode == -9) {TempHTTPCodeText = F("ERROR_ENCODING");} 
if (httpcode == -10) {TempHTTPCodeText = F("ERROR_STREAM_WRITE");} 
if (httpcode == -11) {TempHTTPCodeText = F("ERROR_READ_TIMEOUT");}

if (httpcode == 100) {TempHTTPCodeText = F("Continue");}
if (httpcode == 101) {TempHTTPCodeText = F("Switching Protocols");}
if (httpcode == 102) {TempHTTPCodeText = F("Processing (WebDAV)");}
if (httpcode == 200) {TempHTTPCodeText = F("OK");}
if (httpcode == 201) {TempHTTPCodeText = F("Created");}
if (httpcode == 202) {TempHTTPCodeText = F("Accepted");}
if (httpcode == 203) {TempHTTPCodeText = F("Non-Authoritative Information");}
if (httpcode == 204) {TempHTTPCodeText = F("No Content");}
if (httpcode == 205) {TempHTTPCodeText = F("Reset Content");}
if (httpcode == 206) {TempHTTPCodeText = F("Partial Content");}
if (httpcode == 207) {TempHTTPCodeText = F("Multi-Status (WebDAV)");}
if (httpcode == 208) {TempHTTPCodeText = F("Already Reported (WebDAV)");}
if (httpcode == 226) {TempHTTPCodeText = F("IM Used");}

if (httpcode == 300) {TempHTTPCodeText = F("Multiple Choices");}
if (httpcode == 301) {TempHTTPCodeText = F("Moved Permanently");}
if (httpcode == 302) {TempHTTPCodeText = F("Found");}
if (httpcode == 303) {TempHTTPCodeText = F("See Other");}
if (httpcode == 304) {TempHTTPCodeText = F("Not Modified");}
if (httpcode == 305) {TempHTTPCodeText = F("Use Proxy");}
if (httpcode == 306) {TempHTTPCodeText = F("(Unused)");}
if (httpcode == 307) {TempHTTPCodeText = F("Temporary Redirect");}
if (httpcode == 308) {TempHTTPCodeText = F("Permanent Redirect (experimental)");}

if (httpcode == 400) {TempHTTPCodeText = F("Bad Request");}
if (httpcode == 401) {TempHTTPCodeText = F("Unauthorized");}
if (httpcode == 402) {TempHTTPCodeText = F("Payment Required");}
if (httpcode == 403) {TempHTTPCodeText = F("Forbidden");}
if (httpcode == 404) {TempHTTPCodeText = F("Not Found");}
if (httpcode == 405) {TempHTTPCodeText = F("Method Not Allowed");}
if (httpcode == 406) {TempHTTPCodeText = F("Not Acceptable");}
if (httpcode == 407) {TempHTTPCodeText = F("Proxy Authentication Required");}
if (httpcode == 408) {TempHTTPCodeText = F("Request Timeout");}
if (httpcode == 409) {TempHTTPCodeText = F("Conflict");}
if (httpcode == 410) {TempHTTPCodeText = F("Gone");}
if (httpcode == 411) {TempHTTPCodeText = F("Length Required");}
if (httpcode == 412) {TempHTTPCodeText = F("Precondition Failed");}
if (httpcode == 413) {TempHTTPCodeText = F("Request Entity Too Large");}
if (httpcode == 414) {TempHTTPCodeText = F("Request-URI Too Long");}
if (httpcode == 415) {TempHTTPCodeText = F("Unsupported Media Type");}
if (httpcode == 416) {TempHTTPCodeText = F("Requested Range Not Satisfiable");}
if (httpcode == 417) {TempHTTPCodeText = F("Expectation Failed");}
if (httpcode == 418) {TempHTTPCodeText = F("I'm a teapot (RFC 2324)");}
if (httpcode == 420) {TempHTTPCodeText = F("Enhance Your Calm (Twitter)");}
if (httpcode == 422) {TempHTTPCodeText = F("Unprocessable Entity (WebDAV)");}
if (httpcode == 423) {TempHTTPCodeText = F("Locked (WebDAV)");}
if (httpcode == 424) {TempHTTPCodeText = F("Failed Dependency (WebDAV)");}
if (httpcode == 425) {TempHTTPCodeText = F("Reserved for WebDAV");}
if (httpcode == 426) {TempHTTPCodeText = F("Upgrade Required");}
if (httpcode == 428) {TempHTTPCodeText = F("Precondition Required");}
if (httpcode == 429) {TempHTTPCodeText = F("Too Many Requests");}
if (httpcode == 431) {TempHTTPCodeText = F("Request Header Fields Too Large");}
if (httpcode == 444) {TempHTTPCodeText = F("No Response (Nginx)");}
if (httpcode == 449) {TempHTTPCodeText = F("Retry With (Microsoft)");}
if (httpcode == 450) {TempHTTPCodeText = F("Blocked by Windows Parental Controls (Microsoft)");}
if (httpcode == 451) {TempHTTPCodeText = F("Unavailable For Legal Reasons");}
if (httpcode == 499) {TempHTTPCodeText = F("Client Closed Request (Nginx)");}

if (httpcode == 500) {TempHTTPCodeText = F("Internal Server Error");}
if (httpcode == 501) {TempHTTPCodeText = F("Not Implemented");}
if (httpcode == 502) {TempHTTPCodeText = F("Bad Gateway");}
if (httpcode == 503) {TempHTTPCodeText = F("Service Unavailable");}
if (httpcode == 504) {TempHTTPCodeText = F("Gateway Timeout");}
if (httpcode == 505) {TempHTTPCodeText = F("HTTP Version Not Supported");}
if (httpcode == 506) {TempHTTPCodeText = F("Variant Also Negotiates (Experimental)");}
if (httpcode == 507) {TempHTTPCodeText = F("Insufficient Storage (WebDAV)");}
if (httpcode == 508) {TempHTTPCodeText = F("Loop Detected (WebDAV)");}
if (httpcode == 509) {TempHTTPCodeText = F("Bandwidth Limit Exceeded (Apache)");}
if (httpcode == 510) {TempHTTPCodeText = F("Not Extended");}
if (httpcode == 511) {TempHTTPCodeText = F("Network Authentication Required");}
if (httpcode == 598) {TempHTTPCodeText = F("Network read timeout error");}
if (httpcode == 599) {TempHTTPCodeText = F("Network connect timeout error");}
return String(httpcode) + " - " + TempHTTPCodeText;}
