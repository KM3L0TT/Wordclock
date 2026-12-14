# V6.4.1.226 : son et vibration du flash de l'heure, décalages du soleil, correctif météo la nuit

## Nouveauté

- **Son et vibration du flash de l'heure** (Affichage > Effets > Flash de l'heure) : choix du son, de la vibration, du volume et de la puissance, avec boutons de test, comme pour la fin du minuteur.
  - Un seul signal au début du vrai flash : une sonnerie et une vibration, une fois par heure, sans répétition.
  - Muet par défaut. Les réglages n'apparaissent que si le flash est activé et si un buzzer ou un vibreur est déclaré dans Système > Matériel.
  - Aucun signal pendant le test du flash, ni à minuit les 25 décembre, 1er janvier et 31 octobre (les vœux jouent à la place).

- **Mode nuit, suivre le lever et le coucher du soleil :** les décalages vont de −360 à +360 minutes (6 h) au lieu de −120 à +120. En hiver, avec un coucher à 17 h, +2 h donnait 19 h : on peut maintenant régler par exemple +240 pour 21 h. L'heure du soir du mode nuit reste prioritaire si elle est plus tôt.

## Correctif

- **Mode nuit « affichage éteint » :** la météo n'était plus récupérée pendant la nuit. La température et l'hygrométrie extérieures, le vent et les conditions n'étaient plus enregistrés, et l'historique de 48 h avait des trous. La météo est maintenant demandée aussi quand l'affichage est éteint. Les trous déjà présents ne sont pas comblés.

## Mise à jour

Les réglages existants sont conservés : le nouveau réglage est enregistré à la fin de la mémoire de l'horloge.

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
