# LED-Matrix-Rolling-Clock-with-ESP8266

LED-Matrix-Rolling-Clock with ESP8266 (WEMOS D1 mini)

<b>This is a modified version that is completely translated into Czech.</b>

# Pinout

ESP8266 ----- Max7219   

- VCC  ---------- VCC    
- GND ---------- GND    
- D6    ----------- CLK    
- D7    ----------- CS     
- D8    ----------- DIN    

- VCC = 5V

- D3 = Hardware Button to GND (Optional but recommended)

# Installation

When the clock is switched on for the first time, an access point is started. (SSID: LED-Matrix-Clock)     

In the captive portal (standard IP: 192.168.4.1) where you can select your own WLAN.   
The API-key and the city-ID of "OpenWeatherMap" can also be entered here. (Optional)    

# Changing the WLAN password

When a button installed is (**pin D3 to ground**) then here.    
Press the button until the access point is started (10 times).     
The button also serves to switch the display on and off at the same time.    
Or changing over Webinterface right bottom of the root site.     

# Webinterface

The watch also uses a web interface to make settings.   
The call is made via the IP address of the clock or "http://ledmatrixclock.local" 

# Video

YouTube Video: (English): https://www.youtube.com/watch?v=ZmM3IA_AyQY
