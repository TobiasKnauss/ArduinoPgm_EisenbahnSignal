#include <Arduino.h>

const int DI_Halt    = 19;
const int DI_Langsam = 18;
const int DI_Fahrt   = 17;

const int DO_Rot     = 8;
const int DO_Gelb    = 14;
const int DO_Gruen   = 10;

const int DO_Segment_Oben        = 4;
const int DO_Segment_LinksOben   = 9;
const int DO_Segment_RechtsOben  = 5;
const int DO_Segment_Mitte       = 2;
const int DO_Segment_LinksUnten  = 15;
const int DO_Segment_RechtsUnten = 7;
const int DO_Segment_Unten       = 3;
const int DO_Segment_Punkt       = 6;

enum EnumStatus
{
  Status_Halt    = 0,
  Status_Langsam = 1,
  Status_Fahrt   = 2,
};

int m_InputButtonsPressed = 0;
EnumStatus m_Status = Status_Halt;
int m_Geschwindigkeit = -1;

void setup ()
{
  pinMode (DI_Halt,    INPUT);
  pinMode (DI_Langsam, INPUT);
  pinMode (DI_Fahrt,   INPUT);

  pinMode (DO_Rot,   OUTPUT);
  pinMode (DO_Gelb,  OUTPUT);
  pinMode (DO_Gruen, OUTPUT);

  pinMode (DO_Segment_Oben,         OUTPUT);
  pinMode (DO_Segment_LinksOben,    OUTPUT);
  pinMode (DO_Segment_RechtsOben,   OUTPUT);
  pinMode (DO_Segment_Mitte,        OUTPUT);
  pinMode (DO_Segment_LinksUnten,   OUTPUT);
  pinMode (DO_Segment_RechtsUnten,  OUTPUT);
  pinMode (DO_Segment_Unten,        OUTPUT);
  pinMode (DO_Segment_Punkt,        OUTPUT);

  digitalWrite (DO_Segment_Punkt, LOW);
  digitalWrite (DO_Rot, HIGH);
}

void loop ()
{
  int inputButtonsPressed = digitalRead (DI_Halt)
                          + digitalRead (DI_Langsam) * 2
                          + digitalRead (DI_Fahrt) * 4;
  bool isSameInputs = inputButtonsPressed == m_InputButtonsPressed;
  m_InputButtonsPressed = inputButtonsPressed;
  if (inputButtonsPressed == 0 || isSameInputs)
    return;

  EnumStatus neuerStatus = m_Status;
  int geschwindigkeit = m_Geschwindigkeit;

  if (m_InputButtonsPressed & 0x1)
    neuerStatus = Status_Halt;
  else if (m_InputButtonsPressed & 0x2)
    neuerStatus = Status_Langsam;
  else
    neuerStatus = Status_Fahrt;

  bool isStatusChanged = neuerStatus != m_Status;
  if (isStatusChanged)
  {
    m_Status = neuerStatus;
    geschwindigkeit = -1;

    // setze Signalfarben
    digitalWrite (DO_Rot,   m_Status == Status_Halt);
    digitalWrite (DO_Gelb,  m_Status == Status_Langsam);
    digitalWrite (DO_Gruen, m_Status == Status_Fahrt || m_Status == Status_Langsam);
  }

  switch (neuerStatus)
  {
  case Status_Halt:
    if (!isStatusChanged)
      geschwindigkeit = (geschwindigkeit + 2) % 2 - 1;  // Wechsel zwischen 0 und -1
    break;

  case Status_Langsam:
    if (!isStatusChanged)
    {
      geschwindigkeit = max (geschwindigkeit + 1, 1);
      if (geschwindigkeit > 9)
        geschwindigkeit = -1;
    }
    break;

  case Status_Fahrt:
    break;
  }

  // setze Geschwindigkeitsanzeige
  if (geschwindigkeit != m_Geschwindigkeit)
  {
    m_Geschwindigkeit = geschwindigkeit;
    int s = m_Geschwindigkeit;
    digitalWrite (DO_Segment_Oben,        s==0 ||         s==2 || s==3 ||         s==5 || s==6 || s==7 || s==8 || s==9);
    digitalWrite (DO_Segment_LinksOben,   s==0 ||                         s==4 || s==5 || s==6 ||         s==8 || s==9);
    digitalWrite (DO_Segment_RechtsOben,  s==0 || s==1 || s==2 || s==3 || s==4 ||                 s==7 || s==8 || s==9);
    digitalWrite (DO_Segment_Mitte,                       s==2 || s==3 || s==4 || s==5 || s==6 ||         s==8 || s==9);
    digitalWrite (DO_Segment_LinksUnten,  s==0 ||         s==2 ||                         s==6 ||         s==8        );
    digitalWrite (DO_Segment_RechtsUnten, s==0 || s==1 ||         s==3 || s==4 || s==5 || s==6 || s==7 || s==8 || s==9);
    digitalWrite (DO_Segment_Unten,       s==0 ||         s==2 || s==3 ||         s==5 || s==6 ||         s==8 || s==9);
  }

  delay (100);
}
