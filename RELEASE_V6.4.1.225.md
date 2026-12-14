# V6.4.1.225 : météo par Internet et matrice V8

## ⚠️ La matrice V8 de la plaque 16x16 a évolué dans cette version

Si vous avez fabriqué ou découpé une façade d'après une V8 antérieure, **comparez-la avec `WordClock_16x16-V8.xlsx` à jour** avant de continuer :

- **METEO** remplace ZERO (L02 C10-C14).
- **KM/H** en colonne C15 : K (L04), M (L05), / (L06), H (L07).
- **SEPT** d'une colonne à gauche, **HPA** d'une ligne plus haut, **CINQ** d'une colonne à gauche, **TIMER** d'une colonne à droite, T de remplissage en L10 C15.
- Nouveaux mots verticaux **MIN**, **MAX** et **EXT** (colonne C02) ; mot **SEB** retiré de la 16x16.

## Nouveautés

- **Onglet Météo** : température extérieure, ressentie, hygrométrie, vent, ciel et min / max du jour via Open-Meteo (gratuit, sans clé).
- **Textes défilants** à part pour la température extérieure, l'hygrométrie extérieure, le vent et les conditions, avec icônes météo animées.
- **Bulletin météo** : enchaîne les textes cochés, avec en option le **lever / coucher du soleil** ; un texte déjà affiché par le bulletin ne se répète pas dans le même créneau.
- **Min / max** : les mots MIN / MAX restent au premier plan quand le texte défile dessus.
- **Plaque 16x16** : mots METEO, KM/H, MIN, MAX et EXT allumés avec les valeurs ; vent en compact avec drapeau et jauge.
- **Historique de 48 h** des valeurs extérieures ; bouton poussoir : valeurs extérieures, conditions et vent dans le cycle.
- **Aperçu et test** du bulletin avec valeurs manuelles.
- Espagnol retiré de la page et des textes (sauf les vœux).

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
