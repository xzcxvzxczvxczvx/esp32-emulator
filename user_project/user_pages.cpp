#include "user_pages.h"
#include "platform_interface.h"
#include <Fonts/FreeMono9pt7b.h>
#include <cstdio>

void showDebugPage(Adafruit_ST7789 &display, GFXcanvas16 &canvas) {
    canvas.setFont(NULL);
    canvas.fillScreen(ST77XX_BLACK);
    canvas.setCursor(0, 17);
    canvas.setTextColor(ST77XX_RED);
    canvas.println("Debug Page: ");

    // Network Info:
    canvas.setTextColor(ST77XX_YELLOW);
    canvas.print("IP Address: ");
    canvas.println(platform_get_ip());
    canvas.setTextColor(ST77XX_GREEN); 

    // Battery Info:
    canvas.print("Battery Voltage (V): ");
    char voltage_str[16];
    snprintf(voltage_str, sizeof(voltage_str), "%.2f", platform_get_battery_voltage());
    canvas.println(voltage_str);
    
    canvas.print("Battery Percent (%): ");
    canvas.println(platform_get_battery_percent());

    // Button Output:
    canvas.setTextColor(ST77XX_WHITE);
    canvas.println("");
    canvas.print("Buttons: ");
    
    platform_log("Button check");
    
    if (!platform_button_a()) {
      canvas.print("A, ");
    }
    if (platform_button_b()) {
      canvas.print("B, ");
    }
    if (platform_button_c()) {
      canvas.print("C, ");
    }
}

void showExamplePage(Adafruit_ST7789 &display, GFXcanvas16 &canvas) {
    canvas.setFont(&FreeMono9pt7b);
    // Screen can take any ST77XX Color:
    canvas.fillScreen(ST77XX_BLACK);
    // The starting position for the typesetting matrix can be set to an arbitrary pixel position:
    canvas.setCursor(0, 17);
    // The textcolor can take any ST77XX Color:
    canvas.setTextColor(ST77XX_WHITE);
    // canvas.print can take a wide variety of objects given they can be converted to a string.
    canvas.println("Example Page");
    // canvas.println prints a newline after the printed string.
    canvas.print("Example Sensor:");
    // Presumably the sensor has some method, you may have to swap the type:
    // TYPE data = generic_device.getdata()
    // String data = data.tostr()
    // canvas.println("data")
}

// ============================================================================
// PAGE REGISTRATION
// ============================================================================

void register_user_pages() {
    platform_register_page("showDebugPage", &showDebugPage);
    platform_register_page("showExamplePage", &showExamplePage);
}
