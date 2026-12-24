# V6.4.1.234 : Corrections du double clic pendant un snooze et des effets festifs


## Corrections

- **Double clic pendant un snooze :** Pendant qu’un rappel est en attente, le double appui sur le bouton l’annule de nouveau de façon plus fiable : un second appui un peu lent est accepté et les rebonds du bouton sont ignorés.
- **A / R pendant les effets :** Le fondu et le clignotement des indicateurs A et R continuent pendant les effets festifs et les modes d’ambiance.
- **Couleur de Noël et d’Halloween :** Les indicateurs A et R prennent la couleur festive des lettres, sauf s’ils ont leur propre couleur.
- **Neige, étincelles et chauves-souris :** Le redessin de l’heure ne les fait plus avancer d’un pas supplémentaire ; leur mouvement est plus régulier.
- **Points des minutes à Noël et à Halloween :** Sur la plaque 16x16, ils ne sont plus tous d’une seule couleur (rouge à Noël) ; chacun prend la sienne selon sa position. La couleur fixe reste identique pour les quatre.
- **Aperçu web :** La neige, les étincelles et les chauves-souris sont maintenant affichées, et les points des minutes gardent les couleurs festives, même en arc-en-ciel.


# V6.4.1.227.3 : Corrections du double clic pendant un snooze et des effets festifs


## Corrections

- **Double clic pendant un snooze :** Pendant qu’un rappel est en attente, le double appui sur le bouton l’annule de nouveau de façon plus fiable : un second appui un peu lent est accepté et les rebonds du bouton sont ignorés.
- **A / R pendant les effets :** Le fondu et le clignotement des indicateurs A et R continuent pendant les effets festifs et les modes d’ambiance.
- **Couleur de Noël et d’Halloween :** Les indicateurs A et R prennent la couleur festive des lettres, sauf s’ils ont leur propre couleur.
- **Neige, étincelles et chauves-souris :** Le redessin de l’heure ne les fait plus avancer d’un pas supplémentaire ; leur mouvement est plus régulier.
- **Points des minutes à Noël et à Halloween :** Sur la plaque 16x16, ils ne sont plus tous d’une seule couleur (rouge à Noël) ; chacun prend la sienne selon sa position. La couleur fixe reste identique pour les quatre.
- **Aperçu web :** La neige, les étincelles et les chauves-souris sont maintenant affichées, et les points des minutes gardent les couleurs festives, même en arc-en-ciel.


## Mise à jour ESP8266

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. Une 227 avec les corrections ci-dessus est jointe à cette release ; installation par la mise à jour locale (port 2022) ou par USB. Son numéro de version ne change pas.

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
