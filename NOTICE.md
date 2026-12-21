# Third-party code

This desktop ESP32/Arduino emulator bundles or re-implements APIs from:

- **nlohmann/json** (`extern/nlohmann/json.hpp`) — © Niels Lohmann, MIT License.
- **Adafruit libraries** — the `mocks/Adafruit_*`, GFX fonts, and `glcdfont.c` emulate the public APIs
  of Adafruit's GFX / NeoPixel / ST77xx / MAX1704x libraries (© Adafruit Industries, BSD License) so
  that firmware written against them can run on the desktop. Where Adafruit source is reproduced
  (e.g. `*_Official.*`, fonts), its original BSD license applies.

Everything else — the SDL-based display simulator, the Arduino/WiFi/ESP32 mocks, the platform
interface, and the emulator core — is my own work.
