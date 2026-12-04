const char *weatherHost = "api.openweathermap.org";
void getWeatherData() { 
bool FailConnect;
WiFiClient client;
HTTPClient http;  
OWMLastConnectionDateTime = FormatedDateTimeEN(true);
if (!client.connect(weatherHost, 80)) {FailConnect = true;} else {FailConnect = false;}  
if (!FailConnect) { 
String apiGetData = "http://" + String(weatherHost) + "/data/2.5/weather?id="+cityID+"&units=metric&APPID="+weatherKey;
if (SerialMonitor) {
Serial.println(F(""));
Serial.println(F("Stahovani udajů o pocasi – cekejte prosim ..."));}
   http.setRedirectLimit(3);
   http.begin(client, apiGetData);
   http.useHTTP10(true);
   MyWaitLoop(1000);
    int httpCode = http.GET();
    if (httpCode > 0) {  // checks for connection
    if (SerialMonitor) {Serial.println("[HTTP] GET... code: " + HTTPCodeText(httpCode));}
    if(httpCode == HTTP_CODE_OK) {
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, http.getStream());
    doc.shrinkToFit();
    doc.garbageCollect();

    String weatherLocation = doc["name"];
    WeatherLocation = weatherLocation;
    temp = doc["main"]["temp"];
    humidity =  doc["main"]["humidity"];
    int pressure = doc["main"]["pressure"];
    float tempMin =  doc["main"]["temp_min"];
    float tempMax =  doc["main"]["temp_max"];
    float windSpeed = doc["wind"]["speed"];
    int clouds = doc["clouds"]["all"];
    doc.clear();

    if (weatherLocation !=  "") {
    String ATemperature = String(temp, 0);
    ATemperature.replace("-0", "0");
    ATemperature.replace("+0", "0");
    ATemperature.replace("+", "");
    ATemperature.trim();
    if (!IsNumeric(ATemperature)) {ATemperature = "-99";} // In case of an error
    int IntATemperature = ATemperature.toInt();
    if (IntATemperature < 0) {
    ATemperature.replace("-", String(SM)); // Replace Minus Sign with "short" Minus Sign 
    if (IntATemperature > -10) { 
    ATemp = "            Teplota:      " + String(AT) + " " + ATemperature + String(deg) + "C ";} else { // only current Temperature  
    ATemp = "            Teplota:      " + String(AT2) + " " + ATemperature + String(deg) + "C";}} else { // only current Temperature
    if (IntATemperature > 9) {   
    ATemp = "            Teplota:      " + String(AT) + " " + ATemperature + String(deg) + "C ";} else { // only current Temperature
    ATemp = "            Teplota:      " + String(AT) + "  " + ATemperature + String(deg) + "C ";}} // only current Temperature
    if (humidity > 99) {
    AHum =  "            Vlhkost:      " + String(AL) + " " + String(humidity) + " %";} else {
    if (humidity < 10) { 
    AHum =  "            Vlhkost:      " + String(AL) + "   " + String(humidity) + " % ";} else {   
    AHum =  "            Vlhkost:      " + String(AL) + " " + String(humidity) + " % ";}}

    weatherString = "      +++        Aktualni udaje o pocasi pro " + String(cleanText(weatherLocation)) + ":    ---    ";
    WPweatherString = "+++ Aktualní udaje o počasí pro " + String(weatherLocation) + ":    ---    ";
    weatherString += "Teplota:   " + ATemperature + String(deg) + "C    ---    ";
    WPweatherString += "Teplota:   " + ATemperature + "°C    ---    ";
    weatherString += "Vlhkost:  " + String(humidity) + " %    ---    ";
    WPweatherString += "Vlhkost:  " + String(humidity) + " %    ---    ";
    weatherString += "Tlak:  " + String(pressure) + " hPa    ---    ";
    WPweatherString += "Tlak:  " + String(pressure) + " hPa    ---    ";
    weatherString += "Pravdepodobnost deste:   " + String(clouds) + " %    ---    ";
    WPweatherString += "Pravdepodobnost deště:   " + String(clouds) + " %    ---    ";
    weatherString += "Vitr:   " + String(windSpeed*3.6, 0) + " km/h       +++              ";
    WPweatherString += "Vitr:   " + String(windSpeed*3.6, 0) + " km/h +++";

    if (SerialMonitor) {
    Serial.println("Udaje o pocasi z: "+FormatedDateTimeEN(false));
    Serial.println("Aktualni udaje o pocasi pro " + String(weatherLocation)+":");
    Serial.println("Venkovni teplota: " + String(temp, 0) + " °C");
    Serial.println("Minimálni teplota: " + String(tempMin, 1) + " °C");
    Serial.println("Maximálni teplota: " + String(tempMax, 1) + " °C");
    Serial.println("Vlhkost: " + String(humidity) + " %");
    Serial.println("Vlhkost: " + String(pressure) + " hPa");
    Serial.println("Moznost deste: " + String(clouds) + " %");
    Serial.println("Rychlost vetru: " + String(windSpeed*3.6, 0) + " km/h");
    Serial.println(F(""));} // for DeBug

    if (weatherLocation != "") {StatusOpenWeatherMap = F("OK");} else {StatusOpenWeatherMap = F("Error");}
    if (FirstWeatherData && weatherLocation != "") {FirstWeatherData = false;}
    if (weatherLocation != "") {if (SerialMonitor) {Serial.println(F("Udaje o pocasi byly uspesne nacteny ..."));}} else
                               {if (SerialMonitor) {Serial.println(F("Nejsou nacteny zadne aktualni udaje o pocasi ..."));}}               
    } else {
    if (SerialMonitor) {  
    Serial.println("Nejsou k dispozici zadne aktualni udaje o pocasi! - " + String(apiGetData)); //error message if no client connect
    Serial.println();} 
    weatherString = F("     +++       Nejsou k dispozici zadne aktualni udaje o pocasi!     +++              ");  
    WPweatherString = F("+++ Nejsou k dispozici zadne aktualni udaje o pocasi! +++"); 
    ATemp = weatherString; AHum = weatherString;
    StatusOpenWeatherMap = F("Chyba");} 
    } else {
     if (SerialMonitor) { 
     Serial.println("[HTTP] GET... code: " + HTTPCodeText(httpCode));
     Serial.println("Neplatny pozadavek OpenWeatherMap! - " + String(apiGetData)); //error message if no client connect
     Serial.println(F(""));}
     weatherString = F("     +++       Pripojeni k serveru OpenWeatherMap se nezdarilo !     +++              ");  
     WPweatherString = F("+++ Pripojeni k serveru OpenWeatherMap se nezdarilo ! +++"); 
     ATemp = weatherString; AHum = weatherString;
     StatusOpenWeatherMap = F("Chyba"); 
      }} else {
    if (SerialMonitor) {  
    Serial.println("[HTTP] GET... code: " + HTTPCodeText(httpCode));
    Serial.println("Pripojeni k serveru OpenWeatherMap se nezdarilo ! - " + String(apiGetData)); //error message if no client connect
    Serial.println(F(""));} 
    weatherString = F("     +++       Pripojeni k serveru OpenWeatherMap se nezdarilo !     +++              ");  
     WPweatherString = F("+++ Pripojeni k serveru OpenWeatherMap se nezdarilo ! +++"); 
    ATemp = weatherString; AHum = weatherString;
    StatusOpenWeatherMap = F("Chyba");}   
http.end();
client.flush();
client.stop();
} else { 
weatherString = F("     +++       Pripojeni k serveru OpenWeatherMap se nezdarilo !     +++              ");  
WPweatherString = F("+++ Pripojeni k serveru OpenWeatherMap se nezdarilo ! +++"); 
ATemp = weatherString; AHum = weatherString; 
StatusOpenWeatherMap = F("Chyba"); 
client.flush();
client.stop();
if (SerialMonitor) {Serial.println(F("Pripojeni k serveru OpenWeatherMap se nezdarilo !"));}}} //error message if no client connect
