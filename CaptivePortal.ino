/* ***************** Captive Portal *********************/
IPAddress cpIP(APIPA1, APIPA2, APIPA3, APIPA4);  // Captive Portal IP-Adresse - Outdoor of the router's own DHCP range - Default = 192.168.4.1

String ProgramName = "LED-Matrix-Clock";

// *****************************************************************************************************************************************************

String ipToString(IPAddress ip){
  String s= F("");
  for (int i=0; i<4; i++)
    s += i  ? "." + String(ip[i]) : String(ip[i]);
  return s;}

// *****************************************************************************************************************************************************

void CaptivePortal(){
// Start Captive Portal (Access Point)
WiFi.mode(WIFI_AP);
WiFi.softAPConfig(cpIP, cpIP, IPAddress(255, 255, 255, 0));   //Captive Portal IP-Address
WiFi.softAP(ProgramName, "");
// Web Server - Output if link was not found
server.onNotFound(WebSiteNotFound);
server.on("/", handlePortal);
server.begin();}

// *****************************************************************************************************************************************************

void handlePortal() {
String HTMLString;
if (ProgramName == "") {ProgramName = F("Hostname");} 
// When saved button was pressed 
if (server.method() == HTTP_POST) {
    // Save settings
    TempSSID = server.arg("ssid"); // Wifi SSID
    password = server.arg("password"); // Wifi SSID Passwort
    weatherKey = server.arg("apikey"); // OpenWeatherMap - API-Key
    cityID = server.arg("cityid"); // OpenWeatherMap - City ID
    // Trim Strings
    TempSSID.trim(); password.trim(); weatherKey.trim(); cityID.trim();

    if (TempSSID != "" && password != "") { 
    Serial.println("SSID: "+TempSSID); // Wifi SSID
    Serial.println("Passwort: "+String(password)); // Wifi SSID Passwort

    if (littleFSInit){
    HTMLString = F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Captivní portál</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*,*::before,*::after{box-sizing:border-box}body{margin:0;min-height:100vh;padding:28px 16px;background:#f1eee8;color:#292b29;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#fff;border:1px solid #dedbd4;border-radius:10px;box-shadow:0 8px 24px rgba(32,35,32,.07)}h1{margin:0 0 6px;text-align:center;color:#283b39;font-size:28px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#73766f;font-size:14px;font-weight:400}h6{margin:10px 0;color:#404640;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#414640;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#f5f4f0;color:#344b43;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{background:#e8eee8}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #c9cbc5;border-radius:5px;background:#fff;color:#252925;font:inherit}input:focus{outline:2px solid #92b3a5;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #344b43;border-radius:5px;background:#344b43;color:#fff;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{background:#263b34}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:520px){body{padding:10px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Captivní portál</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Přístupová data a nastavení byly uloženy<br />Hodiny se restartují</h6>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString); // Send HTMLString 
    SaveMatrixAdjustments(); // Save entries in the file system
    MyWaitLoop(500); // 0,5 sek. warten 
    if (SerialMonitor) {Serial.println(F("Prístup k datum ulozen... "));} 
    printStringWithShift("        +++       Pristupova data a nastaveni byly ulozeny...      +++           ",ScrollTextTime); 
    if (SerialMonitor) {Serial.println(F("Hodiny se restartuji"));} 
    printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime);
    // Reset
    ESP.restart();} else
     { // Access data was not saved
     if (SerialMonitor) {Serial.println(F("Pristupova data nebyla ulozena !"));}
     HTMLString = F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Captivní portál</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");    
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*,*::before,*::after{box-sizing:border-box}body{margin:0;min-height:100vh;padding:28px 16px;background:#f1eee8;color:#292b29;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#fff;border:1px solid #dedbd4;border-radius:10px;box-shadow:0 8px 24px rgba(32,35,32,.07)}h1{margin:0 0 6px;text-align:center;color:#283b39;font-size:28px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#73766f;font-size:14px;font-weight:400}h6{margin:10px 0;color:#404640;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#414640;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#f5f4f0;color:#344b43;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{background:#e8eee8}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #c9cbc5;border-radius:5px;background:#fff;color:#252925;font:inherit}input:focus{outline:2px solid #92b3a5;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #344b43;border-radius:5px;background:#344b43;color:#fff;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{background:#263b34}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:520px){body{padding:10px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Captivní portál</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Chyba při ukládání nastavení<br />Hodiny se restartují</h6>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString); // Send HTMLString 
    printStringWithShift("        +++       Pristupova data a nastaveni nebyly ulozeny !     +++           ",ScrollTextTime);
    // Reset
    printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime);
    ESP.restart();}} else {
    // Incomplete settings   
    HTMLString =  F("<!doctype html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Captivní portál</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:450px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*,*::before,*::after{box-sizing:border-box}body{margin:0;min-height:100vh;padding:28px 16px;background:#f1eee8;color:#292b29;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#fff;border:1px solid #dedbd4;border-radius:10px;box-shadow:0 8px 24px rgba(32,35,32,.07)}h1{margin:0 0 6px;text-align:center;color:#283b39;font-size:28px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#73766f;font-size:14px;font-weight:400}h6{margin:10px 0;color:#404640;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#414640;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#f5f4f0;color:#344b43;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{background:#e8eee8}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #c9cbc5;border-radius:5px;background:#fff;color:#252925;font:inherit}input:focus{outline:2px solid #92b3a5;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #344b43;border-radius:5px;background:#344b43;color:#fff;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{background:#263b34}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:520px){body{padding:10px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Captivní portál</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Nastavení jsou neúplná nebo neplatná!<br />Nastavení nebyla uložena</h6>");
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button class=\"button\">zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString);} // Send HTMLString 
  } else {
    // Captive Portal Settings
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);  
    SendHTMLString(""); // Send HTMLString 
    server.sendContent(CPRootHTMLString_1()); // 1. Teil
    server.sendContent(CPRootHTMLString_2()); // 2. Teil
    server.sendContent(CPRootHTMLString_3()); // 3. Teil
    MyWaitLoop(100);
    server.client().flush();
    MyWaitLoop(100);
    server.client().stop();}}

// *****************************************************************************************************************************************************

String CPRootHTMLString_1(){
String HTMLString;  
    HTMLString =  F("<!DOCTYPE html><html lang='en-GB'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Captivní portál</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; margin-left: 110px; margin-top: 15px; margin-bottom: 5px; color: #0245b0;}");
    HTMLString += F("h7 { font-size: 20px; font-weight: bold; margin-left: 110px; margin-top: 0px; margin-bottom: 5px; color: #06942c;}");
    HTMLString += F("*,*::before,*::after{box-sizing:border-box}body{margin:0;min-height:100vh;padding:28px 16px;background:#f1eee8;color:#292b29;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#fff;border:1px solid #dedbd4;border-radius:10px;box-shadow:0 8px 24px rgba(32,35,32,.07)}h1{margin:0 0 6px;text-align:center;color:#283b39;font-size:28px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#73766f;font-size:14px;font-weight:400}h6{margin:10px 0;color:#404640;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#414640;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#f5f4f0;color:#344b43;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{background:#e8eee8}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #c9cbc5;border-radius:5px;background:#fff;color:#252925;font:inherit}input:focus{outline:2px solid #92b3a5;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #344b43;border-radius:5px;background:#344b43;color:#fff;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{background:#263b34}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:520px){body{padding:10px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<form action='/' method='post'>");
    HTMLString += F("<h1>Captivní portál</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    return HTMLString;} 

// *****************************************************************************************************************************************************

String CPRootHTMLString_2(){
String HTMLString, ssidsearch; 
int loops = 0; // for Sort SSID's 
int n = WiFi.scanNetworks(false, false); //WiFi.scanNetworks(async, show_hidden)
    if (n > 0) {
     // WLAN's sort by RSSI
    int indices[n];
    int skip[n];
    int o = n;
    for (int i = 0; i < n; i++) {
    indices[i] = i;}
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
          if (WiFi.RSSI(indices[j]) > WiFi.RSSI(indices[i])) {
            loops++;
            std::swap(indices[i], indices[j]);
            std::swap(skip[i], skip[j]);}}}
      for (int i = 0; i < n; i++) {
        if(indices[i] == -1){
          --o;
          continue;}
        ssidsearch = WiFi.SSID(indices[i]);
        for (int j = i + 1; j < n; j++) {
          loops++;
          if (ssidsearch == WiFi.SSID(indices[j])) {
            indices[j] = -1;}}}
    for (int i = 0; i < n; ++i){
    // Print SSID 
    if (i == 0) {
    HTMLString += "<h7 onclick='SetSSID"+(String)i+"()' id='fssid"+(String)i+"'>" + WiFi.SSID(indices[i]) + "</h7>";} else {
    HTMLString += "<h6 onclick='SetSSID"+(String)i+"()' id='fssid"+(String)i+"'>" + WiFi.SSID(indices[i]) + "</h6>";}
    HTMLString += F("<script>");
    HTMLString += "function SetSSID"+(String)i+"() {document.getElementById('ssid').value = document.getElementById('fssid"+(String)i+"').innerHTML;}";
    HTMLString += F("</script>");}
    } else {
    HTMLString += F("<br/>");  
    HTMLString += F("<br/>"); 
    HTMLString += F("<h6>Nebyla nalezena žádná WiFi!</h6>");
    HTMLString += F("<br/>");}
    HTMLString += F("<br/>");
    HTMLString += F("<div class='form-floating'><label>SSID</label><input type='text' class='form-control' name='ssid' id='ssid' value=''></div>");
    HTMLString += F("<div class='form-floating'><br/><label>Heslo</label><input type='password' class='form-control' name='password' id='password' value=''></div>");
    HTMLString += F("<br/>"); 
    // ******************************************* Parameter ************************************************************************************************************************************
    HTMLString += "<div class='form-floating'><br/><label style=\"margin-left: 6px; font-weight: bold;\">+++ OpenWeatherMap (Volitelnél) +++</label></div>";
    HTMLString += "<div class='form-floating'><br/><label>OpenWeatherMap - API-Key</label><input type='text' maxlength='64' class='form-control' name='apikey' id='apikey' value='"+weatherKey+"'></div>";
    HTMLString += "<div class='form-floating'><br/><label>OpenWeatherMap - City-ID</label><input type='text' maxlength='10' class='form-control' name='cityid' id='cityid' value='"+cityID+"'></div>";
    // ******************************************* Parameter ************************************************************************************************************************************  
    return HTMLString;}  

// *****************************************************************************************************************************************************

String CPRootHTMLString_3(){
    String HTMLString;
    HTMLString += F("<br/><br/>");
    HTMLString += F("<button type='submit'>Uložit</button>");
    HTMLString += F("</form>");
    HTMLString += F("<br/><br/>");
    HTMLString += F("<form action='/' method='get'>");
    HTMLString += F("<button type='submit'>Obnovit</button>");
    HTMLString += F("</form>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    return HTMLString;}

// *****************************************************************************************************************************************************

void WebSiteNotFound() {
String HTMLString;   
HTMLString =  F("<!doctype html><html lang='en-GB'>");
HTMLString += F("<head><meta charset='utf-8'>");
HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
HTMLString += F("<title>Captivní portál</title>");
HTMLString += F("<style>");
HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:410px;padding:15px;margin:auto;}h1,p{text-align: center}");
HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
HTMLString += F("h6 { font-size: 20px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
HTMLString += F("*,*::before,*::after{box-sizing:border-box}body{margin:0;min-height:100vh;padding:28px 16px;background:#f1eee8;color:#292b29;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#fff;border:1px solid #dedbd4;border-radius:10px;box-shadow:0 8px 24px rgba(32,35,32,.07)}h1{margin:0 0 6px;text-align:center;color:#283b39;font-size:28px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#73766f;font-size:14px;font-weight:400}h6{margin:10px 0;color:#404640;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#414640;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#f5f4f0;color:#344b43;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{background:#e8eee8}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #c9cbc5;border-radius:5px;background:#fff;color:#252925;font:inherit}input:focus{outline:2px solid #92b3a5;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #344b43;border-radius:5px;background:#344b43;color:#fff;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{background:#263b34}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:520px){body{padding:10px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
HTMLString += F("</head>");
HTMLString += F("<body><main class='form-signin'>");
HTMLString += F("<h1>Captivní portál</h1>");
HTMLString += "<h5>("+ProgramName+")</h5>";
HTMLString += F("<br/>");
HTMLString += F("<h6>Stránka nebyla nalezena !</h6>");
HTMLString += F("<br/><br/>");
HTMLString += F("<a href =\"/\"><button class=\"button\">zpět na domovskou stránku</button></a>");
HTMLString += F("</main>");
HTMLString += F("</body>");
HTMLString += F("</html>");    
SendHTMLString(HTMLString);} // Send HTMLString   

// *****************************************************************************************************************************************************
// *****************************************************************************************************************************************************
