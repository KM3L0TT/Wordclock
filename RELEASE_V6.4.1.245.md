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

---

## Nouveau : arc-en-ciel au démarrage

**Arc-en-ciel au démarrage** (« Au démarrage », sous « Test des LED », désactivé par défaut) : 3 s d’arc-en-ciel seul, puis SEB / KM3L0TT arrive en blanc scintillant pendant que l’arc-en-ciel s’atténue ; l’arc-en-ciel s’éteint et le scintillement reste seul. Luminosité : celle du jour, ou le maximum automatique avec le capteur de lumière. Désactivé : signature arc-en-ciel, comme avant. Le mode TEST propose « Signature classique » et « Signature arc-en-ciel », quel que soit le réglage.

## Nouveau : vitesse des effets d’ambiance

**Vitesse de l’effet** (onglet LED, mode Ambiance) : curseur de −100 % (10 fois plus lent) à +100 % (3 fois plus rapide) par pas de 5 %, avec un repère au milieu pour la vitesse normale (0 %, par défaut). Il s’applique aussi aux textes colorés par l’effet, sans changer leur vitesse de défilement. Il est masqué pour « Soleil », qui suit l’heure du jour. Au ralenti, « Feu », « Bougie » et « Scintillements » passent en fondu d’un état au suivant.

La vitesse s’enregistre avec le bouton **Enregistrer** et fait partie de la sauvegarde des réglages. Elle est commune à tous les effets. Les réglages existants sont conservés.

## Arc-en-ciel « par mot » : des couleurs plus contrastées

En mode arc-en-ciel « par mot », sur toutes les plaques, les teintes restent tirées au hasard à chaque minute, mais deux mots qui se suivent sont maintenant toujours éloignés d’au moins un tiers de la roue des couleurs. Cela concerne aussi les points des minutes et les voyants en « couleur de l’horloge ». Le mode « par lettre » ne change pas.

## Correctifs

- **Aperçu web 11x11 :** les voyants d’alarme et de rappel s’affichent maintenant en bas à gauche et en bas à droite, comme sur l’horloge (ils apparaissaient en haut). Leur couleur pendant Noël et Halloween suit aussi l’horloge.
- **A / R en mode nuit (16x16 et 11x11) :** en arc-en-ciel « par mot », le voyant d’alarme laissé allumé la nuit a maintenant la même couleur que sur l’aperçu web.
- **Aperçu web 16x16 :** pendant Noël et Halloween, les lettres A / R ont les mêmes couleurs que sur l’horloge.
- **Mode TEST et voyants :** les lettres A / R, les voyants d’alarme et de rappel et les effets (ambiance, fêtes, heure pile) ne s’affichent plus par-dessus le test.
- **Liste « Effet » :** elle affiche l’effet actif dès que le mode Ambiance est choisi (avant : liste vide).
- **Vague arc-en-ciel :** elle ne risque plus de se figer après plusieurs jours sans redémarrage.
- **Icônes météo :** elles gardent leurs couleurs en mode Ambiance, les mots affichés continuant de suivre l’effet (avant : nuages, soleil, pluie… étaient recolorés par l’effet).
- **Signature SEB / KM3L0TT (démarrage et test) :** même vague que l’arc-en-ciel du mode TEST ; les couleurs se suivent d’une lettre à l’autre et le mot forme un seul ensemble. La vague va de gauche à droite sur KM3L0TT et de haut en bas sur SEB (S, E, B).
- **Test de la signature :** la page web répond pendant l’animation (« Stop » ou un autre test l’arrête aussitôt), 2 s de pause entre deux passages en automatique, et le compteur d’étapes est juste.
- **Son et vibration des jeux :** en réglage général, le curseur est grisé dès l’ouverture (message sous la tuile, ou une seule fois centré si les deux sont concernés) ; sans buzzer ou sans vibreur, sa tuile est masquée et le curseur restant prend toute la ligne.
- **Capteur de lumière :** la plage apprise est enregistrée 1 minute après la fin de l’apprentissage, et de même quand elle s’élargit nettement ensuite ; l’état de l’enregistrement s’affiche dans Système, ligne « Capteur de lumière » : « Calibrage en cours », « Mémorisation du calibrage dans … », « Calibrage mémorisé il y a … » (pendant 1 h) puis « Calibrage OK » (avant : jusqu’à 30 minutes, et perdue en cas de redémarrage).
- **Mode TEST (onglet Affichage) :** chenillard, lignes, colonnes, diagonales et « une LED ». Les lignes, colonnes et diagonales ont exactement le nombre de la plaque, la 14x14 est prise en compte, et le numéro de la LED saisi sur la page la fait clignoter.

---

# Aussi depuis la 243 : les nouveautés de la V6.4.1.244

## Plaque 11x11 : voyants d’alarme et de rappel

Les deux points des minutes du bas deviennent des voyants : **gauche = alarme**, **droite = rappel**.

| Situation | Point non utilisé par les minutes | Point utilisé par les minutes |
|---|---|---|
| Alarme ou rappel armé | fondu dans la couleur du voyant | fondu entre les minutes et le voyant, sans extinction |
| Snooze | clignotement voyant / éteint | clignotement voyant / minutes |
| Rien d’armé | éteint | minutes normales |

Les réglages sont ceux des lettres A / R de la 16x16, avec « Fixe » grisé : les voyants sont toujours en fondu.

## Plaque 11x11 : styles compacts

- Jauge sur une colonne avec 3 points de légende, sans boule.
- Signe degré sur le O de ZERO, décimale sous le nombre.
- Le E de la ligne 11 clignote pour les valeurs extérieures (rapidement pour le ressenti).
- Vent avec un drapeau et le V clignotant.
- Signe moins avec les lettres M I D.
- Min / max du jour et tendances animés sur la plaque.

## Plaque 11x11 : animation de démarrage

Au démarrage, **SEB** s’allume à la verticale avec la même vague arc-en-ciel que KM3L0TT sur la 16x16, au lieu de blocs rouge, vert et bleu.

## Mode TEST, bouton et sauvegarde

- **Mode TEST** (onglet Affichage) : chenillard, lignes, colonnes, diagonales, arc-en-ciel, signature, rouge / vert / bleu / blanc, mot par mot (plaques françaises) et une LED avec son numéro. Défilement automatique à vitesse réglable, ou manuel avec la page web ou un appui court sur le bouton (1,5 s pour quitter).
- **Bouton : Wi-Fi seulement** (Système → Matériel, désactivé par défaut) : l’appui long peut effacer le Wi-Fi, mais plus faire la réinitialisation d’usine, qui reste possible depuis la page web.
- **Sauvegarde des réglages** (onglet Système) : 3 copies datées sur l’horloge, conservées après une réinitialisation d’usine, et fichier `.wcbak` à télécharger ou importer. Les copies contiennent aussi les emojis personnalisés, le nom de la ville et les scores des jeux. Le Wi-Fi et l’historique ne sont pas inclus. Le fichier contient des mots de passe : ne le partagez pas.
  - **Bouton « Voir » :** compare une copie avec les réglages actuels avant de restaurer (différences seules, ou « Tout afficher »), avec les dessins des emojis côte à côte. Les mots de passe et la clé API ne sont pas affichés.
  - **Limites de « Voir » :** les alarmes et les anniversaires sont résumés (ni mélodie, ni vibration, ni répétition, ni options par anniversaire) : « Aucune différence » ne garantit donc pas que tout est identique.
  - **Restaurer** remplace aussi les scores : un record battu depuis la copie est perdu.
  - **Anciennes copies :** elles s’affichent « sans résumé » et ne contiennent ni la ville ni les scores. Faites une nouvelle sauvegarde après la mise à jour.
  - **Compatibilité :** les anciens fichiers `.wcbak` s’importent toujours, mais les nouveaux sont refusés par un firmware plus ancien.

## Sans buzzer ou sans vibreur, plus d’activation possible

Une broche doit être déclarée dans **Système → Matériel**.

| Sur la page web | Sans le matériel |
|---|---|
| Alarmes et rappels | Interrupteur grisé sur OFF, choix des sons ou des vibrations masqués |
| Jeux | Tuile Son ou Vibration masquée |
| Fêtes (Noël, Nouvel An, Halloween) | Options masquées |
| Silence la nuit | Masqué s’il n’y a ni buzzer ni vibreur |

Le choix des interrupteurs d’alarme est conservé : il revient quand la broche est de nouveau déclarée.

## Un seul mode d’enregistrement

Le **son**, la **vibration**, le **volume** et la **puissance** de la **fin du minuteur** et du **flash de l’heure** s’enregistrent maintenant avec le bouton **Enregistrer**, comme les alarmes. **Annuler** rétablit les valeurs précédentes. Les boutons de test jouent les valeurs affichées.

Les réglages de son et de vibration des **jeux** restent immédiats : ils sont mémorisés dans le navigateur.

## Volume général du buzzer et force générale du vibreur

Nouveaux réglages dans **Système → Matériel**, enregistrés avec le bouton **Enregistrer**.

| Réglage | Choix | Effet |
|---|---|---|
| Volume du buzzer (buzzer passif uniquement) | Individuel | Chaque option garde son propre volume (par défaut) |
| | Général | Le même volume partout ; les curseurs de chaque option sont grisés |
| | Volume maximum | Chaque option devient un pourcentage de ce maximum (5 % au minimum) |
| Force du vibreur | Individuel | Chaque option garde sa propre force (par défaut) |
| | Général | La même force partout ; les curseurs de chaque option sont grisés |

En mode « Volume maximum », la page affiche le résultat sous chaque curseur, par exemple : 80 % du max (50 %) = 40 %. Les réglages individuels sont conservés quand on change de mode. Les boutons de test utilisent le mode **enregistré**.

---

## ESP8266 : V6.4.1.227.14

La 227.14 est jointe à cette release, avec le même arc-en-ciel « par mot » et les mêmes correctifs de l’aperçu 11x11 et du mode TEST. Elle a aussi l’option « Arc-en-ciel au démarrage » et la correction du test de la signature, ainsi que la vitesse réglable des effets d’ambiance, avec la liste « Effet », la vague arc-en-ciel et les icônes météo corrigées. Elle reprend aussi les nouveautés de la 227.13 : voyants et styles compacts 11x11, changements de son et de vibreur (dont le volume général), même mode d’enregistrement et RESET corrigé sur la 11x11 (RZ). Le numéro affiché reste `V6.4.1.227`. Installation par la mise à jour locale (`http://<IP-de-l-horloge>:2022/update`) ou par USB.
