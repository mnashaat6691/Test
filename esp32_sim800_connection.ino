/*
 * ESP32 SIM800 Connection Example
 * 
 * This code demonstrates how to connect an ESP32 with a SIM800 GSM/GPRS module
 * for SMS, calls, and internet connectivity.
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
unsigned long lastCheck = 0;
const unsigned long CHECK_INTERVAL = 30000; // Check every 30 seconds

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("ESP32 SIM800 Connection Test");
  
  // Initialize SIM800
  if (sim800.begin()) {
    Serial.println("SIM800 initialized successfully");
    
    // Check if SIM card is present
    if (sim800.checkSIM()) {
      Serial.println("SIM card detected");
      
      // Check network registration
      if (sim800.waitForNetwork()) {
        Serial.println("Network registered");
        
        // Get signal strength
        int signalStrength = sim800.getSignalStrength();
        Serial.print("Signal strength: ");
        Serial.println(signalStrength);
        
        // Get operator name
        String operatorName = sim800.getOperator();
        Serial.print("Operator: ");
        Serial.println(operatorName);
        
        // Get IMEI
        String imei = sim800.getIMEI();
        Serial.print("IMEI: ");
        Serial.println(imei);
        
        // Get phone number
        String phoneNumber = sim800.getPhoneNumber();
        Serial.print("Phone number: ");
        Serial.println(phoneNumber);
        
      } else {
        Serial.println("Failed to register to network");
      }
    } else {
      Serial.println("No SIM card detected");
    }
  } else {
    Serial.println("Failed to initialize SIM800");
  }
  
  Serial.println("Setup complete");
}

void loop() {
  // Check for incoming SMS
  if (sim800.checkForSMS()) {
    String sender = sim800.getSMSSender();
    String message = sim800.getSMSMessage();
    
    Serial.println("New SMS received:");
    Serial.print("From: ");
    Serial.println(sender);
    Serial.print("Message: ");
    Serial.println(message);
    
    // Auto-reply example
    if (message.indexOf("STATUS") >= 0) {
      String reply = "ESP32 is online. Signal: " + String(sim800.getSignalStrength());
      sim800.sendSMS(sender, reply);
      Serial.println("Auto-reply sent");
    }
  }
  
  // Periodic status check
  if (millis() - lastCheck > CHECK_INTERVAL) {
    lastCheck = millis();
    
    // Check signal strength
    int signal = sim800.getSignalStrength();
    Serial.print("Current signal strength: ");
    Serial.println(signal);
    
    // Check network status
    if (sim800.isNetworkRegistered()) {
      Serial.println("Network: Connected");
    } else {
      Serial.println("Network: Disconnected");
    }
  }
  
  // Handle serial commands
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    handleSerialCommand(command);
  }
  
  delay(100);
}

void handleSerialCommand(String command) {
  if (command.startsWith("SMS:")) {
    // Format: SMS:phone_number:message
    int firstColon = command.indexOf(':');
    int secondColon = command.indexOf(':', firstColon + 1);
    
    if (secondColon > 0) {
      String phoneNumber = command.substring(firstColon + 1, secondColon);
      String message = command.substring(secondColon + 1);
      
      if (sim800.sendSMS(phoneNumber, message)) {
        Serial.println("SMS sent successfully");
      } else {
        Serial.println("Failed to send SMS");
      }
    }
  }
  else if (command.startsWith("CALL:")) {
    // Format: CALL:phone_number
    String phoneNumber = command.substring(5);
    if (sim800.makeCall(phoneNumber)) {
      Serial.println("Call initiated");
    } else {
      Serial.println("Failed to make call");
    }
  }
  else if (command == "HANGUP") {
    sim800.hangUp();
    Serial.println("Call ended");
  }
  else if (command == "SIGNAL") {
    Serial.print("Signal strength: ");
    Serial.println(sim800.getSignalStrength());
  }
  else if (command == "STATUS") {
    Serial.println("=== SIM800 Status ===");
    Serial.print("Network: ");
    Serial.println(sim800.isNetworkRegistered() ? "Connected" : "Disconnected");
    Serial.print("Signal: ");
    Serial.println(sim800.getSignalStrength());
    Serial.print("Operator: ");
    Serial.println(sim800.getOperator());
    Serial.print("IMEI: ");
    Serial.println(sim800.getIMEI());
  }
  else if (command == "HELP") {
    Serial.println("Available commands:");
    Serial.println("SMS:phone:message - Send SMS");
    Serial.println("CALL:phone - Make call");
    Serial.println("HANGUP - End call");
    Serial.println("SIGNAL - Check signal strength");
    Serial.println("STATUS - Show all status");
    Serial.println("HELP - Show this help");
  }
}