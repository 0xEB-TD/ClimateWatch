# Projet de fin d'étude - Suivi de température et d’humidité

## À quoi sert ce projet ?

Ce projet mesure la température et l’humidité de l’air avec un capteur SHT40. Les mesures sont affichées sur l’écran du Wio Terminal et envoyées sur un réseau Wi-Fi vers un serveur MQTT, pour pouvoir être récupérées par une autre application ou un tableau de bord.

## Matériel nécessaire

- Une carte **Seeed Wio Terminal** (microcontrôleur avec Wi-Fi et écran intégrés).
- Un capteur **SHT40** de température et d’humidité, relié au bus I²C de la carte.
- Un câble USB pour programmer et alimenter le Wio Terminal.
- Un réseau Wi-Fi accessible par la carte.
- Un serveur **MQTT** connecté au même réseau (par exemple Mosquitto). Le serveur doit accepter les connexions sur le port configuré, par défaut `1883`.
- Un ordinateur avec **Visual Studio Code** et l’extension **PlatformIO** pour compiler et téléverser le programme.

## Comment ça marche ?

Au démarrage, le Wio Terminal vérifie que le capteur répond, puis se connecte au Wi-Fi et au serveur MQTT. Toutes les cinq secondes, il lit la température et l’humidité du SHT40. Si la mesure est réussie, les valeurs s’affichent à l’écran et sont publiées sur deux sujets MQTT :

- `temperature` : température en degrés Celsius (`°C`)
- `humidite` : humidité relative en pourcentage (`%`)

Les valeurs MQTT sont envoyées sous forme de nombres en texte, avec deux chiffres après la virgule. Le programme ne fournit pas lui-même de tableau de bord : un client MQTT ou une autre application peut s’abonner à ces deux sujets pour afficher les mesures.

## Mise en route

1. Ouvrez le projet dans Visual Studio Code avec PlatformIO.
2. Dans `src/main.cpp`, remplacez les valeurs de configuration par celles de votre installation :
   - `VOTRE_SSID_WIFI` : nom du réseau Wi-Fi ;
   - `VOTRE_MOT_DE_PASSE_WIFI` : mot de passe Wi-Fi ;
   - `ADRESSE_IP_DU_SERVEUR_MQTT` : adresse IP ou nom d’hôte du serveur MQTT.
3. Vérifiez que le Wio Terminal et le serveur MQTT peuvent communiquer sur le réseau. Si besoin, modifiez `mqtt_port` dans `src/main.cpp`.
4. Branchez le Wio Terminal en USB, sélectionnez l’environnement `seeed_wio_terminal` dans PlatformIO, puis lancez **Build** et **Upload**.
5. Ouvrez le moniteur série à **115200 bauds** pour consulter les messages de connexion et les éventuelles erreurs.

> Ne publiez pas vos véritables identifiants Wi-Fi dans un dépôt public. Pour un usage partagé, conservez-les dans une configuration locale non versionnée.

## En cas de problème

- **Le capteur ne répond pas** : vérifiez son branchement I²C et son alimentation. Le programme affiche une erreur sur l’écran et attend si le SHT40 est introuvable.
- **La connexion Wi-Fi échoue** : vérifiez le nom du réseau, le mot de passe et la disponibilité du Wi-Fi.
- **La connexion MQTT échoue** : vérifiez l’adresse et le port du serveur, ainsi que l’accès réseau depuis le Wio Terminal.
- **Aucune mesure n’apparaît dans votre application** : vérifiez qu’elle est abonnée exactement aux sujets `temperature` et `humidite` sur le bon serveur MQTT.

## Fichiers principaux

- `src/main.cpp` : programme du Wio Terminal (capteur, écran, Wi-Fi et MQTT).
- `platformio.ini` : carte ciblée et bibliothèques nécessaires au projet.
