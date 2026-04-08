// ============================================================
//  Bloons Tower Defense - Projektdokumentation
//  Softwaretechnik II - DHBW Stuttgart - 2025/2026
//  Sprache: Deutsch
// ============================================================

#set document(
  title: "Bloons Tower Defense 4 Projektdokumentation",
  author: "Jonas Muenz, Carl Oliver",
)

#set page(
  paper: "a4",
  margin: (top: 2.5cm, bottom: 2.5cm, left: 2.5cm, right: 2.5cm),
  header: context {
    if counter(page).get().first() > 1 [
      #set text(size: 9pt, fill: luma(140))
      #grid(
        columns: (1fr, 1fr),
        align(left)[Bloons Tower Defense - Projektdokumentation],
        align(right)[Seite #counter(page).display()],
      )
      #line(length: 100%, stroke: 0.5pt + luma(180))
    ]
  },
  numbering: "1",
)

#set text(font: "Libertinus Serif", size: 11pt, lang: "de")
#set par(justify: true, leading: 0.75em)
#set heading(numbering: "1.1")
#show heading.where(level: 1): it => {
  v(1.2em)
  block(
    fill: rgb("#1a3a5c"),
    inset: (x: 10pt, y: 7pt),
    radius: 4pt,
    width: 100%,
    text(fill: white, weight: "bold", size: 13pt)[#it.body]
  )
  v(0.5em)
}

#show heading.where(level: 2): it => {
  v(0.8em)
  text(weight: "bold", size: 12pt, fill: rgb("#1a3a5c"))[#it]
  v(0.3em)
}

#show heading.where(level: 3): it => {
  v(0.5em)
  text(weight: "bold", size: 11pt)[#it]
  v(0.2em)
}

// â”€â”€ Titelseite â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
#page(numbering: none)[
  #v(3cm)
  #align(center)[
    #block(
      fill: rgb("#1a3a5c"),
      inset: 24pt,
      radius: 8pt,
      width: 85%,
    )[
      #text(fill: white, size: 26pt, weight: "bold")[Bloons Tower Defense]
      #linebreak()
      #text(fill: rgb("#a0c4ff"), size: 16pt)[Projektdokumentation]
    ]

    #v(1.5cm)
    #text(size: 13pt)[Software Engineering II]
    #linebreak()
    #text(size: 11pt, fill: luma(80))[Implementierung eines Tower-Defense-Spiels in C++17 mit SFML 3.0.2]

    #v(2.5cm)
    #grid(
      columns: (auto, auto),
      column-gutter: 2cm,
      row-gutter: 0.5em,
      [*Autoren:*], [Jonas Münz, Carl Oliver],
      [*Sprache:*], [C++17],
      [*Plattform:*], [Linux / Windows],
      [*Stand:*], datetime.today().display("[day].[month].[year]"),
    )
  ]
]

#outline(
  title: [Inhaltsverzeichnis],
  indent: 1.5em,
  depth: 3,
)

#pagebreak()

// ============================================================
= Projektüberblick und Lesehilfe
// ============================================================

//finaledits: Neues Einstiegskapitel eingeführt, damit Leser ohne Vorwissen zuerst Ziel, Kontext und Leselogik verstehen.

== Ziel dieses Dokuments

Dieses Dokument erklärt das Projekt so, dass auch Leser ohne Vorkenntnisse den Aufbau, die Spielmechanik und die technische Umsetzung nachvollziehen können. Es verbindet drei Perspektiven:

- *Spielperspektive*: Was passiert während einer Partie und welche Regeln gelten?
- *Architekturperspektive*: Wie ist das System in Module, Zustände und Verantwortlichkeiten aufgeteilt?
- *Engineering-Perspektive*: Wie funktioniert das Multithreading, welche Risiken entstehen und wie werden sie kontrolliert?

//finaledits: Projektgegenstand fachlich geschärft (Proof-of-Concept-Text ersetzt durch klare technische Zielsetzung).
== Projektgegenstand

Das Projekt ist eine Neuimplementierung des Flash-Spiels *Bloons Tower Defense 4* (BTD4) in C++. Der Fokus liegt auf einem erweiterbaren Spielkern mit nachvollziehbarer Architektur statt auf einem Feature-Perfect Nachbau des Originals.

Technische Kernziele:

- Multithreading-Architektur mit klaren Synchronisationsregeln
- Zustandsmaschine für den gesamten Spielfluss
- Konfigurationsgetriebene Spielparameter über config.ini
- Erweiterbarkeit für neue Tower-, Bloon- und Projektiltypen

//finaledits: Abgrenzung zum Original explizit gemacht (prozedurale Runden, Thread-Engine, Architekturpriorität).
== Abgrenzung zum Originalspiel

Die Umsetzung orientiert sich spielerisch am Vorbild, trifft aber bewusste technische Entscheidungen:

- Das originale Flash-Spiel ist *nicht* threadbasiert; diese Version verwendet mehrere parallel laufende Threads.
- Runden sind *prozedural* erzeugt (HP-Budget-System), nicht als feste Original-Rundentabelle hinterlegt - wie sie das Original vorgibt.

//finaledits: Projektumfang als strukturierte Matrix neu aufgebaut, damit Umfang und Implementierungsstand sofort sichtbar sind.
== Projektumfang

#table(
  columns: (auto, 1fr, auto),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if y == 0 { rgb("#1a3a5c") } else if calc.odd(y) { luma(248) } else { white },
  table.cell(fill: rgb("#1a3a5c"))[#text(fill: white)[*Bereich*]],
  table.cell(fill: rgb("#1a3a5c"))[#text(fill: white)[*Inhalt*]],
  table.cell(fill: rgb("#1a3a5c"))[#text(fill: white)[*Status*]],
  [Tower], [15 wählbare Tower-Typen mit individuellen Angriffslogiken], [Implementiert],
  [Bloons], [11 Bloon-Ränge (0 bis 10) mit rekursiven Kindspawns], [Implementiert],
  [Projektile], [Mehrere Projektilklassen inkl. Speziallogiken (z. B. AoE, Homing, Pushback)], [Implementiert],
  [Spielzustände], [Menu, DifficultySelector, MapSelector, Game, Settings, ConfirmExit, GameOver], [Implementiert],
  [Rundenlogik], [Prozedurale Wave-Generierung auf Basis eines HP-Budgets], [Implementiert],
  [Karten], [Karten-Textur + Hitmap + Wegpunkte-CSV], [Implementiert],
  [CI/CD], [Build, Tests, statische Codeanalyse, Asset-Export, Release-Pipeline], [Implementiert],
)

//finaledits: Asset-Herkunft und Aufbereitung nachvollziehbar dokumentiert, inkl. Quelle und Engineering-Nutzen.
== Asset-Extraktion und Aufbereitung

Das Originalspiel wurde aus einer archivierten Flash-Version analysiert @archive-btd4. Für die Dekomposition und Extraktion kam JPEXS zum Einsatz @jpexs.

Die Extraktion verfolgte zwei Ziele:

- Übernahme von Spielparametern (Geschwindigkeit, HP, Upgrade-Niveaus)
- Wiederverwendung visueller Assets mit eigener Benennung und Ordnerstruktur

#figure(
  grid(
    columns: (1fr, 1fr),
    gutter: 1.5em,
    align: center,
    [
      #image("../bloons_td4_assets/images/1036.png", width: 60%)
      _Rohexport mit numerischer Symbol-ID_
    ],
    [
      #image("../assets/Bloons/Bloon_1/1.png", width: 60%)
      _Aufbereitetes Asset im Projektformat_
    ],
  ),
  caption: [Beispiel für den Übergang von Flash-Rohdaten zu Projekt-Assets],
)

#pagebreak()

// ============================================================
= Spielmechanik und Spielerlebnis
// ============================================================

//finaledits: Komplettes Gameplay-Kapitel neu geschrieben; zuvor fragmentierte TODO-Blöcke durch durchgängige Spielerkette ersetzt.

== Einstieg in eine Spielrunde

Der Ablauf aus Spielersicht für ein neues Spiel

1. Schwierigkeit wählen (Beginner, Intermediate, Advanced)
2. Karte auswählen
3. Spiel startet mit Startkapital und Startleben
4. Tower platzieren und upgraden
5. Runde manuell starten
6. Bloons erscheinen, Tower greifen automatisch an
7. Runde endet, wenn alle Bloons geplatzt oder entkommen sind
8. Bei Runde-Ende zahlen Banana Farms Einkommen aus
9. Nächste Runde bis Siegbedingung oder Niederlage

Niederlage tritt ein, wenn die Leben auf 0 fallen. Sieg tritt ein, wenn alle Zielrunden abgeschlossen sind; anschließend ist ein Sandbox-Weiterlauf möglich.

//finaledits: Karten-/Platzierungslogik konkretisiert (Textur, Hitmap, Route) inkl. lesbarer Farbsemantik.
== Karten und Platzierung

Jede Karte besteht aus drei Dateien:

- *Map-Textur* (sichtbares Spielfeld)
- *Hitmap* (Platzierungslogik, da Tower nur auf Nicht-Strecken platziert werden können)
- *Route-CSV* (Wegpunkte für Bloon-Bewegung)

Hitmap-Farblogik:

- Rotlastige Pixel: gesperrt / Weg (keine Platzierung)
- Blau dominante Pixel: Wasser (nur Wassertürme)
- Sonstige Pixel: Land (Landtürme)

#figure(
  grid(
    columns: (1fr, 1fr),
    gutter: 1.2em,
    align: center,
    [
      #image("../assets/Maps/maps_fullView/1.png", width: 92%)
      _Karten-Textur (Map 1)_
    ],
    [
      #image("../assets/Maps/hit_maps/1.png", width: 92%)
      _Hitmap (Map 1)_
    ],
  ),
  caption: [Textur und Hitmap derselben Karte],
)

Zusatzregel: Zwischen zwei Towern gilt ein Mindestabstand (konfigurierbar, Standard 30 Pixel).

//finaledits: Rundenlogik auf Code-Stand korrigiert: prozedurales HP-Budget statt OG-Tabellenrunden.
== Runden- und Wellensystem

Das Projekt verwendet keine starre Original-Rundentabelle für die Bloons die in jeder Runde spawnen, sondern eine prozedurale Erzeugung pro Runde. Kernidee dahinter: Jede Runde besitzt ein HP-Budget, das auf Bloon-Ränge verteilt wird.

Die Budgetfunktion lautet:

$ B(r) = a dot r + b dot r^2 $

Mit Standardwerten aus der Konfiguration:

- $a = 5.0$
- $b = 3.0$
- $r =$ Rundennummer

Zusatzregeln der Wave-Generierung:

- Mit steigender Runde werden höhere Bloon-Ränge freigeschaltet
- Spawn-Intervall sinkt über die Runden bis zu einem Mindestwert
- Ein Minimalumfang pro Runde wird garantiert, damit frühe Runden nicht zu kurz werden

//finaledits: Schwierigkeit transparent gemacht (wirklich implementierte Effekte statt geplanter/angenommener Features).
== Schwierigkeitsgrade (aktueller Implementierungsstand)

Die Schwierigkeit beeinflusst den Spielfluss aktuell *gezielt* in zwei Dimensionen:

#table(
  columns: (auto, auto, auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Modus*], [*Kosten-Multiplikator*], [*Zielrunden*], [*Effekt*],
  [Beginner], [1.00x], [50], [Basisprofil],
  [Intermediate], [1.18x], [60], [Höhere Kauf- und Upgradekosten, mehr Bloons in späteren Runden],
  [Advanced], [1.27x], [75], [Deutlich höhere Ökonomie-Hürde und sehr hohe Anzahl Bloons in Endrunden],
)

Bloon-HP und Bloon-Geschwindigkeit werden aktuell *nicht* direkt pro Schwierigkeit multipliziert; die Schwierigkeit wirkt derzeit vor allem über Ökonomie und Rundenzahl.

//finaledits: Ressourcenmechanik als kompakte Regeltafel neu strukturiert.
== Ressourcen: Geld und Leben

#table(
  columns: (auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Ressource*], [*Mechanik*],
  [Geld], [Tower kaufen, Upgrades bezahlen; Quellen: Bloon-Rewards, Banana-Farm-Einkommen, Tower-Verkauf],
  [Leben], [Jeder entkommene Bloon reduziert Leben um 1; bei 0 Leben erfolgt Game Over],
)

Das Startkapital ist konfigurierbar; im aktuellen Entwicklungs-Build kann der Wert für Testzwecke höher gesetzt sein - so kann das Spiel einfach ausprobiert werden. 

//finaledits: Tower- und Upgrade-System in Spielerlogik übersetzt (nicht nur Klassen-/Code-Namen).
== Tower-System und Upgrades

Alle Tower teilen ein gemeinsames Grundmodell:

- Zielerfassung (abhängig von Reichweite und Zielmodus)
- Abfeuerlogik mit individueller Angriffsgeschwindigkeit
- Upgradepfad Stufe 1 bis 4 (towerabhängig, nicht bei allen implementiert)

Zielmodi (umschaltbar im Upgrade-Panel):

- First: am weitesten fortgeschrittener Bloon
- Last: am wenigsten fortgeschrittener Bloon
- Strong: höchste HP
- Weak: niedrigste HP

Spezialfälle:

- *Banana Farm*: erzeugt Geld statt Schaden, mit eigenen Upgrade-Einkommensstufen
- *Mortar Tower*: manuelles Ziel setzen auf der Karte
- *Dartling Gun*: auf Mausziel ausgerichteter Angriffsvektor
- *Monkey Beacon*: Support-Tower mit Reichweiten-Multiplikator für Nachbartürme

//finaledits: Bloon-Abschnitt mit aktuell genutzter Rang- und Assetzuordnung aktualisiert.
== Bloon-Typen und Kaskaden

Beim Platzen spawnen Bloons (ausser auf Rang 0) zwei "Kinder-Bloons" mit niedrigerem Rang. Die unterschiedlichen Ränge sind folgende:

#table(
  columns: (auto, auto, auto, auto, 1fr),
  inset: 6pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  align: (center, center, left, right, left),
  [*Bild*], [*Rang*], [*Typ*], [*Beispiel-HP*], [*Besonderheit*],
  [#image("../assets/Bloons/Bloon_1/1.png", width: 24pt)], [0], [Red], [1], [Basisbloon, keine],
  [#image("../assets/Bloons/Bloon_2/1.png", width: 24pt)], [1], [Blue], [2], [Etwas schneller],
  [#image("../assets/Bloons/Bloon_3/1.png", width: 24pt)], [2], [Green], [3], [Etwas schneller],
  [#image("../assets/Bloons/Bloon_4/1.png", width: 24pt)], [3], [Yellow], [4], [Schneller],
  [#image("../assets/Bloons/Bloon_5/1.png", width: 24pt)], [4], [Pink], [5], [Sehr schnell],
  [#image("../assets/Bloons/Bloon_6/1.png", width: 24pt)], [5], [Black], [6], [Hoher Durchsatz],
  [#image("../assets/Bloons/Bloon_7/1.png", width: 24pt)], [6], [White], [6], [Hoher Durchsatz],
  [#image("../assets/Bloons/Bloon_9/1.png", width: 24pt)], [7], [Zebra], [8], [Mittlere Tierstufe],
  [#image("../assets/Bloons/Bloon_10/1.png", width: 24pt)], [8], [Rainbow], [10], [Höhere Tierstufe],
  [#image("../assets/Bloons/Bloon_12/1.png", width: 24pt)], [9], [Ceramic], [15], [Glue-immun (nicht verlangsambar)],
  [#image("../assets/Bloons/Bloon_13/1.png", width: 24pt)], [10], [MOAB], [200], [Boss-Bloon],
)

//finaledits: Zustandsdarstellung auf den 6-Frame-Vertrag aus der aktuellen Engine umgestellt.
== Status-Effekte und visuelle Lesbarkeit

Ein zentraler Punkt der Überarbeitung war die klare Trennung von Spielzustand und Darstellung. Die Bloon-Sprites nutzen einen festen 6-Frame-Vertrag:

#table(
  columns: (auto, auto, 1fr),
  inset: 6pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Frame*], [*Beispiel (Standard-Bloon)*], [*Bedeutung*],
  [1], [#image("../assets/Bloons/Bloon_1/1.png", width: 24pt)], [Basiszustand],
  [2], [#image("../assets/Bloons/Bloon_1/2.png", width: 24pt)], [Glue aktiv],
  [3], [#image("../assets/Bloons/Bloon_1/3.png", width: 24pt)], [Frozen aktiv],
  [4], [#image("../assets/Bloons/Bloon_1/4.png", width: 24pt)], [Glue + Frozen gleichzeitig],
  [5], [#image("../assets/Bloons/Bloon_1/5.png", width: 24pt)], [Pop-Animation Phase 1],
  [6], [#image("../assets/Bloons/Bloon_1/6.png", width: 24pt)], [Pop-Animation Phase 2],
)

Damit ist für Spieler und Tester sichtbar, *warum* ein Bloon langsam ist, stillsteht oder gerade zerplatzt.

//finaledits: Unterschiede zum Original explizit herausgestellt, um fachliche Einordnung für Prüfer zu erleichtern.
== Unterschiede zum Original BTD4 auf einen Blick

- Waves sind budgetbasiert prozedural statt per fester Original-Runde.
- Schwierigkeit skaliert primär Ökonomie und Rundenzahl.
- Die Engine ist threadbasiert (Original war dies nicht).
- Fokus liegt auf robuster Architektur und konfigurierbaren Parametern für Engineering-Zwecke.
Damit ist für Spieler und Tester sichtbar, *warum* ein Bloon langsam oder gestoppt ist - und wann er zerplatzt ist.

#pagebreak()

// ============================================================
= Softwarearchitektur und Entwurfsmuster
// ============================================================

//finaledits: Architekturkapitel neu aufgebaut: von Modulgrenzen zu Mustern statt ungeordneter Stichpunkte.

== Modularchitektur
Die Architektur ist in vier klar getrennte Module aufgeteilt: gamemanagement steuert den Spielfluss, towers verwaltet Tower-Verhalten, bloons organisiert Gegnerlogik und Waves, projectiles übernimmt Flug- und Trefferlogik.
#table(
  columns: (auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Modul*], [*Aufgabe*],
  [gamemanagement], [State-Machine, Fenstersteuerung, HUD, Konfiguration, Spielfluss],
  [towers], [Tower-Basisklasse, Spezialtower, TowerManager, Upgrade-Logik],
  [bloons], [Bloon-Basisklasse, Typen, Wave-Generierung, Pop-/Spawn-Logik],
  [projectiles], [Projektil-Basis, Spezialprojektilklassen, Kollisionslogik, ProjectileManager],
)

Diese Trennung reduziert Kopplung und erleichtert testbare Verantwortlichkeiten.

//finaledits: State-Machine-Fluss als klare Zustandsnarration formuliert.
== Zustandsmaschine (State Machine)

Der Spielfluss, sowohl zwischen Menüs und tatsächlicher Spielfläche, ist stackbasiert organisiert. Jeder State kapselt Input, Update und Draw.

Typischer Ablauf beim durchklicken ist dabei:

- MenuState
- DifficultySelectorState
- MapSelectorState
- GameState
- GameOverState oder ConfirmExitState


//finaledits: Manager-Verantwortlichkeiten getrennt dargestellt, damit Zustands- und Datenhoheit klar wird.
== Manager-Verantwortlichkeiten

Die Manager sind die Integrationspunkte zwischen Entity-Threads und Spiellogik. Wir verfügen über drei unterschiedliche Manager, welche in der folgenden Tabelle mit Funktion dargestellt sind.

#table(
  columns: (auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Manager*], [*Verantwortung*],
  [TowerManager], [Tower-Fabrik, Platzierung, Entfernen/Verkauf, Beacon-Effekte, Banana-Einkommen],
  [BloonManager], [Wave-Komposition, Spawn-Queue, Reaping, Rewards, Kindspawns],
  [ProjectileManager], [aktive Projektile verwalten, beendete Projektile aufräumen, Zeichnen (UI)],
)

//finaledits: Entwurfsmuster-Tabelle auf projektnahe Beispiele normalisiert (inkl. Nutzen-Spalte für Bewertungskontext).
== Eingesetzte Entwurfsmuster //TODO Heißen die wirklich so? Finde dieses kapitel so schwach..
Folgende Entwurfsmuster lassen sich in unserer Codebasis wiederfinden. Jedes Muster ist anhand eines Beispiels kurz erklärt.

#table(
  columns: (auto, 1fr, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Muster*], [*Einsatz im Projekt*], [*Nutfszen*],
  [Singleton], [GameConfig, AssetManager], [Zentrale, threadsichere Konfigurations-/Assetverwaltung],
  [State Machine], [StateStack für Menu/Game/Dialogs], [Saubere Zustandsübergänge ohne globale Fallunterscheidungen],
  [Factory Method], [TowerManager::createTower, BloonManager::createByRank], [Erweiterung neuer Typen ohne Änderung der Aufrufer],
  [Template Method], [Basisklassen für Tower/Bloon/Projectile-Loops], [Gemeinsame Struktur, spezialisierbares Verhalten],
  [Strategy], [TargetMode First/Last/Strong/Weak], [Laufzeitumschaltung des Zielverhaltens],
  [Dependency Injection], [Tower erhalten BloonManager/ProjectileManager von aussen], [Geringere Kopplung, bessere Testbarkeit],
)

//finaledits: SOLID von TODO-Notiz zu argumentativer Praxisbeschreibung ausgebaut.
== SOLID-Prinzipien in der Praxis

Die Architektur orientiert sich an den SOLID-Prinzipien:

- *SRP*: Klassen wie Tower, TowerManager und GameState haben klar getrennte Aufgaben.
- *OCP*: Neue Tower/Bloon/Projectile-Typen entstehen durch Vererbung und Registrierung, nicht durch Umbau der Basisklassen.
- *LSP*: Subklassen sind über Basiszeiger nutzbar.
- *ISP*: Schlanke Interfaces mit fokussierten Methoden.
- *DIP*: Höhere Ebenen arbeiten gegen Abstraktionen/Manager-Schnittstellen statt gegen konkrete Untertypen.

#pagebreak()

// ============================================================
= Multithreading (Kernkapitel)
// ============================================================

//finaledits: Multithreading als zentrales Kapitel massiv erweitert (Threadmodell, Synchronisation, Risiken, Alternativen).

== Threading-Strategie

Das Projekt hat das Ziel, Nebenläufigkeit, Multithreading und alle Konflikte die damit aufkommen im harten, eiskalten Stil abzuarbeiten. Unsere Implementierung für die Threads ist daher mit

- 1 Render-Thread,
- 1 Logic-Thread,
- und zusätzlichen Entity-Threads (Tower/Bloon/Projektile)

umgesetzt. 

Dadurch wird die Entwicklung spannend: Typische Nebenläufigkeitsprobleme wie Lock-Contention, Reihenfolgeeffekte und Race-Conditions im Laufzeitverhalten werden schnell sichtbar.
//TODO das ist ein scheiß unverständlicher satz brauchen wir nicht: Dadurch sind Entitätsverhalten und Synchronisationsfragen real sichtbar und bewertbar. 

//finaledits: Thread-Landkarte als Bewertungsanker ergänzt (Rolle, Anzahl, Lebenszyklus pro Thread-Typ).
== Thread-Overview
Anbei ein kurzer Überblick über alle Threads, die in unserem BTD4-Remake eingesetzt wurden:

#table(
  columns: (auto, auto, 1fr, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Thread-Typ*], [*Anzahl*], [*Start/Ende*], [*Aufgabe*],
  [Render-Thread], [1], [Programmstart bis Fensterende], [SFML-Events, Inputverarbeitung, Zeichnen],
  [Logic-Thread], [1], [Game-Konstruktor bis Shutdown], [State-Updates, Spielfortschritt, Manager-Update],
  [Tower-Threads], [1 pro Tower], [bei Platzierung / bei Entfernen], [Angriffsloop, Zielsuche, Projektil-Erzeugung],
  [Bloon-Threads], [1 pro Bloon], [bei Spawn / bei Ende oder Tod], [Bewegung entlang Wegpunkten, Freeze/Slow],
  [Projektil-Threads], [1 pro Projektil], [bei Launch / bei Treffer oder Ende], [Flug, Kollision, Pierce-Logik],
  [HUD-UI-Thread], [1], [GameHUD-Start/Stop], [Button-Zustände, Hover/Click-Verarbeitung],
)

Das ergibt in späten Runden bewusst eine hohe Threadanzahl. Dies zeigt die Stärken und Grenzen eines One-Thread-per-Entity-Ansatzes.

//finaledits: Datenfluss pro Frame dokumentiert, damit Interaktion Render/Logic/Entity nachvollziehbar wird.
== Datenfluss pro Frame

Der typische Ablauf eines Zyklus:

1. Render-Thread pollt Events und schreibt Eingaben in thread-sichere HUD-/State-Strukturen.
2. Logic-Thread verarbeitet GameState::update(dt) unter globalem Schutzmutex.
3. Manager aktualisieren Spawn/Despawn, Rewards und aktive Entitäten.
4. Entity-Threads laufen parallel weiter und arbeiten ihre lokalen Loops ab.
5. Render-Thread zeichnet den konsistenten Snapshot.

//finaledits: Synchronisationskonzept in zwei Ebenen getrennt (Mutex-Schutzräume und Atomic-Schnellpfade).
== Synchronisationskonzept
Für die Synchronisation unserer sehr, sehr, sehr vielen Threads haben wir die nachfolgenden Strategien und Methoden verwendet.

=== Mutexe nach Verantwortungsebene

#table(
  columns: (auto, 1fr, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Mutex*], [*Eigentümer*], [*Geschützte Daten*],
  [gameMutex], [GameData], [State-Machine-Zugriffe zwischen Render- und Logic-Thread],
  [`TowerManager::_mutex`], [TowerManager], [Tower-Liste und managerweite Tower-Operationen],
  [`BloonManager::_bloonsMutex`], [BloonManager], [aktive Bloon-Liste inkl. Spawn/Reap],
  [`ProjectileManager::_mutex`], [ProjectileManager], [aktive Projektil-Liste],
  [`Tower::_mutex`], [einzelner Tower], [Position, Rotation, Attack-Timer],
  [`Bloon::_mutex`], [einzelner Bloon], [Position, HP, aktueller Wegpunktindex],
  [`Projectile::_mutex`], [einzelnes Projektil], [Position, Winkel, Target-Referenz],
  [`GameHUD::_mutex`], [HUD], [UI-Zustand und Event-Flags],
)

=== Atomics für schnelle Zustandsflags

#table(
  columns: (auto, auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Variable*], [*Typ*], [*Bedeutung*],
  [`_stopRequested`], [`atomic<bool>`], [Thread soll sauber auslaufen],
  [`_alive / _finished`], [`atomic<bool>`], [Lebens- und Abschlussstatus von Bloons/Projektilen],
  [`_frozenUntilNs`], [`atomic<long long>`], [Freeze-Endzeitstempel],
  [`_slowedUntilNs`], [`atomic<long long>`], [Slow-Endzeitstempel],
  [`_slowFactorPpt`], [`atomic<int>`], [Slow-Stärke in Tausendstel],
  [`_speedMultiplier`], [`atomic<float>`], [Fast-Forward-Multiplikator],
  [`_difficultyMultiplier`], [`atomic<float>`], [Kostenfaktor je Schwierigkeit],
)

//finaledits: Deadlock-Vermeidung und Locking-Regeln explizit gemacht, statt implizit im Code zu belassen.
== Locking-Regeln zur Deadlock-Vermeidung

Im Projekt gelten folgende Regeln:

- Locking erfolgt so kurz wie möglich, keine langen Blockaden während I/O oder Sleep.
- Es gibt eine grobe Hierarchie: globaler Spielzustand vor Manager-Ebene vor Entity-Ebene.
- Thread-Join-Operationen werden soweit möglich *ausserhalb* grosser Manager-Locks ausgeführt, um Blockadeketten zu vermeiden.
- Identische Mutex-Kombinationen in unterschiedlicher Reihenfolge werden vermieden.

//finaledits: Kill-Join-Muster als sicherheitskritischer Lebenszyklus dokumentiert.
== Lebenszyklus: Kill-Join-Pattern

Jede aktive Entität nutzt denselben sicheren Shutdown-Mechanismus:

1. Stop-Flag setzen (kill)
2. Thread läuft kontrolliert aus
3. join blockiert bis zur sicheren Beendigung
4. Erst danach wird Speicher freigegeben

Das verhindert Use-after-free-Fehler, bei denen ein Hintergrundthread auf bereits gelöschte Objekte zugreifen würde.

//finaledits: Drei typische Konkurrenzszenarien ergänzt, damit Nebenläufigkeit praktisch (nicht nur theoretisch) bewertbar ist.
== Kritische Nebenläufigkeitsszenarien
In der Entwicklung und im Testing sind uns viele kritische Szenarien im Multithreading-Kontext aufgefallen. wir haben drei Szenarien im folgenden aufgelistet.
=== Szenario A: Tower-Zielsuche unter Last

Viele Tower-Threads fragen parallel den BloonManager nach Zielen. Die Bloon-Liste ist deshalb zentral mutex-geschützt. Das verhindert Datenrennen, kann aber unter hoher Last zu Lock-Contention führen.

=== Szenario B: Projektiltreffer und gleichzeitiges Reaping

Projektilthreads markieren Bloons als getroffen/zerstört. Gleichzeitig prüft der BloonManager, welche Bloons entfernt und ggf. in Kinder zerlegt werden müssen. Pop-Animation und Child-Spawn sind zeitlich entkoppelt, damit keine visuelle Inkonsistenz entsteht.

=== Szenario C: UI-Ereignisse zwischen Threads

Input kommt im Render-Thread an, wird in der HUD-Struktur gepuffert und im Logic-Thread gepollt. Das vermeidet direkte Callback-Ketten zwischen Rendering und Spiellogik.

//finaledits: SFML-Threadbindung als technische Randbedingung mit Engineering-Folge klar benannt.


//finaledits: Grenzen des aktuellen Modells und realistische Weiterentwicklungsoptionen vergleichend dargestellt.
== Grenzen des aktuellen Ansatzes und Alternativen
Unser Modell weist Grenzen auf - die Architektur ist nicht optimal gewählt - in der nachfolgenden Tabelle möchten wir auf Alternativen zu unseren Ansätzen aufmerksam machen.

#table(
  columns: (auto, 1fr, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Aspekt*], [*Aktueller Ansatz*], [*Mögliche Weiterentwicklung*],
  [Skalierung], [Viele OS-Threads bei vielen Entitäten], [Thread-Pool oder Task-System],
  [Lock-Contention], [Zentrale Manager-Mutexe], [Feingranularere Datenpartitionierung],
  [Determinismus], [Realzeit mit sleeps], [Fixed-Timestep + Job-Queue],
  [Wartbarkeit], [Sehr anschaulich für Lehre], [ECS-basierte Entkopplung für grosse Projekte],
)

Für das Lehrzeil ist der Ansatz sehr gut geeignet, weil Synchronisationsprobleme während der Entwicklung sehr oft sichtbar wurden. Für einen produktiven Release wären Pooling/Tasking-Konzepte langfristig deutlich robuster.

#pagebreak()

// ============================================================
= Anforderungen
// ============================================================
Für die Entwicklung des Spiels haben wir unterschiedliche funktionale und nichtfunktionale Anforderungen erstellt, um das Projekt einzugrenzen. Zusätzlich zeigen wir, wie man diese Anforderungen verifizieren kann.
//finaledits: Anforderungskapitel komplett konsolidiert; vorherige inkonsistente Mischung aus TODOs und Rohnotizen ersetzt.

== Funktionale Anforderungen

#table(
  columns: (auto, 1fr, auto),
  inset: 7pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*ID*], [*Anforderung*], [*Verifikation*],
  [FR-01], [Spiel startet und zeigt Hauptmenü], [Beobachtung],
  [FR-02], [Schwierigkeitsauswahl vor Kartenwahl], [Funktionstest],
  [FR-03], [Mindestens zwei Karten sind spielbar], [Funktionstest],
  [FR-04], [15 Tower sind in der HUD auswählbar], [Funktionstest],
  [FR-05], [Platzierung validiert Land/Wasser + Mindestabstand], [Funktionstest],
  [FR-06], [Tower greifen Bloons automatisch in Reichweite an], [Beobachtung],
  [FR-07], [Start-Runde-Button startet genau eine Wave], [Funktionstest],
  [FR-08], [Bloons reduzieren Leben beim Entkommen], [Funktionstest],
  [FR-09], [Upgrade-Panel erlaubt stufenweise Upgrades], [Funktionstest],
  [FR-10], [Tower-Verkauf gibt Rückerstattung], [Funktionstest],
  [FR-11], [Fast-Forward skaliert Spieltempo], [Beobachtung],
  [FR-12], [Banana Farm generiert Einkommen am Rundenende], [Funktionstest],
  [FR-13], [Mortar-Ziel kann manuell gesetzt werden], [Funktionstest],
  [FR-14], [Dartling Gun folgt Mausziel], [Funktionstest],
  [FR-15], [Spiel endet bei 0 Leben mit GameOverState], [Funktionstest],
  [FR-16], [Siegdialog nach Erreichen der Zielrunden], [Funktionstest],
)

//finaledits: Nicht-funktionale Anforderungen direkt an Build, Threading und Wartbarkeit ausgerichtet.
== Nicht-funktionale Anforderungen

#table(
  columns: (auto, 1fr, auto),
  inset: 7pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*ID*], [*Anforderung*], [*Verifikation*],
  [NFR-01], [Build auf Linux und Windows], [CI Build-Matrix],
  [NFR-02], [Nebenläufigkeit mit mehreren parallel laufenden Threads], [Code-Inspektion],
  [NFR-03], [Geteilte Daten über Mutexe/Atomics gesichert], [Code-Review],
  [NFR-04], [Fehler bei Assets/Konfiguration führen nicht sofort zum Programmabbruch], [Laufzeittest],
  [NFR-05], [Keine Hardcodierung zentraler Spielwerte], [Konfigurations-Inspektion],
  [NFR-06], [Erweiterbarkeit neuer Tower/Bloon/Projectile-Typen], [Architektur-Review],
  [NFR-07], [Kontrolliertes Shutdown aller Entity-Threads], [Code-Review + Laufzeittest],
  [NFR-08], [Automatisierte statische Analyse in CI], [Workflow-Inspektion],
  [NFR-09], [Automatisierte Unit-Tests in CI], [Workflow-Inspektion],
  [NFR-10], [Dokumentierte Architektur und Designentscheidungen], [Dokument-Review],
)

#pagebreak()

// ============================================================
= Verlässlichkeit (Reliability)
// ============================================================

Verlässlichkeit bezeichnet die Fähigkeit eines Systems, unter definierten Bedingungen korrekt zu funktionieren und bei Fehlern kontrolliert zu reagieren. Im Folgenden zeigen wir, welche Maßnahmen wir in diesem Projekt umgesetzt haben. Die vier Unterpunkte orientieren sich direkt an den Fragen aus der Aufgabenstellung.

== Frage 1: Folgen eines Systemausfalls und Kritikalitätsbewertung

Nach @nerz2026-verlaesslich werden Softwaresysteme anhand der *Folgen eines Systemausfalls* in drei Kritikalitätskategorien eingeteilt:

#table(
  columns: (auto, 1fr, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Kategorie*], [*Ausfallfolgen*], [*Beispiele*],
  [*Safety-critical*], [Personenschäden oder Umweltschäden möglich], [Kernkraftwerk-Steuerung, Flugzeug-Autopilot, medizinische Geräte],
  [*Mission-critical*], [Aktivität kann nicht durchgeführt werden; keine direkte Personengefährdung], [Flugsicherung, militärische Systeme, Raumfahrtsteuerung],
  [*Business-critical*], [Finanzieller Verlust oder Datenverlust; Aktivität ggf. eingeschränkt alternativ durchführbar], [Banksysteme, E-Commerce-Plattformen, ERP-Systeme],
)

*Einordnung unseres Projekts:*

Unser Spiel „Bloons Tower Defense 4" ist ein *nicht-kritisches Unterhaltungssystem*. Ein Systemausfall (Absturz, Freeze, unbehandelter Fehler) hat folgende Konsequenzen:

- Kein Personenschaden: Das Spiel steuert keine physikalischen Geräte oder sicherheitsrelevante Prozesse.
- Kein Umweltschaden: Es besteht keine Verbindung zu realen Infrastruktursystemen.
- Kein finanzieller Schaden: Das Spiel verfügt über kein Echtgeld-Transaktionssystem.
- Verlust des Spielfortschritts: Da kein Autosave/load-System implementiert ist, geht bei einem Absturz, wenn nicht manuell gespeichert, die laufende Spielsitzung verloren.

Die zentrale Auswirkung eines Ausfalls ist Nutzerunzufriedenheit durch den Verlust der aktuellen Spielrunde. Damit liegt das System unterhalb aller drei Kritikalitätskategorien nach Sommerville @nerz2026-verlaesslich. Wir ordnen es klar dem Bereich _entertainment_ zu, also dem niedrigsten Kritikalitätsniveau. Es entsteht weder Sach- noch Personenschaden.

== Frage 2: Zuverlässigkeitsmechanismen

Um die Verlässlichkeit des Spiels zu erhöhen, setzen wir Mechanismen auf fünf Ebenen ein: CI/CD zum Testen grundlegender Fehler, Ausnahmebehandlung in der Game-Loop, Fehlertoleranz beim Laden von Ressourcen, Schutz gemeinsam genutzter Daten im Multithreading sowie geordnete Ressourcenfreigabe beim Beenden.

=== CI/CD

Die CI/CD-Pipeline läuft automatisch nach jedem Push auf den `main`-Branch und bei Pull Requests. Es gibt vier Job-Definitionen; der `build`-Job läuft als paralleler Build für Linux und Windows, sodass zwei getrennte Kompilierungen stattfinden. Ein manuell erstellter Git-Tag vom Typ `v*` triggert zusätzlich den Release-Job.

#table(
  columns: (auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Auslöser*], [*Aktive Jobs*],
  [Push auf `main` oder Pull Request], [clang-format, build (2×), static-analysis, test],
  [Git-Tag `v*`], [clang-format, build (2×), static-analysis, test, release],
)

#table(
  columns: (auto, auto, auto),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Job*], [*Plattform*], [*Blockiert Release*],
  [build (Linux)], [ubuntu-latest], [Ja],
  [build (Windows)], [windows-latest], [Ja],
  [clang-format], [ubuntu-latest], [Nein],
  [static-analysis], [ubuntu-latest], [Nein],
  [test], [ubuntu-latest], [Ja],
  [release], [ubuntu-latest], [],
)

==== Build (Linux & Windows)

Der Build-Job wird auf zwei Plattformen ausgeführt: Ubuntu (mit GCC g++) und Windows (mit MinGW64). SFML 3.0.2 wird von dessen Github gezogen und dann aus dem Quellcode gebaut und via `actions/cache` zwischengespeichert, um wiederholte Kompilierung (und eine sehr lang laufende Pipeline) zu vermeiden. #linebreak()
Dabei sollen insbesondere plattformspezifische Buildprobleme gefunden werden und eine .exe bzw. Binarydatei für die jeweiligen Releases gebaut werden.

==== Codeformatierung (clang-format)

Die Datei `.clang-format` definiert einen Google-basierten Style mit `ColumnLimit: 120` und `IndentWidth: 4`. Der clang-format-Job läuft mit `continue-on-error: true`. Verletzungen der Formatierung führen zu einem Nichtbestehen dieses Schrittes in der Pipeline, blockieren aber den Build nicht.

==== Statische Analyse (cppcheck + clang-tidy)

Zwei Tools laufen sequenziell. `cppcheck` mit `--enable=warning,performance` prüft auf Performance-Antipatterns und verdächtige Konstrukte; ein Fehler hier bricht den Build ab. `clang-tidy` nutzt die `compile_commands.json` für eine Include-Auflösung und läuft im Warning-Only-Modus: Das Flag `--warnings-as-errors` ist nicht gesetzt. Beide Tools blockieren den Release nicht.

==== Unit Tests

Ein Google-Test-Framework wird via `make bin/tests` gebaut und mit `xvfb-run -a` ausgeführt. Ein virtueller X11-Framebuffer simuliert eine X-Session, sodass SFML-UI-Tests auf dem Headless-Runner funktionieren. Der Test-Job hat `continue-on-error: false` gesetzt und blockiert damit den Release, falls Tests fehlschlagen. Die aktuelle Test-Abdeckung umfasst GameConfig-Singleton-Verhalten, Button-Komponente und State-Initialisierung. Wir haben auch über weitergehende Edge-Case-Tests nachgedacht; durch die große Zahl möglicher Fälle ist jedoch keine vollständige Abdeckung realistisch. Ziel ist daher, die grundlegenden Funktionen zuverlässig über Unit-Tests abzusichern.

==== Release

Der Release-Job startet nur bei Push eines Git-Tags, der mit `v*` beginnt (z.B. `v1.0.0`). 

=== Fehlertoleranzkategorien

Wir unterscheiden drei Kategorien:

+ *Laufzeitfehler in Threads* (Thread-Crash, Exception)
+ *Ressourcenfehler* (fehlende Assets, ungültige Konfiguration)
+ *Zustandsinkonsistenz durch nebenläufigen Zugriff* (Race Conditions)

=== Exception-Handling in der Game-Loop

Alle drei Phasen der Game-Loop (`handleInput`, `update`, `draw`) sind mit `try/catch` umschlossen:

```cpp
// Game.cpp - Render-Thread
try {
    _data->machine.getActiveState()->handleInput();
} catch (const std::exception& e) {
    std::cerr << "Exception in handleInput(): " << e.what() << "\n";
} catch (...) {
    std::cerr << "Unknown exception in handleInput()\n";
}
```

*Wirkung*: Ein Fehler in einem Spielzustand führt nicht zum Absturz des gesamten Spiels. Die Game-Loop läuft weiter; im schlimmsten Fall zeigt ein State ein leeres Bild, bis ein Zustandsübergang erfolgt.

=== Fehlertoleranz in der StateMachine

Wenn `State::init()` eine Exception wirft (z. B. weil eine Ressource nicht geladen werden konnte), entfernt die `StateMachine` den fehlerhaften State sofort:

```cpp
// StateMachine.cpp
try {
    _states.top()->init();
} catch (...) {
    _states.pop();   // Kaputten State entfernen
    std::cerr << "StateMachine: Unknown exception in init()\n";
}
```

*Wirkung*: Ein schlecht initialisierter State blockiert das Spiel nicht. Das Spiel kehrt zum vorherigen State zurück.

=== Konfigurationsresilienz

Jeder Konfigurationsparameter hat einen programmatischen Standardwert:

```cpp
// Beispiel aus GameState::init()
_money       = cfg.getInt("game.starting_money", 650);
_lives       = cfg.getInt("game.starting_lives", 200);
_totalRounds = cfg.getInt("game.total_rounds",   50);
```

Fehlt `config.ini` vollständig oder ist ein Schlüssel nicht vorhanden, läuft das Spiel mit sinnvollen Defaults weiter. Parsing-Fehler (z. B. Text statt Zahl) werden still ignoriert und der Standardwert wird verwendet.

=== Asset-Ladefehler

Assets werden über den `AssetManager` geladen, der gecachte Ressourcen verwaltet. Bei fehlgeschlagenem Laden:

```cpp
// Bloon.cpp
if (!_frames[i].loadFromFile(path)) {
    std::cerr << "Failed to load bloon frame: " << path << "\n";
    // _frames[i] bleibt leer, Rendering überspringt leere Textures
}
```

Das Spiel gibt eine Fehlermeldung auf `stderr` aus, aber setzt die Ausführung fort. Renderer prüfen vor dem Zeichnen den `_assetsLoaded`-Flag, sodass unsaubere Sprites nicht gezeichnet werden.

=== Thread-Sicherheit und Inkonsistenzverhinderung

==== Mutex-Hierarchie

Das Projekt vermeidet Deadlocks durch eine klare Mutex-Hierarchie:

```
gameMutex (global)
  └── Tower::_mutex
  └── Bloon::_mutex
  └── Projectile::_mutex
  └── BloonManager::_bloonsMutex
  └── ProjectileManager::_mutex
  └── TowerManager::_mutex
  └── GameHUD::_mutex
```

Innerhalb einer Ebene werden niemals zwei Mutexe gleichzeitig gehalten (kein kreuzweises Sperren). Der `gameMutex` wird immer als äußerste Schicht gesperrt.

==== Kill-Join-Pattern

Alle Entity-Threads werden *immer* via `kill(); join();` beendet, bevor das Objekt zerstört wird. Dies verhindert Use-after-free, da der Thread sicher beendet wurde, bevor der Destruktor den Speicher freigibt.

==== Atomare Flags statt polling unter Mutex

Statusflags (`_alive`, `_finished`, `_stopRequested`, `_roundActive`) sind atomar. Dies erlaubt lock-freie Checks in häufig aufgerufenen Pfaden (z. B. `isAlive()` wird von vielen Tower-Threads pro Frame abgefragt).

=== Ressourcenfreigabe

`GameState::~GameState()` ruft systematisch alle Aufräumfunktionen auf:

```cpp
GameState::~GameState() {
    _hud.stopUIThread();
    _towerManager.clear();       // kill() + join() aller Türme
    _bloonManager.clear();       // kill() + join() aller Bloons
    _projectileManager.clear();  // kill() + join() aller Projektile
}
```

Diese Kaskade stellt sicher, dass kein Thread auf einem bereits zerstörten Objekt arbeitet.

=== Bekannte Einschränkungen / Verbesserungspotential

#table(
  columns: (auto, 1fr),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Bereich*], [*Bemerkung*],
  [Spielstand-Persistenz], [Kein Save/Load implementiert. Bei Programmabsturz ist der Spielstand verloren.],
  [Eingabevalidierung], [Nicht alle Mauseingaben sind validiert (z. B. Außerhalb-Fenster-Klicks werden ignoriert, aber kein explizites Handling)],
  [Thread-Anzahl], [Bei langen Runden kann die Thread-Anzahl kurzzeitig hoch sein (100+). Für Produktivumgebungen würde ein Thread-Pool empfohlen.],
  [Logging], [Fehler gehen auf stderr, kein persistentes Log-File. Für Production-Code wäre ein strukturiertes Logging sinnvoll.],
)

== Frage 3: Geeignete Zuverlässigkeitsmetriken und Wahrscheinlichkeitswerte

=== Metrikauswahl

Der Foliensatz @nerz2026-verlaesslich definiert vier Metriken für Zuverlässigkeit und Verfügbarkeit: *POFOD* (Probability of Failure on Demand), *ROCOF* (Rate of Occurrence of Failures), *MTTF* (Mean Time to Failure) und *AVAIL* (Availability). Für die Messung werden laut @nerz2026-verlaesslich benötigt: die Anzahl der Systemausfälle je Systemdienstaufruf (für POFOD), Zeiten bzw. Aufrufanzahl zwischen Ausfällen (für ROCOF und MTTF) sowie die Zeit für Neustart nach Ausfall (für AVAIL).

Coppola et al. @coppola2024 identifizieren in ihrer spielspezifischen Metrik-Taxonomie die Kategorie *Reliability* als die einzige, die ohne Einschränkungen auf jeden Spieltyp und jede Plattform übertragbar ist. Sie operationalisieren sie durch zwei Metriken: *Number of Crashes* (unerwarteter Programmabbruch) und *Number of Bugs* (funktionale Fehler ohne Absturz) @coppola2024.

*POFOD* ist die am besten geeignete Metrik:

- Eine *Anfrage (Demand)* entspricht dem Start einer Spielsitzung
- Ein *Ausfall* entspricht einem unerwarteten Programmabsturz, was @coppola2024 „Number of Crashes" nennt.
- Ramadan und Hendradjaya @ramadan2014 testen auf sogenannte *Dead-Ends*: _„error which makes player cannot continue the game progression or worse cause the game to crash"._ Genau diese Ereignisse definieren den Ausfall in unserem Kontext
- Die benötigten Messdaten (Anzahl Ausfälle je Aufrufe) sind direkt beobachtbar: Absturz ja/nein pro Spielsitzung @nerz2026-verlaesslich

*MTTF* eignet sich ergänzend: Spielsitzungen sind zeitlich ausgedehnt (20-60 Minuten). Da kein Save/Load-System implementiert ist, bedeutet ein Absturz nach langer Spielzeit den vollständigen Verlust des Fortschritts. Die MTTF sollte die typische Sitzungslänge deutlich übersteigen. Die benötigten Messdaten (Zeit zwischen Ausfällen) können über mehrere Testsitzungen erfasst werden @nerz2026-verlaesslich.

*ROCOF* ist weniger geeignet, da das Spiel nach einem Absturz neu gestartet wird, keine kontinuierliche Betriebszeit mit Reparatur. *AVAIL* ist für eine lokale Desktop-Anwendung ohne Serverkomponente nicht aussagekräftig.

=== Anforderung an Wahrscheinlichkeitswerte

Ramadan und Hendradjaya @ramadan2014 zeigen für ein vergleichbares Studentenprojekt (Project Dice) in strukturierten Feature-Availability-Tests 0 von 65 Functional Failures kein Test führte zu einem Absturz. Shukla et al. @shukla2024 fordern für Spielentwicklung explizit *Stability Testing* über_„extended gameplay sessions and long-term stability, for error handling, crash recovery, and edge cases"_.

Qualitativ wird daher gefordert:

- *POFOD*: Im strukturierten Testbetrieb soll kein Crash auftreten. Da das Spiel deterministisch und lokal läuft, sind Absturzursachen auf Threading-Fehler, Speicherfehler und Asset-Fehler beschränkt alle durch die in Frage 2 beschriebenen Mechanismen abgefedert. Der Wert entspricht damit dem, was Ramadan und Hendradjaya @ramadan2014 als erreichbares Ziel für ein Studentenprojekt nachgewiesen haben.
- *MTTF*: Muss die maximale typische Sitzungslänge (60 Minuten) deutlich übersteigen, damit ein Absturz in einer normalen Spielsitzung statistisch unwahrscheinlich ist.

Eine quantitative Präzisierung ist erst nach Durchführung der in Frage 4 beschriebenen Testreihe möglich.

== Frage 4: Qualitative Beschreibung des Testdatensatzes

=== Betriebsprofil

Nach @nerz2026-verlaesslich wird zunächst ein *Betriebs/nutzungsprofil* erstellt: _„typische Systemeingaben und deren Häufigkeiten im normalen Betrieb"_. @coppola2024 bezeichnen entsprechende Testansätze als szenario-basiertes Testen mit vordefinierten Handlungssequenzen. In @ramadan2014 fordern die explizite Definition eines Nutzerprofils vor jeder Testdurchführung gefordert: _„game developer should provide the required profile or demographic target of what kind of people will be hired as tester."_

Das Betriebsprofil ergibt sich aus der Spielmechanik:

#table(
  columns: (auto, 1fr, auto),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Nutzungsklasse*], [*Typische Eingaben*], [*Häufigkeit*],
  [Kurze Session], [Karte wählen, Türme platzieren, Runden 1-20 (~15 min)], [Hoch],
  [Schnellvorlauf], [Fast-Forward über mehrere Runden], [Hoch],
  [Vollständige Partie], [Runden 1-50, mehrere Upgrades pro Turm (~45-60 min)], [Mittel],
  [Spätrunden-Last], [Runden 40-50: 100+ gleichzeitige Threads (Bloons, Projektile, Türme)], [Mittel],
  [Seltene Aktionen], [ESC-Dialog mid-Round, Einstellungen, Spielabbruch], [Gering],
)

Gemäß @nerz2026-verlaesslich enthält ein typisches Betriebsprofil wenige Klassen mit sehr hoher Häufigkeit und viele Klassen mit seltenen Eingaben. Kurze Sessions und Schnellvorlauf bilden hier den Großteil der Nutzung.

=== Testdatensätze und Durchführung

Die Testdatensätze werden _„passend zu Betriebsprofilen, mit gleichen Wahrscheinlichkeitsverteilungen"_ erstellt @nerz2026-verlaesslich. Shukla et al. @shukla2024 unterscheiden mehrere relevante Testkategorien:

- *Functional Testing*: Verifikation der Kernmechaniken (Tower-Platzierung, Bloon-Popping, Geld- und Lebenssystem) entsprechend den häufigen Nutzungsklassen
- *Performance Testing*: Messung von FPS und Speicherverbrauch; Ramadan und Hendradjaya @ramadan2014 definieren FPS-Stabilität als wichtigere Kennzahl als das Erreichen eines Ziel-FPS — unter 30 FPS gilt als _„unplayable"_
- *Load Testing*: Gezielte Tests für Spätrunden mit maximaler Entitätenzahl @shukla2024, entsprechend der Nutzungsklasse „Spätrunden-Last"
- *Stability Testing*: Mehrere vollständige Spielpartien (Runden 1-50) ohne Unterbrechung @shukla2024, um MTTF und POFOD über Zeit zu messen

Für die Reliability-Messung gilt: Das System wird mit den Testdatensätzen ausgeführt, Systemausfälle (Crashes) werden gezählt und die Zuverlässigkeitsmetrik ermittelt, _„sobald statistisch relevante Anzahl an Ausfällen erreicht ist"_ @nerz2026-verlaesslich.

=== Schwierigkeiten

@nerz2026-verlaesslich benennt typische Schwierigkeiten bei der Testdatensatz-Erstellung, die auch auf unser Projekt zutreffen:

- *Betriebsprofil ungenau*: Da das Spiel nicht in Produktivumgebungen eingesetzt wird, basiert unser Nutzungsprofil auf der Spielmechanik statt auf gemessenen Nutzerdaten.
- *Manuelle Erzeugung und Durchführung*: Das Spiel hat keine automatisierte Test-API; alle Testläufe müssen manuell gespielt werden.
- *Hohe Anzahl Tests für statistische Relevanz*: Bei sehr niedriger Ausfallrate (angestrebtes POFOD ≈ 0) sind viele Sitzungen nötig, um überhaupt statistisch verwertbare Absturzraten zu messen.

#pagebreak()

// ============================================================
= Clean Code, Wartbarkeit und Qualität
// ============================================================
Mit dem Stichwort "Clean Code" sind wir in diesem Projekt öfter konfrontiert worden. Folgende Methoden und Maßnahmen wurden in der Codebase umgesetzt, um Clean Code practices besser einzuhalten.
//finaledits: Codequalitätskapitel von losem Kommentarblock zu wartungsorientierter Engineering-Darstellung umgebaut.

== Struktur und Benennung
Als erstes: Konsequente Benennung senkt Einarbeitungszeit für Reviewer und andere Programmierer und hat als Side-Effect die Erleichtung von Debugging bei gleichzeitigen Thread-Interaktionen.

#table(
  columns: (auto, auto, auto),
  inset: 8pt,
  stroke: 0.5pt + luma(180),
  fill: (x, y) => if calc.odd(y) { luma(248) } else { white },
  [*Element*], [*Konvention*], [*Beispiel*],
  [Klassen], [PascalCase], [TowerManager, BloonManager],
  [Methoden], [camelCase], [getFirstBloonInRange, applyUpgrade],
  [Private Member], [`_camelCase`], [`_attackTimer, _bloonManager`],
  [Konstanten], [SCREAMING_SNAKE], [MAX_PROJECTILE_THREADS],
  [Config-Keys], [section.key], [wave.hp_quadratic],
)



//finaledits: Konfigurationsprinzip als zentrales Wartbarkeitsargument explizit gemacht.
== Konfigurationsprinzip statt Hardcoding

Spielwerte werden zentral aus config.ini gelesen. Das betrifft u. a.:

- Bloon-HP/Speed/Reward
- Tower-Kosten, Reichweiten, Upgradekosten
- Projektilparameter
- Wave-Formel und Spawn-Intervalle

Vorteile:

- Balancing ohne Neukompilierung
- reproduzierbare Testprofile
- klare Trennung zwischen Logik und Parametern

//finaledits: Kommentarstrategie auf Zweckmäßigkeit statt Kommentar-Menge ausgerichtet.
== Dokumentationsansatz im Code

Der Code nutzt kurze, zielgerichtete Kommentare und Header-Beschreibungen für Klassen/Funktionen. Ziel ist nicht maximaler Kommentarumfang, sondern schnelle Verständlichkeit bei nicht-trivialen Stellen (Thread-Lebenszyklen, Wave-Generierung, Pop-Logik).

//finaledits: Tatsächliche Test-/Analyseabdeckung aus CI sauber zusammengeführt.
// finalfinal edits: in CICD Sektion gepackt

//finaledits: Konkrete Wartungsnächstschritte als ausblickende Verbesserungsagenda aufgenommen.
== Wartungsrelevante Punkte für die Zukunft

- Ausbau automatisierter Gameplay-Regressionstests
- Entlastung des Thread-Modells (Pool/Tasking) für Spatrunden
- Weiterer Ausbau der Dokumentation für neue Teammitglieder

#pagebreak()

// ============================================================
= Fazit
// ============================================================

//finaledits: Schlusskapitel auf Bewertungsbezug und Kernergebnis fokussiert, statt offener TODO-Ende.

Das Projekt zeigt eine voll spielbare Tower-Defense-Umsetzung mit klarem Software-Engineering-Fokus:

- Architektur ist modular und erweiterbar
- Spielmechanik ist konfigurierbar und nachvollziehbar
- Multithreading ist nicht nur vorhanden, sondern systematisch dokumentiert
- Zuverlässigkeit wird durch technische Mechanismen und CI/CD abgesichert

Für die Bewertung in Software Engineering II ist besonders relevant, dass technische Entscheidungen transparent begründet und mit konkreten Auswirkungen auf Spielverhalten, Performance und Wartbarkeit verknüpft sind.

#pagebreak()

// ============================================================
//= Quellen
// ============================================================

#bibliography("refs.bib", style: "ieee")

