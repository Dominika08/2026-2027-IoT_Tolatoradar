# ThingsBoard konfiguráció

A projektben a ThingsBoard és a ThingsBoard Edge rendszert használjuk az ESP32 által küldött mérési adatok fogadására és megjelenítésére.

Az ESP32 MQTT protokollon keresztül továbbítja a távolságot és az eszköz állapotát. A dashboardon a következő adatok jeleníthetők meg: distance, zone, buzzerEnabled és buzzerActive.

A buzzer távoli vezérlése az RPC kommunikáció segítségével történik. A setBuzzerEnabled metódus true paraméterrel engedélyezi, false paraméterrel kikapcsolja a hangjelzést.

A központi ThingsBoard és a helyi ThingsBoard Edge Docker Desktopban fut. Az Edge webes felülete a 18080-as porton érhető el.
