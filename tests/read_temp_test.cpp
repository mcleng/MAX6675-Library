// Host test with a simulated MAX6675: SO shows bit 15 when CS goes low and
// moves to the next bit on each falling clock edge.
// Run: c++ -DARDUINO=100 -Itests -I. tests/read_temp_test.cpp MAX6675.cpp -o /tmp/t && /tmp/t
#include <assert.h>
#include <stdio.h>
#include "MAX6675.h"

enum { CS_PIN = 10, SO_PIN = 12, SCK_PIN = 13 };
static uint16_t frame;
static int bit_pos, clocks, sck, cs = 1;
static bool settled;

void pinMode(int, int) {}
void delay(int) { settled = true; }
void delayMicroseconds(int) { settled = true; }
void digitalWrite(int pin, int v) {
    if (pin == CS_PIN) { if (cs && !v) { bit_pos = 15; clocks = 0; } cs = v; }
    if (pin == SCK_PIN) { if (sck && !v) { bit_pos--; clocks++; settled = false; } sck = v; }
}
int digitalRead(int) {
    assert(!sck && settled);  // issue 2: read only after the falling edge
    return (frame >> bit_pos) & 1;
}

int main() {
    MAX6675 raw(CS_PIN, SO_PIN, SCK_PIN, 0), c(CS_PIN, SO_PIN, SCK_PIN, 1), f(CS_PIN, SO_PIN, SCK_PIN, 2);
    for (int v = 0; v < 4096; v++) {
        frame = v << 3;
        assert(raw.read_temp() == v);
        assert(clocks == 16);
    }
    frame = 400 << 3;  // 100 C
    assert(c.read_temp() == 100.0f);
    assert(f.read_temp() == 212.0f);
    frame |= 1 << 2;  // open thermocouple
    assert(c.read_temp() == -CS_PIN);
    puts("ok");
}
