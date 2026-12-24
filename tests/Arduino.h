// Minimal stand-in for the host test
#include <stdint.h>
enum { LOW, HIGH, INPUT = 0, OUTPUT };
void pinMode(int, int);
void delay(int);
void delayMicroseconds(int);
void digitalWrite(int, int);
int digitalRead(int);
