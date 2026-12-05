# LED hodiny s posuvným textem a ESP8266

LED hodiny s řadičem ESP8266 (WEMOS D1 mini). Tato upravená verze je přeložena do češtiny.

## Zapojení

| ESP8266 | MAX7219 |
| ------- | ------- |
| VCC     | VCC     |
| GND     | GND     |
| D6      | CLK     |
| D7      | CS      |
| D8      | DIN     |

- VCC = 5 V
- D3 = tlačítko připojené na GND (volitelné)

## Uvedení do provozu

Při prvním zapnutí hodin se spustí přístupový bod s názvem **LED-Matrix-Clock**. Připojte se k němu a otevřete stránku **Nastavení hodin** na výchozí adrese `192.168.4.1`. Zde vyberete svou síť Wi-Fi a zadáte její heslo.

Volitelně můžete zadat také API klíč a ID města ze služby OpenWeatherMap.

## Změna přihlašovacích údajů k Wi-Fi

Pokud je připojené tlačítko (D3 na GND), stiskněte ho desetkrát, dokud se nespustí přístupový bod.

Tlačítko zároveň slouží k zapnutí a vypnutí displeje. Nastavení Wi-Fi lze změnit také přes webové rozhraní v pravé dolní části hlavní stránky.

## Webové rozhraní

Hodiny umožňují měnit nastavení přes webové rozhraní. Otevřete IP adresu hodin nebo adresu [http://ledmatrixclock.local](http://ledmatrixclock.local).

##](https://www.youtube.com/watch?v=ZmM3IA_AyQY)
