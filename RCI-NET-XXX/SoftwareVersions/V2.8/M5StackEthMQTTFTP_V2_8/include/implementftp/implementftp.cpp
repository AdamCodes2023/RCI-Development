#include "M5StackMQTTFTP.h"

void flagConnect() {
  forceUpdate = false;
  forceLogUpload = false;
  reloadAllFTPFiles = false;
  delay(50);

  logFTPEvent(String("FTP_FLAG_UPDATE_CHECK"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  String ftpFlagDirectory = ftpWorkingDirectory + "\\flags";
  char* dirName = new char[ftpFlagDirectory.length() + 1];
  fillCharArray(dirName, ftpFlagDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Initialize the directory
  ftp->InitFile(COMMAND_XFER_TYPE_BINARY);

  //List directory contents
  String directoryContents[MAX_FTP_DIRECTORY_CONTENTS];
  ftp->ContentListWithListCommand("", directoryContents);
  short directoryIndex = 0;
  String directoryItem = directoryContents[directoryIndex];
  bool ftpHistoryFlagFound = false;
  bool ftpRebootFlagFound = false;
  bool ftpLogFlagFound = false;
  bool ftpReloadFlagFound = false;
  bool ftpHaltFlagFound = false;
  Serial.println("DIRECTORY CONTENTS: ");
  while (!directoryItem.isEmpty()) {
    Serial.println(directoryItem);

    if (directoryItem.indexOf("historyFlag.csv") != -1) {
      ftpHistoryFlagFound = true;
    }

    if (directoryItem.indexOf("rebootFlag.txt") != -1) {
      ftpRebootFlagFound = true;
    }

    if (directoryItem.indexOf("logFlag.txt") != -1) {
      ftpLogFlagFound = true;
    }

    if (directoryItem.indexOf("reloadFlag.txt") != -1) {
      ftpReloadFlagFound = true;
    }

    if (directoryItem.indexOf("haltFlag.txt") != -1) {
      ftpHaltFlagFound = true;
    }

    directoryIndex++;
    if (directoryIndex < MAX_FTP_DIRECTORY_CONTENTS) {
      directoryItem = directoryContents[directoryIndex];
    } else {
      directoryItem = String("");
    }
  }

  //Close everything
  ftp->CloseFile();
  ftp->CloseConnection();

  if (ftpHistoryFlagFound) {
    if (ftpRebootFlagFound) {
      forceUpdate = true;
    }

    if (ftpLogFlagFound) {
      forceLogUpload = true;
    }

    if (ftpReloadFlagFound) {
      reloadAllFTPFiles = true;
    }

    if (ftpHaltFlagFound) {
      haltOutGoingMQTT = true;
      logFTPEvent(String("HALT_OUTGOING_MQTT"));
    } else {
      haltOutGoingMQTT = false;
      logFTPEvent(String("ALLOW_OUTGOING_MQTT"));
    }
  }

  if (forceUpdate) {
    M5.Lcd.clear();
    M5.Lcd.setCursor(0, 0);

    M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
    M5.Lcd.drawString(rciTitle, 50, 70, 1);
    M5.Lcd.drawString("CHECKING", 75, 120, 1);
    M5.Lcd.drawString("REBOOT FLAGS", 45, 170, 1);

    delay(100);

    ftp->OpenConnection();

    //Change directory
    ftp->ChangeWorkDir(dirName);

    //Append the text file or read it
    String event = String(timeinfo.tm_year) + "/" + String(timeinfo.tm_mon) + "/" + String(timeinfo.tm_mday) + "  " +
                    [&](){ char b[9]; snprintf(b, sizeof(b), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec); return String(b); }() + ", FTP_FLAG_REBOOT_CHECK, " +
                    "PERFORMED_REBOOT_FLAG\n";
    ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
    ftp->AppendFile("historyFlag.csv");
    ftp->Write(event.c_str());

    ftp->CloseFile();
    ftp->CloseConnection();

    delete[] ftp_server;
    //delete ftp_port;
    delete[] ftp_user;
    delete[] ftp_pass;
    delete[] dirName;
    delete ftp;

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();

    rebootEspWithReason("FTP FLAG REBOOT");
  }

  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("CHECKING", 75, 120, 1);
  M5.Lcd.drawString("HALTED FLAGS", 45, 170, 1);

  delay(100);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Append the text file or read it
  String event = String(timeinfo.tm_year) + "/" + String(timeinfo.tm_mon) + "/" + String(timeinfo.tm_mday) + "  " +
                  [&](){ char b[9]; snprintf(b, sizeof(b), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec); return String(b); }() + ", FTP_FLAG_HALT_CHECK, " +
                  "PERFORMED_HALT_FLAG\n";
  
  if (!haltOutGoingMQTT) {
    event = String(timeinfo.tm_year) + "/" + String(timeinfo.tm_mon) + "/" + String(timeinfo.tm_mday) + "  " +
                  [&](){ char b[9]; snprintf(b, sizeof(b), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec); return String(b); }() + ", FTP_FLAG_HALT_CHECK, " +
                  "SKIPPED_HALT_FLAG\n";
  }

  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->AppendFile("historyFlag.csv");
  ftp->Write(event.c_str());

  ftp->CloseFile();
  ftp->CloseConnection();

  // Feed the watchdog to prevent a reset
  esp_task_wdt_reset();

  if (forceLogUpload) {
    M5.Lcd.clear();
    M5.Lcd.setCursor(0, 0);

    M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
    M5.Lcd.drawString(rciTitle, 50, 70, 1);
    M5.Lcd.drawString("CHECKING", 75, 120, 1);
    M5.Lcd.drawString("LOG FLAGS", 65, 170, 1);

    delay(100);

    ftp->OpenConnection();

    //Change directory
    ftp->ChangeWorkDir(dirName);

    //Append the text file or read it
    String event = String(timeinfo.tm_year) + "/" + String(timeinfo.tm_mon) + "/" + String(timeinfo.tm_mday) + "  " +
                    [&](){ char b[9]; snprintf(b, sizeof(b), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec); return String(b); }() + ", FTP_FLAG_LOG_CHECK, " +
                    "PERFORMED_LOG_FLAG\n";
    ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
    ftp->AppendFile("historyFlag.csv");
    ftp->Write(event.c_str());

    ftp->CloseFile();
    ftp->CloseConnection();

    /*
    delete[] ftp_server;
    //delete ftp_port;
    delete[] ftp_user;
    delete[] ftp_pass;
    delete[] dirName;
    delete ftp;
    */

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();

    logConnect();

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();
  }

  if (reloadAllFTPFiles) {
    M5.Lcd.clear();
    M5.Lcd.setCursor(0, 0);

    M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
    M5.Lcd.drawString(rciTitle, 50, 70, 1);
    M5.Lcd.drawString("CHECKING", 75, 120, 1);
    M5.Lcd.drawString("NETWORK FLAGS", 40, 170, 1);

    delay(100);

    ftp->OpenConnection();

    //Change directory
    ftp->ChangeWorkDir(dirName);

    //Append the text file or read it
    String event = String(timeinfo.tm_year) + "/" + String(timeinfo.tm_mon) + "/" + String(timeinfo.tm_mday) + "  " +
                    [&](){ char b[9]; snprintf(b, sizeof(b), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec); return String(b); }() + ", FTP_FLAG_UPDATE_CHECK, " +
                    "PERFORMED_RELOAD_FLAG\n";
    ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
    ftp->AppendFile("historyFlag.csv");
    ftp->Write(event.c_str());

    ftp->CloseFile();
    ftp->CloseConnection();

    delete[] ftp_server;
    //delete ftp_port;
    delete[] ftp_user;
    delete[] ftp_pass;
    delete[] dirName;
    delete ftp;

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();

    internalConnect();
    confConnect();
    apiConnect();

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();

    credConnect();
  } else {
    delete[] ftp_server;
    //delete ftp_port;
    delete[] ftp_user;
    delete[] ftp_pass;
    delete[] dirName;
    delete ftp;
  }

  delay(50);

  if (forceLogUpload || reloadAllFTPFiles) {
    returnToNormalOperation();

    M5.Lcd.clear();
    M5.Lcd.setCursor(0, 0);
  }

  forceUpdate = false;
  forceLogUpload = false;
  reloadAllFTPFiles = false;
}

void configConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("CONFIG INFO", 60, 170, 1);

  delay(500);

  if (startUpMode) {
    commFailCurrentMillis = millis();
    commFailPreviousMillis = commFailCurrentMillis;

    ethernetStuckCurrentMillis = millis();
    ethernetStuckPreviousMillis = ethernetStuckCurrentMillis;

    while (!testLAN(customStaticIP, customGatewayIP, customSubnet, customDNS) && Ethernet.begin(mac) == 0) {
      errorCode = "ERROR CODE: 20";
      //M5.Lcd.drawString(errorCode, 35, 210, 1);
      replaceText(35, 210, 250, 50, 1, errorCode);

      // Feed the watchdog to prevent a reset
      esp_task_wdt_reset();

      if (millis() >= periodicUnitResetInterval) {
        rebootEspWithReason("WEEKLY MEMORY CLEAR");
      }

      checkSDCardStateCurrentMillis = millis();
      if (sdEnabled && checkSDCardStateCurrentMillis - checkSDCardStatePreviousMillis >= checkSDCardStateInterval) {
        checkSDCardStatePreviousMillis = checkSDCardStateCurrentMillis;
        checkSDStorageState();
      }

      commFailCurrentMillis = millis();
      if (commFailCurrentMillis - commFailPreviousMillis >= commFailInterval && commFailToggledOnce) {
        commFailToggledOnce = false;
        if (digitalDebugSuccess) {
          pcfw2.digitalWrite(0, true);
        }
      }
      monitorCommFailState();

      ethernetStuckCurrentMillis = millis();
      if (ethernetStuckCurrentMillis - ethernetStuckPreviousMillis >= ethernetStuckInterval) {
        ethernetStuckPreviousMillis = ethernetStuckCurrentMillis;
        rebootEspWithReason("ETHERNET STUCK");
      }
    }
    commFailToggledOnce = true;
    if (digitalDebugSuccess) {
      pcfw2.digitalWrite(0, false);
    }
    //initEthernet();
    Udp.begin(localUDPPort);
    Ethernet.maintain();
    noStartUpConfig = false;
    forceUpdate = true;
  }

  checkTimeRoutine();

  logFTPEvent(String("CONFIGURATION_UPDATE_MANUAL"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString(configFileName.c_str(), response);

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  if (response.length() > 10) {
    receivedConfigFTP = true;
    numberOfRemoteUnits = 0;
    for (int i = 0; i < 20; i++) {
      connectedRemoteUnitIDs[i] = -1;
    }
  }

  String FTPKeyword = "";
  for (int i = 0; i < response.length(); i++) {
    String character = response.substring(i, i + 1);
    if (character.equalsIgnoreCase(";")) {
      analyzeFTPFileContents(FTPKeyword);
      FTPKeyword = "";
    }
    else {
      FTPKeyword += character;
    }
  }  

  if (startUpMode) {
    for (int i = 1; i <= IONum.toInt(); i++) {
      String di_feed = groupID + "_" + unitID + "_DI" + i;
      if (noHandshakeDigitalInputFeeds[i - 1]) {
        di_feed = globalZeroText + "_DI" + i;
      }
      *di_feeds[i - 1] = di_feed;
      String di_feedACK = di_feed + "_ACK";
      *di_feedsACK[i - 1] = di_feedACK;

      String ai_feed = groupID + "_" + unitID + "_AI" + i;
      if (noHandshakeAnalogInputFeeds[i - 1]) {
        ai_feed = globalZeroText + "_AI" + i;
      }
      *ai_feeds[i - 1] = ai_feed;
      String ai_feedACK = ai_feed + "_ACK";
      *ai_feedsACK[i - 1] = ai_feedACK;
    }
  }

  preferences.begin(pnamespace);
  preferences.putBool(publishConfigPrefKey, receivedConfigFTP);
  preferences.end();

  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("CONFIG INFO", 40, 0, 1);
  cycleConfigItems(viewConfigItemsIterator);
}

void confConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("CONFIG INFO", 60, 170, 1);

  delay(500);

  logFTPEvent(String("CONFIGURATION_UPDATE_BACKGROUND"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString(configFileName.c_str(), response);

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  if (response.length() > 10) {
    receivedConfigFTP = true;
    numberOfRemoteUnits = 0;
    for (int i = 0; i < 20; i++) {
      connectedRemoteUnitIDs[i] = -1;
    }
  }

  String FTPKeyword = "";
  for (int i = 0; i < response.length(); i++) {
    String character = response.substring(i, i + 1);
    if (character.equalsIgnoreCase(";")) {
      analyzeFTPFileContents(FTPKeyword);
      FTPKeyword = "";
    }
    else {
      FTPKeyword += character;
    }
  }

  preferences.begin(pnamespace);
  preferences.putBool(publishConfigPrefKey, receivedConfigFTP);
  preferences.end();

  if (!reloadAllFTPFiles) {
    returnToNormalOperation();

    rebootEspWithReason("CONFIGURATION UPDATE");
  }
}

void credConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("CRED INFO", 65, 170, 1);

  delay(500);

  logFTPEvent(String("CREDENTIALS_AND_FIRMWARE_UPDATE_BACKGROUND"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  String firmwareWorkingDirectory = String("");
  String firmwareFilename = String("");
  bool sendLatestFirmware = false;

  if (requestedFTPFirmware.equalsIgnoreCase("L")) {
    firmwareWorkingDirectory = String("RCI-" + String(RCI_MODEL_TYPE) + "Firmware\\LatestFirmware");
    sendLatestFirmware = true;
  } else {
    firmwareWorkingDirectory = String("RCI-" + String(RCI_MODEL_TYPE) + "Firmware");
    firmwareFilename = String("updateRCI-" + String(RCI_MODEL_TYPE) + "_") + requestedFTPFirmware + String(".bin");
  }

  char* firmwareDirName = new char[firmwareWorkingDirectory.length() + 1];
  fillCharArray(firmwareDirName, firmwareWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  //Dynammically allocate buffer
  unsigned char * downloaded_file = (unsigned char *) malloc(UPDATE_BINARY_FILE_SIZE);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString("creds.txt", response);
  
  ftp->CloseFile();
  ftp->CloseConnection();

  if (sendLatestFirmware) {
    delay(100);

    ftp->OpenConnection();

    //Change directory
    ftp->ChangeWorkDir(firmwareDirName);

    //Initialize the directory
    ftp->InitFile(COMMAND_XFER_TYPE_BINARY);

    //List directory contents
    String directoryContents[MAX_FTP_DIRECTORY_CONTENTS];
    ftp->ContentListWithListCommand("", directoryContents);
    firmwareFilename = directoryContents->substring(directoryContents->indexOf("update"), directoryContents->indexOf(".bin") + 4);

    //Close everything
    ftp->CloseFile();
    ftp->CloseConnection();
  }

  delay(100);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(firmwareDirName);

  //Download the text file or read it
  ftp->InitFile(COMMAND_XFER_TYPE_BINARY);
  ftp->DownloadFile(firmwareFilename.c_str(), downloaded_file, UPDATE_BINARY_FILE_SIZE, false);

  bool connectedToFTPFirmwareFile = ftp->isConnected();

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  // Feed the watchdog to prevent a reset
  esp_task_wdt_reset();

  if (response.length() > 10 && connectedToFTPFirmwareFile) {
    receivedCredsFTP = true;


    if (sdStorageSuccess) {
      myFile = SD.open("/update.bin", FILE_WRITE);
      myFile.write(downloaded_file, UPDATE_BINARY_FILE_SIZE);
      myFile.close();
    } else {
      myFile = LittleFS.open("/update.bin", FILE_WRITE);
      myFile.write(downloaded_file, UPDATE_BINARY_FILE_SIZE);
      myFile.close();
    }


    String FTPKeyword = "";
    for (int i = 0; i < response.length(); i++) {
      String character = response.substring(i, i + 1);
      if (character.equalsIgnoreCase(";")) {
        analyzeFTPFileContents(FTPKeyword);
        FTPKeyword = "";
      }
      else {
        FTPKeyword += character;
      }
    }

    preferences.begin(pnamespace);

    preferences.putString(mqttBrokerKey, mqttBroker);
    preferences.putString(mqttUsernameKey, mqttUsername);
    preferences.putString(mqttPasswordKey, mqttPassword);
    preferences.putString(mqttPortKey, stringMqttPort);

    preferences.putString(backupMqttBrokerKey, backupMqttBroker);
    preferences.putString(backupMqttUsernameKey, backupMqttUsername);
    preferences.putString(backupMqttPasswordKey, backupMqttPassword);
    preferences.putString(backupMqttPortKey, backupStringMqttPort);

    preferences.putString(ftpBrokerKey, ftpBroker);
    preferences.putString(ftpPortKey, stringFtpPort);
    preferences.putString(ftpUsernameKey, ftpUsername);
    preferences.putString(ftpPasswordKey, ftpPassword);
    preferences.putString(ftpWorkingDirectoryKey, ftpWorkingDirectory);

    preferences.putBool(publishCredsPrefKey, receivedCredsFTP);

    preferences.end();

    // Feed the watchdog to prevent a reset
    esp_task_wdt_reset();

    if (sdStorageSuccess) {
      updateFromFS(SD);
    } else {
      updateFromFS(LittleFS);
    }
  }

  returnToNormalOperation();

  rebootEspWithReason("FIRMWARE UPDATE");
}

void internalConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("INTERNAL INFO", 55, 170, 1);

  delay(500);

  logFTPEvent(String("INTERNAL_UPDATE_BACKGROUND"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString("internal.txt", response);

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  if (response.length() > 10) {
    receivedInternalFTP = true;
  }

  String FTPKeyword = "";
  for (int i = 0; i < response.length(); i++) {
    String character = response.substring(i, i + 1);
    if (character.equalsIgnoreCase(";")) {
      analyzeFTPFileContents(FTPKeyword);
      FTPKeyword = "";
    }
    else {
      FTPKeyword += character;
    }
  }

  preferences.begin(pnamespace);
  preferences.putString(serialKey, serialNumber);
  preferences.putString(macKey, stringMac);
  preferences.putBool(publishInternalPrefKey, receivedInternalFTP);
  preferences.end();

  if (serialNumber.length() != 0) {
    *configItems[0] = "SN: " + serialNumber;
  }
  if (stringMac.length() != 0) {
    *configItems[1] = "MAC: " + stringMac.substring(0, stringMac.length() - 1);
  }

  if (stringMac.indexOf(":") != -1) {
    hexCharacterStringToBytes(mac, stringMac.substring(0, stringMac.length() - 1).c_str());
  }

  configFileName = serialNumber + ".txt";
  sdConfigFileName = "/" + configFileName;

  if (!reloadAllFTPFiles) {
    returnToNormalOperation();

    rebootEspWithReason("INTERNAL UPDATE");
  }
}

void apiConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("API INFO", 70, 170, 1);

  delay(500);

  logFTPEvent(String("API_UPDATE_BACKGROUND"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString("api.txt", response);

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  if (response.length() > 10) {
    receivedApiFTP = true;
  }

  String FTPKeyword = "";
  for (int i = 0; i < response.length(); i++) {
    String character = response.substring(i, i + 1);
    if (character.equalsIgnoreCase(";")) {
      analyzeFTPFileContents(FTPKeyword);
      FTPKeyword = "";
    }
    else {
      FTPKeyword += character;
    }
  }

  preferences.begin(pnamespace);
  preferences.putString(optAccountIDKey, optAccountID);
  preferences.putString(optApplicationIDKey, optApplicationID);
  preferences.putString(optSecretIDKey, optSecretID);
  preferences.putString(optRadioSNKey, optRadioSN);
  preferences.putBool(publishApiPrefKey, receivedApiFTP);
  preferences.end();


  if (!forceUpdate && !reloadAllFTPFiles) {
    returnToNormalOperation();

    rebootEspWithReason("API UPDATE");
  }
}

void ipConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("RECEIVING", 65, 120, 1);
  M5.Lcd.drawString("IP INFO", 80, 170, 1);

  delay(500);

  logFTPEvent(String("IP_UPDATE_BACKGROUND"));

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Download the text file or read it
  String response = "";
  ftp->InitFile(COMMAND_XFER_TYPE_ASCII);
  ftp->DownloadString("ip.txt", response);

  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete ftp;

  if (response.length() > 10) {
    receivedIpFTP = true;
  }

  String FTPKeyword = "";
  for (int i = 0; i < response.length(); i++) {
    String character = response.substring(i, i + 1);
    if (character.equalsIgnoreCase(";")) {
      analyzeFTPFileContents(FTPKeyword);
      FTPKeyword = "";
    }
    else {
      FTPKeyword += character;
    }
  }

  preferences.begin(pnamespace);
  preferences.putString(tempCustomStaticIPKey, tempCustomStaticIP);
  preferences.putString(tempCustomGatewayIPKey, tempCustomGatewayIP);
  preferences.putString(tempCustomSubnetKey, tempCustomSubnet);
  preferences.putString(tempCustomDNSKey, tempCustomDNS);
  preferences.putString(tempLanTestServerKey, tempLanTestServer);
  preferences.putBool(publishIpPrefKey, receivedIpFTP);
  preferences.end();


  if (!forceUpdate && !reloadAllFTPFiles) {
    returnToNormalOperation();

    rebootEspWithReason("IP UPDATE");
  }
}

void logConnect() {
  M5.Lcd.clear();
  M5.Lcd.setCursor(0, 0);

  M5.Lcd.drawString("PRIBUSIN INC.", 40, 20, 1);
  M5.Lcd.drawString(rciTitle, 50, 70, 1);
  M5.Lcd.drawString("UPLOADING", 65, 120, 1);
  M5.Lcd.drawString("LOG DATA", 70, 170, 1);

  delay(500);

  logFTPEvent(String("LOG_UPLOAD_BACKGROUND"));
  logDataUploadTimestamp();

  File logUploadFile;
  if (sdStorageSuccess) {
    logUploadFile = SD.open(String("/" + uploadLogFileName), FILE_READ);
  } else {
    logUploadFile = LittleFS.open(String("/" + uploadLogFileName), FILE_READ);
  }

  char* ftp_server = new char[ftpBroker.length() + 1];
  fillCharArray(ftp_server, ftpBroker);

  uint16_t ftp_port = stringFtpPort.toInt();

  char* ftp_user = new char[ftpUsername.length() + 1];
  fillCharArray(ftp_user, ftpUsername);

  char* ftp_pass = new char[ftpPassword.length() + 1];
  fillCharArray(ftp_pass, ftpPassword);

  char* dirName = new char[ftpWorkingDirectory.length() + 1];
  fillCharArray(dirName, ftpWorkingDirectory);

  ftpLogWorkingDirectory = String(ftpWorkingDirectory + "\\" + FTP_LOG_DIRECTORY_SUFFIX);
  char* logDirName = new char[ftpLogWorkingDirectory.length() + 1];
  fillCharArray(logDirName, ftpLogWorkingDirectory);

  ftp = new FTPClient_Generic (ftp_server, ftp_port, ftp_user, ftp_pass, 10000);

  ftp->OpenConnection();

  //Change directory
  ftp->ChangeWorkDir(dirName);

  //Initialize the text file
  ftp->InitFile(COMMAND_XFER_TYPE_BINARY);

  //Create log directory
  String directoryContents[MAX_FTP_DIRECTORY_CONTENTS];
  ftp->ContentListWithListCommand("", directoryContents);
  short directoryIndex = 0;
  String directoryItem = directoryContents[directoryIndex];
  bool ftpMakeLogDirectory = true;
  Serial.println("DIRECTORY CONTENTS: ");
  while (!directoryItem.isEmpty()) {
    Serial.println(directoryItem);

    if (directoryItem.indexOf(FTP_LOG_DIRECTORY_SUFFIX) != -1) {
      ftpMakeLogDirectory = false;
    }

    directoryIndex++;
    if (directoryIndex < MAX_FTP_DIRECTORY_CONTENTS) {
      directoryItem = directoryContents[directoryIndex];
    } else {
      directoryItem = String("");
    }
  }

  if (ftpMakeLogDirectory) {
    ftp->MakeDir(FTP_LOG_DIRECTORY_SUFFIX);
  }

  ftp->CloseFile();
  ftp->CloseConnection();

  delay(50);

  ftp->OpenConnection();

  //Change to log directory
  ftp->ChangeWorkDir(logDirName);

  //Download the text file or read it
  ftp->InitFile(COMMAND_XFER_TYPE_BINARY);
  ftp->AppendFile(uploadLogFileName.c_str());

  // Establish a small 512-byte bucket buffer in RAM
  uint8_t internalBuffer[512];
  
  // Read from SD and pipe directly to the FTP server socket chunk-by-chunk
  while (logUploadFile.available()) {
    int bytesRead = logUploadFile.read(internalBuffer, sizeof(internalBuffer));
    ftp->WriteData(internalBuffer, bytesRead);
  }

  //Still connected after upload (successful)
  bool ftpSysLogConnectionSuccessful = ftp->isConnected();

  //Close everything
  logUploadFile.close();
  ftp->CloseFile();
  ftp->CloseConnection();

  delay(50);

  //Switch to the I/O Data Log
  if (sdStorageSuccess) {
    logUploadFile = SD.open(String("/" + uploadDataLogFileName), FILE_READ);
  } else {
    logUploadFile = LittleFS.open(String("/" + uploadDataLogFileName), FILE_READ);
  }

  ftp->OpenConnection();

  //Change to log directory
  ftp->ChangeWorkDir(logDirName);

  //Download the text file or read it
  ftp->InitFile(COMMAND_XFER_TYPE_BINARY);
  ftp->AppendFile(uploadDataLogFileName.c_str());

  // Read from SD and pipe directly to the FTP server socket chunk-by-chunk
  while (logUploadFile.available()) {
    int bytesRead = logUploadFile.read(internalBuffer, sizeof(internalBuffer));
    ftp->WriteData(internalBuffer, bytesRead);
  }

  //Still connected after upload (successful)
  bool ftpDataLogConnectionSuccessful = ftp->isConnected();

  //Close everything
  logUploadFile.close();
  ftp->CloseFile();
  ftp->CloseConnection();

  delete[] ftp_server;
  //delete ftp_port;
  delete[] ftp_user;
  delete[] ftp_pass;
  delete[] dirName;
  delete[] logDirName;
  //delete[] directoryContents;
  delete ftp;

  if (ftpSysLogConnectionSuccessful && ftpDataLogConnectionSuccessful) {
    sentLogFTP = true;
  }

  if (!reloadAllFTPFiles) {
    returnToNormalOperation();

    M5.Lcd.clear();
    M5.Lcd.setCursor(0, 0);
  }
}

void logDelete() {
  if (SD.exists(deleteLogFileName.c_str())) {
    SD.remove(deleteLogFileName.c_str());
  }
  if (SD.exists(deleteDataLogFileName.c_str())) {
    SD.remove(deleteDataLogFileName.c_str());
  }
  if (LittleFS.exists(deleteLogFileName.c_str())) {
    LittleFS.remove(deleteLogFileName.c_str());
  }
  if (LittleFS.exists(deleteDataLogFileName.c_str())) {
    LittleFS.remove(deleteDataLogFileName.c_str());
  }
  initializeLogFile();
  logDeleteEvent(deleteLogFileName);
  logDeleteEvent(deleteDataLogFileName);
  deletedLogFTP = true;
}

void clearUpdateFlags() {
  confUpdateStep1 = false;
  confUpdateStep2 = false;
  internalUpdateStep1 = false;
  internalUpdateStep2 = false;
  credUpdateStep1 = false;
  credUpdateStep2 = false;
  credUpdateStep3 = false;
  apiUpdateStep1 = false;
  apiUpdateStep2 = false;
  ipUpdateStep1 = false;
  ipUpdateStep2 = false;
  aiFilterChangeStep1 = false;
  aiFilterChangeStep2 = false;
  unitRebootStep1 = false;
  unitRebootStep2 = false;
  logUploadStep1 = false;
  logUploadStep2 = false;
  logUploadStep3 = false;
  logDeleteStep1 = false;
  logDeleteStep2 = false;
  logDeleteStep3 = false;
  sdEnableStep1 = false;
  sdEnableStep2 = false;
  confUpdateStep1PubOnce = false;
  confUpdateStep2PubOnce = false;
  internalUpdateStep1PubOnce = false;
  internalUpdateStep2PubOnce = false;
  credUpdateStep1PubOnce = false;
  credUpdateStep2PubOnce = false;
  apiUpdateStep1PubOnce = false;
  apiUpdateStep2PubOnce = false;
  ipUpdateStep1PubOnce = false;
  ipUpdateStep2PubOnce = false;
  aiFilterChangeStep1PubOnce = false;
  aiFilterChangeStep2PubOnce = false;
  unitRebootStep1PubOnce = false;
  unitRebootStep2PubOnce = false;
  logUploadStep1PubOnce = false;
  logUploadStep2PubOnce = false;
  logDeleteStep1PubOnce = false;
  logDeleteStep2PubOnce = false;
  sdEnableStep1PubOnce = false;
  sdEnableStep2PubOnce = false;
}