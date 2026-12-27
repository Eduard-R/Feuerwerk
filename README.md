# Feuerwerk auf einer 32×32-RGB-Matrix

Ein kleiner Arduino-Sketch lässt auf einer RGB-LED-Matrix Raketen aufsteigen und als Funkenringe oder -kugeln explodieren. Im Vordergrund zeichnet er eine einfache Stadtsilhouette mit beleuchteten Fenstern.

## Animation

- Raketen starten mit einer einstellbaren Wahrscheinlichkeit und steigen von unten bis zu einer zufälligen Zielhöhe auf.
- Es können bis zu drei Raketen gleichzeitig aktiv sein.
- Die Explosionen erscheinen als gleichmäßiger Ring, zufällige Kugel oder bunte Kugel.
- Funken bewegen sich mit einfacher Schwerkraft- und Luftwiderstandssimulation; ihre Farbe wechselt von weißglühend zu farbig und verblasst anschließend.
- Eine Stadt aus acht vier Pixel breiten Blöcken bleibt im Vordergrund sichtbar.

Die Animation wird pro Schleifendurchlauf neu gezeichnet. `FRAME_MS` gibt die zusätzliche Pause zwischen den Durchläufen vor; tatsächliche Bildrate und Darstellung hängen auch von Matrix und Hardware ab.

## Hardware und Anschlüsse

Der Sketch ist für eine **32×32-RGB-Matrix** mit einer zur verwendeten `RGBmatrixPanel`-Bibliothek passenden Ansteuerung geschrieben. Die im Sketch festgelegte Pinbelegung lautet:

| Signal | Arduino-Pin |
| --- | --- |
| Adressleitungen A–D | A0, A1, A2, A3 |
| CLK | 50 |
| LAT | 10 |
| OE | 51 |

Zusätzlich verwendet der Sketch `A15` als Quelle für den Startwert des Zufallszahlengenerators. Das Board muss daher diese Pins unterstützen und mit der Matrixbibliothek kompatibel sein. Die tatsächliche Verdrahtung, das Board und die Stromversorgung sind nicht projektspezifisch dokumentiert; prüfe sie anhand der Datenblätter deiner Matrix und deines Boards. RGB-Matrixpanels benötigen je nach Modell eine geeignete externe Versorgung. Verbinde Masse gemeinsam und speise das Panel nicht ungeprüft über den Arduino.

## Benötigte Software

- Arduino IDE
- **Adafruit GFX Library**
- **RGBmatrixPanel** (Adafruit RGB-Matrix-Panel-Bibliothek)

Installiere beide Bibliotheken über den Bibliotheksverwalter der Arduino IDE. Wähle eine Version und ein Board, die mit deiner konkreten Matrix und deren Anschlussart kompatibel sind.

## Kompilieren und Hochladen

1. Öffne `Feuerwerk.ino` in der Arduino IDE.
2. Installiere die oben genannten Bibliotheken, falls sie noch fehlen.
3. Wähle unter **Werkzeuge → Board** das tatsächlich verwendete, kompatible Board und den passenden Prozessor aus.
4. Wähle unter **Werkzeuge → Port** den Anschluss des Boards.
5. Nutze **Sketch → Überprüfen/Kompilieren**. Bei Erfolg kannst du mit **Sketch → Hochladen** den Sketch auf das Board übertragen.

Für die Pinbelegung des Sketches muss das ausgewählte Board mindestens die Pins 50, 51, A0–A3 und A15 bereitstellen. Board, Matrixanschluss und Bibliothekskompatibilität sind vor dem Hochladen zu prüfen; für dieses Projekt ist kein konkretes Boardmodell oder getesteter Hardwareaufbau angegeben.

## Parameter anpassen

Die zentralen Werte stehen am Anfang von `Feuerwerk.ino`:

| Konstante | Standardwert | Bedeutung |
| --- | ---: | --- |
| `MAX_PARTIKEL` | 96 | Speicherplätze für alle Funken zusammen |
| `MAX_RAKETEN` | 3 | Maximal gleichzeitig aktive Raketen |
| `FUNKEN_PRO_BUMM` | 30 | Funken pro Explosion |
| `STARTWAHRSCH` | 7 | Startwahrscheinlichkeit in Prozent pro Bilddurchlauf |
| `FRAME_MS` | 30 | Pause in Millisekunden pro Bilddurchlauf |

Die Silhouette wird über `haus` festgelegt. Ihre acht Einträge geben die Gebäudehöhen in Pixeln an; jeder Eintrag füllt vier Spalten der 32 Pixel breiten Matrix. Die Pins und die Ausrichtung der Matrix werden im Aufruf von `RGBmatrixPanel matrix(...)` konfiguriert. Änderungen daran müssen zur Verdrahtung und Bibliothek passen.

## Dateien

- `Feuerwerk.ino` – Arduino-Sketch mit Animation und Matrixsteuerung
