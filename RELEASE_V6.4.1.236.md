# V6.4.1.236 : Support WLED, rappels répétés et LED d'état


## Nouveautés

- **Support WLED (DDP) :** un WLED calcule l'effet et l'envoie à l'horloge sur le port UDP 4048. Au choix : couleurs sur les mots, plein écran ou fond ; disposition matrice (2D) ou ordre des LED (1D), sur toutes les plaques (16x16, 11x11, DE / EN) ; luminosité minimale des lettres et luminosité du fond. L'horloge reprend son affichage 2,5 s après le dernier paquet, et le port est fermé quand l'effet est désactivé.
- **WLED, lettres seulement :** 14x14 central de la plaque 16x16 (196 LED, bordure et coins sans WLED), 121 LED (11x11) ou 110 (DE / EN). Sur la 16x16, réglez de préférence WLED en 14x14 ; une image 16x16 est acceptée, son tour est coupé. LED des minutes éteintes en plein écran.
- **Onglet Réseau :** quand l'effet WLED est activé, un bloc indique le port, l'adresse, le nombre de LED, la matrice (en 2D) et l'état de la réception.
- **Luminosité des couleurs WLED :** « Horloge » (capteur, jour / nuit, luminosité du fond) ou « WLED seul ». Un affichage éteint reste éteint et la limite de courant s'applique toujours.
- **Adresse `wordclock.local` :** avec le numéro 0, plus de « 0 » dans le nom ; les numéros 1 à 9 ne changent pas. **Attention :** mettez à jour vos favoris et requêtes qui utilisaient `wordclock0.local`.
- **Numéro de l'horloge dès le hotspot :** la page de configuration Wi-Fi permet de choisir `WordClock` à `WordClock9`, pour éviter deux horloges avec la même adresse `.local`.
- **Rappels répétés :** de toutes les 15 min à toutes les 4 h, ou durée personnalisée, jusqu'à une heure de fin.
- **Fiches anniversaires et dates spéciales :** de nouvelles couleurs, un dégradé pour le compte à rebours, et le nombre de jours restants (avec l'âge à venir quand l'année de naissance est connue).
- **LED d'état :** cause du redémarrage, démarrage, réseau / heure, mise à jour, alarmes, minuteur et bouton. Réglages dans Système → Matériel.


# Mise à jour ESP8266 (227.5)

## WLED est réservé à l'ESP32. Une horloge sur ESP8266 reste en V6.4.1.227
Une mise à jour 227.5 jointe à cette release ajoute :
- **Adresse `wordclock.local` :** avec le numéro 0, plus de « 0 » dans le nom ; les numéros 1 à 9 ne changent pas. **Attention :** mettez à jour vos favoris et requêtes qui utilisaient `wordclock0.local`.
- **Rappels répétés :** de toutes les 15 min à toutes les 4 h, ou durée personnalisée, jusqu'à une heure de fin.
- **Fiches anniversaires et dates spéciales :** de nouvelles couleurs, un dégradé pour le compte à rebours, et le nombre de jours restants (avec l'âge à venir quand l'année de naissance est connue).
- **LED d'état :** cause du redémarrage, démarrage, réseau / heure, mise à jour, alarmes, minuteur et bouton. Réglages dans Système → Matériel.

Installation par la mise à jour locale (port 2022) ou par USB ; le numéro de version ne change pas.


## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).