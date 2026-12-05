IPAddress cpIP(APIPA1, APIPA2, APIPA3, APIPA4);  // Captive Portal IP-Adresse - Outdoor of the router's own DHCP range - Default = 192.168.4.1

String ProgramName = "LED-Matrix-Clock";


void CaptivePortal(){
// Start Captive Portal (Access Point)
WiFi.mode(WIFI_AP);
WiFi.softAPConfig(cpIP, cpIP, IPAddress(255, 255, 255, 0));   //Captive Portal IP-Address
WiFi.softAP(ProgramName, "");
// Web Server - Output if link was not found
server.onNotFound(WebSiteNotFound);
server.on("/", handlePortal);
server.begin();}


void handlePortal() {
String HTMLString;
if (ProgramName == "") {ProgramName = F("Hostname");} 
// When saved button was pressed 
if (server.method() == HTTP_POST) {
    TempSSID = server.arg("ssid");
    password = server.arg("password");
    weatherKey = server.arg("apikey");
    cityID = server.arg("cityid");
    TempSSID.trim(); password.trim(); weatherKey.trim(); cityID.trim();

    if (TempSSID != "" && password != "") { 
    Serial.println("SSID: "+TempSSID);
    Serial.println("Passwort: "+String(password));

    if (littleFSInit){
    HTMLString = F("<!doctype html><html lang='cs'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Nastavení hodin</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*{box-sizing:border-box}body{max-width:980px;min-height:100vh;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:16px auto;padding:20px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 2px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 10px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}h6{margin:3px 0;color:#e8e4dc;font-size:15px;font-weight:500}label{display:block;margin:8px 0 3px;color:#c6cecb;font-size:14px}.section-heading{margin:12px 0 4px;color:#f0b35b;font-weight:600}h6[onclick],h7[onclick]{display:block;margin:3px 0;padding:5px 9px;border-radius:5px;background:#111820;color:#e8e4dc;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{border-color:#f0b35b;color:#f0b35b}input{width:100%;min-height:38px;padding:7px 9px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}input:focus{outline:2px solid #f0b35b;outline-offset:1px}.form-actions{display:flex;gap:10px;margin-top:12px}.form-actions>button,.form-actions>form{flex:1;min-width:0}.form-actions button{width:100%;min-height:38px;padding:7px 10px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 14px Arial,Helvetica,sans-serif;cursor:pointer}.form-actions button:hover{border-color:#f0b35b;color:#f0b35b}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Nastavení hodin</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Přístupová data a nastavení byly uloženy<br />Hodiny se restartují</h6>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString);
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
     HTMLString = F("<!doctype html><html lang='cs'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Nastavení hodin</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:420px;padding:15px;margin:auto;}h1,p{text-align: center}");    
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*{box-sizing:border-box}body{max-width:980px;min-height:100vh;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 6px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}h6{margin:10px 0;color:#e8e4dc;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#c6cecb;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#111820;color:#e8e4dc;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{border-color:#f0b35b;color:#f0b35b}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}input:focus{outline:2px solid #f0b35b;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{border-color:#f0b35b;color:#f0b35b}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Nastavení hodin</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Chyba při ukládání nastavení<br />Hodiny se restartují</h6>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString);
    printStringWithShift("        +++       Pristupova data a nastaveni nebyly ulozeny !     +++           ",ScrollTextTime);
    // Reset
    printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime);
    ESP.restart();}} else {
    // Incomplete settings   
    HTMLString =  F("<!doctype html><html lang='cs'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Nastavení hodin</title>");
    HTMLString += F("<style>");
    HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
    HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
    HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
    HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
    HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
    HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:450px;padding:15px;margin:auto;}h1,p{text-align: center}");
    HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
    HTMLString += F("h6 { font-size: 18px; text-align:center; margin-top: 0px; margin-bottom: 15px;}"); 
    HTMLString += F("*{box-sizing:border-box}body{max-width:980px;min-height:100vh;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 6px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}h6{margin:10px 0;color:#e8e4dc;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#c6cecb;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#111820;color:#e8e4dc;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{border-color:#f0b35b;color:#f0b35b}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}input:focus{outline:2px solid #f0b35b;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{border-color:#f0b35b;color:#f0b35b}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<h1>Nastavení hodin</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    HTMLString += F("<br/>");
    HTMLString += F("<h6>Nastavení jsou neúplná nebo neplatná!<br />Nastavení nebyla uložena</h6>");
    HTMLString += F("<br/>");
    HTMLString += F("<a href =\"/\"><button class=\"button\">zpět na domovskou stránku</button></a>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    SendHTMLString(HTMLString);}
  } else {
    // Captive Portal Settings
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);  
    SendHTMLString("");
    server.sendContent(CPRootHTMLString_1());
    server.sendContent(CPRootHTMLString_2());
    server.sendContent(CPRootHTMLString_3());
    MyWaitLoop(100);
    server.client().flush();
    MyWaitLoop(100);
    server.client().stop();}}


String CPRootHTMLString_1(){
String HTMLString;  
    HTMLString =  F("<!DOCTYPE html><html lang='cs'>");
    HTMLString += F("<head><meta charset='utf-8'>");
    HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
    HTMLString += F("<title>Nastavení hodin</title>");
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
    HTMLString += F("*{box-sizing:border-box}body{max-width:980px;min-height:100vh;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:16px auto;padding:20px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 2px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 10px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}h6{margin:3px 0;color:#e8e4dc;font-size:15px;font-weight:500}label{display:block;margin:8px 0 3px;color:#c6cecb;font-size:14px}.section-heading{margin:12px 0 4px;color:#f0b35b;font-weight:600}h6[onclick],h7[onclick]{display:block;margin:3px 0;padding:5px 9px;border-radius:5px;background:#111820;color:#e8e4dc;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{border-color:#f0b35b;color:#f0b35b}input{width:100%;min-height:38px;padding:7px 9px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}input:focus{outline:2px solid #f0b35b;outline-offset:1px}.form-actions{display:flex;gap:10px;margin-top:12px}.form-actions>button,.form-actions>form{flex:1;min-width:0}.form-actions button{width:100%;min-height:38px;padding:7px 10px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 14px Arial,Helvetica,sans-serif;cursor:pointer}.form-actions button:hover{border-color:#f0b35b;color:#f0b35b}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:16px}}");
    HTMLString += F("</style>");
    HTMLString += F("</head>");
    HTMLString += F("<body><main class='form-signin'>");
    HTMLString += F("<form id='settingsForm' action='/' method='post'>");
    HTMLString += F("<h1>Nastavení hodin</h1>");
    HTMLString += "<h5>("+ProgramName+")</h5>";
    return HTMLString;} 


String CPRootHTMLString_2(){
String HTMLString, ssidsearch; 
int loops = 0; // for Sort SSID's 
int n = WiFi.scanNetworks(false, false);
    if (n > 0) {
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
    if (indices[i] == -1 || WiFi.SSID(indices[i]) == "") {continue;}
    if (i == 0) {
    HTMLString += "<h7 onclick='SetSSID"+(String)i+"()' id='fssid"+(String)i+"'>" + WiFi.SSID(indices[i]) + "</h7>";} else {
    HTMLString += "<h6 onclick='SetSSID"+(String)i+"()' id='fssid"+(String)i+"'>" + WiFi.SSID(indices[i]) + "</h6>";}
    HTMLString += F("<script>");
    HTMLString += "function SetSSID"+(String)i+"() {document.getElementById('ssid').value = document.getElementById('fssid"+(String)i+"').innerHTML;}";
    HTMLString += F("</script>");}
    } else {
    HTMLString += F("<h6>Nebyla nalezena žádná WiFi!</h6>");
    }
    HTMLString += F("<div class='form-floating'><label>SSID</label><input type='text' class='form-control' name='ssid' id='ssid' value=''></div>");
    HTMLString += F("<div class='form-floating'><label>Heslo</label><input type='password' class='form-control' name='password' id='password' value=''></div>");
    // ******************************************* Parameter ************************************************************************************************************************************
    HTMLString += "<div class='form-floating'><label class='section-heading'>OpenWeatherMap (volitelné)</label></div>";
    HTMLString += "<div class='form-floating'><label>OpenWeatherMap – API klíč</label><input type='text' maxlength='64' class='form-control' name='apikey' id='apikey' value='"+weatherKey+"'></div>";
    HTMLString += "<div class='form-floating'><label>OpenWeatherMap – ID města</label><input type='text' maxlength='10' class='form-control' name='cityid' id='cityid' value='"+cityID+"'></div>";
    // ******************************************* Parameter ************************************************************************************************************************************  
    return HTMLString;}  


String CPRootHTMLString_3(){
    String HTMLString;
    HTMLString += F("</form>");
    HTMLString += F("<div class='form-actions'><button type='submit' form='settingsForm'>Uložit</button>");
    HTMLString += F("<form action='/' method='get'><button type='submit'>Obnovit</button></form></div>");
    HTMLString += F("</main>");
    HTMLString += F("</body>");
    HTMLString += F("</html>");
    return HTMLString;}


void WebSiteNotFound() {
String HTMLString;   
HTMLString =  F("<!doctype html><html lang='cs'>");
HTMLString += F("<head><meta charset='utf-8'>");
HTMLString += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
HTMLString += F("<title>Nastavení hodin</title>");
HTMLString += F("<style>");
HTMLString += F("*,::after,::before{box-sizing:border-box;}body{margin:0;font-family:");
HTMLString += F("'Segoe UI',Roboto,'Helvetica Neue',Arial,'Noto Sans','Liberation Sans';font-size:1rem;");
HTMLString += F("font-weight:400;line-height:1.5;color:#212529;background-color:#f5f5f5;}.form-control{display:");
HTMLString += F("block;width:100%;height:calc(1.5em + .75rem + 2px);border:1px solid #ced4da;}button{border:1px solid");
HTMLString += F("transparent;color:#fff;background-color:#007bff;border-color:#007bff;padding:.5rem 1rem;font-size:1.25rem;");
HTMLString += F("line-height:1.5;border-radius:.3rem;width:100%}.form-signin{width:100%;max-width:410px;padding:15px;margin:auto;}h1,p{text-align: center}");
HTMLString += F("h5 { font-size: 24px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
HTMLString += F("h6 { font-size: 20px; text-align:center; margin-top: 0px; margin-bottom: 10px;}"); 
HTMLString += F("*{box-sizing:border-box}body{max-width:980px;min-height:100vh;margin:0 auto;padding:24px 20px 40px;background:#111820;color:#e8e4dc;font:16px/1.5 Arial,Helvetica,sans-serif}.form-signin{width:100%;max-width:480px;margin:28px auto;padding:26px;background:#202c34;border:1px solid #35414a;border-radius:10px}h1{margin:0 0 6px;text-align:center;color:#f0b35b;font-size:30px;font-weight:600}h5{margin:0 0 18px;text-align:center;color:#b9c3c6;font-size:14px;font-weight:400}h6{margin:10px 0;color:#e8e4dc;font-size:15px;font-weight:500}label{display:block;margin:12px 0 5px;color:#c6cecb;font-size:14px}h6[onclick],h7[onclick]{display:block;margin:4px 0;padding:7px 10px;border-radius:5px;background:#111820;color:#e8e4dc;cursor:pointer}h6[onclick]:hover,h7[onclick]:hover{border-color:#f0b35b;color:#f0b35b}input{width:100%;min-height:42px;padding:9px 10px;border:1px solid #46545d;border-radius:5px;background:#111820;color:#e8e4dc;font:inherit}input:focus{outline:2px solid #f0b35b;outline-offset:1px}button{width:100%;min-height:44px;padding:10px 14px;border:1px solid #46545d;border-radius:6px;background:#202c34;color:#e8e4dc;font:600 15px Arial,Helvetica,sans-serif;cursor:pointer}button:hover{border-color:#f0b35b;color:#f0b35b}a{color:inherit;text-decoration:none}.form-signin form+form{margin-top:10px}@media(max-width:600px){body{padding:14px}.form-signin{margin:10px auto;padding:20px 16px}}");
    HTMLString += F("</style>");
HTMLString += F("</head>");
HTMLString += F("<body><main class='form-signin'>");
HTMLString += F("<h1>Nastavení hodin</h1>");
HTMLString += "<h5>("+ProgramName+")</h5>";
HTMLString += F("<br/>");
HTMLString += F("<h6>Stránka nebyla nalezena !</h6>");
HTMLString += F("<br/><br/>");
HTMLString += F("<a href =\"/\"><button class=\"button\">zpět na domovskou stránku</button></a>");
HTMLString += F("</main>");
HTMLString += F("</body>");
HTMLString += F("</html>");    
SendHTMLString(HTMLString);}
