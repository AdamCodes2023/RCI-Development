#include "M5StackMQTTFTP.h"

void analyzeFTPFileContents(String topic) {
  if (topic.indexOf('-') != -1) {
    serialNumber = topic;
    //*configItems[0] = serialNumber;
  }
  if (topic.indexOf(':') != -1) {
    stringMac = topic;
    //*configItems[1] = stringMac.substring(0, stringMac.length() - 1);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("GID")) {
    groupID = topic.substring(0, topic.length() - 4);
    *configItems[2] = "GID: " + groupID;
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("UID")) {
    unitID = topic.substring(0, topic.length() - 4);
    *configItems[3] = "UID: " + unitID;
    if (unitID.equalsIgnoreCase(MESSAGING_HOST_UNIT_ID)) {
      isHost = true;
    } else {
      isHost = false;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("ION")) {
    IONum = topic.substring(0, topic.length() - 4);
    *configItems[4] = "IO#: " + IONum;
    ioKnown = true;
    
    switch (IONum.toInt()) {
      case 1:
      case 2:
        rciTitle = String("RCI-200-") + String(RCI_MODEL_TYPE);
        break;

      case 3:
      case 4:
        rciTitle = String("RCI-400-") + String(RCI_MODEL_TYPE);
        break;
      
      case 5:
      case 6:
      case 7:
      case 8:
        rciTitle = String("RCI-800-") + String(RCI_MODEL_TYPE);
        break;

      default:
        rciTitle = String("RCI-000-") + String(RCI_MODEL_TYPE);
        break;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("UPT")) {
    updateTime = topic.substring(0, topic.length() - 4);
    *configItems[21] = "UPDATE: " + updateTime;
    checkForSubscribeInterval = updateTime.toInt();
    checkForPublishInterval = updateTime.toInt();
  }
  if (topic.substring(topic.length() - 2, topic.length()).equalsIgnoreCase("CN")) {
    consumerName = topic.substring(0, topic.length() - 3);
    *configItems[24] = "NAME: " + consumerName;
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI1")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[0] = true;
    } else {
      noHandshakeDigitalInputFeeds[0] = false;
      di1_feed = topic;
      di1_feedACK = di1_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI2")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[1] = true;
    } else {
      noHandshakeDigitalInputFeeds[1] = false;
      di2_feed = topic;
      di2_feedACK = di2_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI3")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[2] = true;
    } else {
      noHandshakeDigitalInputFeeds[2] = false;
      di3_feed = topic;
      di3_feedACK = di3_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI4")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[3] = true;
    } else {
      noHandshakeDigitalInputFeeds[3] = false;
      di4_feed = topic;
      di4_feedACK = di4_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI5")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[4] = true;
    } else {
      noHandshakeDigitalInputFeeds[4] = false;
      di5_feed = topic;
      di5_feedACK = di5_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI6")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[5] = true;
    } else {
      noHandshakeDigitalInputFeeds[5] = false;
      di6_feed = topic;
      di6_feedACK = di6_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI7")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[6] = true;
    } else {
      noHandshakeDigitalInputFeeds[6] = false;
      di7_feed = topic;
      di7_feedACK = di7_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI8")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[7] = true;
    } else {
      noHandshakeDigitalInputFeeds[7] = false;
      di8_feed = topic;
      di8_feedACK = di8_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI1")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[0] = true;
    } else {
      noHandshakeAnalogInputFeeds[0] = false;
      ai1_feed = topic;
      ai1_feedACK = ai1_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI2")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[1] = true;
    } else {
      noHandshakeAnalogInputFeeds[1] = false;
      ai2_feed = topic;
      ai2_feedACK = ai2_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI3")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[2] = true;
    } else {
      noHandshakeAnalogInputFeeds[2] = false;
      ai3_feed = topic;
      ai3_feedACK = ai3_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI4")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[3] = true;
    } else {
      noHandshakeAnalogInputFeeds[3] = false;
      ai4_feed = topic;
      ai4_feedACK = ai4_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI5")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[4] = true;
    } else {
      noHandshakeAnalogInputFeeds[4] = false;
      ai5_feed = topic;
      ai5_feedACK = ai5_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI6")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[5] = true;
    } else {
      noHandshakeAnalogInputFeeds[5] = false;
      ai6_feed = topic;
      ai6_feedACK = ai6_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI7")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[6] = true;
    } else {
      noHandshakeAnalogInputFeeds[6] = false;
      ai7_feed = topic;
      ai7_feedACK = ai7_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI8")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[7] = true;
    } else {
      noHandshakeAnalogInputFeeds[7] = false;
      ai8_feed = topic;
      ai8_feedACK = ai8_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO1")) {
    do1_feed = String("");
    *configItems[5] = "DO1: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do1_feed = topic.substring(0, topic.length() - 4);
      *configItems[5] = "DO1: " + do1_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO2")) {
    do2_feed = String("");
    *configItems[6] = "DO2: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do2_feed = topic.substring(0, topic.length() - 4);
      *configItems[6] = "DO2: " + do2_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO3")) {
    do3_feed = String("");
    *configItems[7] = "DO3: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do3_feed = topic.substring(0, topic.length() - 4);
      *configItems[7] = "DO3: " + do3_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO4")) {
    do4_feed = String("");
    *configItems[8] = "DO4: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do4_feed = topic.substring(0, topic.length() - 4);
      *configItems[8] = "DO4: " + do4_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO5")) {
    do5_feed = String("");
    *configItems[9] = "DO5: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do5_feed = topic.substring(0, topic.length() - 4);
      *configItems[9] = "DO5: " + do5_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO6")) {
    do6_feed = String("");
    *configItems[10] = "DO6: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do6_feed = topic.substring(0, topic.length() - 4);
      *configItems[10] = "DO6: " + do6_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO7")) {
    do7_feed = String("");
    *configItems[11] = "DO7: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do7_feed = topic.substring(0, topic.length() - 4);
      *configItems[11] = "DO7: " + do7_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO8")) {
    do8_feed = String("");
    *configItems[12] = "DO8: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do8_feed = topic.substring(0, topic.length() - 4);
      *configItems[12] = "DO8: " + do8_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO1")) {
    ao1_feed = String("");
    *configItems[13] = "AO1: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao1_feed = topic.substring(0, topic.length() - 4);
      *configItems[13] = "AO1: " + ao1_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO2")) {
    ao2_feed = String("");
    *configItems[14] = "AO2: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao2_feed = topic.substring(0, topic.length() - 4);
      *configItems[14] = "AO2: " + ao2_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO3")) {
    ao3_feed = String("");
    *configItems[15] = "AO3: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao3_feed = topic.substring(0, topic.length() - 4);
      *configItems[15] = "AO3: " + ao3_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO4")) {
    ao4_feed = String("");
    *configItems[16] = "AO4: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao4_feed = topic.substring(0, topic.length() - 4);
      *configItems[16] = "AO4: " + ao4_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO5")) {
    ao5_feed = String("");
    *configItems[17] = "AO5: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao5_feed = topic.substring(0, topic.length() - 4);
      *configItems[17] = "AO5: " + ao5_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO6")) {
    ao6_feed = String("");
    *configItems[18] = "AO6: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao6_feed = topic.substring(0, topic.length() - 4);
      *configItems[18] = "AO6: " + ao6_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO7")) {
    ao7_feed = String("");
    *configItems[19] = "AO7: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao7_feed = topic.substring(0, topic.length() - 4);
      *configItems[19] = "AO7: " + ao7_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO8")) {
    ao8_feed = String("");
    *configItems[20] = "AO8: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao8_feed = topic.substring(0, topic.length() - 4);
      *configItems[20] = "AO8: " + ao8_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MBR")) {
    mqttBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MUN")) {
    mqttUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MPW")) {
    mqttPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MPT")) {
    stringMqttPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMB")) {
    backupMqttBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMU")) {
    backupMqttUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMP")) {
    backupMqttPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMS")) {
    backupStringMqttPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FBR")) {
    ftpBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FPT")) {
    stringFtpPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FUN")) {
    ftpUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FPW")) {
    ftpPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FWD")) {
    ftpWorkingDirectory = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("ACC")) {
    optAccountID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("APP")) {
    optApplicationID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("SEC")) {
    optSecretID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("RSN")) {
    optRadioSN = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF1")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df1ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do1_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do1_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do1_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF2")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df2ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do2_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do2_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do2_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF3")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df3ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do3_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do3_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do3_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF4")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df4ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do4_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do4_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do4_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF5")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df5ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do5_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do5_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do5_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF6")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df6ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do6_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do6_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do6_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF7")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df7ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do7_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do7_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do7_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF8")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df8ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do8_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do8_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do8_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF1")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af1ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao1_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao1_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF2")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af2ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao2_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao2_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF3")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af3ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao3_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao3_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF4")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af4ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao4_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao4_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF5")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af5ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao5_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao5_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF6")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af6ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao6_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao6_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF7")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af7ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao7_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao7_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF8")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af8ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao8_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao8_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 2, topic.length()).equalsIgnoreCase("HB")) {
    heartbeatSubscriptionsString = topic.substring(0, topic.length() - 3);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FLT")) {
    aiFilterSize = topic.substring(0, topic.length() - 4).toInt();
  }

  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPA")) {
    tempCustomStaticIP = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPG")) {
    tempCustomGatewayIP = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPS")) {
    tempCustomSubnet = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPD")) {
    tempCustomDNS = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPL")) {
    tempLanTestServer = topic.substring(0, topic.length() - 4);
  }
}

void analyzeSDCardContents() {
  bool state = false;
  int rawCh = 0;
  char ch = 'n';
  String topic = String("");
  while (!state) {
    rawCh = myFile.read();
    if (rawCh == 59) {
      state = true;
    }
    else {
      ch = char(rawCh);
      topic += ch;
    }
  }

  Serial.println(topic);

  if (topic.indexOf('-') != -1) {
    serialNumber = topic;
    //*configItems[0] = serialNumber;
  }
  if (topic.indexOf(':') != -1) {
    stringMac = topic;
    //*configItems[1] = stringMac.substring(0, stringMac.length() - 1);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("GID")) {
    groupID = topic.substring(0, topic.length() - 4);
    *configItems[2] = "GID: " + groupID;
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("UID")) {
    unitID = topic.substring(0, topic.length() - 4);
    *configItems[3] = "UID: " + unitID;
    if (unitID.equalsIgnoreCase(MESSAGING_HOST_UNIT_ID)) {
      isHost = true;
    } else {
      isHost = false;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("ION")) {
    IONum = topic.substring(0, topic.length() - 4);
    *configItems[4] = "IO#: " + IONum;
    
    switch (IONum.toInt()) {
      case 1:
      case 2:
        rciTitle = String("RCI-200-") + String(RCI_MODEL_TYPE);
        break;

      case 3:
      case 4:
        rciTitle = String("RCI-400-") + String(RCI_MODEL_TYPE);
        break;
      
      case 5:
      case 6:
      case 7:
      case 8:
        rciTitle = String("RCI-800-") + String(RCI_MODEL_TYPE);
        break;

      default:
        rciTitle = String("RCI-000-") + String(RCI_MODEL_TYPE);
        break;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("UPT")) {
    updateTime = topic.substring(0, topic.length() - 4);
    *configItems[21] = "UPDATE: " + updateTime;
    checkForSubscribeInterval = updateTime.toInt();
    checkForPublishInterval = updateTime.toInt();
  }
  if (topic.substring(topic.length() - 2, topic.length()).equalsIgnoreCase("CN")) {
    consumerName = topic.substring(0, topic.length() - 3);
    *configItems[24] = "NAME: " + consumerName;
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI1")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[0] = true;
    } else {
      noHandshakeDigitalInputFeeds[0] = false;
      di1_feed = topic;
      di1_feedACK = di1_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI2")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[1] = true;
    } else {
      noHandshakeDigitalInputFeeds[1] = false;
      di2_feed = topic;
      di2_feedACK = di2_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI3")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[2] = true;
    } else {
      noHandshakeDigitalInputFeeds[2] = false;
      di3_feed = topic;
      di3_feedACK = di3_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI4")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[3] = true;
    } else {
      noHandshakeDigitalInputFeeds[3] = false;
      di4_feed = topic;
      di4_feedACK = di4_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI5")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[4] = true;
    } else {
      noHandshakeDigitalInputFeeds[4] = false;
      di5_feed = topic;
      di5_feedACK = di5_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI6")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[5] = true;
    } else {
      noHandshakeDigitalInputFeeds[5] = false;
      di6_feed = topic;
      di6_feedACK = di6_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI7")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[6] = true;
    } else {
      noHandshakeDigitalInputFeeds[6] = false;
      di7_feed = topic;
      di7_feedACK = di7_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DI8")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeDigitalInputFeeds[7] = true;
    } else {
      noHandshakeDigitalInputFeeds[7] = false;
      di8_feed = topic;
      di8_feedACK = di8_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI1")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[0] = true;
    } else {
      noHandshakeAnalogInputFeeds[0] = false;
      ai1_feed = topic;
      ai1_feedACK = ai1_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI2")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[1] = true;
    } else {
      noHandshakeAnalogInputFeeds[1] = false;
      ai2_feed = topic;
      ai2_feedACK = ai2_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI3")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[2] = true;
    } else {
      noHandshakeAnalogInputFeeds[2] = false;
      ai3_feed = topic;
      ai3_feedACK = ai3_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI4")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[3] = true;
    } else {
      noHandshakeAnalogInputFeeds[3] = false;
      ai4_feed = topic;
      ai4_feedACK = ai4_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI5")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[4] = true;
    } else {
      noHandshakeAnalogInputFeeds[4] = false;
      ai5_feed = topic;
      ai5_feedACK = ai5_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI6")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[5] = true;
    } else {
      noHandshakeAnalogInputFeeds[5] = false;
      ai6_feed = topic;
      ai6_feedACK = ai6_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI7")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[6] = true;
    } else {
      noHandshakeAnalogInputFeeds[6] = false;
      ai7_feed = topic;
      ai7_feedACK = ai7_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AI8")) {
    if (topic.substring(0, topic.length() - 4).equalsIgnoreCase("0")) {
      noHandshakeAnalogInputFeeds[7] = true;
    } else {
      noHandshakeAnalogInputFeeds[7] = false;
      ai8_feed = topic;
      ai8_feedACK = ai8_feed + "_ACK";
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO1")) {
    do1_feed = String("");
    *configItems[5] = "DO1: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do1_feed = topic.substring(0, topic.length() - 4);
      *configItems[5] = "DO1: " + do1_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO2")) {
    do2_feed = String("");
    *configItems[6] = "DO2: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do2_feed = topic.substring(0, topic.length() - 4);
      *configItems[6] = "DO2: " + do2_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO3")) {
    do3_feed = String("");
    *configItems[7] = "DO3: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do3_feed = topic.substring(0, topic.length() - 4);
      *configItems[7] = "DO3: " + do3_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO4")) {
    do4_feed = String("");
    *configItems[8] = "DO4: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do4_feed = topic.substring(0, topic.length() - 4);
      *configItems[8] = "DO4: " + do4_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO5")) {
    do5_feed = String("");
    *configItems[9] = "DO5: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do5_feed = topic.substring(0, topic.length() - 4);
      *configItems[9] = "DO5: " + do5_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO6")) {
    do6_feed = String("");
    *configItems[10] = "DO6: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do6_feed = topic.substring(0, topic.length() - 4);
      *configItems[10] = "DO6: " + do6_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO7")) {
    do7_feed = String("");
    *configItems[11] = "DO7: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do7_feed = topic.substring(0, topic.length() - 4);
      *configItems[11] = "DO7: " + do7_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DO8")) {
    do8_feed = String("");
    *configItems[12] = "DO8: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_DI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      do8_feed = topic.substring(0, topic.length() - 4);
      *configItems[12] = "DO8: " + do8_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO1")) {
    ao1_feed = String("");
    *configItems[13] = "AO1: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao1_feed = topic.substring(0, topic.length() - 4);
      *configItems[13] = "AO1: " + ao1_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO2")) {
    ao2_feed = String("");
    *configItems[14] = "AO2: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao2_feed = topic.substring(0, topic.length() - 4);
      *configItems[14] = "AO2: " + ao2_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO3")) {
    ao3_feed = String("");
    *configItems[15] = "AO3: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao3_feed = topic.substring(0, topic.length() - 4);
      *configItems[15] = "AO3: " + ao3_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO4")) {
    ao4_feed = String("");
    *configItems[16] = "AO4: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao4_feed = topic.substring(0, topic.length() - 4);
      *configItems[16] = "AO4: " + ao4_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO5")) {
    ao5_feed = String("");
    *configItems[17] = "AO5: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao5_feed = topic.substring(0, topic.length() - 4);
      *configItems[17] = "AO5: " + ao5_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO6")) {
    ao6_feed = String("");
    *configItems[18] = "AO6: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao6_feed = topic.substring(0, topic.length() - 4);
      *configItems[18] = "AO6: " + ao6_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO7")) {
    ao7_feed = String("");
    *configItems[19] = "AO7: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao7_feed = topic.substring(0, topic.length() - 4);
      *configItems[19] = "AO7: " + ao7_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AO8")) {
    ao8_feed = String("");
    *configItems[20] = "AO8: NONE";
    if (topic.substring(0, topic.length() - 4).indexOf("_AI0") < 0 && !topic.substring(0, topic.length() - 4).isEmpty()) {
      ao8_feed = topic.substring(0, topic.length() - 4);
      *configItems[20] = "AO8: " + ao8_feed;
      collectRemoteUnitIDs(topic.substring(topic.indexOf("_") + 1, topic.indexOf("_", topic.indexOf("_") + 1)));
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MBR")) {
    mqttBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MUN")) {
    mqttUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MPW")) {
    mqttPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("MPT")) {
    stringMqttPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMB")) {
    backupMqttBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMU")) {
    backupMqttUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMP")) {
    backupMqttPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("BMS")) {
    backupStringMqttPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FBR")) {
    ftpBroker = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FPT")) {
    stringFtpPort = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FUN")) {
    ftpUsername = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FPW")) {
    ftpPassword = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FWD")) {
    ftpWorkingDirectory = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("ACC")) {
    optAccountID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("APP")) {
    optApplicationID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("SEC")) {
    optSecretID = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("RSN")) {
    optRadioSN = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF1")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df1ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do1_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do1_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do1_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF2")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df2ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do2_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do2_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do2_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF3")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df3ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do3_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do3_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do3_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF4")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df4ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do4_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do4_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do4_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF5")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df5ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do5_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do5_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do5_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF6")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df6ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do6_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do6_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do6_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF7")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df7ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do7_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do7_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do7_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("DF8")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    df8ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("ON")) {
      do8_fail_default = 1;
    } else if (analyzedFailValue.equalsIgnoreCase("OFF")) {
      do8_fail_default = 0;
    } else if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      do8_fail_default = 2;
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF1")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af1ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao1_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao1_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF2")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af2ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao2_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao2_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF3")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af3ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao3_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao3_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF4")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af4ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao4_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao4_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF5")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af5ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao5_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao5_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF6")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af6ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao6_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao6_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF7")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af7ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao7_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao7_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("AF8")) {
    analyzedFailValue = topic.substring(0, topic.length() - 4);
    af8ReadValue = analyzedFailValue;
    if (analyzedFailValue.equalsIgnoreCase("LAST")) {
      ao8_fail_default = 30.0;
    } else if (analyzedFailValue.toDouble() != 0.0) {
      ao8_fail_default = analyzedFailValue.toDouble();
    }
  }
  if (topic.substring(topic.length() - 2, topic.length()).equalsIgnoreCase("HB")) {
    heartbeatSubscriptionsString = topic.substring(0, topic.length() - 3);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("FLT")) {
    aiFilterSize = topic.substring(0, topic.length() - 4).toInt();
  }

  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPA")) {
    tempCustomStaticIP = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPG")) {
    tempCustomGatewayIP = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPS")) {
    tempCustomSubnet = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPD")) {
    tempCustomDNS = topic.substring(0, topic.length() - 4);
  }
  if (topic.substring(topic.length() - 3, topic.length()).equalsIgnoreCase("IPL")) {
    tempLanTestServer = topic.substring(0, topic.length() - 4);
  }
}

void createHeartbeatSubscriptionArrays(String subscriptions) {
  subCount = 0;
  heartbeatCheckUnitID = String("");
  for (int i = 0; i < subscriptions.length(); i++) {
    if (subscriptions[i] == ',' && subCount < maxHeartbeatChecks) {
      *heartbeat_check_feeds[subCount] = groupID + "_" + heartbeatCheckUnitID + "_" + "HB";
      //heartbeatCheckPreviousMillis[subCount] = 1;
      //heartbeatCheckCurrentMillis[subCount] = 1;
      subCount++;
      heartbeatCheckUnitID = String("");
    } else {
      heartbeatCheckUnitID += subscriptions[i];
    }
  }
  if (heartbeatCheckUnitID.length() != 0 && subCount < maxHeartbeatChecks) {
    *heartbeat_check_feeds[subCount] = groupID + "_" + heartbeatCheckUnitID + "_" + "HB";
    //heartbeatCheckPreviousMillis[subCount] = 1;
    //heartbeatCheckCurrentMillis[subCount] = 1;
    subCount++;
    heartbeatCheckUnitID = String("");
  }
}

void checkHeartbeatSubscriptionArrays(String subscription) {
  for (int i = 0; i < subCount; i++) {
    String tempHeartbeatCheckFeed = *heartbeat_check_feeds[i];
    if (tempHeartbeatCheckFeed.substring(tempHeartbeatCheckFeed.indexOf("_") + 1, tempHeartbeatCheckFeed.indexOf("_", tempHeartbeatCheckFeed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
      if (heartbeatCheckAlreadySetFailDefaults[i]) {
        heartbeatCheckAlreadySetFailDefaults[i] = false;
        logExitFailEvent(subscription);
      }

      heartbeatCheckPreviousMillis[i] = millis();
    }
  }

  if (IONum.toInt() >= 1) {
    if (analogOutOneSuccess) {
      if (ao1_feed.substring(ao1_feed.indexOf("_") + 1, ao1_feed.indexOf("_", ao1_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao1CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do1_feed.substring(do1_feed.indexOf("_") + 1, do1_feed.indexOf("_", do1_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do1CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 2) {
    if (analogOutOneSuccess) {
      if (ao2_feed.substring(ao2_feed.indexOf("_") + 1, ao2_feed.indexOf("_", ao2_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao2CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do2_feed.substring(do2_feed.indexOf("_") + 1, do2_feed.indexOf("_", do2_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do2CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 3) {
    if (analogOutOneSuccess) {
      if (ao3_feed.substring(ao3_feed.indexOf("_") + 1, ao3_feed.indexOf("_", ao3_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao3CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do3_feed.substring(do3_feed.indexOf("_") + 1, do3_feed.indexOf("_", do3_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do3CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 4) {
    if (analogOutOneSuccess) {
      if (ao4_feed.substring(ao4_feed.indexOf("_") + 1, ao4_feed.indexOf("_", ao4_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao4CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do4_feed.substring(do4_feed.indexOf("_") + 1, do4_feed.indexOf("_", do4_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do4CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 5) {
    if (analogOutTwoSuccess) {
      if (ao5_feed.substring(ao5_feed.indexOf("_") + 1, ao5_feed.indexOf("_", ao5_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao5CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do5_feed.substring(do5_feed.indexOf("_") + 1, do5_feed.indexOf("_", do5_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do5CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 6) {
    if (analogOutTwoSuccess) {
      if (ao6_feed.substring(ao6_feed.indexOf("_") + 1, ao6_feed.indexOf("_", ao6_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao6CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do6_feed.substring(do6_feed.indexOf("_") + 1, do6_feed.indexOf("_", do6_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do6CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 7) {
    if (analogOutTwoSuccess) {
      if (ao7_feed.substring(ao7_feed.indexOf("_") + 1, ao7_feed.indexOf("_", ao7_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao7CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do7_feed.substring(do7_feed.indexOf("_") + 1, do7_feed.indexOf("_", do7_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do7CommFailTriggered = false;
      }
    }
  }

  if (IONum.toInt() >= 8) {
    if (analogOutTwoSuccess) {
      if (ao8_feed.substring(ao8_feed.indexOf("_") + 1, ao8_feed.indexOf("_", ao8_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        ao8CommFailTriggered = false;
      }
    }

    if (digitalOutputSuccess) {
      if (do8_feed.substring(do8_feed.indexOf("_") + 1, do8_feed.indexOf("_", do8_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        do8CommFailTriggered = false;
      }
    }
  }
}

void setGroupMemberLossOfCommunicationDefaults(String subscription) {
  //Serial.print("LOSS COMM: ");
  //Serial.println(subscription);

  if (IONum.toInt() >= 1) {
    if (analogOutOneSuccess) {
      if (ao1_feed.substring(ao1_feed.indexOf("_") + 1, ao1_feed.indexOf("_", ao1_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao1_fail_default != 30.0) {
          Wire.beginTransmission(0x1f);
          Wire.write(byte(0));
          Wire.write(byte(int(ao1_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao1_fail_default * 3276.75)));
          Wire.endTransmission();
          dac1Out1Recv = int16_t(ao1_fail_default * 3276.75 / 2.048);
          updateAO1(String(int(ao1_fail_default * 3276.75)));
        }
        ao1CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do1_feed.substring(do1_feed.indexOf("_") + 1, do1_feed.indexOf("_", do1_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do1_fail_default != 2) {
          pcfw1.digitalWrite(0, !bool(do1_fail_default));
          pcfw1Out1Recv = do1_fail_default;
          do1_value = String(do1_fail_default);
        }
        do1CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 2) {
    if (analogOutOneSuccess) {
      if (ao2_feed.substring(ao2_feed.indexOf("_") + 1, ao2_feed.indexOf("_", ao2_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao2_fail_default != 30.0) {
          Wire.beginTransmission(0x1f);
          Wire.write(byte(1));
          Wire.write(byte(int(ao2_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao2_fail_default * 3276.75)));
          Wire.endTransmission();
          dac1Out2Recv = int16_t(ao2_fail_default * 3276.75 / 2.048);
          updateAO2(String(int(ao2_fail_default * 3276.75)));
        }
        ao2CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do2_feed.substring(do2_feed.indexOf("_") + 1, do2_feed.indexOf("_", do2_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do2_fail_default != 2) {
          pcfw1.digitalWrite(1, !bool(do2_fail_default));
          pcfw1Out2Recv = do2_fail_default;
          do2_value = String(do2_fail_default);
        }
        do2CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 3) {
    if (analogOutOneSuccess) {
      if (ao3_feed.substring(ao3_feed.indexOf("_") + 1, ao3_feed.indexOf("_", ao3_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao3_fail_default != 30.0) {
          Wire.beginTransmission(0x1f);
          Wire.write(byte(2));
          Wire.write(byte(int(ao3_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao3_fail_default * 3276.75)));
          Wire.endTransmission();
          dac1Out3Recv = int16_t(ao3_fail_default * 3276.75 / 2.048);
          updateAO3(String(int(ao3_fail_default * 3276.75)));
        }
        ao3CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do3_feed.substring(do3_feed.indexOf("_") + 1, do3_feed.indexOf("_", do3_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do3_fail_default != 2) {
          pcfw1.digitalWrite(2, !bool(do3_fail_default));
          pcfw1Out3Recv = do3_fail_default;
          do3_value = String(do3_fail_default);
        }
        do3CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 4) {
    if (analogOutOneSuccess) {
      if (ao4_feed.substring(ao4_feed.indexOf("_") + 1, ao4_feed.indexOf("_", ao4_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao4_fail_default != 30.0) {
          Wire.beginTransmission(0x1f);
          Wire.write(byte(3));
          Wire.write(byte(int(ao4_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao4_fail_default * 3276.75)));
          Wire.endTransmission();
          dac1Out4Recv = int16_t(ao4_fail_default * 3276.75 / 2.048);
          updateAO4(String(int(ao4_fail_default * 3276.75)));
        }
        ao4CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do4_feed.substring(do4_feed.indexOf("_") + 1, do4_feed.indexOf("_", do4_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do4_fail_default != 2) {
          pcfw1.digitalWrite(3, !bool(do4_fail_default));
          pcfw1Out4Recv = do4_fail_default;
          do4_value = String(do4_fail_default);
        }
        do4CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 5) {
    if (analogOutTwoSuccess) {
      if (ao5_feed.substring(ao5_feed.indexOf("_") + 1, ao5_feed.indexOf("_", ao5_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao5_fail_default != 30.0) {
          Wire.beginTransmission(0x1c);
          Wire.write(byte(0));
          Wire.write(byte(int(ao5_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao5_fail_default * 3276.75)));
          Wire.endTransmission();
          dac2Out1Recv = int16_t(ao5_fail_default * 3276.75 / 2.048);
          updateAO5(String(int(ao5_fail_default * 3276.75)));
        }
        ao5CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do5_feed.substring(do5_feed.indexOf("_") + 1, do5_feed.indexOf("_", do5_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do5_fail_default != 2) {
          pcfw1.digitalWrite(4, !bool(do5_fail_default));
          pcfw1Out5Recv = do5_fail_default;
          do5_value = String(do5_fail_default);
        }
        do5CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 6) {
    if (analogOutTwoSuccess) {
      if (ao6_feed.substring(ao6_feed.indexOf("_") + 1, ao6_feed.indexOf("_", ao6_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao6_fail_default != 30.0) {
          Wire.beginTransmission(0x1c);
          Wire.write(byte(1));
          Wire.write(byte(int(ao6_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao6_fail_default * 3276.75)));
          Wire.endTransmission();
          dac2Out2Recv = int16_t(ao6_fail_default * 3276.75 / 2.048);
          updateAO6(String(int(ao6_fail_default * 3276.75)));
        }
        ao6CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do6_feed.substring(do6_feed.indexOf("_") + 1, do6_feed.indexOf("_", do6_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do6_fail_default != 2) {
          pcfw1.digitalWrite(5, !bool(do6_fail_default));
          pcfw1Out6Recv = do6_fail_default;
          do6_value = String(do6_fail_default);
        }
        do6CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 7) {
    if (analogOutTwoSuccess) {
      if (ao7_feed.substring(ao7_feed.indexOf("_") + 1, ao7_feed.indexOf("_", ao7_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao7_fail_default != 30.0) {
          Wire.beginTransmission(0x1c);
          Wire.write(byte(2));
          Wire.write(byte(int(ao7_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao7_fail_default * 3276.75)));
          Wire.endTransmission();
          dac2Out3Recv = int16_t(ao7_fail_default * 3276.75 / 2.048);
          updateAO7(String(int(ao7_fail_default * 3276.75)));
        }
        ao7CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do7_feed.substring(do7_feed.indexOf("_") + 1, do7_feed.indexOf("_", do7_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do7_fail_default != 2) {
          pcfw1.digitalWrite(6, !bool(do7_fail_default));
          pcfw1Out7Recv = do7_fail_default;
          do7_value = String(do7_fail_default);
        }
        do7CommFailTriggered = true;
      }
    }
  }

  if (IONum.toInt() >= 8) {
    if (analogOutTwoSuccess) {
      if (ao8_feed.substring(ao8_feed.indexOf("_") + 1, ao8_feed.indexOf("_", ao8_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (ao8_fail_default != 30.0) {
          Wire.beginTransmission(0x1c);
          Wire.write(byte(3));
          Wire.write(byte(int(ao8_fail_default * 3276.75) >> 8));
          Wire.write(byte(int(ao8_fail_default * 3276.75)));
          Wire.endTransmission();
          dac2Out4Recv = int16_t(ao8_fail_default * 3276.75 / 2.048);
          updateAO8(String(int(ao8_fail_default * 3276.75)));
        }
        ao8CommFailTriggered = true;
      }
    }

    if (digitalOutputSuccess) {
      if (do8_feed.substring(do8_feed.indexOf("_") + 1, do8_feed.indexOf("_", do8_feed.indexOf("_") + 1)).equalsIgnoreCase(subscription)) {
        if (do8_fail_default != 2) {
          pcfw1.digitalWrite(7, !bool(do8_fail_default));
          pcfw1Out8Recv = do8_fail_default;
          do8_value = String(do8_fail_default);
        }
        do8CommFailTriggered = true;
      }
    }
  }
}

void collectRemoteUnitIDs(String remoteUnitID) {
  int intRemoteUnitID = remoteUnitID.toInt();
  for (int i = 0; i < numberOfRemoteUnits; i++) {
    if (connectedRemoteUnitIDs[i] == intRemoteUnitID) {
      return;
    }
  }
  connectedRemoteUnitIDs[numberOfRemoteUnits] = intRemoteUnitID;
  numberOfRemoteUnits++;
}

void monitorCommFailState() {
  for (int i = 0; i < subCount; i++) {
    heartbeatCheckCurrentMillis[i] = millis();
    if ((heartbeatCheckCurrentMillis[i] - heartbeatCheckPreviousMillis[i] >= heartbeatCheckInterval) && (!heartbeatCheckAlreadySetFailDefaults[i])) {
      String tempHeartbeatCheckFeed = *heartbeat_check_feeds[i];
      setGroupMemberLossOfCommunicationDefaults(tempHeartbeatCheckFeed.substring(tempHeartbeatCheckFeed.indexOf("_") + 1, tempHeartbeatCheckFeed.indexOf("_", tempHeartbeatCheckFeed.indexOf("_") + 1)));
      heartbeatCheckAlreadySetFailDefaults[i] = true;

      logEnterFailEvent(tempHeartbeatCheckFeed.substring(tempHeartbeatCheckFeed.indexOf("_") + 1, tempHeartbeatCheckFeed.indexOf("_", tempHeartbeatCheckFeed.indexOf("_") + 1)));
    }
  }

  heartbeatCommFail = false;
  for (int i = 0; i < subCount; i++) {
    if (heartbeatCheckAlreadySetFailDefaults[i]) {
      heartbeatCommFail = true;
      break;
    }
  }

  if (!commFailToggledOnce) {
    heartbeatCommFail = true;
  }

  if (digitalDebugSuccess) {
    pcfw2.digitalWrite(0, heartbeatCommFail);
  }
}