// Web Server Homepage
void handleRoot() { 
// send Data
if (!MEP){
server.setContentLength(CONTENT_LENGTH_UNKNOWN);  
SendHTMLString(""); // Send HTMLString                    
server.sendContent(RootHTMLString_1());  // 1. Part
server.sendContent(RootHTMLString_2());  // 2. Part
server.sendContent(RootHTMLString_3());  // 3. Part
server.sendContent(RootHTMLString_4());  // 4. Part
server.sendContent(RootHTMLString_5());  // 5. Part
server.sendContent(RootHTMLString_6());  // 6. Part
server.sendContent(RootHTMLString_7());  // 7. Part
server.sendContent(RootHTMLString_11()); // 11. Part
server.client().flush();
MyWaitLoop(100); // short pause so that the memory can be emptied
server.client().stop();
if (RebootNow) {
if (!Display) {
printStringWithShift("           ",ScrollTextTime);
sendCmdAll(CMD_SHUTDOWN,1); // Display on  
} // Switch on Display when off  
printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime); 
ESP.restart();} // Restart Clock
if (littleFSInit && ResetNow) {ResetClock();}}} // Settings to Standard - WLAN Access Data will be deleted

/********************************************************************************************************************************************************/

String RootHTMLString_1(){
/* &nbsp = Space | <meta http-equiv=\"refresh\" content=\"60\">\ = Refresh all 60 sec*/ 
String RefreshTime = F("60"); // Refresh Website after X seconds
  String HTMLString = F("");
  // Check HTML Substring
// 1. Part of the HTML string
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

/********************************************************************************************************************************************************/

String RootHTMLString_2(){ 
// Selection of brightness of the Matrix and Runtime of the Clock
  String HTMLString = F("");
  // 2. Teil des HTML-Strings
  HTMLString = F("<h2>Displej: ZAP / VYP / TEST / Úrovně jasu:</h2>");
  if (!Display) { 
  HTMLString += CreateButton("Display ZAP","mon","","110","10","");
  HTMLString += CreateButton("Display VYP","moff","","110","20","");
  HTMLString += CreateButton("Display TEST","","","110","20","disabled");} else {
  HTMLString += CreateButton("Display ZAP","mon","","110","10","");
  HTMLString += CreateButton("Display VYP","moff","","110","20","");
  HTMLString += CreateButton("Display TEST","mdt","","110","20","");}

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
  return HTMLString;}

/********************************************************************************************************************************************************/

String RootHTMLString_3(){
String HTMLString = F("");
String DisplayAutomaticOnOff = F("");  
// Display automatically ON/OFF if specified in Access Point
  if (DisplayOnTime != "" && DisplayOffTime != ""){
  DisplayAutomaticOnOff = "Automatické zapínání displeje v &nbsp;"+FDOnTime+"&nbsp;&nbsp; hodin<br />Automatické vypínání displeje v &nbsp;"+FDOffTime+"&nbsp;&nbsp; hodin";} else {
  if (DisplayOnTime == "" && DisplayOffTime == ""){
  DisplayAutomaticOnOff = F("Automatické zapínání displeje je zakázáno");} else {  
  if (DisplayOnTime != ""){
  DisplayAutomaticOnOff = "Automatické zapínání displeje v &nbsp;"+FDOnTime+"&nbsp;&nbsp; hodin";} else {
  if (DisplayOffTime != ""){
  DisplayAutomaticOnOff = "Automatické vypínání displeje v &nbsp;"+FDOffTime+"&nbsp;&nbsp; hodin";}}}}
// 3. Part of the HTML string
HTMLString = "<h4>"+DisplayAutomaticOnOff+"</h4>";
HTMLString += F("<a href =\"/cdof\"><button class=\"button\" style=\"margin-right: 10px; height: 24px; font-size: 14px; font-weight: bold; width: 80px;\">Změnit</button></a>");
HTMLString += F("<p></p>");
HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
return HTMLString;}  

/********************************************************************************************************************************************************/

String RootHTMLString_4(){ // Status Doublepoint
  String HTMLString = F("");
  // 4. Part of the HTML string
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

/********************************************************************************************************************************************************/

String RootHTMLString_5(){ // ScrollText Speedlevel
String HTMLString = F("");
  // 5. Part of the HTML string
  HTMLString = F("<h2>Rychlost posouvání textu:</h2>"); 
  if (!Display) { 
  HTMLString += CreateButton("Úroveň",""," 1","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 2","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 3","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 4","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 5","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 6","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 7","80","10","disabled");
  HTMLString += CreateButton("Úroveň",""," 8","80","10","disabled");
  } else { 
  HTMLString += CreateButton("Úroveň","vlt1"," 1","80","10","");
  HTMLString += CreateButton("Úroveň","vlt2"," 2","80","10","");
  HTMLString += CreateButton("Úroveň","vlt3"," 3","80","10","");
  HTMLString += CreateButton("Úroveň","vlt4"," 4","80","10","");
  HTMLString += CreateButton("Úroveň","vlt5"," 5","80","10","");
  HTMLString += CreateButton("Úroveň","vlt6"," 6","80","10","");
  HTMLString += CreateButton("Úroveň","vlt7"," 7","80","10","");
  HTMLString += CreateButton("Úroveň","vlt8"," 8","80","10","");}
  HTMLString += F("<p></p>"); 
  HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
  return HTMLString;}

/********************************************************************************************************************************************************/

String RootHTMLString_6(){ // Additional functions
String HTMLString = F("");
String EF = F("");
if (EnhancedFunctions) {
EF =  CreateButton("ZAP","zfon","","80","10","");
EF += CreateButton("VYP","zfoff","","80","10","");} else {
EF =  CreateButton("ZAP","zfon","","80","10","");
EF += CreateButton("VYP","zfoff","","80","10","");}
// 6. Part of the HTML string
HTMLString = F("<h2>Doplňkové funkce &nbsp;ZAP / VYP: &nbsp;(Datum, Narozeniny)</h2>");
HTMLString += EF; // Additional functions (date, birthdays) - ON/OFF
if (EnhancedFunctions && GreetingsToday && GT1 != "") { // GT1 = Birthdays and other Greetings   
HTMLString += "<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\">ToDay: &nbsp;&nbsp;"+GT1+"</a>";} else { // Additional features
if (EnhancedFunctions) {
HTMLString += "<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\">&nbsp;&nbsp;"+DateString+"</a>";} else {
HTMLString += F("<a style=\"font-family:arial; color: aqua; font-size: 16px; margin-left: 40px;\"></a>");}}
HTMLString += F("<p></p>");
HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
return HTMLString;}

/********************************************************************************************************************************************************/

String RootHTMLString_7() { // Display Weather Data from OpenWeatherMap
// Enable/disable Weather Data
String HTMLString = F("");
String OWMA = F("");
// Show OpenWeatherMap Status or not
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
if (IsNumeric(WSTemp) && IsNumeric(String(humidity))) { // Check Temperatur und Luftfeuchte 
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
// 7. Part of the HTML string  
HTMLString =  F("<h2>Zobrazit aktuální údaje o počasí z ---OpenWeatherMAP--- &nbsp; ZAP / VYP / POČASÍ / STAV:</h2>");
HTMLString += OWMA;
HTMLString += F("<p></p>");
HTMLString += F("<hr style=\"border-top: 3px solid #095484;margin-left: 0px;width: auto;\">");
return HTMLString;}

/********************************************************************************************************************************************************/

String RootHTMLString_11() { // Softwareversion
String HTMLString = F("");
String rtime = F("");
rtime = runtime(); // Clock Runtime
// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// int ESPRAM = ESP.getMaxFreeBlockSize() / 1024;  // Check RAM
int ESPRAM = ESP.getFreeHeap() / 1024; // Check RAM
String ESPCore = ESP.getCoreVersion() + "&nbsp; (LOLIN / WEMOS D1 mini)"; // Lolin (Wemos) D1 Mini Core Version
// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
HTMLString += F("<div class=\"footer-actions\"><a href=\"/reset\"><button class=\"button danger\">Reset !</button></a><a href=\"/reboot\"><button class=\"button\">Restart</button></a></div>");
HTMLString += F("</body>");
HTMLString += F("</html>");
return HTMLString;}

/********************************************************************************************************************************************************/ 

void HTMLAnswer(String WebFunction) {
server.sendHeader("Location", "/", true);
server.send(303, "text/plain", "");
}

/********************************************************************************************************************************************************/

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
SendHTMLString(HTMLString); // Send HTMLString 
HTMLString = F("");} else {PleaseWait();}}

/********************************************************************************************************************************************************/

// Matrix On
void MatrixOn() {
if (!MEP) {  
if (!await){  
if (!Display) {
await = true;
MEP = true;    
if (SerialMonitor) {Serial.println(F("LED displej byl zapnut."));}  
printStringWithShift("           ",1);
sendCmdAll(CMD_SHUTDOWN,1); // // Display on
ClockScrollIn(); // Clock scroll in
MyWaitLoop(100); // short wait
HTMLAnswer("MatrixOn");
Display = true; MEP = false; await = false;} else {HTMLAnswer("MatrixIsOn");}
} else {PleaseWait();}}}

/********************************************************************************************************************************************************/

// Matrix Off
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
sendCmdAll(CMD_SHUTDOWN,0); await = false;} else {HTMLAnswer("MatrixIsOff");} // Display off
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

void DoublePointFlash() {
if (!await){      
DoublePointStatus = 2; // Make the Doublepoint of the clock flash
// Status Doublepoint
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointFlash");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin blika."));}
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

void DoublePointOn() {
if (!await){  
DoublePointStatus = 1; // The Doublepoint of the clock is permanently ON
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointOn");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin je pernamentne zapnuta"));}
} else {PleaseWait();}}


/********************************************************************************************************************************************************/

void DoublePointOff() {
if (!await){  
DoublePointStatus = 0; // The Doublepoint of the clock is permanently OFF
if (littleFSInit) {
SetupSave("status_doublepoint.txt", String(DoublePointStatus));}
HTMLAnswer("DoublePointOff");
if (SerialMonitor) {Serial.println(F("Dvojtecka hodin je pernamentne vypnuta"));}
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

// Set the brightness Levels (BrightnessLevel) of the LEDs of the Max7219 via the Web Server
void BrightnessLevel1() {SetBrightnessLevel("L1", 1);}

/********************************************************************************************************************************************************/

void BrightnessLevel2() {SetBrightnessLevel("L2", 2);}

/********************************************************************************************************************************************************/

void BrightnessLevel3() {SetBrightnessLevel("L3", 3);}

/********************************************************************************************************************************************************/

void BrightnessLevel4() {SetBrightnessLevel("L4", 4);}

/********************************************************************************************************************************************************/

void BrightnessLevel5() {SetBrightnessLevel("L5", 5);}

/********************************************************************************************************************************************************/

void SetBrightnessLevel(String BLText, int BLInt) {
if (!await){
sendCmdAll(CMD_INTENSITY, BLInt-1);
Brightness = BLText;
if (littleFSInit) {
SetupSave("matrix_brightness.txt", Brightness);}
HTMLAnswer("BrightnessLevel"+String(BLInt));
if (SerialMonitor) {Serial.println("Uroven jasu "+String(BLInt)+" enabled");}
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

// Adjust the Speed of the Scrolling Text
void ScrollTextTimeLevel1() {
SetScrollTimeAndLevel(60,1);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel2() { 
SetScrollTimeAndLevel(55,2); }

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel3() { 
SetScrollTimeAndLevel(50,3);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel4() {
SetScrollTimeAndLevel(45,4);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel5() {  
SetScrollTimeAndLevel(40,5);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel6() { 
SetScrollTimeAndLevel(35,6);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel7() {  
SetScrollTimeAndLevel(30,7);}

/********************************************************************************************************************************************************/

void ScrollTextTimeLevel8() {
SetScrollTimeAndLevel(25,8);}

/********************************************************************************************************************************************************/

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

/********************************************************************************************************************************************************/

void WeatherFunctionsOn() {
if (!await) {  
if (!WeatherFunctions) {
WeatherFunctions = true;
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

/********************************************************************************************************************************************************/

void WeatherFunctionsOff() {
if (!await) {   
WeatherFunctions = false;
StatusOpenWeatherMap = F("disabled");
if (littleFSInit) {
SetupSave("status_weatherfunctions.txt", "Off");} 
HTMLAnswer("WeatherFunctionsOFF");
if (SerialMonitor) {Serial.println(F("OpenWeatherMap - Udaje o pocasi jsou vypnute"));}
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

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

/********************************************************************************************************************************************************/

void EnhancedFunctionsOff() {
if (!await) {   
EnhancedFunctions = false;
if (littleFSInit) {
SetupSave("status_enhancedfunctions.txt", "Off");} 
HTMLAnswer("EnhancedFunctionsOFF");
if (SerialMonitor) {Serial.println(F("Doplnkove funkce jsou vypnuty - (Datum, Narozeniny)"));}
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

void GetAdjustments() {
String OWMAPI = F("");
String OWMCID = F("");
String CheckIP = F(""); 
String HTMLString = F("");
if (!await) { 
// Check IP-Address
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
SendHTMLString(HTMLString); // Send HTMLString
HTMLString = F("");
if (SerialMonitor) {Serial.println(F("Vyvola se nastaveni z pristupoveho bodu (Captivni portal)."));}}
else {PleaseWait();}}

/********************************************************************************************************************************************************/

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
else if (BHRef == "vlt1") selected = ScrollTextTime == 60;
else if (BHRef == "vlt2") selected = ScrollTextTime == 55;
else if (BHRef == "vlt3") selected = ScrollTextTime == 50;
else if (BHRef == "vlt4") selected = ScrollTextTime == 45;
else if (BHRef == "vlt5") selected = ScrollTextTime == 40;
else if (BHRef == "vlt6") selected = ScrollTextTime == 35;
else if (BHRef == "vlt7") selected = ScrollTextTime == 30;
else if (BHRef == "vlt8") selected = ScrollTextTime == 25;
else if (BHRef == "zfon") selected = EnhancedFunctions;
else if (BHRef == "zfoff") selected = !EnhancedFunctions;
else if (BHRef == "owmfon") selected = WeatherFunctions;
else if (BHRef == "owmfoff") selected = !WeatherFunctions;
String selectionClass = selected ? " selected" : "";
HTMLString = "<a href=\"/"+BHRef+"\"><button class=\"button"+selectionClass+"\" style=\"margin-right: "+BRmargin+"px; height: 26px; width: "+Bwidth+"px;\" "+Bdisable+">"+BMark+Blevel+"</button></a>";
return HTMLString;}

/********************************************************************************************************************************************************/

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
SendHTMLString(HTMLString); // Send HTMLString
HTMLString = F("");
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

void ResetClockYes() { 
/*Weiterleiter - <meta http-equiv=\"refresh\" content=\"3\" URL=\"http://www.google.de\">\     <meta http-equiv=\"refresh\" content=\"3\"; URL=\"http://"+ip1+"\">\*/
if (!await) { 
HTMLAnswer("ResetClockYes");
ResetNow = true; // Reset - Default Settings 
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

void RebootClock()
{
if (!await) {   
HTMLAnswer("RebootClock");
RebootNow = true;
} else {PleaseWait();}}

/********************************************************************************************************************************************************/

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
SendHTMLString(HTMLString); // Send HTMLString
HTMLString = F("");}

/********************************************************************************************************************************************************/

void ChangeDisplayAutoOnOff() {
String HTMLString;
bool MDTime;
if (!await) {
if (server.method() == HTTP_POST) {
    // Einstellungen speichern
    DisplayOnTime = server.arg("DOnT"); // Display On-Time
    DisplayOffTime = server.arg("DOffT"); // Display Off-Time
    DisplayOnTime.trim();
    DisplayOffTime.trim();

    // Check the plausibility of the information for Matrix Display Automatic On/Off
    if (DisplayOnTime != "") {
    MDTime = false;
    if (DisplayOnTime.length() != 5) {
    if (DisplayOnTime.length() == 4) {
    if (DisplayOnTime.indexOf(':') == 1) {
    DisplayOnTime = "0"+DisplayOnTime;
    } else {DisplayOnTime = F("!");}
    } else {DisplayOnTime = F("!");}} else {
    if (strstr(DisplayOnTime.c_str(), ":") == NULL) {DisplayOnTime = F("!");}}
    if (DisplayOnTime != "!") {
    int DP = DisplayOnTime.indexOf(':'); 
    String CheckMDHourOn = DisplayOnTime.substring(0,DP); 
    String CheckMDMinOn =  DisplayOnTime.substring(DP+1,6);
    CheckMDMinOn.trim();
    int CheckMDHourOnInt, CheckMDMinOnInt;
    if (IsNumeric(CheckMDHourOn)) {CheckMDHourOnInt = CheckMDHourOn.toInt();} else {DisplayOnTime = F("!");}
    if (IsNumeric(CheckMDMinOn))  {CheckMDMinOnInt = CheckMDMinOn.toInt();} else {DisplayOnTime = F("!");}
    if (DisplayOnTime != "" && DisplayOnTime != "!" ) {
    for (int i=0; i <= 23; i++){
    if (i ==  CheckMDHourOnInt) {MDTime = true; break;}} 
    if (!MDTime) {DisplayOnTime = F("!");} else {   
    MDTime = false;    
    for (int i=0; i <= 59; i++){
    if (i ==  CheckMDMinOnInt) {MDTime = true; break;}} 
    if (!MDTime) {DisplayOnTime = F("!");}}}}}

    if (DisplayOffTime != "") {
    MDTime = false;
    if (DisplayOffTime.length() != 5) {
    if (DisplayOffTime.length() == 4) {
    if (DisplayOffTime.indexOf(':') == 1) {
    DisplayOffTime = "0"+DisplayOffTime;
    } else {DisplayOffTime = F("!");}
    } else {DisplayOffTime = F("!");}} else {
    if (strstr(DisplayOffTime.c_str(), ":") == NULL) {DisplayOffTime = F("!");}}
    if (DisplayOffTime != "!") {
    int DP = DisplayOffTime.indexOf(':'); 
    String CheckMDHourOff = DisplayOffTime.substring(0,DP); 
    String CheckMDMinOff =  DisplayOffTime.substring(DP+1,6);
    CheckMDMinOff.trim();
    int CheckMDHourOffInt, CheckMDMinOffInt;
    if (IsNumeric(CheckMDHourOff)) {CheckMDHourOffInt = CheckMDHourOff.toInt();} else {DisplayOffTime = F("!");}
    if (IsNumeric(CheckMDMinOff))  {CheckMDMinOffInt = CheckMDMinOff.toInt();} else {DisplayOffTime = F("!");}
    if (DisplayOffTime != "" && DisplayOffTime != "!") {
    for (int i=0; i <= 23; i++){
    if (i== CheckMDHourOffInt) {MDTime = true; break;}} 
    if (!MDTime) {DisplayOffTime = F("!");} else {   
    MDTime = false;    
    for (int i=0; i <= 59; i++){
    if (i ==  CheckMDMinOffInt) {MDTime = true; break;}} 
    if (!MDTime) {DisplayOffTime = F("!");}}}}}

    FDOnTime =  DisplayOnTime; // for Display only
    FDOffTime = DisplayOffTime; // for Display only

    // If Input Error
    if (DisplayOnTime == "!" || DisplayOffTime == "!" || DisplayOnTime == DisplayOffTime) {
    if (DisplayOnTime == "!") {DisplayOnTime = F("");} 
    if (DisplayOffTime == "!") {DisplayOffTime = F("");}  
    HTMLString = F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>LED hodiny</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#585858;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h1 { font-size: 42px; color: #2ECCFA; margin-top: 50px; margin-bottom: 0px; }");
    HTMLString += F("h5 { font-size: 16px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 0px;}"); 
    HTMLString += F("h6 { font-size: 14px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>LED hodiny</h1>");
    HTMLString += F("<h5>(Automatické zapínání LED displeje ZAP/VYP)</h5>");
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Neplatný záznam(y) – prosím opravte!</h6>");
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button>zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString); // Send HTMLString
    } else {
    if (littleFSInit){
    HTMLString = F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>LED hodiny</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#585858;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h1 { font-size: 42px; color: #2ECCFA; margin-top: 50px; margin-bottom: 0px; }");
    HTMLString += F("h5 { font-size: 16px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 0px;}"); 
    HTMLString += F("h6 { font-size: 14px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>LED hodiny</h1>");
    HTMLString += F("<h5>(LED Matrix Display automatically ON/OFF)</h5>");
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Nastavení byla uložena<br /><br />Po návratu na domovskou stránku se Hodiny restartují</h6>");
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button>zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");   
    SendHTMLString(HTMLString); // Send HTMLString
    // *** Save entries in the file system ***
    // Matrix Display ON time
    if (DisplayOnTime != ""){
    SetupSave("display-on-time.txt", DisplayOnTime);} else {
    if (LittleFS.exists("/display-on-time.txt")){LittleFS.remove("/display-on-time.txt");}}
    // Matrix Display OFF time
    if (DisplayOffTime != ""){
    SetupSave("display-off-time.txt", DisplayOffTime);} else {
    if (LittleFS.exists("/display-off-time.txt")){LittleFS.remove("/display-off-time.txt");}}
    SetupSave("display-change-time.txt", "True"); // Display On/Off Daten wurden geändert
    MyWaitLoop(500); // 0,5 sek. wait 
    if (SerialMonitor) {Serial.println(F("Zobrazeni automaticky ON/OFF Data ulozena... "));} 
    // Trigger reboot when back to homepage
    RebootNow = true;
    }
     else
     { // Access data was not saved
     if (SerialMonitor) {Serial.println(F("Pristupova data a nastaveni nebyly ulozeny !"));}
    HTMLString =  F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>LED hodiny</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#585858;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}"); 
    HTMLString += F("h1 { font-size: 42px; color: #2ECCFA; margin-top: 50px; margin-bottom: 0px; }");   
    HTMLString += F("h5 { font-size: 16px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 0px;}"); 
    HTMLString += F("h6 { font-size: 14px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1LED hodiny</h1>");
    HTMLString += F("<h5>(Automatické zapínání LED displeje)</h5>");
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Chyba při ukládání přístupových dat a nastavení<br />Hodiny se restartují</h6>");
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button>zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>"); 
    SendHTMLString(HTMLString); // Send HTMLString
    // Restart trigger
    if (!Display) {sendCmdAll(CMD_SHUTDOWN, 1);} // Switch on Display when off
    printStringWithShift("        +++       Hodiny se restartují      +++           ",ScrollTextTime);
    ESP.restart();  
    } 
    SendHTMLString(HTMLString); // Send HTMLString 
    } // Ende Inputerror
  } else {  
    // Settings
    HTMLString =  F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>LED hodiny</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#585858;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("label {color: white;}");
    HTMLString += F("h1 { font-size: 42px; color: #2ECCFA; margin-top: 50px; margin-bottom: 0px; }");
    HTMLString += F("h5 { font-size: 16px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 0px;}"); 
    HTMLString += F("h6 { font-size: 12px; color: #ffcc00; text-align:center; margin-top: 15px; margin-bottom: 15px;}");
    HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<form action='/cdof' method='post'>");
    HTMLString += F("<h1>LED hodiny</h1>");
    HTMLString += F("<h5>(Automatické zapínání LED displeje)</h5>");
    // ******************************************* Parameter ************************************************************************************************************************************
    HTMLString += "<div class='form-floating'><br/><label>Displej zapnut v čase (Např: 07:00)   -Volitelné*-</label><input type='text' maxlength='5' class='form-control' name='DOnT' id='DOnT' value='"+FDOnTime+"'></div>";
    HTMLString += "<div class='form-floating'><br/><label>Displej vypnut v čase (Např: 23:30)   -Volitelné*-</label><input type='text' maxlength='5' class='form-control' name='DOffT' id='DOffT' value='"+FDOffTime+"'></div>";
    // ******************************************* Parameter ************************************************************************************************************************************
    HTMLString += F("<h6>*) - Prázdný formulář deaktivuje funkci</h6>");
    HTMLString += F("<button type='submit'>Uložit</button>");
    HTMLString += F("<br/><br/>");
    HTMLString += F("</form>");
    HTMLString += F("<a href =\"/cdofc\"><button>Zrušit</button></a>");
    HTMLString += F("<br/><br/>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");  
    SendHTMLString(HTMLString);}} else {PleaseWait();}}  // Send HTMLString or wait

// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void DisplayCheck() {
if (!await) {
await = true; 
char  MDC   = '9' + 2; // Full Display ON
String MDCShow = "      "+String(MDC)+String(MDC)+String(MDC)+String(MDC);
HTMLAnswer("DisplayCheck");
printStringWithShift3(MDCShow.c_str(),ScrollTextTime);
HandleOTAandWebServer();  // OTA and Web Server query
MyWaitLoop(8000); // Short wait (8 seconds)
HandleOTAandWebServer();  // OTA and Web Server query
printStringWithShift3("      ",ScrollTextTime);
HandleOTAandWebServer();  // OTA and Web Server query
ClockScrollIn(); // Scroll the time in the Display 
await = false; 
} else {HTMLAnswer("NoDisplayCheck");}}

// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void ChangeDisplayAutoOnOffCancel() {
String HTMLString = F("");
  // Display switch-on time as a string
  if (littleFSInit) {
  if (LittleFS.exists("/display-on-time.txt")){
  DisplayOnTime = SetupLoad("display-on-time.txt");
  DisplayOnTime.trim(); // Remove spaces at the front and back
  } else {DisplayOnTime = F("");}} else
         {DisplayOnTime = F("");}
  // Display Ausschaltzeit als String
  if (littleFSInit) {
  if (LittleFS.exists("/display-off-time.txt")){
  DisplayOffTime = SetupLoad("display-off-time.txt");
  DisplayOffTime.trim(); // Remove spaces at the front and back
  } else {DisplayOffTime = F("");}} else
         {DisplayOffTime = F("");}

  // Check the plausibility of the information for Matrix Display Automatic On/Off
  CheckLEDMatrixDisplayOnOff();

    HTMLString = F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>LED hodiny</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#585858;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h1 { font-size: 42px; color: #2ECCFA; margin-top: 50px; margin-bottom: 0px; }");
    HTMLString += F("h5 { font-size: 16px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 0px;}"); 
    HTMLString += F("h6 { font-size: 14px; color: #f5f5f5; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("body{max-width:980px;margin:0 auto;padding:24px 20px 40px;background:#111820!important;color:#e8e4dc!important;font:16px/1.5 Arial,Helvetica,sans-serif!important}h1{color:#f0b35b!important;font-size:30px!important;font-weight:600}h2,h3{color:#f3eee6!important}button{width:auto!important;min-width:88px;min-height:34px;height:auto!important;white-space:nowrap;border:1px solid #46545d!important;border-radius:6px!important;background:#202c34!important;color:#e8e4dc!important;padding:6px 11px!important;font:600 14px Arial,Helvetica,sans-serif!important;cursor:pointer}button:hover{background:#2d3b44!important;border-color:#f0b35b!important}button.selected{border-color:#d59a45!important;box-shadow:0 0 0 1px #d59a45!important;color:#f0b35b!important}input{max-width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#202c34;color:#e8e4dc;font:inherit}label{color:#c6cecb}a{color:inherit}@media(max-width:600px){body{padding:14px!important}button{max-width:100%}}");
HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>LED hodiny</h1>");
    HTMLString += F("<h5>(Automatické zapínání LED displeje)</h5>");
    HTMLString += F("<br/>");
    if (littleFSInit) {
    HTMLString += F("<h6>Zrušeno! - Staré nastavení bylo znovu načteno ...</h6>");} else {
    HTMLString += F("<h6>Zrušeno! - Nelze načíst staré nastavení !!! ...</h6>");}
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button>zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString); // Send HTMLString
 HTMLString = F("");}

// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

void PleaseWait() {
// Please wait, show page
String RefreshTime = F("5"); // Refresh the website after X seconds
String HTMLString;
HTMLString = F("<!DOCTYPE html><html lang='en-GB'>");
HTMLString += F("<head>");
HTMLString += F("<title>LED hodiny</title>");
HTMLString += F("<meta http-equiv=\"content-type\" content=\"text/html; charset=utf-8\">");
// HTMLString += F("<meta http-equiv=\"refresh\" content=\""+RefreshTime+"\">");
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

// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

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

// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
