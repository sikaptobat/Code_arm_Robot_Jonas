
#include <Wire.h>
#include "RobotConfig.h"
#include "EncoderAS5600.h"
#include "StepperAxis.h"
#include "RobotArm.h"
#include "MotionPlanner.h"
#include "Calibration.h"
#include "PresetManager.h"
#include "DebugManager.h"
#include "SerialCommand.h"

#include <WiFi.h>
#include <WebSocketsServer.h>

//=====================================================
// Wi-Fi Configuration
//=====================================================

const char* AP_SSID = "AXIONIX_ROBOT";
const char* AP_PASSWORD = "12345678";

//=====================================================
// WebSocket
//=====================================================

WebSocketsServer webSocket(81);

unsigned long lastTelemetryMs = 0;
unsigned long lastStatusMs = 0;

const unsigned long TELEMETRY_INTERVAL_MS = 300;
const unsigned long STATUS_INTERVAL_MS = 100;

//=====================================================
// Hardware
//=====================================================

FastAccelStepperEngine engine;

//=====================================================
// Encoder
//=====================================================

EncoderAS5600 encoder1(0, GEAR_RATIO[0]);
EncoderAS5600 encoder2(1, GEAR_RATIO[1]);
EncoderAS5600 encoder3(2, GEAR_RATIO[2]);
EncoderAS5600 encoder4(3, GEAR_RATIO[3]);
EncoderAS5600 encoder5(4, GEAR_RATIO[4]);
EncoderAS5600 encoder6(5, GEAR_RATIO[5]);

//=====================================================
// Stepper
//=====================================================

StepperAxis joint1(&engine, 0, &encoder1);
StepperAxis joint2(&engine, 1, &encoder2);
StepperAxis joint3(&engine, 2, &encoder3);
StepperAxis joint4(&engine, 3, &encoder4);
StepperAxis joint5(&engine, 4, &encoder5);
StepperAxis joint6(&engine, 5, &encoder6);

//=====================================================
// Framework
//=====================================================

RobotArm robot;
MotionPlanner planner(&robot);
Calibration calibration;
PresetManager preset;
DebugManager debug(&robot);

//=====================================================
// Serial Command
//=====================================================

SerialCommand serial(
    &planner,
    &robot,
    &preset,
    &debug
);

//=====================================================
// WebSocket Event
//=====================================================

void webSocketEvent(
    uint8_t clientNum,
    WStype_t type,
    uint8_t* payload,
    size_t length
)
{
    switch (type)
    {
        //=================================================
        // Client Connected
        //=================================================

        case WStype_CONNECTED:
        {
            Serial.print("WebSocket Client Connected: ");
            Serial.println(clientNum);

            webSocket.sendTXT(
                clientNum,
                "AXIONIX_CONNECTED"
            );

            break;
        }

        //=================================================
        // Client Disconnected
        //=================================================

        case WStype_DISCONNECTED:
        {
            Serial.print("WebSocket Client Disconnected: ");
            Serial.println(clientNum);

            break;
        }

        //=================================================
        // Text Message
        //=================================================

        case WStype_TEXT:
        {
            String command = "";

            // Ambil payload WebSocket
            for (size_t i = 0; i < length; i++)
            {
                command += (char)payload[i];
            }

            command.trim();

            // Debug
            Serial.print("WebSocket RX: ");
            Serial.println(command);

            //=================================================
            // Eksekusi command
            //=================================================

            serial.executeCommand(command);

            //=================================================
            // Normalisasi command
            //=================================================

            String responseCommand = command;

            responseCommand.trim();
            responseCommand.toUpperCase();

            //=================================================
            // STATUS
            //=================================================

            if (responseCommand == "STATUS")
            {
                String response = serial.getStatusResponse();

                Serial.print("WebSocket TX: ");
                Serial.println(response);

                webSocket.sendTXT(
                    clientNum,
                    response
                );
            }

            //=================================================
            // POS
            //=================================================

            else if (responseCommand == "POS")
            {
                String response = serial.getPositionResponse();

                Serial.print("WebSocket TX: ");
                Serial.println(response);

                webSocket.sendTXT(
                    clientNum,
                    response
                );
            }

            //=================================================
            // Command lainnya
            //=================================================

            else
            {
                webSocket.sendTXT(
                    clientNum,
                    "COMMAND_RECEIVED"
                );
            }

            break;
        }

        //=================================================
        // Default
        //=================================================

        default:
        {
            break;
        }
    }
}

//=====================================================
// SETUP
//=====================================================

void setup()
{
    Serial.begin(115200);

    delay(500);

    //===================================================
    // Wi-Fi Access Point
    //===================================================

    WiFi.mode(WIFI_AP);

    WiFi.softAP(
        AP_SSID,
        AP_PASSWORD
    );

    delay(500);

    //===================================================
    // WebSocket Server
    //===================================================

    webSocket.begin();
    webSocket.onEvent(webSocketEvent);

    //===================================================
    // Wi-Fi Information
    //===================================================

    Serial.println();
    Serial.println("===================================");
    Serial.println("       AXIONIX ROBOT Wi-Fi");
    Serial.println("===================================");

    Serial.print("SSID       : ");
    Serial.println(AP_SSID);

    Serial.print("Password   : ");
    Serial.println(AP_PASSWORD);

    Serial.print("IP Address : ");
    Serial.println(WiFi.softAPIP());

    Serial.println("WebSocket  : Port 81");

    Serial.println("===================================");

    //===================================================
    // I2C
    //===================================================

    Wire.begin();

    //===================================================
    // Stepper Engine
    //===================================================

    engine.init();

    //===================================================
    // Encoder
    //===================================================

    encoder1.begin();
    encoder2.begin();
    encoder3.begin();
    encoder4.begin();
    encoder5.begin();
    encoder6.begin();

    //===================================================
    // Attach Robot Joints
    //===================================================

    robot.attachJoint(0, &joint1);
    robot.attachJoint(1, &joint2);
    robot.attachJoint(2, &joint3);
    robot.attachJoint(3, &joint4);
    robot.attachJoint(4, &joint5);
    robot.attachJoint(5, &joint6);

    //===================================================
    // Robot Framework
    //===================================================

    robot.begin();
    planner.begin();
    calibration.begin();
    preset.begin();
    debug.begin();
    serial.begin();

    //===================================================
    // Ready
    //===================================================

    Serial.println();
    Serial.println("===================================");
    Serial.println("      Robot Framework Ready");
    Serial.println("===================================");

    Serial.println("Wi-Fi AP      : READY");
    Serial.println("WebSocket     : READY");
    Serial.println("Robot         : READY");

    Serial.println();
    Serial.println("Ketik HELP untuk melihat command.");
    Serial.println();
}

//=====================================================
// LOOP
//=====================================================

void loop()
{
    //===================================================
    // Robot Update
    //===================================================

    robot.update();
    planner.update();
    serial.update();

    //===================================================
    // WebSocket Update
    //===================================================

    webSocket.loop();

    //===================================================
    // Automatic Position Telemetry
    // Interval: 300 ms
    //===================================================

    if (
        webSocket.connectedClients() > 0 &&
        millis() - lastTelemetryMs >= TELEMETRY_INTERVAL_MS
    )
    {
        lastTelemetryMs = millis();

        String positionData = serial.getPositionResponse();

        webSocket.broadcastTXT(positionData);
    }

    //===================================================
    // Automatic Robot Status
    // Interval: 100 ms
    //===================================================

    if (
        webSocket.connectedClients() > 0 &&
        millis() - lastStatusMs >= STATUS_INTERVAL_MS
    )
    {
        lastStatusMs = millis();

        String statusData = serial.getStatusResponse();

        webSocket.broadcastTXT(statusData);
    }
}
