#include "M5StackMQTTFTP.h"

bool newDI1Available() {
    return pcfr0Prev != int(pcfr.digitalRead(0));
}

bool newDI2Available() {
    return pcfr1Prev != int(pcfr.digitalRead(1));
}

bool newDI3Available() {
    return pcfr2Prev != int(pcfr.digitalRead(2));
}

bool newDI4Available() {
    return pcfr3Prev != int(pcfr.digitalRead(3));
}

bool newDI5Available() {
    return pcfr4Prev != int(pcfr.digitalRead(4));
}

bool newDI6Available() {
    return pcfr5Prev != int(pcfr.digitalRead(5));
}

bool newDI7Available() {
    return pcfr6Prev != int(pcfr.digitalRead(6));
}

bool newDI8Available() {
    return pcfr7Prev != int(pcfr.digitalRead(7));
}


bool newDO1Available(String doUpdateValue) {
    return !do1_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO2Available(String doUpdateValue) {
    return !do2_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO3Available(String doUpdateValue) {
    return !do3_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO4Available(String doUpdateValue) {
    return !do4_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO5Available(String doUpdateValue) {
    return !do5_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO6Available(String doUpdateValue) {
    return !do6_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO7Available(String doUpdateValue) {
    return !do7_value.equalsIgnoreCase(doUpdateValue);
}

bool newDO8Available(String doUpdateValue) {
    return !do8_value.equalsIgnoreCase(doUpdateValue);
}


bool newAI1Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai1Filter[i] = ai1Filter[i + 1];
        aiFilterSum += ai1Filter[i];
    }
    ai1Filter[aiFilterSize - 1] = ads1115.readADC_SingleEnded(0);
    aiFilterSum += ai1Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc0Prev + 200) < aiFilterSum || (adc0Prev - 200) > aiFilterSum;
}

bool newAI2Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai2Filter[i] = ai2Filter[i + 1];
        aiFilterSum += ai2Filter[i];
    }
    ai2Filter[aiFilterSize - 1] = ads1115.readADC_SingleEnded(1);
    aiFilterSum += ai2Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;
    
    return (adc1Prev + 200) < aiFilterSum || (adc1Prev - 200) > aiFilterSum;
}

bool newAI3Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai3Filter[i] = ai3Filter[i + 1];
        aiFilterSum += ai3Filter[i];
    }
    ai3Filter[aiFilterSize - 1] = ads1115.readADC_SingleEnded(2);
    aiFilterSum += ai3Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc2Prev + 200) < aiFilterSum || (adc2Prev - 200) > aiFilterSum;
}

bool newAI4Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai4Filter[i] = ai4Filter[i + 1];
        aiFilterSum += ai4Filter[i];
    }
    ai4Filter[aiFilterSize - 1] = ads1115.readADC_SingleEnded(3);
    aiFilterSum += ai4Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc3Prev + 200) < aiFilterSum || (adc3Prev - 200) > aiFilterSum;
}

bool newAI5Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai5Filter[i] = ai5Filter[i + 1];
        aiFilterSum += ai5Filter[i];
    }
    ai5Filter[aiFilterSize - 1] = ads1115second.readADC_SingleEnded(0);
    aiFilterSum += ai5Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc0secondPrev + 200) < aiFilterSum || (adc0secondPrev - 200) > aiFilterSum;
}

bool newAI6Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai6Filter[i] = ai6Filter[i + 1];
        aiFilterSum += ai6Filter[i];
    }
    ai6Filter[aiFilterSize - 1] = ads1115second.readADC_SingleEnded(1);
    aiFilterSum += ai6Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc1secondPrev + 200) < aiFilterSum || (adc1secondPrev - 200) > aiFilterSum;
}

bool newAI7Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai7Filter[i] = ai7Filter[i + 1];
        aiFilterSum += ai7Filter[i];
    }
    ai7Filter[aiFilterSize - 1] = ads1115second.readADC_SingleEnded(2);
    aiFilterSum += ai7Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc2secondPrev + 200) < aiFilterSum || (adc2secondPrev - 200) > aiFilterSum;
}

bool newAI8Available() {
    long aiFilterSum = 0;

    for (int i = 0; i < aiFilterSize - 1; i++) {
        ai8Filter[i] = ai8Filter[i + 1];
        aiFilterSum += ai8Filter[i];
    }
    ai8Filter[aiFilterSize - 1] = ads1115second.readADC_SingleEnded(3);
    aiFilterSum += ai8Filter[aiFilterSize - 1];
    aiFilterSum /= aiFilterSize;

    return (adc3secondPrev + 200) < aiFilterSum || (adc3secondPrev - 200) > aiFilterSum;
}


bool newAO1Available(String aoUpdateValue) {
    return !ao1_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO2Available(String aoUpdateValue) {
    return !ao2_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO3Available(String aoUpdateValue) {
    return !ao3_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO4Available(String aoUpdateValue) {
    return !ao4_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO5Available(String aoUpdateValue) {
    return !ao5_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO6Available(String aoUpdateValue) {
    return !ao6_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO7Available(String aoUpdateValue) {
    return !ao7_value.equalsIgnoreCase(aoUpdateValue);
}

bool newAO8Available(String aoUpdateValue) {
    return !ao8_value.equalsIgnoreCase(aoUpdateValue);
}


void updateDI1() {
    pcfr0Prev = int(pcfr.digitalRead(0));
    di1_value = String(pcfr0Prev);
    logSingleIOEvent("DI1", di1_value);
}

void updateDI2() {
    pcfr1Prev = int(pcfr.digitalRead(1));
    di2_value = String(pcfr1Prev);
    logSingleIOEvent("DI2", di2_value);
}

void updateDI3() {
    pcfr2Prev = int(pcfr.digitalRead(2));
    di3_value = String(pcfr2Prev);
    logSingleIOEvent("DI3", di3_value);
}

void updateDI4() {
    pcfr3Prev = int(pcfr.digitalRead(3));
    di4_value = String(pcfr3Prev);
    logSingleIOEvent("DI4", di4_value);
}

void updateDI5() {
    pcfr4Prev = int(pcfr.digitalRead(4));
    di5_value = String(pcfr4Prev);
    logSingleIOEvent("DI5", di5_value);
}

void updateDI6() {
    pcfr5Prev = int(pcfr.digitalRead(5));
    di6_value = String(pcfr5Prev);
    logSingleIOEvent("DI6", di6_value);
}

void updateDI7() {
    pcfr6Prev = int(pcfr.digitalRead(6));
    di7_value = String(pcfr6Prev);
    logSingleIOEvent("DI7", di7_value);
}

void updateDI8() {
    pcfr7Prev = int(pcfr.digitalRead(7));
    di8_value = String(pcfr7Prev);
    logSingleIOEvent("DI8", di8_value);
}


void updateDO1(String doUpdateValue) {
    do1_value = doUpdateValue;
    logSingleIOEvent("DO1", do1_value);
}

void updateDO2(String doUpdateValue) {
    do2_value = doUpdateValue;
    logSingleIOEvent("DO2", do2_value);
}

void updateDO3(String doUpdateValue) {
    do3_value = doUpdateValue;
    logSingleIOEvent("DO3", do3_value);
}

void updateDO4(String doUpdateValue) {
    do4_value = doUpdateValue;
    logSingleIOEvent("DO4", do4_value);
}

void updateDO5(String doUpdateValue) {
    do5_value = doUpdateValue;
    logSingleIOEvent("DO5", do5_value);
}

void updateDO6(String doUpdateValue) {
    do6_value = doUpdateValue;
    logSingleIOEvent("DO6", do6_value);
}

void updateDO7(String doUpdateValue) {
    do7_value = doUpdateValue;
    logSingleIOEvent("DO7", do7_value);
}

void updateDO8(String doUpdateValue) {
    do8_value = doUpdateValue;
    logSingleIOEvent("DO8", do8_value);
}


void updateAI1() {
    adc0 = ads1115.readADC_SingleEnded(0);
    adc0Prev = adc0;
    ai1_value = String(adc0);
    if (ai1_value.toInt() < 0) {
        ai1_value = "0";
    }
    logSingleIOEvent("AI1", String(ai1_value.toFloat() / 1600.00, 2));
}

void updateAI2() {
    adc1 = ads1115.readADC_SingleEnded(1);
    adc1Prev = adc1;
    ai2_value = String(adc1);
    if (ai2_value.toInt() < 0) {
        ai2_value = "0";
    }
    logSingleIOEvent("AI2", String(ai2_value.toFloat() / 1600.00, 2));
}

void updateAI3() {
    adc2 = ads1115.readADC_SingleEnded(2);
    adc2Prev = adc2;
    ai3_value = String(adc2);
    if (ai3_value.toInt() < 0) {
        ai3_value = "0";
    }
    logSingleIOEvent("AI3", String(ai3_value.toFloat() / 1600.00, 2));
}

void updateAI4() {
    adc3 = ads1115.readADC_SingleEnded(3);
    adc3Prev = adc3;
    ai4_value = String(adc3);
    if (ai4_value.toInt() < 0) {
        ai4_value = "0";
    }
    logSingleIOEvent("AI4", String(ai4_value.toFloat() / 1600.00, 2));
}

void updateAI5() {
    adc0second = ads1115second.readADC_SingleEnded(0);
    adc0secondPrev = adc0second;
    ai5_value = String(adc0second);
    if (ai5_value.toInt() < 0) {
        ai5_value = "0";
    }
    logSingleIOEvent("AI5", String(ai5_value.toFloat() / 1600.00, 2));
}

void updateAI6() {
    adc1second = ads1115second.readADC_SingleEnded(1);
    adc1secondPrev = adc1second;
    ai6_value = String(adc1second);
    if (ai6_value.toInt() < 0) {
        ai6_value = "0";
    }
    logSingleIOEvent("AI6", String(ai6_value.toFloat() / 1600.00, 2));
}

void updateAI7() {
    adc2second = ads1115second.readADC_SingleEnded(2);
    adc2secondPrev = adc2second;
    ai7_value = String(adc2second);
    if (ai7_value.toInt() < 0) {
        ai7_value = "0";
    }
    logSingleIOEvent("AI7", String(ai7_value.toFloat() / 1600.00, 2));
}

void updateAI8() {
    adc3second = ads1115second.readADC_SingleEnded(3);
    adc3secondPrev = adc3second;
    ai8_value = String(adc3second);
    if (ai8_value.toInt() < 0) {
        ai8_value = "0";
    }
    logSingleIOEvent("AI8", String(ai8_value.toFloat() / 1600.00, 2));
}


void updateAO1(String aoUpdateValue) {
    ao1_value = aoUpdateValue;
    logSingleIOEvent("AO1", String(ao1_value.toFloat() / 3276.75, 2));
}

void updateAO2(String aoUpdateValue) {
    ao2_value = aoUpdateValue;
    logSingleIOEvent("AO2", String(ao2_value.toFloat() / 3276.75, 2));
}

void updateAO3(String aoUpdateValue) {
    ao3_value = aoUpdateValue;
    logSingleIOEvent("AO3", String(ao3_value.toFloat() / 3276.75, 2));
}

void updateAO4(String aoUpdateValue) {
    ao4_value = aoUpdateValue;
    logSingleIOEvent("AO4", String(ao4_value.toFloat() / 3276.75, 2));
}

void updateAO5(String aoUpdateValue) {
    ao5_value = aoUpdateValue;
    logSingleIOEvent("AO5", String(ao5_value.toFloat() / 3276.75, 2));
}

void updateAO6(String aoUpdateValue) {
    ao6_value = aoUpdateValue;
    logSingleIOEvent("AO6", String(ao6_value.toFloat() / 3276.75, 2));
}

void updateAO7(String aoUpdateValue) {
    ao7_value = aoUpdateValue;
    logSingleIOEvent("AO7", String(ao7_value.toFloat() / 3276.75, 2));
}

void updateAO8(String aoUpdateValue) {
    ao8_value = aoUpdateValue;
    logSingleIOEvent("AO8", String(ao8_value.toFloat() / 3276.75, 2));
}