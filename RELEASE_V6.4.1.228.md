# V6.4.1.228 : âge sur les anniversaires, symboles de tendance plus discrets, défilement plus régulier

## Important : fin de l’ESP8266

**ESP8266 (NodeMCU, D1 mini) : la V6.4.1.227 est la dernière version.** À partir de la 228, le firmware ne tient plus dans sa mémoire ; il faut une carte ESP32. Cette release ne contient aucun fichier ESP8266. Sur ces horloges, ne lancez pas la mise à jour vers la 228 et désactivez la mise à jour automatique (Système → Mise à jour).

## Nouveauté

- **Anniversaires, texte du jour J au choix** (sur chaque fiche d'anniversaire) : **Vœux** (« Joyeux anniversaire Léa », par défaut) ou **Rappel** (« Anniversaire de Léa »).
  - Le gâteau, le son et la vibration sont les mêmes dans les deux cas.
  - Les dates spéciales ne changent pas.

- **Anniversaires, affichage de l'âge :** année de naissance facultative et case « Afficher l'âge ».
  - L'âge s'ajoute au message du jour J, par exemple « (12 ans) », et au compte à rebours (l'âge que la personne va avoir).
  - Sans année ou case décochée, aucun âge n'est affiché. Un texte d'aide explique ces réglages sur la page.

## Améliorations

- **Symboles de tendance + / − / =** (plaque 16x16, compact et compact + barre : températures, hygrométries, baromètre) : ils sont affichés à **35 % de luminosité**. Les flèches du lever et du coucher du soleil ne changent pas. En mode ambiance, ces symboles gardent une couleur fixe.

- **Textes défilants :** les demandes de la page web et MQTT sont traitées une seule fois par colonne, pour réduire les petites saccades quand la page est consultée. La page peut répondre un peu plus lentement pendant un défilement.

## Mise à jour

Les réglages existants sont conservés : les nouveaux réglages sont enregistrés à la fin de la mémoire de l'horloge.

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
