# Docker konfiguráció

A projektben a ThingsBoard és a ThingsBoard Edge szolgáltatásokat Docker Desktop segítségével futtatjuk.

A Docker Desktop elindítása után a Containers menüpontban indítjuk el a szükséges konténereket.

A számítógép és az ESP32 ugyanahhoz a mobiltelefonos Wi-Fi-hotspothoz csatlakozik, így közös helyi hálózaton kommunikálnak.

A ThingsBoard Edge webes felülete a `http://localhost:18080` címen érhető el. Az ESP32 az Edge MQTT-szolgáltatásához a számítógép helyi IP-címén, az 11883-as porton csatlakozik.

A konténerek indítása és leállítása a Docker Desktop felületén történik.

