#ifndef SMART_CABINE_DEVICE_H
#define SMART_CABINE_DEVICE_H

#include "Device.h"
#include "EnvironmentSensor.h"
#include "GasSensor.h"
#include "Led.h"
#include "GpsService.h"
#include "DisplayService.h"
#include "EdgeServiceClient.h"

class SmartCabineDevice : public Device {
private:
    EnvironmentSensor dhtSensor;
    GasSensor mq2Sensor;
    Led led;
    GpsService gpsService;
    DisplayService display;
    EdgeServiceClient edgeClient;  ///< Edge service client for telemetry.
    
    unsigned long lastUpdate;
    unsigned long lastSend;        ///< Timestamp for telemetry sending.
    bool showGpsPage;

public:
    static const int DHT_PIN = 5;            ///< GPIO pin for the DHT sensor.
    static const int DHT_TYPE = DHT11;       ///< DHT sensor type.
    static const int MQ2_PIN = 23;           ///< GPIO pin for the MQ2 sensor.
    static const int LED_PIN = 4;            ///< GPIO pin for the onboard LED.
    static const int GPS_RX_PIN = 16;        ///< GPS RX pin.
    static const int GPS_TX_PIN = 17;        ///< GPS TX pin.
    static const int LCD_ADDR = 0x27;        ///< I2C address for the LCD.
    static const int LCD_COLS = 16;          ///< Number of LCD columns.
    static const int LCD_ROWS = 2;           ///< Number of LCD rows.
    static const int LCD_SDA = 21;           ///< SDA pin for LCD I2C bus.
    static const int LCD_SCL = 22;           ///< SCL pin for LCD I2C bus.

    static const int EVENT_GAS_DETECTED = 20; ///< Event ID for gas detection.
    static const int EVENT_AIR_CLEAN = 21;    ///< Event ID for clean air.

    static const unsigned long SEND_INTERVAL = 10000;  ///< Telemetry send interval in milliseconds.

    SmartCabineDevice();

    /// Initialize sensors, peripherals, and connectivity.
    void setup();
    /// Main loop logic for reading sensors, acting, and sending telemetry.
    void update();

    void on(Event event) override;
    void handle(Command command) override;

    EnvironmentSensor& getEnvironmentSensor();
    GasSensor& getGasSensor();
    Led& getLed();
};

#endif

