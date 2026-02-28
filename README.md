# ThreeToGo — Jeu de puzzle en C

Jeu de puzzle développé en **C** avec rendu graphique via la bibliothèque **MLV**. Le joueur manipule des **tokens** (jetons) caractérisés par une forme et une couleur, disposés dans une liste circulaire. L'objectif est d'aligner **3 tokens consécutifs** de même forme ou de même couleur pour marquer des points, le tout dans un temps limité de **2 minutes**.

---

## À propos du projet

ThreeToGo est un jeu de réflexion rapide où le joueur insère des tokens (cercle, carré, triangle, diamant × rouge, vert, bleu, jaune) dans une chaîne et utilise des décalages circulaires pour créer des alignements de 3. Le jeu repose sur une structure de données avancée : une **liste chaînée circulaire multi-dimensionnelle** avec trois niveaux de chaînage (principal, par couleur, par forme), permettant des opérations de décalage sur les attributs des tokens.

---

## Architecture & Structure

```
3togo-C-game/
├── src/
│   ├── 3togo.c              → Code source complet (1627 lignes)
│   ├── 3togo                 → Exécutable compilé
│   ├── BabySchoolItalic.ttf  → Police pour les titres
│   └── Deqboza.ttf           → Police pour le score et textes
└── docs/
    ├── Rapport ThreeToGo.pdf → Rapport de projet
    └── doc.pdf               → Documentation technique
```

**1 fichier source** | **~1600 lignes de C** | **Interface graphique complète**

---

## Compétences techniques démontrées

### Structure de données avancée — Liste chaînée circulaire multi-chaînée

- **Liste circulaire principale** — Chaque token est un nœud avec un pointeur `suivant` formant un cycle (le dernier pointe vers le premier), permettant un parcours infini
- **Chaînage secondaire par couleur** — Pointeurs `suivant_couleur` et `precedant_couleur` reliant tous les tokens de même couleur en sous-listes circulaires doublement chaînées indépendantes
- **Chaînage secondaire par forme** — Pointeurs `suivant_forme` et `precedant_forme` reliant tous les tokens de même forme en sous-listes circulaires doublement chaînées indépendantes
- **Structure à 6 pointeurs** — Chaque nœud `Tokens` contient : `suivant` (chaîne principale), `suivant_couleur`/`precedant_couleur` (sous-chaîne couleur), `suivant_forme`/`precedant_forme` (sous-chaîne forme)
- **Construction dynamique des chaînages** — `chainage_couleurs()` et `chainage_formes()` parcourent la liste et relient automatiquement les nœuds partageant un attribut commun

### Gestion de la mémoire en C

- **Allocation dynamique** — `malloc` pour chaque token avec vérification de nullité, typedef `Liste` comme alias de pointeur `Tokens*`
- **Libération complète** — `libere_liste()` parcourt la liste circulaire et libère chaque nœud individuellement
- **Suppression avec mise à jour des chaînages** — `supprime_token()` met à jour simultanément les 3 niveaux de chaînage (principal, couleur, forme) avant de libérer le nœud, gestion du cas particulier de la suppression en tête de liste

### Algorithmes de manipulation

- **Décalage circulaire des formes** — `decalage_circulaire_formes()` effectue une rotation des attributs `forme` sur tous les tokens partageant la même couleur, en parcourant le chaînage couleur via `precedant_couleur`
- **Décalage circulaire des couleurs** — `decalage_circulaire_couleurs()` effectue la rotation inverse des attributs `couleur` sur les tokens de même forme via `precedant_forme`
- **Détection d'alignement** — `deletion_tokens()` parcourt la chaîne principale et détecte les triplets consécutifs de même couleur OU de même forme, puis supprime les 3 tokens et reconstruit les chaînages
- **Insertion circulaire** — `insertion_debut()` et `insertion_fin()` gèrent l'insertion dans la liste circulaire en maintenant l'invariant du cycle (le dernier élément pointe vers le premier)
- **Fonction de longueur polymorphe** — `len_liste()` calcule la longueur selon le type de chaîne demandé (`"Tokens"`, `"Couleurs"`, `"Formes"`) en parcourant le chaînage approprié

### Interface graphique & Game Loop (MLV)

- **Menu principal complet** — Navigation entre Jouer, Historique, Règles, Options et Quitter avec détection de clics par zones rectangulaires
- **Rendu des 4 formes** — Cercles (`MLV_draw_filled_circle`), carrés (`MLV_draw_filled_rectangle`), triangles et diamants (`MLV_draw_filled_polygon` avec coordonnées calculées)
- **4 couleurs dynamiques** — Rouge, vert, bleu, jaune avec `switch` sur les codes couleur
- **Système de preview** — File de 5 tokens à venir affichée en haut de l'écran, décalage FIFO via `graph_tokens_preview()` avec tirage aléatoire
- **Timer intégré** — Chronomètre 120 secondes via `MLV_get_time()`, affichage en temps réel du temps restant
- **Boutons interactifs** — "Insertion début", "Insertion fin", boutons de décalage forme/couleur apparaissant au clic sur un token, hit detection par coordonnées
- **Conversion clic → position** — `clic_to_position()` traduit les coordonnées pixel en index de token dans la liste

### Persistance & Fonctionnalités annexes

- **Sauvegarde des scores** — Écriture dans `score.txt` avec pseudo, score, date et heure via `MLV_get_date()` et `fprintf`
- **Historique des parties** — Lecture du fichier `score.txt` avec `fgets` et affichage formaté
- **Saisie du pseudo** — `MLV_wait_input_box_with_font()` pour la saisie interactive du nom du joueur
- **Polices personnalisées** — Chargement de `.ttf` avec `MLV_load_font()` pour titres, scores et textes
- **Page de règles illustrée** — Écran dédié avec exemples visuels dessinés programmatiquement

### Mode double

- **Mode graphique** — Interface complète avec menu, timer, score, preview
- **Mode ASCII** — `jeu_ascii()` permet de jouer en console pour le debug et les tests, avec saisie `scanf`

---

## Lancement

### Prérequis
- **GCC**
- **Bibliothèque MLV** (libMLV)
- **Linux** (Ubuntu/Debian recommandé)

### Installation de MLV (Debian/Ubuntu)
```bash
sudo apt-get install libmlv3-dev
```

### Compilation
```bash
gcc -Wall -lMLV -lm src/3togo.c -o 3togo
```

### Exécution
```bash
./3togo
```

---

## Contrôles

| Action | Contrôle |
|--------|----------|
| Insérer un token au début | Bouton "INSERTION DEBUT" (flèche gauche) |
| Insérer un token à la fin | Bouton "INSERTION FIN" (flèche droite) |
| Décaler les formes (même couleur) | Cliquer sur un token → bouton couleur (haut) |
| Décaler les couleurs (même forme) | Cliquer sur un token → bouton forme (bas) |
| Naviguer dans le menu | Clic souris sur les boutons |

---

## Règle du jeu

1. Des tokens (forme + couleur aléatoires) apparaissent dans la file de preview
2. Le joueur choisit de les insérer au **début** ou à la **fin** de la chaîne
3. Si **3 tokens consécutifs** partagent la même **forme** ou la même **couleur**, ils sont supprimés et le score augmente
4. Le joueur peut **décaler circulairement** les attributs pour créer des alignements
5. La partie se termine après **2 minutes** ou si la chaîne dépasse **11 tokens**

---

## Technologies

| Technologie | Usage |
|-------------|-------|
| C | Langage principal |
| Bibliothèque MLV | Rendu graphique, événements, polices |
| GCC | Compilation |
| Fichiers `.ttf` | Polices personnalisées (BabySchool, Deqboza) |
| Fichier texte | Persistance des scores |

---

## Documentation

- `docs/Rapport ThreeToGo.pdf` — Rapport complet du projet
- `docs/doc.pdf` — Documentation technique

---

## Auteur

**Nelson Camara** — Étudiant en Master Informatique

---

*Projet académique — Jeu de puzzle avec liste chaînée circulaire multi-dimensionnelle en C.*
