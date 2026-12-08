#ifndef PONG_H
#define PONG_H

#include <Arduino.h>

void loopPong();
void resetPong();
void loopPongKI(int KISchwierigkeit);
void KIBewegung(int KISchwierigkeit);
void KIBewegungLeicht();
void KIBewegungMittel();
void KIBewegungSchwer();
#endif