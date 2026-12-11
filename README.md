# Chaîne de mesure d'une flèche par jauge de contrainte

> Projet tutoré (SAÉ 2.03) – BUT Mesures Physiques, IUT de Bordeaux – soutenance du 26 mai 2025

Conception, réglage et analyse d'une chaîne de mesure complète : une lame d'aluminium se fléchit, une jauge de contrainte convertit la déformation en variation de résistance, un pont de Wheatstone puis un amplificateur d'instrumentation la transforment en tension, et une carte Arduino affiche la flèche sur un écran OLED.

📄 **[Voir la présentation complète (PDF)](docs/presentation.pdf)** · 📝 **[Compte rendu de TP](docs/compte-rendu.pdf)**

> [!NOTE]
> Ce projet est publié tel qu'il a été soumis à l'évaluation (note obtenue : **18,5/20**). Il peut donc comporter des erreurs ou des approximations, qui n'ont pas été corrigées depuis.

![Banc de mesure](images/banc_de_mesure.png)

## Sommaire

1. [Objectif](#objectif)
2. [Équipe](#équipe)
3. [La chaîne de mesure](#la-chaîne-de-mesure)
4. [Résultats](#résultats)
5. [Acquisition avec Arduino](#acquisition-avec-arduino)
6. [Problèmes rencontrés et analyse](#problèmes-rencontrés-et-analyse)
7. [Pistes d'amélioration](#pistes-damélioration)
8. [Organisation du dépôt](#organisation-du-dépôt)

## Objectif

Mesurer la **flèche** (en mm) d'une lame d'aluminium soumise à une force, à partir de sa déformation, puis afficher la valeur en temps réel. Le projet couvre toute la démarche : modélisation de chaque maillon, calcul de la sensibilité théorique, mesures expérimentales, comparaison et analyse des écarts.

## Équipe

| Nom | LinkedIn | Parties traitées |
|---|---|
| Clément Chataigner | [LinkedIn](https://www.linkedin.com/in/clement-chataigner/) | Présentation du projet, jauge de contrainte |
| Cyprien Deveze | [LinkedIn](https://www.linkedin.com/in/cyprien-deveze/) | Pont de Wheatstone, amplificateur d'instrumentation |
| Noah Onolfo | [LinkedIn](https://www.linkedin.com/in/noah-onolfo-646b19359/) | Acquisition Arduino, analyse des problèmes |

## La chaîne de mesure

```mermaid
flowchart LR
    A["Corps d'épreuve<br/>(lame d'aluminium)"] -- "déformation (µm/m)" --> B["Jauge<br/>de contrainte"]
    B -- "résistance (Ω)" --> C["Pont de<br/>Wheatstone"]
    C -- "tension (mV)" --> D["Amplificateur<br/>d'instrumentation"]
    D -- "tension (mV)" --> E["Arduino<br/>+ écran OLED"]
```

Entrée de la chaîne : la **flèche** $f$. Sortie : une **tension** proportionnelle à $f$.

### 1. Corps d'épreuve

La lame d'aluminium, encastrée à une extrémité, fléchit sous l'effet d'une force. La déformation maximale à l'emplacement de la jauge est liée à la flèche par :

$$\varepsilon_{max} = \frac{3\,e\,l}{2\,L^3}\, f$$

| Symbole | Signification | Valeur |
|---|---|---|
| *e* | épaisseur de la lame | 3 mm |
| *l* | distance jauge – point d'application de la force | 225 mm |
| *L* | distance point d'application – encastrement | 250 mm |

Sensibilité du corps d'épreuve : S<sub>CE</sub> = 3el / 2L³ = 6,48·10⁻² mm/m par mm de flèche.

### 2. Jauge de contrainte
 
Capteur **résistif** : sa résistance dépend de sa longueur, donc de la déformation du corps d'épreuve.
 
$$R = \rho\,\frac{l}{S}$$
 
$$\frac{\Delta R}{R_0} = K\,\frac{\Delta L}{L_0}$$
 
- Résistance initiale : R<sub>0</sub> = 120 Ω ± 0,2 % (120,04 Ω mesurée)
- Facteur de jauge : K ≈ 2,01 ± 0,1 % (donnée constructeur), qui correspond à la sensibilité de la jauge
- Problème : la variation de R est très faible, d'où le pont de Wheatstone.
 
### 3. Pont de Wheatstone
 
Il convertit la variation de résistance en tension. Le pont est équilibré au repos (réglage du zéro avec le module à potentiomètre), puis la variation de R<sub>2</sub> le déséquilibre :
 
$$dU_{AB} = \frac{e_s}{4}\times\frac{dR_2}{R_0}$$
 
- Tension d'alimentation : e<sub>s</sub> = 5 V
- Résistance initiale : R<sub>0</sub> = 120 Ω
- Sensibilité : S<sub>PdW</sub> = e<sub>s</sub> / 4 = 1,25

### 4. Amplificateur d'instrumentation

Le signal en sortie du pont est de l'ordre du millivolt : il doit être amplifié avant d'être exploitable. Gain visé : **100**.

### Sensibilité globale

$$S_{th} = S_{CE}\times S_{jauge}\times S_{PdW}\times S_{ampli} = 6{,}48\cdot10^{-2}\times 2{,}02\times 1{,}25\times 116 \approx 19\ \text{mV/mm}$$

## Résultats

Mesures de la tension de sortie en fonction de la flèche (données brutes dans [`data/mesures.xlsx`](data/mesures.xlsx)) :

| Configuration | Équation (U en mV, f en mm) | R² | Sensibilité |
|---|---|---|---|
| Sans amplificateur | U = 0,1715·f − 0,0185 | 0,9997 | 0,1715 mV/mm |
| Avec amplificateur | U = 8,7448·f + 0,3982 | 0,9999 | 8,74 mV/mm |

![Tension en fonction de la flèche (sans AI)](images/courbe-tension-fleche-sans-ai.png)
![Tension en fonction de la flèche (avec AI)](images/courbe-tension-fleche-avec-ai.png)

- La réponse est **linéaire** dans les deux cas (R² > 0,999).
- Gain réel de l'amplificateur : 8,7448 / 0,1715 ≈ 51, contre un gain visé de 100.
- Sensibilité expérimentale : S<sub>exp</sub> ≈ 8,3 mV/mm, nettement sous la sensibilité théorique S<sub>th</sub> ≈ 19 mV/mm. L'écart vient presque entièrement du gain insuffisant de l'amplificateur.

## Acquisition avec Arduino

La tension de sortie de la chaîne est lue sur l'entrée analogique A0 d'une carte Arduino, puis affichée sur un écran OLED (flèche et tension).

### Protection de l'entrée : limiteur de tension
 
Un montage à diode limite la tension envoyée à l'Arduino. Un pont diviseur (10 kΩ / 56 kΩ sous 5 V) fournit une tension de consigne :
 
$$V_{consigne} = \frac{R_{56k}}{R_{10k}+R_{56k}}\times V_{5V}$$
 
Application numérique : V<sub>consigne</sub> = 56 / (10 + 56) × 5 ≈ 4,24 V (4,28 V mesurée).
 
- Si V<sub>capteur</sub> < V<sub>consigne</sub> : la diode est bloquée, la sortie vaut V<sub>capteur</sub>.
- Si V<sub>capteur</sub> > V<sub>consigne</sub> : la diode conduit, la sortie est écrêtée à V<sub>consigne</sub> + V<sub>AK</sub>.

### Algorithme

```
Importer la librairie de l'écran OLED
Initialiser les variables

setup()
    Définir les entrées / sorties
    Initialiser l'écran OLED

loop()
    Acquérir la valeur analogique du capteur
    Convertir en tension
    Si Vcapteur > 4,3 V  →  afficher « hors gamme »
    Sinon, appliquer la fonction de transfert pour obtenir la flèche
    Afficher la flèche et la tension sur l'écran OLED
```

Le code source se trouve dans [`programme/`](programme/). Le programme présenté n'est pas à jour.

## Problèmes rencontrés et analyse

- **Gain de l'amplificateur insuffisant** : environ 51 mesuré (≈ 64 lors de la première séance) pour un gain visé de 100. La tension de sortie est donc plus faible que prévu.
- **Sources d'erreur identifiées** : amplificateur d'instrumentation, effets de la température, utilisation d'une seule jauge.
- **Systèmes différents** : La jauge et les résistances ne sont pas les mêmes systèmes. Donc la jauge ne subit pas les effets extérieurs au même titre que les résistances.

## Pistes d'amélioration

- Remplacer ou régler l'amplificateur pour atteindre le gain de 100 visé.
- Utiliser plusieurs jauges (demi-pont ou pont complet) pour augmenter la sensibilité et compenser la température.
- Étalonner la chaîne complète pour corriger directement la fonction de transfert utilisée par l'Arduino.

## Compétences mobilisées

- Modélisation d'une chaîne de mesure et calcul de sensibilité
- Instrumentation : jauge de contrainte, pont de Wheatstone, amplificateur d'instrumentation
- Acquisition de données et programmation Arduino
- Analyse des écarts entre théorie et expérience
- Travail en équipe et présentation orale

## Organisation du dépôt

```
.
├── data/
│   └── mesures.xlsx          # mesures des séances 1 et 2
├── docs/
│   ├── presentation.pdf
│   └── compte-rendu.pdf                  
├── images/
│   └── banc_de_mesure.png    # photos du banc
├── programme/
│   └── chaine_de_mesure.ino  # code Arduino
└── README.md
```
