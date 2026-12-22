# V6.4.1.229 : capteur extérieur sans fil et alertes

## Nouveautés (ESP32)

- **Capteur extérieur par ESP-NOW** (`CapteurExt.ino`) : ESP8266 (D1 mini), ESP32-C3 ou ESP32-S3 avec BMP280, BME280 et / ou AHT20. Ni mot de passe Wi-Fi ni appairage.
  - Tant que l'horloge le reçoit, sa température et son hygrométrie remplacent celles d'Open-Meteo. Après 16 minutes de silence, retour à Open-Meteo.
  - Veille profonde entre deux mesures (5 minutes), avec `TEST_MODE 0`.
  - Heure du dernier envoi dans les onglets Système et Météo.
  - Version du firmware du capteur (1.0.0) affichée sur la page et dans le moniteur série. Mettre à jour l'horloge avant le capteur.
- **Batterie du capteur** (facultatif, pont de résistances à ajouter) : tension affichée, correction de la tension réglable, seuil selon le type (Li-ion / LiPo, 2 accus NiMH, 2 piles alcalines).
  - Niveau de la batterie sur les tableaux de bord et le mini tableau de bord : tension, pourcentage estimé, jauge et repère du seuil d'alerte.
  - Mesure de batterie improbable (sous 1,5 V en Li-ion / LiPo, sous 0,5 V en NiMH / alcalines, ou au-dessus de 5 V) : alerte « Vérifier capteur ext. : mesure batterie ».
- **Alertes** : batterie faible, capteur extérieur muet, capteur de l'horloge en panne, capteur de lumière incohérent, pile RTC / heure invalide, échec NTP.
  - Tuile sur le mini tableau de bord : toutes les anomalies y sont affichées.
  - « Texte d'alerte » (onglet Textes défilants) : interrupteur, puis sous « Options » l'intervalle (1 min à 24 h), la vitesse, le choix des alertes, la plage horaire et les mots de la plaque (INFO, MESSAGE, ALARME), avec en option ALARME clignotant. Bouton « Afficher maintenant ».
  - Son et vibration au choix, avec volume (buzzer passif), puissance et test ; muets par défaut. Un seul cycle au début de la série d'alertes.
  - Sans alerte active, « Afficher maintenant » ne fait rien défiler.
  - Aperçu « Alerte » avec les alertes actuelles ou un choix manuel, et test sur l'horloge.
  - Un capteur retiré volontairement s'efface avec le bouton « Retirer », dans la liste des capteurs (onglet Système).
- **Correction des capteurs** (onglet Système, nouvelle tuile) : température des capteurs de l'horloge (auparavant sous Matériel), et pour le capteur extérieur température, type de batterie et correction de la tension. La correction de température du capteur extérieur s'applique à l'affichage, à la page et à l'historique.
- **Baromètre sans capteur sur l'horloge** : pression du capteur extérieur, sinon d'Open-Meteo.

## Améliorations

- Tuiles météo : prévisions min / max d'hygrométrie et de pression (Open-Meteo).
- Textes min / max : note « Open-Meteo, météo à activer ».
- Page de démonstration : ESP32, avec capteur extérieur et alerte d'exemple.

## Mise à jour

Les réglages existants sont conservés. La réinitialisation d'usine efface aussi les réglages d'alerte. Ceux-ci ne font pas partie de l'export des réglages.

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227 et ne peut pas utiliser le capteur extérieur : il faut une horloge sur ESP32. La carte du capteur, elle, peut être un D1 mini (ESP8266).

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Il peut aussi être compilé depuis les sources (`CapteurExt/CapteurExt.ino`, `BAT_PIN -1` par défaut). Journal complet : [RELEASE.md](./RELEASE.md).
