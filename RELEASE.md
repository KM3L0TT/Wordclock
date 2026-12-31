# Journal des modifications : WordClock (fork KM3L0TT)

De l'origine du fork à la version 6.4.1.227 et à ses mises à jour 227.1 à 227.14 (ESP8266), la plus récente en premier. À partir de la 6.4.1, le numéro indiqué est le dernier chiffre de la version. Les mises à jour 227.x ne changent pas le numéro affiché par l'horloge.

## Arc-en-ciel, aperçu 11x11 et mode TEST (227.14)

- **227.14 – Vitesse de l’effet** (onglet LED, mode Ambiance) : curseur de −100 % (10 fois plus lent) à +100 % (3 fois plus rapide) par pas de 5 %, avec un repère au milieu pour la vitesse normale (0 %, par défaut). Il s’applique aussi aux textes colorés par l’effet, sans changer leur vitesse de défilement. Il est masqué pour « Soleil », qui suit l’heure du jour. Au ralenti, « Feu », « Bougie » et « Scintillements » passent en fondu d’un état au suivant.
- **227.14 (correctif) – Liste « Effet » :** elle affiche l’effet actif dès que le mode Ambiance est choisi (avant : liste vide).
- **227.14 (correctif) – Vague arc-en-ciel :** elle ne risque plus de se figer après plusieurs jours sans redémarrage.
- **227.14 (correctif) – Icônes météo :** elles gardent leurs couleurs en mode Ambiance, les mots affichés continuant de suivre l’effet (avant : nuages, soleil, pluie… étaient recolorés par l’effet).
- **227.14 – Arc-en-ciel au démarrage** (« Au démarrage », sous « Test des LED », désactivé par défaut) : 3 s d’arc-en-ciel seul, puis SEB / KM3L0TT arrive en blanc scintillant pendant que l’arc-en-ciel s’atténue ; l’arc-en-ciel s’éteint et le scintillement reste seul. Luminosité : celle du jour, ou le maximum automatique avec le capteur de lumière. Désactivé : signature arc-en-ciel, comme avant. Le mode TEST propose « Signature classique » et « Signature arc-en-ciel », quel que soit le réglage.
- **227.14 (correctif) – Test de la signature :** la page web répond pendant l’animation (« Stop » ou un autre test l’arrête aussitôt), 2 s de pause entre deux passages en automatique, et le compteur d’étapes est juste.
- **227.14 (correctif) – Son et vibration des jeux :** en réglage général, le curseur est grisé dès l’ouverture (message sous la tuile, ou une seule fois centré si les deux sont concernés) ; sans buzzer ou sans vibreur, sa tuile est masquée et le curseur restant prend toute la ligne.
- **227.14 (correctif) – Capteur de lumière :** la plage apprise est enregistrée 1 minute après la fin de l’apprentissage, et de même quand elle s’élargit nettement ensuite ; l’état de l’enregistrement s’affiche dans Système, ligne « Capteur de lumière » : « Calibrage en cours », « Mémorisation du calibrage dans … », « Calibrage mémorisé il y a … » (pendant 1 h) puis « Calibrage OK » (avant : jusqu’à 30 minutes, et perdue en cas de redémarrage).
- **227.14 – Arc-en-ciel « par mot » :** sur toutes les plaques, les teintes restent tirées au hasard à chaque minute, mais deux mots qui se suivent sont maintenant toujours éloignés d’au moins un tiers de la roue des couleurs. Cela concerne aussi les points des minutes et les voyants en « couleur de l’horloge ». Le mode « par lettre » ne change pas.
- **227.14 (correctif) – Aperçu web 11x11 :** les voyants d’alarme et de rappel s’affichent maintenant en bas à gauche et en bas à droite, comme sur l’horloge (ils apparaissaient en haut). Leur couleur pendant Noël et Halloween suit aussi l’horloge.
- **227.14 (correctif) – A / R en mode nuit (16x16 et 11x11) :** en arc-en-ciel « par mot », le voyant d’alarme laissé allumé la nuit a maintenant la même couleur que sur l’aperçu web.
- **227.14 (correctif) – Aperçu web 16x16 :** pendant Noël et Halloween, les lettres A / R ont les mêmes couleurs que sur l’horloge.
- **227.14 (correctif) – Mode TEST et voyants :** les lettres A / R, les voyants d’alarme et de rappel et les effets (ambiance, fêtes, heure pile) ne s’affichent plus par-dessus le test.
- **227.14 (correctif) – Signature SEB / KM3L0TT (démarrage et test) :** même vague que l’arc-en-ciel du mode TEST ; les couleurs se suivent d’une lettre à l’autre et le mot forme un seul ensemble. La vague va de gauche à droite sur KM3L0TT et de haut en bas sur SEB (S, E, B).
- **227.14 (correctif) – Mode TEST (onglet Affichage) :** chenillard, lignes, colonnes, diagonales et « une LED ». Les lignes, colonnes et diagonales ont exactement le nombre de la plaque, la 14x14 est prise en compte, et le numéro de la LED saisi sur la page la fait clignoter.

## Plaque 11x11 : voyants, styles compacts, son et vibration (227.13)

- **227.13 – Voyants sur la plaque 11x11 :** les deux points des minutes du bas servent de voyants, à gauche pour l’alarme, à droite pour le rappel. Mêmes réglages que les lettres A / R de la 16x16, toujours en fondu (« Fixe » grisé).
- **227.13 – Styles compacts sur la plaque 11x11 :** jauge sur une colonne avec 3 points de légende, signe degré sur le O de ZERO, décimale sous le nombre, vent avec drapeau, signe moins avec les lettres M I D.
- **227.13 (correctif) – Plaque 11x11 :** le RESET affiché avant un redémarrage s’écrit « RZ ».

- **227.13 – Sans buzzer ou sans vibreur :** les interrupteurs des alarmes et rappels et les boutons des jeux sont grisés sur OFF ; les options correspondantes des fêtes sont masquées. « Silence la nuit » est masqué quand il n’y a ni l’un ni l’autre. Le choix des interrupteurs d’alarme est conservé.
- **227.13 – Enregistrement :** le son, la vibration, le volume et la puissance de la fin du minuteur et du flash de l’heure s’enregistrent avec le bouton « Enregistrer » (« Annuler » rétablit), et non plus aussitôt.

- **227.13 – Volume général :** dans Système → Matériel, le volume du buzzer passif peut être individuel, général (le même partout) ou limité par un volume maximum (chaque option en est un pourcentage) ; la force du vibreur peut être individuelle ou générale. Les réglages individuels sont conservés.

- **227.13 – Animation de démarrage (11x11) :** SEB s’allume avec la même vague arc-en-ciel que KM3L0TT, à la verticale.

### Mode TEST, bouton et sauvegarde (227.13)

- **Mode TEST** (onglet Affichage) : chenillard, lignes, colonnes, diagonales, arc-en-ciel, signature, rouge / vert / bleu / blanc, mot par mot (plaques françaises) et une LED avec son numéro. Défilement automatique à vitesse réglable, ou manuel avec la page web ou un appui court sur le bouton (1,5 s pour quitter).
- **Bouton : Wi-Fi seulement** (Système → Matériel, désactivé par défaut) : l’appui long peut effacer le Wi-Fi, mais plus faire la réinitialisation d’usine, qui reste possible depuis la page web.
- **Sauvegarde des réglages** (onglet Système) : 3 copies datées sur l’horloge, conservées après une réinitialisation d’usine, et fichier `.wcbak` à télécharger ou importer. Les copies contiennent aussi les emojis personnalisés, le nom de la ville et les scores des jeux. Le Wi-Fi et l’historique ne sont pas inclus. Le fichier contient des mots de passe : ne le partagez pas.
  - **Bouton « Voir » :** compare une copie avec les réglages actuels avant de restaurer (différences seules, ou « Tout afficher »), avec les dessins des emojis côte à côte. Les mots de passe et la clé API ne sont pas affichés.
  - **Limites de « Voir » :** les alarmes et les anniversaires sont résumés (ni mélodie, ni vibration, ni répétition, ni options par anniversaire) : « Aucune différence » ne garantit donc pas que tout est identique.
  - **Restaurer** remplace aussi les scores : un record battu depuis la copie est perdu.
  - **Anciennes copies :** elles s’affichent « sans résumé » et ne contiennent ni la ville ni les scores. Faites une nouvelle sauvegarde après la mise à jour.
  - **Compatibilité :** les anciens fichiers `.wcbak` s’importent toujours, mais les nouveaux sont refusés par un firmware plus ancien.

## Capteur de lumière (227.12)

- **227.12 :** choix « Aucun » pour le capteur de lumière, par défaut sur une installation neuve ; la luminosité automatique reste grisée tant que le capteur (A0) n’est pas choisi.
- **227.12 (correctif) – Aperçu web :** les points des minutes s’allument de nouveau dans l’aperçu des plaques 11x11 et DE / EN.
- **227.12 – Bouton et réinitialisations :** appui long en zones (rien n’est effacé avant le relâchement, zones d’annulation), une couleur par réinitialisation. Plaque 11x11 : 4 coins orange en attente du Wi-Fi.

## Réveils et rappels (227.11)

- **227.11 – Correction :** un réveil ou un rappel enregistré depuis la page web ne disparaît plus aussitôt.

## Câblage 11x11 et page web (227.10)

- **227.10 – Plaque française 11x11 :** les LED des minutes changent d’ordre : 121 en bas à droite, 122 en bas à gauche, 123 en haut à gauche, 124 en haut à droite. L’affichage ne change pas.
- **227.10 – Page web :** police de l’aperçu réduite aux caractères des plaques françaises.

## Météo et virgule décimale (227.9)

- **227.9 – Météo :** quand la mémoire manque pour le HTTPS, la météo est demandée en HTTP simple au lieu d'échouer (erreur « memory »). La position circule alors en clair et la réponse n'est pas protégée.
- **227.9 – Page web :** la durée de pause des textes défilants s'affiche avec une virgule (sauf en anglais).

## Plaque française 14x14 (227.8)

- **227.8 – Nouvelle plaque :** grande plaque française 14x14 + 4, soit 200 LED, à choisir dans Affichage → « Grande 14 × 14 » (en français uniquement). Reprise de la 239.
- **227.8 – Câblage :** lettres en serpentin (LED 0 à 195), puis les minutes 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche).

## Confirmations des alarmes et rappels (227.7)

- **227.7 – Enregistrement :** confirmation avec l'heure pour une alarme ou un rappel activé. Entrée désactivée ou supprimée : rien.
- **227.7 – Snooze :** l'heure de la prochaine sonnerie s'affiche, y compris pour le snooze automatique.
- **227.7 – Arrêt et annulation :** OK à l'arrêt d'une sonnerie, NOK à l'annulation d'un snooze.
- **227.7 – Page web :** pendant un snooze, la tuile reste active (même « 1 fois ») avec l'heure de reprise, le temps restant et un bouton « Annuler » ; le mini tableau de bord affiche le snooze à la place de la prochaine alarme ou du prochain rappel.
- **227.7 – Plaques :** mots sur la plaque française 16x16 ; les autres affichent un ✓ vert ou un ✗ rouge, avec la cloche et l'heure pour un enregistrement ou un snooze.

## API de commande (227.6)

- **227.6 – API de commande :** nouvelles adresses `/api/btn` (appui court), `/api/led` (allumer / éteindre) et `/api/rappel` (rappel ponctuel, annulation), clé obligatoire. La clé reste facultative pour `timer`, `alarm` et `notify` sur le réseau local.
- **227.6 – Tuile « API » (onglet Réseau) :** clé, bouton « Nouvelle clé » et adresses prêtes à copier. Exemples détaillés dans le [README](./README.md#api-http--commander-lhorloge).
- **227.6 – Clé et code PIN :** quand un code PIN est défini, la clé n'est envoyée à la page qu'après sa saisie.
- **227.6 – Aperçu des textes défilants :** marges corrigées.
- **227.6 – Affichages, lampe, mode nuit :** `/api/show`, `/api/lamp` et `/api/night` avec la clé ; les routes POST sans clé sont conservées.
- **227.6 (correctif) – Mode éteint :** quand l'horloge est éteinte (`/api/led?cmd=off`, bouton, MQTT ou surveillance ping), la température et les textes programmés ne s'affichent plus.
- **227.6 (correctif) – Tuile « API » :** le bloc « API » de l'onglet Réseau reste toujours déplié.

## Rappels répétés, LED d'état et nouvelles fiches (227.5)

- **227.5 – Rappels répétés :** de toutes les 15 min à toutes les 4 h, ou durée personnalisée, jusqu'à une heure de fin.
- **227.5 – LED d'état :** interrupteur, GPIO et type (simple ou inversée, pas de RGB) dans Système → Matériel ; aucune par défaut. Elle signale le démarrage, le réseau, l'heure, la mise à jour, les alarmes, le minuteur et le bouton.
- **227.5 – Fiches anniversaires et dates spéciales :** de nouvelles couleurs, un dégradé pour le compte à rebours et le nombre de jours restants.
- **227.5 – Nom de l'horloge :** avec le numéro 0, l'adresse est `wordclock.local` au lieu de `wordclock0.local` ; les numéros 1 à 9 ne changent pas. Mettez à jour vos favoris et requêtes.

## Serveur NTP (227.4)

- **227.4 – Liste des serveurs NTP :** une liste déroulante propose les serveurs courants ; « Autre… » permet d'en saisir un.
- **227.4 – Synchroniser maintenant :** un bouton relance la synchro avec le serveur enregistré ; le résultat s'affiche juste en dessous.

## Snooze, effets festifs et neige fluide (227.3)

- **227.3 – Double appui pendant un snooze :** l'annulation d'un rappel en attente est plus fiable : un second appui un peu lent est accepté et les rebonds du bouton sont ignorés.
- **227.3 – A / R pendant les effets :** leur fondu et leur clignotement continuent pendant les effets festifs et les modes d'ambiance ; ils prennent la couleur de Noël ou d'Halloween, sauf s'ils ont leur propre couleur.
- **227.3 – Points des minutes à Noël et à Halloween :** sur la plaque 16x16, ils ne sont plus tous d'une seule couleur.
- **227.3 – Neige de Noël fluide :** les flocons passent en fondu d'une LED à l'autre ; neige, étincelles et chauves-souris avancent plus régulièrement.
- **227.3 – Aperçu web :** la neige, les étincelles et les chauves-souris sont affichées.

## Onglet Système et code PIN (227.2)

- **227.2 – Textes d'aide de l'onglet Système :** l'explication des numéros GPIO est sous le titre « Hardware » et celle des appuis sur le bouton sous la ligne « Bouton ».
- **227.2 – Fenêtre du code PIN :** les messages (code incorrect, blocage, erreur réseau) s'affichent de nouveau.

## Couleurs étendues et page web plus légère (227.1)

- **227.1 – Couleurs étendues :** en mode « Arc-en-ciel », un interrupteur ajoute des nuances, des tons vifs aux pastels. Désactivé par défaut.
- **227.1 – Indicateurs A et R :** en arc-en-ciel « par mot », ils font partie du même cercle de couleurs que les mots et les points des minutes.
- **227.1 – Modes d'ambiance :** plus de flash blanc à chaque redessin, sur l'horloge et dans l'aperçu.
- **227.1 – Page web plus légère :** les commentaires sont retirés de la copie embarquée.
- **227.1 – Mises à jour :** l'ESP8266 ne propose plus de mise à jour automatique ; installation par la mise à jour locale (port 2022) ou par USB.

## Mode nuit silencieux, anniversaires, Mastermind (227)

- **227 – Bouton, réinitialisation en deux niveaux :** relâché après 3 s (et avant 10 s), le bouton remet le Wi-Fi à zéro et supprime les mots de passe et le code PIN. Maintenu 10 s, il fait une **réinitialisation d'usine** : Wi-Fi, tous les réglages (broches matérielles comprises), scores, historique et ville météo sont effacés. Les LED des minutes et des bips accompagnent l'appui ; à partir de 7 s, un clignotement rapide (en rouge sur la 16x16) avertit de la réinitialisation d'usine.
- **227 – Mode nuit, « Silence la nuit » :** nouvelle option (désactivée par défaut), valable avec « Affichage éteint » comme avec « Luminosité réduite ». Pendant les heures de nuit, **seules les alarmes sonnent et vibrent**. Rappels, vœux, anniversaires, comptes à rebours, notifications, minuteur, signal des heures et jeux restent muets. Les alarmes et l'affichage ne changent pas ; les boutons de test de la page restent audibles.
- **227 – Anniversaires et dates spéciales, « Sonner une seule fois par jour » :** nouvelle option (désactivée par défaut) avec le choix de l'heure de la notification (09:00 par défaut). Le son et la vibration ne se déclenchent qu'une fois dans la journée, les répétitions du message restent silencieuses. La notification peut avoir jusqu'à 30 min de retard si l'horloge est occupée ; si l'heure est déjà passée au démarrage, elle n'est pas rejouée ce jour-là. Le compte à rebours ne change pas.
- **227 – Nouveau son « Happy Birthday (court) » :** les 6 premières notes de la mélodie (2,4 s).
- **227 – Nouveau jeu Mastermind :** dans l'onglet Jeux, trouvez un code de 4 couleurs parmi 6 (répétitions possibles) en 8 essais. Un point blanc fixe indique une bonne couleur bien placée, un point blanc pulsant une bonne couleur mal placée. Score de 80 (trouvé au 1er essai) à 10 (au 8e), avec les 5 meilleurs scores conservés sur l'horloge.

## Flash de l'heure, décalages du soleil (226)

- **226 – Son et vibration du flash de l'heure :** dans Affichage > Effets > Flash de l'heure, nouveaux réglages de son, de vibration, de volume et de puissance, avec boutons de test (comme pour la fin du minuteur). Un seul signal part au début du vrai flash (option activée, affichage allumé, 10 premières secondes de l'heure) : une sonnerie et une vibration, une fois par heure, sans répétition. Muet par défaut. Aucun signal pendant le test du flash ni à minuit les 25 décembre, 1er janvier et 31 octobre (les vœux jouent à la place). Les lignes n'apparaissent que si le flash est activé et qu'un buzzer ou un vibreur est déclaré dans Système > Matériel.
- **226 – Correctif :** en mode nuit « affichage éteint », la météo n'était plus récupérée (le test se faisait sur un indicateur qui reste faux dans ce mode) : température et hygrométrie extérieures, vent et conditions n'étaient plus enregistrés, et l'historique de 48 h avait des trous. La météo est maintenant demandée aussi quand l'affichage est éteint.

- **226 – Mode nuit, suivre le lever et le coucher du soleil :** les décalages vont maintenant de −360 à +360 minutes (6 h) au lieu de −120 à +120. En hiver, avec un coucher à 17 h, +2 h donnait 19 h, trop tôt pour éteindre l'horloge ; on peut par exemple régler +240 pour 21 h. L'heure du soir du mode nuit reste prioritaire si elle est plus tôt.

## Météo par Internet et matrice V8 de la plaque 16x16 (225)

### La matrice V8 a évolué pendant cette version

La plaque 16x16 passe à la **matrice V8** (`WordClock_16x16-V8.xlsx`), et la V8 elle-même a été modifiée en cours de route. Si vous avez fabriqué ou découpé une façade d'après une V8 antérieure à cette version, comparez-la avec le fichier à jour avant de continuer :

- **METEO** remplace ZERO (L02 C10-C14) ; le O reste le signe degré.
- **KM/H** en colonne C15 : K (le K de NOK, L04), M (L05), / (L06), H (L07). La première version de la V8 les plaçait autrement.
- **SEPT** décalé d'une colonne vers la gauche (L06 C11-C14) ; **HPA** remonté d'une ligne (H L07, P L08, A L09) ; **CINQ** (heure) d'une colonne vers la gauche ; **TIMER** d'une colonne vers la droite ; L10 C15 devient un T de remplissage.
- Mots verticaux nouveaux : **MIN** (C02 L04-L06), **MAX** (C02 L08-L10) et **EXT** (C02 L12-L14, juste au-dessus du A de l'alarme).
- Le mot **SEB** est retiré de la plaque 16x16 (il reste sur la 11x11).
- Ces mots s'allument maintenant avec les valeurs : EXT pour les valeurs extérieures, MIN / MAX à la place des symboles − / + du min / max, KM/H avec le vent en km/h, METEO au choix pour les textes météo.

### Météo par Internet

- **225 – Nouvel onglet Météo :** l'horloge interroge Open-Meteo (gratuit, sans clé) toutes les 10 à 180 minutes (30 par défaut) : température extérieure, ressentie, hygrométrie, vent, ciel, min / max du jour. La position est celle du mode nuit et du lever / coucher du soleil ; elle se règle maintenant dans l'onglet Météo. Données météo : Open-Meteo.com (CC BY 4.0).
- **225 – Textes défilants à part :** température extérieure, hygrométrie extérieure, vent et conditions (icône et / ou mot) ont chacun leurs réglages (interrupteur, intervalle, vitesse, styles, mots de la plaque, unité du vent). Icônes météo redessinées et animées.
- **225 – Bulletin météo :** il enchaîne les textes cochés, chacun avec ses propres réglages, même s'il est désactivé seul : conditions, température extérieure (avec ressentie, min / max), hygrométrie extérieure, vent, et en option **lever / coucher du soleil**. Si le bulletin passe dans le même créneau qu'un de ses textes, ce texte ne s'affiche pas une seconde fois.
- **225 – Min / max :** « Min / max avec les mots » (styles défilant et avec pauses) ; les mots MIN / MAX restent au premier plan quand le texte défile dessus, comme EXT. L'option est grisée en compact et compact + barre.
- **225 – Compact sur 16x16 :** vent avec drapeau et jauge propres (petit drapeau en compact + barre, grand drapeau en compact ; rouge clignotant au-dessus de 100 km/h), lever / coucher en style compact (heures sur minutes, flèches), ressentie avec EXT et R qui « respirent » (aussi en défilant et avec pauses), thermomètre à un point blanc pour les valeurs extérieures.
- **225 – Historique :** 48 h de température, hygrométrie et vent extérieurs, enregistré avec l'historique de la pièce.
- **225 – Bouton :** l'appui court enchaîne aussi température et hygrométrie extérieures, conditions et vent (seulement s'ils sont activés).
- **225 – Page :** l'aperçu « Météo » des textes défilants fonctionne (deux boutons avaient le même identifiant), avec les valeurs manuelles dans l'ordre d'affichage du bulletin, utilisables aussi pour tester sur l'horloge. Libellé « Hygrométrie extérieure ».
- **225 – Espagnol retiré :** la page et les textes de l'horloge ne sont plus proposés en espagnol (environ 57 Ko de moins). Les numéros de langue ne changent pas ; une horloge enregistrée en espagnol revient à l'allemand. Les vœux de Noël, du Nouvel An et d'Halloween défilent toujours en espagnol.

## Bouton, historique et affichage sur téléphone (222 à 224)

- **222 – Page :** en français, la date et l'heure des valeurs mini / maxi et du curseur du graphique s'écrivent « 07h42 ». En mode nuit « affichage éteint » avec le voyant A la nuit, le A de l'aperçu est bien visible.
- **223 – Bouton :** un appui court affiche l'information (ou l'heure en mode nuit éteint) aussi pendant qu'une alarme ou un rappel est en snooze ; un double appui annule toujours le rappel.
- **223 – Mini tableau de bord :** la valeur de la luminosité reste sur une seule ligne, et le mode français s'écrit « (Auto) ».
- **224 – Historique de 48 h :** il est maintenant enregistré juste avant chaque redémarrage (mise à jour locale ou GitHub, bouton, page web, MQTT, réinitialisation du Wi-Fi), et plus seulement toutes les 30 min : un redémarrage ne fait plus perdre jusqu'à 30 min de courbe.
- **224 – Téléphone en paysage :** colonne de gauche 20 % plus étroite, valeur de chaque jauge sous son titre (alignée à droite), légende du capteur de lumière raccourcie (« Appris : 12 - 800 »).
- **224 – Ordinateur :** colonne de droite environ 20 % plus large.

## ESP32 avec PSRAM (221)

- **221 – Nouveau firmware ESP32 avec PSRAM (ESP32-WROVER) :** la release contient maintenant `WordClockWithWeb.ino.ESP32PSRAM.bin` (mise à jour) et `WordClockWithWeb.ino.ESP32PSRAM.factory.bin` (première installation). Les GPIO 16 et 17 étant utilisés par la PSRAM, les broches par défaut sont différentes : LED sur le GPIO 18 et DHT22 sur le GPIO 25. La mise à jour automatique d'une horloge WROVER télécharge ce fichier. Une horloge WROVER déjà installée avec le firmware ESP32 doit être flashée une fois avec le fichier `factory`. Sur ESP32-S3, les GPIO 33 à 37 (PSRAM octale) sont désormais toujours refusés, comme les GPIO 26 à 32, avec ou sans PSRAM.

## Minuteur, mode nuit et coins (213 à 220)

- **213 à 215 – Fin du minuteur et du pomodoro :** son et vibration au choix, avec volume, puissance et test. Muet par défaut. Le texte de fin défile une fois, puis le son se coupe (30 s au maximum).
- **216 – Correctif :** « Tester les coins » suit le sens choisi (horaire, antihoraire, personnalisé).
- **217 – Correctif :** en mode nuit « affichage éteint », l'écran s'allume quand une alarme sonne (luminosité de nuit, ou min avec le capteur).
- **219 – Rappels la nuit :** en mode nuit « affichage éteint », aucun son, écran ni voyant R. Un rappel prévu la nuit est abandonné.
- **218 à 220 – Voyant A la nuit :** fixe à la luminosité 1, clignotant en snooze, sans fondu.

## Jeux (195 à 212)

- **195 à 200, 204 – Pendu :** nouvelle potence (11 erreurs), clavier AZERTY / QWERTY / ABC, mot affiché sur l'horloge, mise en page revue.
- **201 et 202 :** pendu partagé entre plusieurs téléphones.
- **203 – Dessin :** bouton Supprimer toujours visible, effacement des emojis enregistrés.
- **205 à 208 :** nouveau jeu Simon, sons et volume dans les jeux, musique de Tetris.
- **209 et 210 :** meilleurs scores conservés après redémarrage, remise à zéro ; correctif de compilation.
- **211 :** vibreur dans les jeux.
- **212 :** le solitaire remplace le Jeu de la vie.

## Fêtes, bouton, heure et voyants (174 à 194)

- **174 à 176 – Halloween :** couleur de l'heure (par lettre ou par mot), test et chauves-souris sur l'horloge.
- **177 – Correctif :** la page affiche la luminosité réelle en mode nuit.
- **178 à 184 – Nouvel An :** année animée par feux d'artifice, bouquet final, nouveau décompte blanc et rouge, répétitions dans la langue de l'horloge.
- **185, 189 à 192 :** heure du module RTC et écart avec l'horloge dans l'onglet Heure.
- **186, 194 :** en mode nuit éteint, un appui court affiche l'heure.
- **187 :** option « Voyant A la nuit ».
- **188 :** les voyants A et R suivent la luminosité de l'horloge ; intensité manuelle en option.
- **193 :** logo multicolore.

## Textes et capteurs : tendances et défilement (145 à 173)

- **145 à 149 :** tendance (+ / - / =) et mot de confort pour la température et l'humidité ; options séparées de la météo pour le baromètre.
- **150, 153, 154 :** nouvelles couleurs et échelle du thermomètre (5 à 40 °C).
- **155, 156, 159 à 161 :** « défilement avec arrêts » revu, parties enchaînées, unité du baromètre corrigée.
- **157 – Correctif :** l'historique s'enregistre aussi la nuit.
- **158 :** la décimale nulle de la température n'est plus affichée.
- **162, 165 :** mots de confort et de météo entre parenthèses, avec leur propre couleur.
- **163, 164 :** arrêts sur le jour et l'année, option année sur 2 chiffres.
- **166, 167, 171 – Correctifs :** l'aperçu de la page correspond à l'horloge.
- **168 à 170 – Page web :** correction du blocage avec les gestionnaires de mots de passe.
- **172, 173 :** aides du baromètre, navigation sur téléphone, comptes à rebours dans le mini tableau de bord.

## Tableau de bord web (118 à 144)

- **118, 122, 123 :** historique de 48 h (une valeur toutes les 5 min), utilisé aussi pour la tendance du baromètre.
- **119 :** état détaillé des capteurs et des modules RTC, source de l'heure.
- **120 :** ordre des informations du bouton revu, sortie par appui de 0,5 s.
- **120 à 141 :** graphiques, jauges, mini / maxi, tendances, couleurs et rafraîchissement en direct.
- **142, 143 :** boutons Snooze / Arrêter pendant la sonnerie.
- **144 :** thème clair / sombre, qualité du Wi-Fi.
- **146b, 151, 152 :** onglet LED et graphique de luminosité réorganisés.

## Capteurs, baromètre et plaque 16x16 (97 à 117)

- **97 :** modules RTC DS3231 et PCF8563, seuls ou ensemble.
- **98 :** compatibilité ESP32-C6.
- **99 à 102 :** capteurs AHT20 et BMP280 / BME280, nouveau module de pression et ses styles.
- **103 à 109 :** nouvelles matrices de lettres, unités allumées sur la plaque, option « Afficher l'unité ».
- **110 :** ESP32 classique, LED pilotées par I2S + DMA.
- **111 à 114 :** couleurs de la pression, baromètre avec tendance et prévision.
- **114b :** décompte du Nouvel An avec un chiffre centré et en fondu.
- **115 :** les vœux allument l'écran en mode nuit éteint.
- **116 :** détection des capteurs en panne.
- **117 :** appui court sur le bouton = information suivante.

## Sons, vibrations et fêtes (80 à 96)

- **80, 81 :** correctifs des boutons de test et du flash horaire ; effets clignotement, fondu, vague.
- **82, 83 :** son et vibration des anniversaires et dates spéciales, interrupteurs indépendants.
- **84 :** 10 sons de notification et 3 sons style Nokia.
- **85, 86, 89, 90 :** son et vibration de Noël, Nouvel An et Halloween, option minuit, son du décompte.
- **87, 88 :** grands chiffres pour le décompte, test de 15 s.
- **91, 94 :** bouton Arrêter à côté des tests.
- **92 :** couleur aléatoire du flash horaire, vibration à chaque seconde du décompte.
- **93 à 96 :** nouvelles mélodies, claquements de doigts, feux d'artifice synchronisés avec l'animation.

## Textes, réglages et mode nuit (75 à 79)

- **75 :** capteur de lumière : durée du fondu, graphique, fondu pendant les animations et les jeux.
- **76 :** luminosité figée pendant la mise à jour.
- **77, 79 :** choix des mots INFO / MESSAGE pendant chaque texte.
- **78 :** option de confirmation à l'enregistrement.
- **79b à 79d :** onglets Affichage, Textes et Nuit réorganisés.
- **79e, 79f :** horaires du mode nuit à la minute.
- **79g :** aperçu avec les valeurs du capteur.
- **79h, 79i :** jusqu'à 5 textes libres.
- **79j :** type de buzzer déplacé dans Système > Matériel.

## Matériel, stabilité et mise à jour (62 à 74)

- **62 – Correctif :** bouton interdit sur D0 / GPIO16 (ESP8266), qui provoquait des redémarrages en boucle.
- **63 :** nouveaux textes du compte à rebours.
- **64 – Correctif :** artefacts colorés avec un buzzer passif sur ESP8266.
- **65, 66 – Correctifs :** plantage au démarrage sur ESP32-WROVER ; seuls les GPIO utilisables sont proposés.
- **67 :** page web plus rapide sur ESP32.
- **68 :** broche du capteur de lumière déplacée dans Système > Matériel.
- **69, 70, 72, 73 :** affichage pendant la mise à jour revu sur la plaque 16x16.
- **71 :** une seule vitesse de défilement pour les textes.
- **74 :** délai avant la prise en compte du capteur de lumière (remplacé en 75).

## Mise à jour, sons et vibreur (50 à 61)

- **50 :** encadré d'état de la page réorganisé, capteur de lumière signalé s'il est incohérent.
- **51 :** double appui pour annuler le snooze ; le son d'un rappel n'est plus coupé pendant son texte.
- **52, 53 :** date en toutes lettres, ou format personnalisé avec codes (numéro de semaine, etc.).
- **54 :** lever et coucher du soleil dans un module à part.
- **55 à 57 :** vibreur indépendant, nouveaux sons et motifs, volume et puissance, vibration par alarme, SOS en morse.
- **57 :** un appui d'1 s arrête immédiatement une alarme.
- **58 :** compte à rebours réservé aux dates spéciales, texte à la couleur de l'horloge.
- **59, 60 :** textes affichés sur l'horloge pendant et après la mise à jour.
- **61 – Correctif :** la confirmation d'enregistrement utilise la bonne luminosité avec le capteur.

## Alarmes, rappels et chronomètre (30 à 49)

- **30 :** minuscules et accents dans les textes, noms d'anniversaire plus longs, Halloween toutes les 30 min.
- **31, 32 :** nouvelle disposition de la plaque 16x16, OK / NOK après mise à jour, enregistrement et configuration Wi-Fi.
- **33 :** chronomètre, minuteur amélioré, version au démarrage, nouvelles animations de fêtes.
- **34 à 36 :** alarmes et rappels (8 entrées), buzzer, snooze, voyants A et R, sons et couleurs par entrée, bouton configurable.
- **37, 38 :** thermomètre, arc-en-ciel sur les textes défilants.
- **39 :** option pour masquer les voyants A / R.
- **40, 41 :** affichage de la mise à jour harmonisé avec les couleurs de l'horloge.
- **42, 43 :** une seule barre d'enregistrement sur la page ; alarme « une fois » ou répétée.
- **44 :** jeu de dés, mode lampe adapté à la plaque 16x16.
- **45 :** voyant R en bas à droite.
- **46, 47 :** couleurs et clignotement du chronomètre, emoji citrouille.
- **48 :** nouvel ordre des onglets, page accessible pendant les animations.
- **49 :** courbe de luminosité réglable pour le capteur.

## Base 6.4.1 et plaques françaises (17 à 29)

- **17 :** fusion du fork 6.2.0.8 et de la version 6.4.1 de N1cls (mode lampe, nuit selon le soleil, MQTT / Home Assistant, journal des redémarrages) ; plaque française 11x11.
- **18, 19 :** plaques françaises 11x11 et 16x16 ; détection automatique du DHT22.
- **20 :** vœux d'Halloween, feux d'artifice du Nouvel An, taille des emojis.
- **21, 22 :** luminosité automatique en temps réel, sans perte de couleurs.
- **23 :** correction de la température.
- **24, 25 :** nouvelle disposition 16x16 ; « Essayer une heure » agit sur l'horloge.
- **26 :** barre d'onglets défilante.
- **28, 29 :** feux d'artifice avant le texte français, nouveau rythme des vœux.

## Avant la 6.4.1 (versions 6.1.0.x et 6.2.0.x)

- **6.1.0.x, débuts :** panneau 10x11, limite de courant, bouton de réinitialisation Wi-Fi, styles des textes, emojis, vœux de Noël et du Nouvel An, jeux, un seul firmware pour tous les panneaux.
- **6.1.0.7 :** mot de passe, minuteur et pomodoro, anniversaires, modes d'ambiance, notifications (API pour MacroDroid).
- **6.1.0.8 :** chiffres et symboles dans les textes, import d'emojis.
- **6.1.0.9 :** correctif de la mise à jour automatique (erreur -104).
- **Jusqu'à 6.2.0.5 :** nouvelles icônes d'applications, texte des notifications activable pour chaque application.
- **6.2.0.6 :** texte périodique, arc-en-ciel par mot ou par lettre, rythme de la couleur aléatoire.
- **6.2.0.7 :** les effets d'ambiance colorent aussi les textes.
- **6.2.0.8 :** correctif de la lettre Z, mise à jour plus fiable, texte libre de 80 caractères.
