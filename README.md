# ESP32 SIM800 Connection Library

A comprehensive Arduino library for connecting ESP32 microcontrollers with SIM800 GSM/GPRS modules. This library provides easy-to-use functions for SMS, voice calls, network monitoring, and basic GPRS functionality.

## Features

- **SMS Management**: Send and receive SMS messages
- **Voice Calls**: Make and receive phone calls
- **Network Monitoring**: Check signal strength, operator info, network status
- **Module Information**: Get IMEI, phone number, ICCID
- **GPRS Support**: Basic GPRS connectivity for internet access
- **Power Management**: Control module power and reset functionality
- **Error Handling**: Comprehensive error checking and timeout management

## Hardware Requirements

### Components
- ESP32 Development Board
- SIM800 GSM/GPRS Module
- SIM Card (with credit/plan)
- Antenna for SIM800 module
- Breadboard and jumper wires
- Power supply (3.3V for ESP32, 4.2V for SIM800)

### Pin Connections

| ESP32 Pin | SIM800 Pin | Description |
|-----------|------------|-------------|
| 3.3V      | VCC        | Power supply |
| GND       | GND        | Ground |
| GPIO17    | TX         | ESP32 TX → SIM800 RX |
| GPIO16    | RX         | ESP32 RX ← SIM800 TX |
| GPIO4     | PWRKEY     | Power control |
| GPIO5     | RST        | Reset control |

**Note**: The SIM800 module requires a 4.2V power supply for optimal operation. You may need a separate power supply or voltage regulator for the SIM800 module.

## Installation

1. **Download the files** to your Arduino project folder:
   - `SIM800.h` - Header file
   - `SIM800.cpp` - Implementation file
   - `esp32_sim800_connection.ino` - Full example
   - `simple_sim800_example.ino` - Simple example

2. **Open Arduino IDE** and load one of the example sketches

3. **Select your ESP32 board** in Tools → Board → ESP32 Arduino

4. **Upload the code** to your ESP32

## Quick Start

### Basic Setup

```cpp
#include <HardwareSerial.h>
#include "SIM800.h"

// Pin definitions
#define SIM800_PWRKEY_PIN 4
#define SIM800_RST_PIN    5

// Create hardware serial instance for SIM800
HardwareSerial sim800Serial(2); // Use UART2

// Create SIM800 object
SIM800 sim800(&sim800Serial, SIM800_PWRKEY_PIN, SIM800_RST_PIN);

void setup() {
  Serial.begin(115200);
  
  // Initialize SIM800
  if (sim800.begin()) {
    Serial.println("SIM800 initialized successfully");
    
    // Check SIM card
    if (sim800.checkSIM()) {
      Serial.println("SIM card detected");
      
      // Wait for network registration
      if (sim800.waitForNetwork()) {
        Serial.println("Network registered");
      }
    }
  }
}
```

### Send SMS

```cpp
// Send an SMS
String phoneNumber = "+1234567890";
String message = "Hello from ESP32!";
if (sim800.sendSMS(phoneNumber, message)) {
  Serial.println("SMS sent successfully");
} else {
  Serial.println("Failed to send SMS");
}
```

### Receive SMS

```cpp
void loop() {
  // Check for incoming SMS
  if (sim800.checkForSMS()) {
    String sender = sim800.getSMSSender();
    String message = sim800.getSMSMessage();
    
    Serial.print("SMS from: ");
    Serial.println(sender);
    Serial.print("Message: ");
    Serial.println(message);
  }
  
  delay(100);
}
```

### Make a Call

```cpp
// Make a call
String phoneNumber = "+1234567890";
if (sim800.makeCall(phoneNumber)) {
  Serial.println("Call initiated");
} else {
  Serial.println("Failed to make call");
}

// Hang up
sim800.hangUp();
```

## API Reference

### Initialization

- `bool begin()` - Initialize the SIM800 module
- `bool checkSIM()` - Check if SIM card is present
- `bool waitForNetwork(unsigned long timeout = 60000)` - Wait for network registration
- `bool isNetworkRegistered()` - Check if network is registered

### SMS Functions

- `bool sendSMS(const String& phoneNumber, const String& message)` - Send SMS
- `bool checkForSMS()` - Check for incoming SMS
- `String getSMSSender()` - Get SMS sender number
- `String getSMSMessage()` - Get SMS message content
- `bool deleteSMS(int index)` - Delete SMS by index
- `bool deleteAllSMS()` - Delete all SMS messages

### Call Functions

- `bool makeCall(const String& phoneNumber)` - Make a call
- `bool hangUp()` - Hang up call
- `bool answerCall()` - Answer incoming call
- `bool rejectCall()` - Reject incoming call
- `bool isCallActive()` - Check if call is active

### Information Functions

- `int getSignalStrength()` - Get signal strength (0-31)
- `String getOperator()` - Get operator name
- `String getIMEI()` - Get module IMEI
- `String getPhoneNumber()` - Get SIM phone number
- `String getICCID()` - Get SIM card serial number

### GPRS Functions

- `bool enableGPRS(const String& apn = "")` - Enable GPRS
- `bool disableGPRS()` - Disable GPRS
- `bool isGPRSEnabled()` - Check if GPRS is enabled

### Utility Functions

- `void setEcho(bool enable)` - Enable/disable command echo
- `void setVerbose(bool enable)` - Enable/disable verbose mode
- `String getLastError()` - Get last error message
- `void resetModule()` - Reset the module

## Examples

### Example 1: Simple SMS Sender

```cpp
#include <HardwareSerial.h>
#include "SIM800.h"

HardwareSerial sim800Serial(2);
SIM800 sim800(&sim800Serial, 4, 5);

void setup() {
  Serial.begin(115200);
  
  if (sim800.begin() && sim800.checkSIM() && sim800.waitForNetwork()) {
    Serial.println("Ready to send SMS");
  }
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    if (command.startsWith("SMS:")) {
      // Format: SMS:phone:message
      int firstColon = command.indexOf(':');
      int secondColon = command.indexOf(':', firstColon + 1);
      
      if (secondColon > 0) {
        String phone = command.substring(firstColon + 1, secondColon);
        String message = command.substring(secondColon + 1);
        
        if (sim800.sendSMS(phone, message)) {
          Serial.println("SMS sent!");
        }
      }
    }
  }
}
```

### Example 2: Auto-Reply SMS Bot

```cpp
#include <HardwareSerial.h>
#include "SIM800.h"

HardwareSerial sim800Serial(2);
SIM800 sim800(&sim800Serial, 4, 5);

void setup() {
  Serial.begin(115200);
  
  if (sim800.begin() && sim800.checkSIM() && sim800.waitForNetwork()) {
    Serial.println("SMS Bot ready");
  }
}

void loop() {
  if (sim800.checkForSMS()) {
    String sender = sim800.getSMSSender();
    String message = sim800.getSMSMessage();
    
    // Auto-reply based on message content
    if (message.indexOf("HELLO") >= 0) {
      sim800.sendSMS(sender, "Hello! How can I help you?");
    } else if (message.indexOf("STATUS") >= 0) {
      String status = "Signal: " + String(sim800.getSignalStrength());
      sim800.sendSMS(sender, status);
    } else if (message.indexOf("TIME") >= 0) {
      String time = "Current time: " + String(millis() / 1000) + " seconds";
      sim800.sendSMS(sender, time);
    }
  }
  
  delay(100);
}
```

## Troubleshooting

### Common Issues

1. **Module not responding**
   - Check power supply (SIM800 needs 4.2V)
   - Verify pin connections
   - Check antenna connection
   - Try resetting the module

2. **No network registration**
   - Ensure SIM card has credit/plan
   - Check signal strength
   - Try different location
   - Verify APN settings for your carrier

3. **SMS not sending**
   - Check phone number format (include country code)
   - Verify SIM card has SMS credit
   - Check signal strength
   - Ensure network is registered

4. **Serial communication issues**
   - Verify baud rate (9600)
   - Check TX/RX connections
   - Ensure proper voltage levels

### Debug Commands

Use these serial commands for debugging:

- `STATUS` - Show module status
- `INFO` - Show module information
- `SIGNAL` - Check signal strength
- `RESET` - Reset module
- `HELP` - Show available commands

### Signal Strength Reference

| Value | Signal Quality |
|-------|----------------|
| 0-9   | Poor           |
| 10-14 | Fair           |
| 15-19 | Good           |
| 20-31 | Excellent      |

## Power Consumption

The SIM800 module can consume significant power:
- **Idle**: ~50mA
- **SMS sending**: ~200mA
- **Voice call**: ~300-500mA
- **GPRS data**: ~200-400mA

Consider using a separate power supply for the SIM800 module to avoid voltage drops on the ESP32.

## License

This project is open source. Feel free to modify and distribute as needed.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or report issues.

## Support

For issues and questions:
1. Check the troubleshooting section
2. Verify hardware connections
3. Test with simple examples first
4. Check your SIM card and network coverage