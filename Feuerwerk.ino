#include <Adafruit_GFX.h>
#include <RGBmatrixPanel.h>

#define CLK 50
#define LAT 10
#define OE  51
#define A   A0
#define B   A1
#define C   A2
#define D   A3

RGBmatrixPanel matrix(A, B, C, D, CLK, LAT, OE, true);

// ---------------- Einstellungen ----------------
#define MAX_PARTIKEL   96     // Pool fuer alle Funken zusammen
#define MAX_RAKETEN    3      // gleichzeitig aufsteigende Raketen
#define FUNKEN_PRO_BUMM 30    // Funken pro Explosion
#define STARTWAHRSCH   7      // % pro Frame, dass eine Rakete startet
#define FRAME_MS       30     // ca. 33 Bilder pro Sekunde

// Positionen und Geschwindigkeiten in 1/256 Pixel (Festkomma 8.8)
struct Partikel {
  int16_t  x, y, vx, vy;
  uint8_t  leben;      // 255 = frisch, 0 = frei/erloschen
  uint8_t  zerfall;    // Verlust pro Bild
  uint16_t farbton;    // 0..1535
};

struct Rakete {
  int16_t  x, y, vy, zielY;
  uint16_t farbton;
  uint8_t  art;        // 0 = Ring, 1 = Kugel, 2 = bunte Kugel
  bool     aktiv;
};

Partikel partikel[MAX_PARTIKEL];
Rakete   raketen[MAX_RAKETEN];

// Hochhaeuser fuer die Silhouette: 8 Bloecke zu je 4 Spalten, Hoehe in Pixeln
const uint8_t haus[8] = {4, 7, 3, 6, 5, 8, 3, 5};

// ---------------- Hilfsfunktionen ----------------
void pixel(int16_t fx, int16_t fy, uint16_t farbe) {
  int x = fx >> 8;
  int y = fy >> 8;
  if (x < 0 || x > 31 || y < 0 || y > 31) return;
  matrix.drawPixel(x, y, farbe);
}

void starteRakete() {
  for (uint8_t i = 0; i < MAX_RAKETEN; i++) {
    if (!raketen[i].aktiv) {
      Rakete &r = raketen[i];
      r.x       = (int16_t)random(6, 26) * 256;
      r.y       = 31 * 256;
      r.vy      = -(int16_t)random(160, 240);   // 0,6 .. 0,9 Pixel pro Bild
      r.zielY   = (int16_t)random(5, 15) * 256;
      r.farbton = random(0, 1536);
      r.art     = random(0, 3);
      r.aktiv   = true;
      return;
    }
  }
}

void explodiere(const Rakete &r) {
  uint8_t erzeugt = 0;
  for (uint8_t i = 0; i < MAX_PARTIKEL && erzeugt < FUNKEN_PRO_BUMM; i++) {
    if (partikel[i].leben != 0) continue;
    Partikel &p = partikel[i];

    float winkel, tempo;
    if (r.art == 0) {                                   // Ring: gleichmaessig verteilt
      winkel = (2.0 * PI * erzeugt) / FUNKEN_PRO_BUMM;
      tempo  = 0.9;
    } else {                                            // Kugel: zufaellig
      winkel = random(0, 628) / 100.0;
      tempo  = 0.2 + random(0, 90) / 100.0;
    }
    p.x  = r.x;
    p.y  = r.y;
    p.vx = (int16_t)(cos(winkel) * tempo * 256);
    p.vy = (int16_t)(sin(winkel) * tempo * 256);
    p.leben   = 255;
    p.zerfall = random(5, 11);
    p.farbton = (r.art == 2) ? random(0, 1536)
                             : (r.farbton + 1536 + random(-40, 41)) % 1536;
    erzeugt++;
  }
}

void aktualisiere() {
  for (uint8_t i = 0; i < MAX_RAKETEN; i++) {
    Rakete &r = raketen[i];
    if (!r.aktiv) continue;
    r.y += r.vy;
    if (r.y <= r.zielY) {
      explodiere(r);
      r.aktiv = false;
    }
  }

  for (uint8_t i = 0; i < MAX_PARTIKEL; i++) {
    Partikel &p = partikel[i];
    if (p.leben == 0) continue;
    p.vx = (p.vx * 31) >> 5;            // Luftwiderstand (ca. 3 % pro Bild)
    p.vy = ((p.vy * 31) >> 5) + 5;      // plus Schwerkraft
    p.x += p.vx;
    p.y += p.vy;
    p.leben = (p.leben <= p.zerfall) ? 0 : p.leben - p.zerfall;
  }
}

void zeichneStadt() {
  uint16_t wand    = matrix.Color333(0, 0, 1);
  uint16_t fenster = matrix.Color333(3, 2, 0);
  for (int x = 0; x < 32; x++) {
    uint8_t h = haus[x / 4];
    for (uint8_t i = 0; i < h; i++) {
      bool spalte = ((x % 4) == 1 || (x % 4) == 2);
      bool licht  = spalte && (i % 2 == 1) && (i < h - 1) && (((x * 7 + i * 5) % 4) != 0);
      matrix.drawPixel(x, 31 - i, licht ? fenster : wand);
    }
  }
}

void zeichne() {
  matrix.fillScreen(0);

  // Raketen mit kurzem Schweif
  for (uint8_t i = 0; i < MAX_RAKETEN; i++) {
    Rakete &r = raketen[i];
    if (!r.aktiv) continue;
    pixel(r.x, r.y,       matrix.Color333(7, 6, 3));
    pixel(r.x, r.y + 256, matrix.Color333(5, 2, 0));
    pixel(r.x, r.y + 512, matrix.Color333(2, 1, 0));
  }

  // Funken: erst weissglühend, dann farbig, dann verglühend
  for (uint8_t i = 0; i < MAX_PARTIKEL; i++) {
    Partikel &p = partikel[i];
    if (p.leben == 0) continue;
    uint8_t saettigung = (p.leben > 215) ? (uint8_t)((255 - p.leben) * 6) : 255;
    pixel(p.x, p.y, matrix.ColorHSV(p.farbton, saettigung, p.leben, true));
  }

  zeichneStadt();                       // Silhouette liegt vor dem Feuerwerk
  matrix.swapBuffers(false);
}

// ---------------- Setup / Loop ----------------
void setup() {
  randomSeed(analogRead(A15));          // offener Eingang = Zufallsstart
  matrix.begin();
}

void loop() {
  if (random(100) < STARTWAHRSCH) starteRakete();
  aktualisiere();
  zeichne();
  delay(FRAME_MS);
}