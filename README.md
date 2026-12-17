# ESP32 alapú ultrahangos tolatóradar

## 1. A projekt bemutatása

A projekt célja egy ESP32 mikrokontrollerre épülő ultrahangos tolatóradar elkészítése, amely a közeledő akadályok távolságát méri, és fény- valamint hangjelzéssel figyelmeztet. A rendszer elsősorban oktatási és demonstrációs célokat szolgál, működése a parkolást segítő rendszerek elvét mutatja be.

## 2. Csapattagok

A projektet két hallgató készíti. Juszku Dorina, DV0PEQ, GitHub: Dorina8212, feladata a Docker, a ThingsBoard Edge, a kommunikáció és a dokumentáció kezelése. Lévai Dominika, EZ55YI, GitHub: Dominika08, az ESP32 programozásáért és a hardver összeállításáért és a dokumentációért felelős.

## 3. Funkcionális követelmények

A távolságmérést HC-SR04 ultrahangos érzékelő végzi. Az ESP32 a mért érték alapján vezérli a zöld, sárga és piros LED-et, valamint az aktív buzzert. A zöld LED 60 cm felett, a sárga 30 és 60 cm között, a piros pedig 30 cm alatt jelez. A hangjelzés 100 cm alatt indul, a távolság csökkenésével gyorsul, 10 cm alatt pedig folyamatossá válik. A buzzer a ThingsBoard Edge dashboardjáról RPC segítségével távolról kikapcsolható és visszakapcsolható, miközben a mérés és a LED-ek tovább működnek. A rendszer a hibás méréseket is felismeri. Tartós offline adattárolás jelenleg nem része a megoldásnak.

## 4. Rendszerarchitektúra

A rendszer központi eleme az ESP32, amelyhez a HC-SR04 érzékelő, a három LED és a buzzer csatlakozik. Az érzékelő adatait a mikrokontroller feldolgozza, majd Wi-Fi-kapcsolaton és MQTT protokollon keresztül továbbítja a ThingsBoard Edge rendszernek. A mérési adatok a dashboardon jeleníthetők meg. A felhasználó innen RPC-paranccsal küldhet vezérlést az ESP32-nek. A ThingsBoard és a ThingsBoard Edge a számítógépen, Docker Desktop segítségével fut; az Edge a helyi eszközkommunikációt és megjelenítést biztosítja.

## 5. Felhasznált technológiák

A hardver ESP32 DevKit mikrokontrollerből, HC-SR04 ultrahangos érzékelőből, három LED-ből és egy aktív buzzerből áll. A firmware Arduino IDE környezetben, az ESP32 Arduino platformra készül. A kommunikáció Wi-Fi és MQTT használatával történik, az üzenetek formátuma JSON. A program PubSubClient és ArduinoJson könyvtárakat használ. A felügyeletet ThingsBoard és ThingsBoard Edge biztosítja, a szolgáltatások Docker Desktopban futnak, az Edge adatbázisa PostgreSQL 16.

## 6. Telepítés és indítás

A rendszer indításához először megnyitjuk a Docker Desktop alkalmazást, majd elindítjuk a ThingsBoard és ThingsBoard Edge konténereit. A számítógépet és az ESP32-t ugyanahhoz a mobiltelefonos Wi-Fi-hotspothoz csatlakoztatjuk. Az Arduino IDE segítségével feltöltjük a firmware-t, amelyben megadjuk a Wi-Fi-adatokat, a számítógép helyi IP-címét és a ThingsBoard eszközazonosító tokenjét. Az Edge webes felülete a `http://localhost:18080` címen érhető el, az MQTT-kommunikáció pedig az 11883-as porton történik. Az ESP32 a számítógép hotspoton kapott helyi IP-címét használja MQTT-szerverként.

## 7. Gyors kipróbálás és kommunikáció

A konténerek elindítása és az ESP32 csatlakoztatása után az érzékelő elé különböző távolságokra tárgyat helyezünk. Megfigyeljük a LED-ek és a buzzer működését, majd ellenőrizzük a dashboardon megjelenő adatokat és a távoli némítás lehetőségét. Az ESP32 a `v1/devices/me/telemetry` MQTT témán küldi a `distance`, `zone`, `buzzerEnabled` és `buzzerActive` adatokat. A távoli vezérléshez a `v1/devices/me/rpc/request/+` témán érkező `setBuzzerEnabled` RPC-metódust használja. A `true` érték engedélyezi, a `false` érték kikapcsolja a hangjelzést.

## 8. Korlátozások és továbbfejlesztés

A HC-SR04 mérési pontosságát a tárgy alakja és felülete is befolyásolhatja. Az érzékelő ECHO kimenetéhez feszültségosztót alkalmazunk, hogy az ESP32 bemenete ne kapjon 5 V-os jelet. Hálózati kapcsolat nélkül a telemetria továbbítása szünetel, a mérési adatok tartós tárolása és utólagos szinkronizálása nem megvalósított funkció. A későbbi fejlesztések között szerepelhet a mérési adatok szűrése, az automatikus riasztások kialakítása és a kommunikáció biztonságának növelése.
