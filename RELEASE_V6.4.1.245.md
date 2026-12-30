# V6.4.1.245 : ESP32 avec PSRAM (WROVER)

## Firmware `ESP32PSRAM` allégé

Avec la PSRAM activée, le firmware était devenu trop gros pour la mémoire flash. Le fichier `ESP32PSRAM` est maintenant compilé **sans activer la PSRAM**.

| Sur une horloge WROVER | |
|---|---|
| Fichier de mise à jour | inchangé : `WordClockWithWeb.ino.ESP32PSRAM.bin` |
| Broches par défaut | inchangées : LED sur le GPIO 18, DHT22 sur le GPIO 25 |
| GPIO 16 et 17 | toujours refusés |
| Mémoire PSRAM | n’est plus utilisée |

Rien à faire : la mise à jour se fait comme d’habitude, sans passer par la 244.

Les autres puces ne sont pas concernées.

## ESP8266

La dernière version reste la 6.4.1.227 (update .13)
