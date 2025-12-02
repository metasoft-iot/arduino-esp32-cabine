#ifndef EDGE_SERVICE_CLIENT_H
#define EDGE_SERVICE_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

/**
 * @brief Client for sending telemetry data to SafeCar Edge Service
 *
 * Handles WiFi connection and HTTP POST requests to the Edge Service.
 * Supports both Wokwi simulation and real hardware deployment.
 */
class EdgeServiceClient {
private:
    /**
     * @brief WiFi credentials for the active deployment target.
     * @note Replace with Wokwi credentials when running simulations.
     */
    const char* wifiSsid = "Iphone Sharvel";
    const char* wifiPassword = "larry2798";

    /**
     * @brief Endpoint for sending telemetry to the Edge Service.
     * @note Update this URL when targeting a local Wokwi simulation endpoint.
     */
    String edgeServiceUrl = "https://edge.joyeria-sharvel.com/api/v1/telemetry/data-records";

    /// @brief API key used to authenticate telemetry requests.
    const char* apiKey = "share_api_key";

    /// @brief Cached MAC address for telemetry payloads.
    String macAddress;

    HTTPClient httpClient;

public:
    EdgeServiceClient();

    /**
     * @brief Connect to WiFi network
     * @return true if connected successfully
     */
    bool connectWiFi();

    /**
     * @brief Send telemetry data from CABINA sensors to Edge Service
     * @param temperature Cabin temperature in Celsius (DHT11)
     * @param humidity Cabin humidity in percent (DHT11)
     * @param gasValue Gas concentration from MQ2 sensor
     * @param latitude GPS latitude (NEO6M)
     * @param longitude GPS longitude (NEO6M)
     * @return true if data sent successfully
     */
    bool sendTelemetry(float temperature, float humidity, int gasValue,
                      double latitude, double longitude);

    /**
     * @brief Check if WiFi is connected
     * @return true if connected
     */
    bool isConnected();
};

#endif
