#include <Arduino.h>      // bibliothèque d'Arduino avec les fonctions et définitions de base pour utiliser un Arduino.
#include <MicroOscSlip.h> //permet de gérer la communication OSC (Open Sound Control).
#include <FastLED.h>      //permet de créer des effets lumineux.
#include <M5_PbHub.h>
M5_PbHub myPbHub;

#define MA_BROCHE_BOUTON 39
#define BROCHE_ATOM_FIL_BLANC 32
#define BROCHE_ATOM_FIL_JAUNE 26
#define CANAL_KEY_UNIT 0

// CRGB KeyPixel;
CRGB PixelAtom;

void setup()
{
  // Initialiser FastLED pour contrôler le pixel RGB du M5Stack Key Unit
  // FastLED.addLeds<WS2812, BROCHE_ATOM_FIL_JAUNE, GRB>(&KeyPixel, 1);

  // Initialiser FastLED pour contrôler le pixel RGB du M5Atom
  FastLED.addLeds<WS2812, 27, GRB>(&PixelAtom, 1);

  // Initialiser la touche du key unit
  // pinMode(BROCHE_ATOM_FIL_BLANC, INPUT_PULLUP);

  pinMode(MA_BROCHE_BOUTON, INPUT);

  Wire.begin();
  myPbHub.begin();

  myPbHub.setPixelCount( CANAL_KEY_UNIT , 1 );

}

void loop()
{

  // KEY
  //int maLectureKey = digitalRead(BROCHE_ATOM_FIL_BLANC);
  int maLectureKey = myPbHub.digitalRead(CANAL_KEY_UNIT);

  if (maLectureKey == 1)
  {
    // KeyPixel = CRGB(0, 0, 0);
    myPbHub.setPixelColor( CANAL_KEY_UNIT , 0 , 0 , 0 , 0 );
  }
  else
  {
    int rouge = random(0, 256); // (0 à 255)
    int vert = random(0, 256);
    // KeyPixel = CRGB(rouge, vert, 0);
    myPbHub.setPixelColor( CANAL_KEY_UNIT , 0 , rouge , vert , 0 );
  }

  // INTÉGRÉ
  int maLectureBouton = digitalRead(MA_BROCHE_BOUTON);

  if (maLectureBouton == 1)
  {
    PixelAtom = CRGB(0, 0, 0);
  }
  else
  {
    PixelAtom = CRGB(127, 255, 0);
  }

  FastLED.show();

  delay(20);
}