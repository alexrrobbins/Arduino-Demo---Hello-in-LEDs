// Arduino sketch: output the ASCII bytes of "Hello" in binary using digital pins 1..9
// Pins 1..8 = data bits (bit7..bit0). Pin 9 = strobe/character separator (pulses HIGH between characters).

const uint8_t dataPins[8] = {1, 2, 3, 4, 5, 6, 7, 8}; // bit7 ... bit0
const uint8_t strobePin = 9;
const char message[] = "Hello";
const unsigned long bitHoldMs = 100;     // how long each character bit pattern stays
const unsigned long charPauseMs = 300;   // pause after strobe before next char

void setup() {
    // configure data pins and strobe as outputs
    for (uint8_t i = 0; i < 8; ++i) pinMode(dataPins[i], OUTPUT);
    pinMode(strobePin, OUTPUT);

    // start with all LOW
    for (uint8_t i = 0; i < 8; ++i) digitalWrite(dataPins[i], LOW);
    digitalWrite(strobePin, LOW);
}

void loop() {
    // send each character in the message
    for (size_t i = 0; i < sizeof(message) - 1; ++i) {
        uint8_t ch = (uint8_t)message[i];
        // set pins 1..8 to the bits of ch (bit7 on dataPins[0], ... bit0 on dataPins[7])
        for (uint8_t b = 0; b < 8; ++b) {
            bool bitVal = (ch >> (7 - b)) & 0x01;
            digitalWrite(dataPins[b], bitVal ? HIGH : LOW);
        }

        // hold pattern briefly
        delay(bitHoldMs);

        // pulse strobe to mark end of character
        digitalWrite(strobePin, HIGH);
        delay(50);
        digitalWrite(strobePin, LOW);

        // pause before next character
        delay(charPauseMs);
    }

    // optional pause before repeating the whole word
    delay(1000);
}