/*
 * SIM800 Library for ESP32
 * 
 * This library provides an easy-to-use interface for the SIM800 GSM/GPRS module
 * with ESP32 microcontrollers.
 * 
 * Features:
 * - SMS sending and receiving
 * - Voice calls
 * - Network status monitoring
 * - Signal strength checking
 * - IMEI and phone number retrieval
 * - Operator information
 * 
 * Author: AI Assistant
 * Date: 2024
 */

#ifndef SIM800_H
#define SIM800_H

#include <Arduino.h>
#include <HardwareSerial.h>

class SIM800 {
private:
  HardwareSerial* _serial;
  int _pwrkeyPin;
  int _rstPin;
  String _buffer;
  unsigned long _lastResponse;
  const unsigned long _timeout = 10000; // 10 seconds timeout
  
  // Private methods
  bool sendCommand(const String& command, const String& expectedResponse = "OK", unsigned long timeout = 5000);
  String sendCommandWithResponse(const String& command, unsigned long timeout = 5000);
  bool waitForResponse(const String& expectedResponse, unsigned long timeout = 5000);
  String readResponse(unsigned long timeout = 5000);
  void clearBuffer();
  bool powerOn();
  bool powerOff();
  bool reset();

public:
  // Constructor
  SIM800(HardwareSerial* serial, int pwrkeyPin, int rstPin);
  
  // Initialization
  bool begin();
  bool checkSIM();
  bool waitForNetwork(unsigned long timeout = 60000);
  bool isNetworkRegistered();
  
  // SMS functions
  bool sendSMS(const String& phoneNumber, const String& message);
  bool checkForSMS();
  String getSMSSender();
  String getSMSMessage();
  bool deleteSMS(int index);
  bool deleteAllSMS();
  
  // Call functions
  bool makeCall(const String& phoneNumber);
  bool hangUp();
  bool answerCall();
  bool rejectCall();
  bool isCallActive();
  
  // Information functions
  int getSignalStrength();
  String getOperator();
  String getIMEI();
  String getPhoneNumber();
  String getICCID(); // SIM card serial number
  
  // GPRS functions (basic)
  bool enableGPRS(const String& apn = "");
  bool disableGPRS();
  bool isGPRSEnabled();
  
  // Utility functions
  void setEcho(bool enable);
  void setVerbose(bool enable);
  String getLastError();
  void resetModule();
};

#endif // SIM800_H