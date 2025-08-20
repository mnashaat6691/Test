/*
 * SIM800 Library Implementation for ESP32
 * 
 * This file contains the implementation of all SIM800 library functions.
 * 
 * Author: AI Assistant
 * Date: 2024
 */

#include "SIM800.h"

// Constructor
SIM800::SIM800(HardwareSerial* serial, int pwrkeyPin, int rstPin) {
  _serial = serial;
  _pwrkeyPin = pwrkeyPin;
  _rstPin = rstPin;
  _buffer = "";
  _lastResponse = 0;
}

// Initialize the SIM800 module
bool SIM800::begin() {
  // Configure pins
  pinMode(_pwrkeyPin, OUTPUT);
  pinMode(_rstPin, OUTPUT);
  digitalWrite(_pwrkeyPin, LOW);
  digitalWrite(_rstPin, HIGH);
  
  // Initialize serial communication
  _serial->begin(9600);
  delay(1000);
  
  // Power on the module
  if (!powerOn()) {
    return false;
  }
  
  // Wait for module to be ready
  delay(3000);
  
  // Test AT command
  if (!sendCommand("AT", "OK", 10000)) {
    return false;
  }
  
  // Disable echo
  setEcho(false);
  
  // Set SMS text mode
  sendCommand("AT+CMGF=1");
  
  // Set SMS storage to SIM card
  sendCommand("AT+CPMS=\"SM\",\"SM\",\"SM\"");
  
  return true;
}

// Check if SIM card is present
bool SIM800::checkSIM() {
  return sendCommand("AT+CPIN?", "READY", 5000);
}

// Wait for network registration
bool SIM800::waitForNetwork(unsigned long timeout) {
  unsigned long startTime = millis();
  
  while (millis() - startTime < timeout) {
    if (sendCommand("AT+CREG?", "+CREG: 0,1") || 
        sendCommand("AT+CREG?", "+CREG: 0,5")) {
      return true;
    }
    delay(1000);
  }
  
  return false;
}

// Check if network is registered
bool SIM800::isNetworkRegistered() {
  String response = sendCommandWithResponse("AT+CREG?");
  return (response.indexOf("+CREG: 0,1") >= 0 || response.indexOf("+CREG: 0,5") >= 0);
}

// Send SMS
bool SIM800::sendSMS(const String& phoneNumber, const String& message) {
  // Set phone number
  String command = "AT+CMGS=\"" + phoneNumber + "\"";
  if (!sendCommand(command, ">", 5000)) {
    return false;
  }
  
  // Send message content
  _serial->print(message);
  _serial->write(26); // Ctrl+Z to send
  
  return waitForResponse("+CMGS:", 30000);
}

// Check for incoming SMS
bool SIM800::checkForSMS() {
  String response = sendCommandWithResponse("AT+CMGL=\"REC UNREAD\"");
  return (response.indexOf("+CMGL:") >= 0);
}

// Get SMS sender number
String SIM800::getSMSSender() {
  String response = sendCommandWithResponse("AT+CMGL=\"REC UNREAD\"");
  
  // Parse the response to extract sender number
  int startIndex = response.indexOf("+CMGL:");
  if (startIndex >= 0) {
    int quoteStart = response.indexOf("\"", startIndex);
    int quoteEnd = response.indexOf("\"", quoteStart + 1);
    if (quoteStart >= 0 && quoteEnd >= 0) {
      return response.substring(quoteStart + 1, quoteEnd);
    }
  }
  
  return "";
}

// Get SMS message content
String SIM800::getSMSMessage() {
  String response = sendCommandWithResponse("AT+CMGL=\"REC UNREAD\"");
  
  // Parse the response to extract message content
  int startIndex = response.indexOf("+CMGL:");
  if (startIndex >= 0) {
    int messageStart = response.indexOf("\r\n", startIndex);
    if (messageStart >= 0) {
      messageStart += 2;
      int messageEnd = response.indexOf("\r\n", messageStart);
      if (messageEnd >= 0) {
        return response.substring(messageStart, messageEnd);
      }
    }
  }
  
  return "";
}

// Delete SMS by index
bool SIM800::deleteSMS(int index) {
  String command = "AT+CMGD=" + String(index);
  return sendCommand(command);
}

// Delete all SMS
bool SIM800::deleteAllSMS() {
  return sendCommand("AT+CMGD=1,4");
}

// Make a call
bool SIM800::makeCall(const String& phoneNumber) {
  String command = "ATD" + phoneNumber + ";";
  return sendCommand(command, "OK", 10000);
}

// Hang up call
bool SIM800::hangUp() {
  return sendCommand("ATH");
}

// Answer incoming call
bool SIM800::answerCall() {
  return sendCommand("ATA");
}

// Reject incoming call
bool SIM800::rejectCall() {
  return sendCommand("ATH");
}

// Check if call is active
bool SIM800::isCallActive() {
  String response = sendCommandWithResponse("AT+CLCC");
  return (response.indexOf("+CLCC:") >= 0);
}

// Get signal strength
int SIM800::getSignalStrength() {
  String response = sendCommandWithResponse("AT+CSQ");
  
  // Parse signal strength from response
  int startIndex = response.indexOf("+CSQ:");
  if (startIndex >= 0) {
    int commaIndex = response.indexOf(",", startIndex);
    if (commaIndex >= 0) {
      String signalStr = response.substring(startIndex + 5, commaIndex);
      signalStr.trim();
      return signalStr.toInt();
    }
  }
  
  return -1;
}

// Get operator name
String SIM800::getOperator() {
  String response = sendCommandWithResponse("AT+COPS?");
  
  // Parse operator name from response
  int startIndex = response.indexOf("+COPS:");
  if (startIndex >= 0) {
    int quoteStart = response.indexOf("\"", startIndex);
    int quoteEnd = response.indexOf("\"", quoteStart + 1);
    if (quoteStart >= 0 && quoteEnd >= 0) {
      return response.substring(quoteStart + 1, quoteEnd);
    }
  }
  
  return "";
}

// Get IMEI
String SIM800::getIMEI() {
  String response = sendCommandWithResponse("AT+CGSN");
  
  // Parse IMEI from response
  int startIndex = response.indexOf("AT+CGSN");
  if (startIndex >= 0) {
    int endIndex = response.indexOf("\r\n", startIndex);
    if (endIndex >= 0) {
      endIndex += 2;
      int nextLine = response.indexOf("\r\n", endIndex);
      if (nextLine >= 0) {
        return response.substring(endIndex, nextLine);
      }
    }
  }
  
  return "";
}

// Get phone number
String SIM800::getPhoneNumber() {
  String response = sendCommandWithResponse("AT+CNUM");
  
  // Parse phone number from response
  int startIndex = response.indexOf("+CNUM:");
  if (startIndex >= 0) {
    int quoteStart = response.indexOf("\"", startIndex);
    int quoteEnd = response.indexOf("\"", quoteStart + 1);
    if (quoteStart >= 0 && quoteEnd >= 0) {
      return response.substring(quoteStart + 1, quoteEnd);
    }
  }
  
  return "";
}

// Get ICCID (SIM card serial number)
String SIM800::getICCID() {
  String response = sendCommandWithResponse("AT+CCID");
  
  // Parse ICCID from response
  int startIndex = response.indexOf("AT+CCID");
  if (startIndex >= 0) {
    int endIndex = response.indexOf("\r\n", startIndex);
    if (endIndex >= 0) {
      endIndex += 2;
      int nextLine = response.indexOf("\r\n", endIndex);
      if (nextLine >= 0) {
        return response.substring(endIndex, nextLine);
      }
    }
  }
  
  return "";
}

// Enable GPRS
bool SIM800::enableGPRS(const String& apn) {
  // Set APN if provided
  if (apn.length() > 0) {
    String command = "AT+CGDCONT=1,\"IP\",\"" + apn + "\"";
    sendCommand(command);
  }
  
  // Attach to GPRS service
  return sendCommand("AT+CGATT=1", "OK", 10000);
}

// Disable GPRS
bool SIM800::disableGPRS() {
  return sendCommand("AT+CGATT=0");
}

// Check if GPRS is enabled
bool SIM800::isGPRSEnabled() {
  String response = sendCommandWithResponse("AT+CGATT?");
  return (response.indexOf("+CGATT: 1") >= 0);
}

// Set echo mode
void SIM800::setEcho(bool enable) {
  if (enable) {
    sendCommand("ATE1");
  } else {
    sendCommand("ATE0");
  }
}

// Set verbose mode
void SIM800::setVerbose(bool enable) {
  if (enable) {
    sendCommand("ATV1");
  } else {
    sendCommand("ATV0");
  }
}

// Get last error
String SIM800::getLastError() {
  return sendCommandWithResponse("AT+CEER");
}

// Reset module
void SIM800::resetModule() {
  digitalWrite(_rstPin, LOW);
  delay(100);
  digitalWrite(_rstPin, HIGH);
  delay(1000);
}

// Power on the module
bool SIM800::powerOn() {
  digitalWrite(_pwrkeyPin, HIGH);
  delay(1000);
  digitalWrite(_pwrkeyPin, LOW);
  delay(2000);
  
  // Wait for module to respond
  unsigned long startTime = millis();
  while (millis() - startTime < 10000) {
    if (_serial->available()) {
      String response = _serial->readString();
      if (response.indexOf("RDY") >= 0 || response.indexOf("OK") >= 0) {
        return true;
      }
    }
    delay(100);
  }
  
  return false;
}

// Power off the module
bool SIM800::powerOff() {
  digitalWrite(_pwrkeyPin, HIGH);
  delay(1000);
  digitalWrite(_pwrkeyPin, LOW);
  return true;
}

// Reset the module
bool SIM800::reset() {
  digitalWrite(_rstPin, LOW);
  delay(100);
  digitalWrite(_rstPin, HIGH);
  delay(1000);
  return true;
}

// Send AT command and wait for response
bool SIM800::sendCommand(const String& command, const String& expectedResponse, unsigned long timeout) {
  clearBuffer();
  _serial->println(command);
  return waitForResponse(expectedResponse, timeout);
}

// Send AT command and return response
String SIM800::sendCommandWithResponse(const String& command, unsigned long timeout) {
  clearBuffer();
  _serial->println(command);
  return readResponse(timeout);
}

// Wait for specific response
bool SIM800::waitForResponse(const String& expectedResponse, unsigned long timeout) {
  unsigned long startTime = millis();
  
  while (millis() - startTime < timeout) {
    if (_serial->available()) {
      String response = _serial->readString();
      _buffer += response;
      
      if (_buffer.indexOf(expectedResponse) >= 0) {
        return true;
      }
      
      if (_buffer.indexOf("ERROR") >= 0) {
        return false;
      }
    }
    delay(10);
  }
  
  return false;
}

// Read response from serial
String SIM800::readResponse(unsigned long timeout) {
  unsigned long startTime = millis();
  String response = "";
  
  while (millis() - startTime < timeout) {
    if (_serial->available()) {
      response += _serial->readString();
      
      if (response.indexOf("OK") >= 0 || response.indexOf("ERROR") >= 0) {
        break;
      }
    }
    delay(10);
  }
  
  return response;
}

// Clear buffer
void SIM800::clearBuffer() {
  _buffer = "";
  while (_serial->available()) {
    _serial->read();
  }
}