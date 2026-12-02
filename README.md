# Gestion des commandes (Fr)

<p align="center">
  <b>[ 🇫🇷 <a href="#-Gestion-des-commandes-(Fr)">Français</a> | 🇬🇧 <a href="#-Order-Management-(English)">English</a> ]</b>
</p>

Application de bureau de saisie et de suivi des commandes, développée en C++17
avec Qt 6 Widgets. Les commandes et leurs motifs sont gérés depuis une
interface graphique et enregistrés dans un fichier CSV.

## Fonctionnalités

### Configuration

Au démarrage, l’application permet de choisir :

- le fichier CSV dans lequel enregistrer les commandes (création ou reprise
  d’un fichier existant) ;
- le fichier texte contenant les motifs, avec un motif par ligne ;
- le titre de la fenêtre ;
- une couleur de fond parmi 27 choix. Le nom d’une couleur apparaît au survol
  de son bouton.

Les motifs vides du fichier texte sont ignorés. Le premier motif de la liste
est sélectionné par défaut.

### Saisie des commandes

- Saisie du numéro de commande et sélection d’un motif d’escalade.
- Enregistrement avec le bouton **Valider** ou la touche Entrée dans le champ
  du numéro.
- Affichage du nombre de commandes enregistrées et du numéro, du motif et de
  l’heure de validation de la dernière commande.
- Après un enregistrement réussi, le numéro est effacé et le motif revient au
  premier de la liste.
- Si le numéro saisi existe déjà (comparaison sans tenir compte des majuscules
  et minuscules), un message **« Cette commande existe déjà. »** s’affiche.
  L’enregistrement est ensuite tout de même autorisé.

### Gestion des commandes

Le bouton **Gérer les commandes…** ouvre un tableau qui permet de :

- consulter le numéro, le motif et l’heure de saisie de chaque commande ;
- rechercher dans le numéro, le motif et l’heure ; le filtre s’applique au fur
  et à mesure et ne distingue pas les majuscules des minuscules ;
- modifier le numéro ou le motif d’une commande existante ;
- supprimer une commande après confirmation.

La date et l’heure initiales sont conservées lors d’une modification. Après
une suppression, la numérotation des lignes du CSV est recalculée.

## Fichier CSV

Le CSV utilise le point-virgule comme séparateur, l’encodage UTF-8 et un BOM
pour faciliter l’ouverture dans Excel. Il contient l’en-tête et les colonnes
suivantes :

```csv
nombre_commande;num_commande;motif;date_validation
1;1915B;Valide;2026-08-31 11:25:55
```

- `nombre_commande` : numéro de ligne séquentiel ;
- `num_commande` : numéro saisi dans l’application ;
- `motif` : motif sélectionné ;
- `date_validation` : date et heure au format `AAAA-MM-JJ HH:MM:SS`.

Les champs contenant un point-virgule, un guillemet ou un saut de ligne sont
échappés selon les règles CSV. Les anciens fichiers à deux colonnes
(`Numero;Motif`) restent lisibles ; ils sont convertis au nouveau format à
l’ouverture. Comme ces anciens fichiers ne contiennent pas de date, leur
colonne `date_validation` reste vide.

Pour éviter l’exécution de formules dans un tableur, les champs commençant
par `=`, `+`, `-` ou `@` (y compris après des espaces ou caractères de
contrôle) sont préfixés par une apostrophe dans le CSV. Cette protection est
appliquée lors de chaque enregistrement et à l’ouverture des fichiers
existants. La valeur originale reste affichée dans l’application.

## Compilation et lancement

Prérequis : CMake 3.16 ou plus récent, un compilateur C++17 et Qt 6 avec le
module Widgets.

```sh
cmake -S . -B build
cmake --build build --config Release
```

Si Qt 6 n’est pas dans le chemin de recherche standard de CMake, précisez son
emplacement avec `CMAKE_PREFIX_PATH`, par exemple sous Windows :

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2019_64"
```

L’exécutable se trouve dans le dossier de compilation. Sous Windows, le
déploiement des bibliothèques Qt peut être préparé avec :

```sh
windeployqt build/Release/GestionCommandes.exe
```

## Organisation du code

- `src/models/` : structure `Order` et modèle Qt `OrderModel`, qui gère les
  commandes, le CSV et les mises à jour du tableau ;
- `src/views/` : écrans de configuration, de saisie et de gestion des
  commandes ;
- `src/controllers/` : `AppController`, qui relie les écrans au modèle et
  traite les opérations de l’application.

Le projet suit une organisation MVC (modèle-vue-contrôleur).

---

# Order Management (English)

A desktop application for entering and tracking orders, built with C++17 and
Qt 6 Widgets. Orders and their reasons are managed through a graphical
interface and stored in a CSV file.

## Features

### Setup

At startup, choose:

- the CSV file used to save orders (create a new file or reuse an existing
  one);
- the text file containing reasons, with one reason per line;
- the window title;
- a background color from 27 options. Hover over a color to see its name.

Blank lines in the reasons file are ignored. The first reason is selected by
default. The setup screen also lets you switch the application interface
between French and English.

### Entering orders

- Enter an order number and select an escalation reason.
- Save with **Submit** or press Enter in the order-number field.
- The screen shows the number of saved orders and the last order's number,
  reason, and submission time.
- After a successful save, the number field is cleared and the first reason
  is selected again.
- If the entered number already exists (case-insensitive comparison), the
  message **“This order already exists.”** is shown. Saving is still allowed.

### Managing orders

Select **Manage orders…** to open a table where you can:

- view each order's number, reason, and entry time;
- search by number, reason, or time as you type; the search is
  case-insensitive;
- edit an existing order's number or reason;
- delete an order after confirmation.

Editing preserves the original date and time. After a deletion, the CSV row
numbers are recalculated.

## CSV file

The CSV uses semicolons as separators and UTF-8 encoding, with a byte-order
mark (BOM) to make it easier to open in Excel. The header and columns are:

```csv
nombre_commande;num_commande;motif;date_validation
1;1915B;Valide;2026-08-31 11:25:55
```

- `nombre_commande`: sequential row number;
- `num_commande`: order number entered in the application;
- `motif`: selected reason;
- `date_validation`: date and time in `YYYY-MM-DD HH:MM:SS` format.

Fields containing a semicolon, quote, or line break are escaped according to
CSV rules. Older two-column files (`Numero;Motif`) can still be read and are
converted to the current format when opened. Since they contain no timestamp,
their `date_validation` values remain blank.

To prevent spreadsheet formula execution, fields beginning with `=`, `+`,
`-`, or `@` (including after whitespace or control characters) are prefixed
with an apostrophe in the CSV. This protection is applied when saving and when
opening existing files. The original value remains visible in the application.

## Build and run

Requirements: CMake 3.16 or later, a C++17 compiler, and Qt 6 with the Widgets
module.

```sh
cmake -S . -B build
cmake --build build --config Release
```

If CMake cannot find Qt 6 automatically, set `CMAKE_PREFIX_PATH`, for example
on Windows:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2019_64"
```

The executable is created in the build directory. On Windows, deploy the Qt
libraries with:

```sh
windeployqt build/Release/GestionCommandes.exe
```

## Code structure

- `src/models/`: `Order` data structure and Qt `OrderModel` for order data,
  CSV persistence, and table updates;
- `src/views/`: setup, order-entry, and order-management screens;
- `src/controllers/`: `AppController`, which connects the views to the model
  and handles application operations.

The project follows the Model-View-Controller (MVC) pattern.
# saisie_commande_cpp
