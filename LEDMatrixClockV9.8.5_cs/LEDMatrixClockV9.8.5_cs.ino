/*******************************************************************************************
 ** Author:  Mario Ammerschuber                                                           **
 ** Date:    February 2024                                                                **
 ** Version: 9.8.5 (English-UK) - without Holidays                                        ** 
 ** Board:   LOLIN (WEMOS) D1 R2 und mini                                                 **  
 ** LED:     3mm Yellow                                                                   **  
 ** Website: https://github.com/ammerscm68/LED-Matrix-Rolling-Clock-with-ESP8266          **  
 ** Lizenz:  Creative Commons Zero v1.0 Universal                                         **
 *******************************************************************************************
*/

/************************( Importing the libraries )************************/

#include <ESP8266WiFi.h>                    // Install via library
#include <ArduinoOTA.h>                     // Install via library
#include <ArduinoJson.h>                    // Install via library Version: 7
#include <Timezone.h>                       
#include <TimeLib.h>                        
#include <ESP8266WebServer.h>               // Webserver - Install via library
#include <WiFiClient.h>                     // WLAN Client - Install via library
#include <ESP8266HTTPClient.h>              // HTTPClient - Install via library
#include "LittleFS.h"                       // Little Filesystem - Install via library
#include <WiFiUdp.h>
#include <string.h>
#include "LedControl.h"                     // Install via library

ESP8266WebServer server(80); // Webserver on Port 80     border-radius: 50\%

/********************( Defining Global Variables and Constants )********************/

// ###################################### Owner of the Clock ######################################################
// ************************ Main Owner ************************************  [for void Greetings_and_Holiday()]
String WatchOwner1FirstName = ""; // First Name of the Main Owner - Example: Mike
String WatchOwner1LastName  = ""; // Main Owner's last Name - Example: Johnson
String Gender1 = "";  // male=masculine | female=female
String Birthday1 = ""; // Example: 17.3 or 2.4 or 5.10 or 23.11
// **************************************************************************************************
// ************************ 2. Owner (Optional) *****************************************************
String WatchOwner2FirstName = ""; // First Name of the second Owner
String WatchOwner2LastName  = ""; // Last Name of the 2nd Owner (Optional) - is not yet used
String Gender2 = "";  // male=masculine | female=female
String Birthday2 = ""; // Example: 17.3 or 2.4 or 5.10 or 23.11
// **************************************************************************************************
// ************************ 3. Owner (Optional) *****************************************************
String WatchOwner3FirstName = ""; // First Name of the 3rd Owner
String WatchOwner3LastName  = ""; // Last Name of the 3rd Owner (Optional) - is not yet used
String Gender3 = "";  // male=masculine | female=female
String Birthday3 = ""; // Example: 17.3 or 2.4 or 5.10 or 23.11
// **************************************************************************************************

// ########################## Access Point (Captive Portal) IP-Address #########################################################################
int APIPA1 = 192; int APIPA2 = 168; int APIPA3 = 4; int APIPA4 = 1; // Default = 192.168.4.1
// #############################################################################################################################################

// #############################################################################################################################################
int ScrollClockTime  = 80; // Scroll Delay when the Time is Animated    80 = Default
// #############################################################################################################################################

// ########################## Show a Ghost at Midnight #########################################################################################
bool MidnightGhost = true; // true = show a ghost at midnight / false= not show a ghost at midnight
// #############################################################################################################################################

// #############################################################################################################################################
bool SerialMonitor = false; // Serial-Monitor   true = On / false = Off
// #############################################################################################################################################

// ############################################################################################################################################# 
// #############################################################################################################################################

// ########################### !!!!!!!!!!! #####################################################################################################
bool FormatFileSystem = false; // true = Deletes all stored Files in the Filesystem !!!  /  false = default
// #############################################################################################################################################

// #############################################################################################################################################
const int PushButtonPin = D3; // Hardware-PushButton-Pin (D3 = GPIO 0)
// #############################################################################################################################################

// ###### Display Times for "OpenWeatherMAP" and "NewsAPI" ##############################################################

// Actions every 3 Minutes
int OnlyTempViewTimeCount = 6; // Number of Times
String OnlyTempViewTime[] = {"3","12","21","36","48","57"}; // Show outdoor temperature (Minute)
int OnlyHumViewTimeCount = 5; // Number of Times
String OnlyHumViewTime[] = {"6","24","33","39","51"}; // Display outdoor air humidity (Minute)
int DateNewsViewTimeCount = 5; // Number of Times
String DateNewsViewTime[] = {"9","18","27","42","54"}; // Current Date, Greetings and News (Minute) 
int FullWeatherViewTimeCount = 3; // Number of Times
String FullWeatherViewTime[] = {"15","30","45"}; // Full Weather (Minute)

/// Actions every 5 Minutes
/*int OnlyTempViewTimeCount = 3; // Number of Times
String OnlyTempViewTime[] = {"20", "35", "50"}; // Only Show Indoor and Outdoor Temperature (Minute)
int OnlyHumViewTimeCount = 3; // Number of Times
String OnlyHumViewTime[] = {"5", "30", "55"}; // Display outdoor air humidity (Minute)
int DateNewsViewTimeCount = 3; // Number of Times
String DateNewsViewTime[] = {"10", "25", "40"}; // Current Date, Greetings and News (Minute) 
int FullWeatherViewTimeCount = 2; // Number of Times
String FullWeatherViewTime[] = {"15", "45"}; // Full Weather (Minute)*/
//##############################################################################################################################################


String ssid = "";       // SSID of local network 
String TempSSID = "";   // Temp SSID of local network 
String password = "";   // Password on network 
String weatherKey = ""; // API-Key von OpenWeatherMap - https://openweathermap.org
String cityID = "";     // OpenWeatherMap City-ID 
bool AccessOpenWeatherMap = false;
bool AccessNewsAPI = false;

String WeatherLocation = "";
String StatusOpenWeatherMap = "";
bool FirstWeatherData = true;

String SecureAppToken = ""; // Pushover SecureAppToken
String UserToken = ""; // Pushover UserToken
String PushoverDevice1 = ""; // Pushover Device (Example: Smartphone)
String PushoverDevice2 = ""; // Pushover Device
String PushoverDevice3 = ""; // Pushover Device
String PushoverMessageSound = "none"; // Pushover Message Sound
bool IsPushover = false; // Pushover default disabled

// NTP Server Pool for Ireland:
static const char ntpServerName[] = "uk.pool.ntp.org";    //Find local Server under http://www.pool.ntp.org/zone/uk
const int timeZone = 0;                     // 0 when working with <Timezone.h>!
WiFiUDP Udp;
unsigned int localPort = 1701; // local port for listening to UDP packets
time_t getNtpTime();
void sendNTPpacket(IPAddress &address);

// GreetingsToday
bool GreetingsToday = false;

// For Clock Reboot and Reset
bool ResetNow = false; // For Clock Reset
bool RebootNow = false; // For Clock Reboot

uint16_t bootTime; // Start Time LED Matrix Clock

String newsKey = ""; // NewsAPI Key;
String APINews = "";
String WPAPINews = "";
String StatusNewsAPI = "";

String DisplayOnTime = "";
String DisplayOffTime = "";
String FDOnTime = "";
String FDOffTime = "";
String Brightness = "L1";
bool MEP = false;
bool OWMAdjustChange = false;
bool NAAdjustChange = false;
bool ClockWiFiConnectFail = false; // false standard
bool SIC = false; // Scroll In Clock 

float temp;
String SText = "";
String weatherString = "";
String WPweatherString = "";
String ATemp = "";
String AHum = "";
String DateString = "";
String cip = "";
String cip2 = "";

#define NUM_MAX 4

// for ESP-01 module - PINs MAX7219 LED-Matrix Display
//#define DIN_PIN 2 // D4 - ESP-01
//#define CS_PIN  3 // D9/RX - ESP-01
//#define CLK_PIN 0 // D3 - ESP-01

// for NodeMCU 1.0 and WEMOS D1 mini - PINs MAX7219 LED-Matrix Display
#define DIN_PIN 15  // D8 - NodeMCU or WEMOS D1 mini
#define CS_PIN  13  // D7 - NodeMCU or WEMOS D1 mini
#define CLK_PIN 12  // D6 - NodeMCU or WEMOS D1 mini

#include "max7219.h" // MAX7219 LED-Matrix Display
#include "fonts.h"

// for ESP-01 module
// LedControl lc=LedControl(2,0,3,4);

// for NodeMCU 1.0 or WEMOS D1 mini
LedControl lc=LedControl(15,12,13,4);

int  WaitForNTPIP = 0;
bool await = false;
bool swait = false;
bool littleFSInit = true;


String GT =  ""; // Greetings
String GT1 = ""; // Greetings
String HT =  ""; // Holliday
String HT1 = ""; // Holliday
int GNCounter = 1; // Counter for Greetings/Holidays and News

#define MAX_DIGITS 16
byte dig[MAX_DIGITS] = {0};
byte digold[MAX_DIGITS] = {0};
byte digtrans[MAX_DIGITS] = {0};
int dots = 0;
unsigned long dotTime = 0;
unsigned long hwsTime = 0;
unsigned long hwsTime1 = 0;
int dx = 0;
int dy = 0;
byte del = 0;
int h, m, s, w, mo, ye, d;
String OWMLastConnectionDateTime = ""; // last Connection Time OpenWeatherMap
String NewsAPILastConnectionDateTime = ""; // last Connection Time NewsAPI
long localMillisAtUpdate = 0;
int ScrollTextTime = 0; 
int waitloop = 0;
int WiFiConnectLoop = 0;
int MaxWiFiConnectLoop = 30;  // Maximum Number of Loops when Connected to WiFi
bool StartFail = false;
bool Display = true; // Displaymode - ON
int DoublePointStatus = 1; // Doublepoint Status - Default = Permanent ON
bool PDP = false;
bool EnhancedFunctions = true; // Additional Functions ON / OFF - Standard = ON (Date, Holidays, Birthdays, etc.)
bool WeatherFunctions = true; // Weather Data Function ON / OFF - Default = ON (OpenWeatherMap API Key and City ID Available)
bool NewsAPIFunction = true; // Current News Function ON / OFF - Default = ON (NewsAPI API Key Available)
int StartStopServers = 0;
int APStart = 0;
bool ClockStart = true;
int humidity = -1; // Humidity of OpenWeatherMAP

/***************************************** ( Setup ) ****************************************/
void setup() {
  // system_update_cpu_freq(SYS_CPU_160MHZ); // Set CPU clock to 160MHz
  if (SerialMonitor) {Serial.begin(115200);} // Initialize Serial Connection with 115200 baud
  delay(250); //waits for data
  clearscreen(); // Serial Monitor clear screen

// #####################################################################################
// für autobrightness (Photoresistor)
// pinMode(A0, INPUT); 
  // Initialize Button
   pinMode(PushButtonPin, INPUT_PULLUP); // (default PushButtonPin = D3)
// #####################################################################################

  // LEDControl.h
  for(int index=0;index<lc.getDeviceCount();index++) {
  lc.shutdown(index,false);} 

   if (SerialMonitor) {
   Serial.println(F("*** LED-Matrix-Clock ***"));
   Serial.println(F(""));
   Serial.println("Number Max7219 Module: "+String(lc.getDeviceCount())); // LEDControl.h
   Serial.println(F(""));}

   LoadMatrixAdjustments(); // Load LED Matrix Clock settings....

  // Initialize Matrix
  initMAX7219();
  sendCmdAll(CMD_SHUTDOWN, 1);
  sendCmdAll(CMD_INTENSITY, 0); // LED Matrix brightness --> 0= Minimum
  MyWaitLoop(1000);

  // Format Little-Filesystem
  if (FormatFileSystem) {
  if (littleFSInit) {
  LittleFS.format(); 
  printStringWithShift("     +++       Souborovy system byl naformatovan !  \
  --- Nastavte promennou -FormatFileSystem- zpet na -false- a \
  Nahrajte skicu znovu.....",ScrollTextTime);
  printStringWithShift("                              +++\
         Hodiny se restartují      +++           ",ScrollTextTime);
  MyWaitLoop(5000); // short wait
  ESP.restart(); // Restart Clock
  }}

  if (SerialMonitor) {
  if (ssid == "") {
    Serial.println(F(""));
    Serial.println(F("***** Prvni spusteni hodin *****")); // First Start Clock
    Serial.println(F(""));
    }}

  WiFi.hostname("LEDMatrixClock"); // Clock Hostname

  if (ssid != ""){
  if (SerialMonitor) {  
  Serial.print(F("Pripojeno k WiFi SSID: "));
  Serial.println(ssid);}
  printStringWithShift("WiFi  ", ScrollTextTime);
  wificonnect(true); // Making wireless Connection
  } else {ClockWiFiConnectFail = true;} // Bypass the WLAN registration when you start the Clock for the first time! - Start the Access Point immediately
  
  if (!ClockWiFiConnectFail) { 
  // Show assigned IP Address on Matrix
  cip = (String)WiFi.localIP()[0]+"."+(String)WiFi.localIP()[1]+"."+(String)WiFi.localIP()[2]+"."+(String)WiFi.localIP()[3];
  cip2 = "             IP-Adresa:  "+cip+"                "; // Determined IP address (DHCP)

  printStringWithShift(cip2.c_str(), ScrollTextTime); // Display IP Address  MyWaitLoop(10); // short wait

  if (SerialMonitor) {Serial.println(F("Startuji UDP-Server  ..."));}
  WiFiUDPStart();  // Start UPD Server

  // #######################################################################################
  // Arduino OTA/DNS
  if (SerialMonitor) {Serial.println(F("Startuji Arduino OTA/DNS-Server ... - URL: http://ledmatrixclock.local"));}
  ArduinoOTA.setHostname("ledmatrixclock");
  ArduinoOTA.setPassword("74656"); // default Passwort for OTA
  ArduinoOTA.onEnd([]() {if (SerialMonitor) {Serial.println("\nEnd");}});
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
  if (SerialMonitor) {Serial.printf("Progress: %u%%\r", (progress / (total / 100)));}});
  ArduinoOTA.onError([](ota_error_t error) {(void)error; 
  ESP.restart();}); // Restart on OTA Error
  // Now start Arduino now OTA/DNS
  ArduinoOTA.begin();
  // Start TCP (HTTP) Server
  WebServerStart();
  // #####################################################################################
  if (SerialMonitor) {
  if (!WeatherFunctions) {
  Serial.println(F(""));
  Serial.println(F("OpenWeatherMap byla deaktivovana – zadna data o pocasi"));
  Serial.println(F("")); 
   } else {Serial.println(F(""));Serial.println(F(""));}

  if (!NewsAPIFunction) {
  Serial.println(F(""));
  Serial.println(F("NewsAPI byla deaktivovana - zadna data o zpravach"));
  Serial.println(F("")); 
   } else {Serial.println(F(""));Serial.println(F(""));}}
   
    // Get all information of your LittleFS
    if (littleFSInit) {  
    if (SerialMonitor) {  
    Serial.println(F("Little Filesystem Init - hotovo."));
    FSInfo fs_info;
    LittleFS.info(fs_info);
    Serial.println(F("File system info."));
    Serial.print(F("Celkovy prostor:      "));
    Serial.print(fs_info.totalBytes);
    Serial.println(F("byte"));
    Serial.print(F("Celkovy pouzity prostor: "));
    Serial.print(fs_info.usedBytes);
    Serial.println(F("byte"));
    Serial.print(F("Velikost bloku:       "));
    Serial.print(fs_info.blockSize);
    Serial.println(F("byte"));
    Serial.print(F("Velikost stranky:        "));
    Serial.print(fs_info.totalBytes);
    Serial.println(F("byte"));
    Serial.print(F("Maximalni pocet otevrenych souboru:   "));
    Serial.println(fs_info.maxOpenFiles);
    Serial.print(F("Maximalni delka cesty:  "));
    Serial.println(fs_info.maxPathLength);
    Serial.println(F(""));}
    // Open dir folder
    Dir dir = LittleFS.openDir("/");
    // Cycle all the content
    while (dir.next()) {
        // get filename
        if (SerialMonitor) {Serial.print(dir.fileName());
        Serial.print(F(" - "));}
        // If element have a size display It else write 0
        if(dir.fileSize()) {
            File f = dir.openFile("r");
            if (SerialMonitor) {Serial.println(f.size());}
            f.close();
        }else{if (SerialMonitor) {Serial.println(F("0"));}}}
   if (SerialMonitor) {
   Serial.println(F("_______________________________"));
   Serial.println(F(""));}} else {
   if (SerialMonitor) {  
   Serial.println(F("Little Filesystem Init - Chyba."));}}
  if (SerialMonitor) {   
  Serial.println("StartTime: "+FormatedDateTimeEN(false));
  Serial.println(F(""));
  Serial.println(F(""));}

    // Web server - if the link is wrong, back to the Homepage
  server.onNotFound(SiteNotFound);

  // Web server - Homepage, brightness modes and Display test
  server.on("/", handleRoot);
  server.on("/moff", MatrixOff);
  server.on("/mon",MatrixOn);
  server.on("/mb1", BrightnessLevel1);
  server.on("/mb2", BrightnessLevel2);
  server.on("/mb3", BrightnessLevel3);
  server.on("/mb4", BrightnessLevel4);
  server.on("/mb5", BrightnessLevel5);
  server.on("/cdof", ChangeDisplayAutoOnOff);
  server.on("/cdofc", ChangeDisplayAutoOnOffCancel);
  server.on("/mdt", DisplayCheck);

  // Doublepoint Status
  server.on("/sdflash", DoublePointFlash);
  server.on("/sdon", DoublePointOn);
  server.on("/sdoff", DoublePointOff);

  // Scrolling Speed
  server.on("/vlt1", ScrollTextTimeLevel1);
  server.on("/vlt2", ScrollTextTimeLevel2);
  server.on("/vlt3", ScrollTextTimeLevel3);
  server.on("/vlt4", ScrollTextTimeLevel4);
  server.on("/vlt5", ScrollTextTimeLevel5);
  server.on("/vlt6", ScrollTextTimeLevel6);
  server.on("/vlt7", ScrollTextTimeLevel7);
  server.on("/vlt8", ScrollTextTimeLevel8);

  // Activate/deactivate additional Functions
  server.on("/zfon", EnhancedFunctionsOn);
  server.on("/zfoff", EnhancedFunctionsOff);

  // Enable/Disable Weather Data
  if (AccessOpenWeatherMap) {
  server.on("/owmfon", WeatherFunctionsOn);
  server.on("/owmfoff", WeatherFunctionsOff);
  server.on("/aowmn", ActualWeather);}

   // Activate/Deactivate current News
  if (AccessNewsAPI) {
  server.on("/nafon", NewsAPIFunctionOn);
  server.on("/nafoff", NewsAPIFunctionOff);
  server.on("/aapin", ActualAPINews);}

  // Pushover Test Message
  if (IsPushover) {
  server.on("/potmdevice1", TMPushoverDevice1);
  server.on("/potmdevice2", TMPushoverDevice2);
  server.on("/potmdevice3", TMPushoverDevice3);}

  // Clear settings - Reset
  server.on("/reset", ResetClockSettings); 
  server.on("/goreset", ResetClockYes); 

  // Restart the Clock
  server.on("/reboot", RebootClock); 

  // View API Keys
  server.on("/cpadjust", GetAdjustments); 

  // Switch off Display if "Automatic OFF" time is exceeded
  if (FormatedDisplayOffTime() != 0) {
  if (FormatedTime() >= FormatedDisplayOffTime() && String(d) + "." + String(mo) != "31.12") {
  Display = false; 
  ClockStart = false;
  if (WatchOwner1FirstName != "") { 
  SText = Politeness(true);} else {SText = Politeness(false);}
  printStringWithShift(SText.c_str(),ScrollTextTime);
  sendCmdAll(CMD_SHUTDOWN,0); // Display off
  if (SerialMonitor) {Serial.println("Matrix vypnuty v "+ String(h) + ":" + String(m));}}}

  DateString = ExpandedDateEN(); // Calculate Date and Calendar Week

  if (SerialMonitor) {
  Serial.println(F(""));  
  Serial.println(DateString);
  Serial.println(F(""));}

  //saveing millis after setup for Runtime Modul - WLAN connection OK - start the clock
  bootTime = millis();} else { 
  // ++++ If WiFi connection failed ++++
  if (ssid != ""){ 
  if (SerialMonitor) {Serial.println(F("Pripojeni WiFi se nezdarilo!"));}  
  printStringWithShift("        +++  Pripojeni WiFi se nezdarilo !  +++           ",ScrollTextTime);
  MyWaitLoop(100);} // short Pause
  else { 
  // No saved Data - Start Access Point (Captive Portal).
  if (SerialMonitor) {  
  Serial.println(F("Zapinam AP ... [LED-Matrix-Clock]")); 
  Serial.println(F(""));}
  String APIPAdresse = "        +++       AP je spusteno      +++       IP-Adresa: "+String(APIPA1)+"."+String(APIPA2)+"."+String(APIPA3)+"."+String(APIPA4)+"      +++           ";
  printStringWithShift(APIPAdresse.c_str(),ScrollTextTime);  
  printCharWithShift('.',ScrollTextTime);
    printCharWithShift('.',ScrollTextTime);
      printCharWithShift('.',ScrollTextTime);
      // ########################################################
       CaptivePortal();}}} // Start Captive Portal (WiFi-Manager)
      // ######################################################## 

/*************************************(Main Program)**************************************/

void loop() {  
if (ssid == "") {getTimeLocal(); server.handleClient();} else {

// contrast(); //AutoBrightness

 // Switch the Display on and off using a Push Button
 if (!await) {MatrixButtonOnOff();} 

  // Check whether there is still an Internet Connection
  WiFi.mode(WIFI_STA);
  if (WiFi.status() != WL_CONNECTED) {
  wificonnect(false); // Making wireless connection
  if (ClockWiFiConnectFail) {
  if (StartStopServers == 0) { // Stop server only once
  StartStopServers += 1;  
  WebServerStop(); // Stop web server
  WiFiUDPStop(); // Stop UDP server
  }
  if (Display){
  printStringWithShift("        +++       WiFi pripojeni: odpojeno       +++           ",ScrollTextTime); 
  MyWaitLoop(100); // 0,1 sek. wait
  if (SerialMonitor) {Serial.println("Prosim cekejte... "+FormatedDateTimeEN(false));}
  printStringWithShift("        +++       Prosim cekejte...      +++           ",ScrollTextTime);}
  MyWaitLoop(1000);}} else { // 1 sek. wait
  ClockWiFiConnectFail = false;  // // WLAN-Connection OK
  if (StartStopServers == 1)
  { // Restart server only once
  StartStopServers -= 1;
  if (SerialMonitor) {Serial.println("WiFi pripojeni: obnoveno - "+FormatedDateTimeEN(false));}
  WiFiUDPStart(); // start UDP-Server
  WebServerStart(); // start Webserver
  if (Display) {printStringWithShift("        +++       WiFi pripojeni: obnoveno...       +++           ",ScrollTextTime);}
  MyWaitLoop(1000);
  sendCmdAll(CMD_SHUTDOWN,0); // Display off
  if (DoublePointStatus == 0) {
  dots = 0;} else {dots = 1;}  // Doublepoint Status
  for (int i=0; i <= 60; i++){
  MyWaitLoop(10); // short wait
  getTimeLocal(); // get current local time     
  HandleOTAandWebServer();  // OTA and web server query  
  getAnimClock(false);} // Show / Calculate Time
  printStringWithShift("           ",1);
  sendCmdAll(CMD_SHUTDOWN,1); // Display on
  ClockScrollIn();}} // Scroll the time in the Display 

  // Only if there is a WiFi Connection
  if (!ClockWiFiConnectFail) { 
  HandleOTAandWebServer();  // OTA and Web Server query 
  if (StartFail) {if (SerialMonitor) {Serial.println(F("Hodiny se restartuji..."));}
  if (!Display) {sendCmdAll(CMD_SHUTDOWN, 1);} // Switch on Display when off
  printStringWithShift("        +++       Hodiny se restartuji      +++           ",ScrollTextTime); 
  ESP.restart();} // Restart the Clock if there are WiFi problems

if (!await) {
// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++    
// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/*if (String(s) == "5" || String(s) == "15"  || String(s) == "30" || String(s) == "45") { // FONT Test
await = true; 
FT++;
char  test = '~' + FT; // Sign
String TestString = "     "+String(test)+"     ";
if (FT > 7) {FT = 0;} 
printStringWithShift(TestString.c_str(),ScrollTextTime); 
MyWaitLoop(8500); // short wait
await = false;
} // */
// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

// Start the Clock
if (ClockStart) {
ClockStart = false; // Setup beendet 
await = true; 
// *********************  A Hello at the start to the Main Owner **********************************************************
if (WatchOwner1FirstName != "") {
String SHT= "       +++   Vitejte  "+cleanText(WatchOwner1FirstName)+"    ---    Hodiny jsou spusteny...       +++                    "; 
printStringWithShift(SHT.c_str(), ScrollTextTime);} else {
printStringWithShift("       +++     Hodiny jsou spusteny...     +++                    ", ScrollTextTime);} 
// ***************************************************************************************************************************
Greetings(true); // First, greetings and Holidays if available 
sendCmdAll(CMD_SHUTDOWN,0); // Display switch off
if (DoublePointStatus == 0)
{dots = 0;} else {dots = 1;}  // Doublepoint Status
ClockScrollIn(); // Scroll the time in the Display 
await = false;} // Start of the clock - End

  // Midnight Action
  if (MidnightGhost || EnhancedFunctions) {
  if (String(h) == "0" && String(m) == "0" && String(s) == "5" && Display) {PDP = true;} // DoublePoint on    
  if (String(h) == "0" && String(m) == "0" && String(s) == "6") {
  await = true;
  MyWaitLoop(1000); // short wait
  if (MidnightGhost && String(d) + "." + String(mo) != "1.1") {
  if (SerialMonitor) {Serial.println(F("Zobrazuji Ducha"));}  
  ShowGhost();} // Ghost at Midnight
  getTimeLocal(); 
  if (EnhancedFunctions) {Greetings(false); // Determine Greetings for the new Day  
  DateString = ExpandedDateEN();}
  PDP = false; // Doublepoint permanently off again when flashing mode
  await = false;}}

  // ****** Switch off Matrix automatically *******
  if (Display && DisplayOffTime != "" && String(d) + "." + String(mo) != "31.12") { // Leave the display on on New Year's Eve
  if  (String(h)+":"+String(m)+":"+String(s) == DisplayOffTime+":7") {PDP = true;} // DoublePoint on 
  if  (String(h)+":"+String(m)+":"+String(s) == DisplayOffTime+":8") {     
  await = true;
  Display = false; 
  if (WatchOwner1FirstName != "") { 
  SText = Politeness(true);} else {SText = Politeness(false);}
  printStringWithShift(SText.c_str(),ScrollTextTime);
  sendCmdAll(CMD_SHUTDOWN,0); // Matrix switch off
  if (SerialMonitor) {Serial.println("Matrix vypnuty v "+ String(h) + ":" + String(m));} 
  PDP = false; // Doublepoint permanently off again when flashing mode
  await = false;}}

  // ***** Switch on Matrix automatically ******
  if (!Display && DisplayOnTime != "") {    
  if  (String(h)+":"+String(m)+":"+String(s) == DisplayOnTime+":8") {   
  await = true; 
  for (int i=0; i <= 50; i++){ 
  MyWaitLoop(10);     
  HandleOTAandWebServer();  // OTA and Web Server query  
  getAnimClock(false);} // Show / Calculate Time   
  printStringWithShift("           ",1);  
  sendCmdAll(CMD_SHUTDOWN,1); // Matrix turn on
  MyWaitLoop(1500); // short wait
  if (WatchOwner1FirstName != "") { 
  SText = Politeness(true);} else {SText = Politeness(false);}
  printStringWithShift(SText.c_str(),ScrollTextTime);
  ClockScrollIn(); // Scroll the Time in the Display
  if (SerialMonitor) {Serial.println("Matrix zapnuty v "+ String(h) + ":" + String(m));} 
  Display = true;
  await = false;}}

  // ******************** Begin actual Program *******************************
  if (Display) {
  if (GoMatrixAction()) { // No more Actions 10 minutes before the Matrix switches off automatically!
                          // (for Safe switching off of the Matrix - No possible overlap with an Action)
  // Outdoor Temperature --- 3x per Hour (default)
  if (WeatherFunctions) {
  for (int i=0; i <= OnlyTempViewTimeCount; i++){
  if  (String(m)+":"+String(s) == OnlyTempViewTime[i]+":10") {PDP = true;} // Doublepoint on
  if  (String(m)+":"+String(s) == OnlyTempViewTime[i]+":11") {    
    await = true;
    // *** Outdoor Temperature ***
    if (WeatherFunctions && AccessOpenWeatherMap){
    getWeatherData(); // Get current weather data (download)
    SIC = true; // ScrollIn Clock
    printStringWithShift(ATemp.c_str(), ScrollTextTime); // Show Outdoor Temperature
    if (StatusOpenWeatherMap == "OK") { MyWaitLoop(10000);} // short wait (10 sek. - default)
    printStringWithShift("             ", ScrollTextTime);} // Let the Outdoor Temperature run from the display
    if (SIC) {ClockScrollIn(); SIC = false;} // ScrollIn Clock
    PDP = false; // Doublepoint permanently off again when flashing mode
    await = false;}}}

  // Outdoor Air Humidity --- 3x per Hour (default)
  if (WeatherFunctions) {
  for (int i=0; i <= OnlyHumViewTimeCount; i++){
  if  (String(m)+":"+String(s) == OnlyHumViewTime[i]+":10") {PDP = true;} // Doublepoint on
  if  (String(m)+":"+String(s) == OnlyHumViewTime[i]+":11") { 
    await = true;
    // *** Outdoor Air Humidity ***
    if (WeatherFunctions && AccessOpenWeatherMap){
    getWeatherData();  // Get current Weather Data (download)
    SIC = true; // ScrollIn Clock
    printStringWithShift(AHum.c_str(), ScrollTextTime); // Display Outdoor Humidity
    if (StatusOpenWeatherMap == "OK") { MyWaitLoop(10000);} // short wait (10 sec. - default)
    printStringWithShift("             ", ScrollTextTime);} // Let the outside air humidity run from the display
    if (SIC) {ClockScrollIn(); SIC = false;} // ScrollIn Clock
    PDP = false; // Doublepoint permanently off again when flashing mode
    await = false;}}}

  // Additional Functions (Date, Holidays, Birthdays) and/or News Displays --- every 10 Minutes
  if (NewsAPIFunction || EnhancedFunctions) {
  for (int i=0; i <= DateNewsViewTimeCount; i++){ 
  if  (String(m)+":"+String(s) == DateNewsViewTime[i]+":10") {PDP = true;} // Doublepoint on      
  if  (String(m)+":"+String(s) == DateNewsViewTime[i]+":11") { 
    await = true;
    if (NewsAPIFunction && AccessNewsAPI) {getNews();} // get actual News

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    if (EnhancedFunctions) {
    DateString = ExpandedDateEN(); // Calculate date with calendar week
    SIC = true; // ScrollIn Clock
    printStringWithShift(DateString.c_str(), ScrollTextTime); // Output date with calendar week
    if (GNCounter == 0) {Greetings(false);} else {GreetingsToday = false;}
    GNCounter++;
    if (GNCounter > 1) {GNCounter = 0;}} // Alternately display Greetings and Holidays as well as News
    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // NewsAPI Messages 
    // Show Message on Matrix Display if no Greetings
    if (!GreetingsToday && NewsAPIFunction && AccessNewsAPI) {
    if (APINews != "") {
    SIC = true; // ScrollIn Clock  
    printStringWithShift(APINews.c_str(), ScrollTextTime);}} // Show News
    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    if (SIC) {ClockScrollIn(); SIC = false;} // ScrollIn Clock 
    waitloop = 0; // Variable reset
    PDP = false; //Doublepoint permanently off again when flashing mode
    await = false;}}}

  // Detailed Weather --- 2x per Hour (default)
  if (WeatherFunctions && AccessOpenWeatherMap) { 
  for (int i=0; i <= FullWeatherViewTimeCount; i++) { 
  if  (String(m)+":"+String(s) == FullWeatherViewTime[i]+":10") {PDP = true;} // Doublepoint on   
  if  (String(m)+":"+String(s) == FullWeatherViewTime[i]+":11") { 
  await = true;
  getWeatherData(); // Get current Weather Data (download)
  printStringWithShift(weatherString.c_str(), ScrollTextTime);
  ClockScrollIn(); // ScrollIn Clock 
  PDP = false; //Doublepoint permanently off again when flashing mode
  await = false;}}}
}  // OnMatrixAction() = True

// Let the Doublepoint flash
if (DoublePointStatus == 2) { 
 if (millis() - dotTime > 500) { 
 dotTime = millis();
 if (!PDP) {dots = !dots;} else {dots = 1;}
 // short wait
 delay(1);}}
// Doublepoint off 
if (DoublePointStatus == 0) {dots = 0;} 
// Doppelpunkt Dauerleuchten
if (DoublePointStatus == 1) {dots = 1;} 
} // Display = true 
getAnimClock(true); // Show / Calculate Time
ResetAPCounter(); // Access Point Button Reset every 2 Minutes
}}}
} // Loop - Ende
