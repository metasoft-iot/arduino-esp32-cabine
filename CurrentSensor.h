#ifndef __CURRENT_SENSOR_H__
#define __CURRENT_SENSOR_H__

#include "Sensor.h"
#include <ACS712.h>

class CurrentSensor : public Sensor {
private:
    ACS712 acs;
    float currentDC;

public:
    CurrentSensor(int pin, EventHandler* eventHandler = nullptr);
    void begin();
    /// Reads direct current or default sensor value.
    void read();
    /// Wrapper for alternating current sampling in milliamps.
    int readSampled();
    float getCurrentDC() const;
    int getFormFactor();
    void printCalibration();
};

#endif

