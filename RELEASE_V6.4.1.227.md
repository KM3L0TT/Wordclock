# WordClock V6.4.1.227

## Nouveautés

- **Bouton, réinitialisation en deux niveaux :** relâché après 3 s (et avant 10 s), le bouton remet le Wi-Fi à zéro et supprime les mots de passe et le code PIN. Maintenu 10 s, il fait une **réinitialisation d'usine** : Wi-Fi, tous les réglages (broches matérielles comprises), scores, historique et ville météo sont effacés. Les LED des minutes et des bips accompagnent l'appui ; à partir de 7 s, un clignotement rapide (en rouge sur la 16x16) avertit de la réinitialisation d'usine.
- **Mode nuit, « Silence la nuit » :** nouvelle option (désactivée par défaut), valable avec « Affichage éteint » comme avec « Luminosité réduite ». Pendant les heures de nuit, **seules les alarmes sonnent et vibrent**. Rappels, vœux, anniversaires, comptes à rebours, notifications, minuteur, signal des heures et jeux restent muets. Les alarmes et l'affichage ne changent pas ; les boutons de test de la page restent audibles.
- **Anniversaires et dates spéciales, « Sonner une seule fois par jour » :** nouvelle option (désactivée par défaut) avec le choix de l'heure de la notification (09:00 par défaut). Le son et la vibration ne se déclenchent qu'une fois dans la journée, les répétitions du message restent silencieuses. La notification peut avoir jusqu'à 30 min de retard si l'horloge est occupée ; si l'heure est déjà passée au démarrage, elle n'est pas rejouée ce jour-là. Le compte à rebours ne change pas.
- **Nouveau son « Happy Birthday (court) » :** les 6 premières notes de la mélodie (2,4 s).
- **Nouveau jeu Mastermind :** dans l'onglet Jeux, trouvez un code de 4 couleurs parmi 6 (répétitions possibles) en 8 essais. Un point blanc fixe indique une bonne couleur bien placée, un point blanc pulsant une bonne couleur mal placée. Score de 80 (trouvé au 1er essai) à 10 (au 8e), avec les 5 meilleurs scores conservés sur l'horloge.

## Mise à jour

- Depuis l'interface web : **Système → Mise à jour** (automatique, ou locale avec le fichier `.bin` de votre puce).
- Les réglages sont conservés.
