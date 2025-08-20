/*
 * Simple SIM800 Example for ESP32
 * 
 * This is a basic example showing how to connect ESP32 with SIM800 module
 * and perform simple operations like sending SMS and checking status.
 * 
 * Hardware Connections:
 * ESP32    SIM800
 * 3.3V  -> VCC
 * GND   -> GND
 * GPIO17 -> TX (SIM800 RX)
 * GPIO16 -> RX (SIM800 TX)
 * GPIO4  -> PWRKEY (Power control)
 * GPIO5  -> RST (Reset)
 * 
 * Author: AI Assistant
 * Date: 2024
 */

#include <HardwareSerial.h>
#include "SIM800.h"

// Pin definitions
#define SIM800_PWRKEY_PIN 4
#define SIM800_RST_PIN    5
#define SIM800_TX_PIN     17
#define SIM800_RX_PIN     16

// Create hardware serial instance for SIM800
HardwareSerial sim800Serial(2); // Use UART2

// Create SIM800 object
SIM800 sim800(&sim800Serial, SIM800_PWRKEY_PIN, SIM800_RST_PIN);

// Variables
unsigned long lastStatusCheck = 0;
const unsigned long STATUS_CHECK_INTERVAL = 60000; // Check every minute

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);
  Serial.println("ESP32 SIM800 Simple Example");
  Serial.println("Initializing...");
  
  // Initialize SIM800
  if (sim800.begin()) {
    Serial.println("✓ SIM800 initialized successfully");
    
    // Check SIM card
    if (sim800.checkSIM()) {
      Serial.println("✓ SIM card detected");
      
      // Wait for network registration
      Serial.println("Waiting for network registration...");
      if (sim800.waitForNetwork()) {
        Serial.println("✓ Network registered");
        
        // Display module information
        displayModuleInfo();
        
        // Send a test SMS (uncomment and modify phone number to test)
        // sendTestSMS();
        
      } else {
        Serial.println("✗ Failed to register to network");
      }
    } else {
      Serial.println("✗ No SIM card detected");
    }
  } else {
    Serial.println("✗ Failed to initialize SIM800");
  }
  
  Serial.println("Setup complete. Type 'HELP' for available commands.");
}

void loop() {
  // Check for incoming SMS
  if (sim800.checkForSMS()) {
    handleIncomingSMS();
  }
  
  // Periodic status check
  if (millis() - lastStatusCheck > STATUS_CHECK_INTERVAL) {
    lastStatusCheck = millis();
    checkStatus();
  }
  
  // Handle serial commands
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    handleSerialCommand(command);
  }
  
  delay(100);
}

void displayModuleInfo() {
  Serial.println("\n=== Module Information ===");
  Serial.print("Signal Strength: ");
  Serial.println(sim800.getSignalStrength());
  Serial.print("Operator: ");
  Serial.println(sim800.getOperator());
  Serial.print("IMEI: ");
  Serial.println(sim800.getIMEI());
  Serial.print("Phone Number: ");
  Serial.println(sim800.getPhoneNumber());
  Serial.print("ICCID: ");
  Serial.println(sim800.getICCID());
  Serial.println("========================\n");
}

void checkStatus() {
  Serial.println("=== Status Check ===");
  Serial.print("Network: ");
  Serial.println(sim800.isNetworkRegistered() ? "Connected" : "Disconnected");
  Serial.print("Signal: ");
  Serial.println(sim800.getSignalStrength());
  Serial.println("===================");
}

void handleIncomingSMS() {
  String sender = sim800.getSMSSender();
  String message = sim800.getSMSMessage();
  
  Serial.println("📱 New SMS received:");
  Serial.print("From: ");
  Serial.println(sender);
  Serial.print("Message: ");
  Serial.println(message);
  
  // Auto-reply to status requests
  if (message.indexOf("STATUS") >= 0) {
    String reply = "ESP32 Status: Online, Signal: " + String(sim800.getSignalStrength());
    if (sim800.sendSMS(sender, reply)) {
      Serial.println("✓ Auto-reply sent");
    } else {
      Serial.println("✗ Failed to send auto-reply");
    }
  }
}

void sendTestSMS() {
  // Replace with your phone number
  String phoneNumber = "+1234567890";
  String message = "Hello from ESP32! Signal: " + String(sim800.getSignalStrength());
  
  Serial.print("Sending test SMS to ");
  Serial.println(phoneNumber);
  
  if (sim800.sendSMS(phoneNumber, message)) {
    Serial.println("✓ Test SMS sent successfully");
  } else {
    Serial.println("✗ Failed to send test SMS");
  }
}

void handleSerialCommand(String command) {
  if (command == "HELP") {
    Serial.println("Available commands:");
    Serial.println("STATUS - Show module status");
    Serial.println("INFO - Show module information");
    Serial.println("SMS:phone:message - Send SMS");
    Serial.println("SIGNAL - Check signal strength");
    Serial.println("RESET - Reset module");
    Serial.println("HELP - Show this help");
  }
  else if (command == "STATUS") {
    checkStatus();
  }
  else if (command == "INFO") {
    displayModuleInfo();
  }
  else if (command.startsWith("SMS:")) {
    // Format: SMS:phone_number:message
    int firstColon = command.indexOf(':');
    int secondColon = command.indexOf(':', firstColon + 1);
    
    if (secondColon > 0) {
      String phoneNumber = command.substring(firstColon + 1, secondColon);
      String message = command.substring(secondColon + 1);
      
      Serial.print("Sending SMS to ");
      Serial.println(phoneNumber);
      
      if (sim800.sendSMS(phoneNumber, message)) {
        Serial.println("✓ SMS sent successfully");
      } else {
        Serial.println("✗ Failed to send SMS");
      }
    } else {
      Serial.println("Invalid SMS format. Use: SMS:phone:message");
    }
  }
  else if (command == "SIGNAL") {
    Serial.print("Signal strength: ");
    Serial.println(sim800.getSignalStrength());
  }
  else if (command == "RESET") {
    Serial.println("Resetting module...");
    sim800.resetModule();
    delay(5000);
    if (sim800.begin()) {
      Serial.println("✓ Module reset successfully");
    } else {
      Serial.println("✗ Module reset failed");
    }
  }
  else if (command.length() > 0) {
    Serial.println("Unknown command. Type 'HELP' for available commands.");
  }
}