#ifndef ADAFRUIT_MAX17048_H
#define ADAFRUIT_MAX17048_H

#include <cstdint>

class Adafruit_MAX17048 {
public:
    bool begin() { 
        return true; 
    }
    
    void refreshBattery() { }
    
    float cellVoltage() { 
        return 4.2f;  // Dummy value
    }
    
    float cellPercent() { 
        return 85.0f;  // Dummy value
    }
};

#endif
