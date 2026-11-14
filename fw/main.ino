#include <Arduino.h>
#include "mesh.hpp"
#include "perifeal.hpp"
#include <EEPROM.h>

// Utility functions to initialize the lora interaface

void LoRaMeshSetup(char* MeshName, int MeshID, int DeviceID, int* DevicesList, int MeshPwd) {
    LoRaWANMesh mesh;
    mesh.MeshInitialize(MeshName, MeshID, DeviceID, DevicesList, MeshPwd);
    mesh.MeshConnect();
}

void LoRaMeshSend(char* data, int dataSize, int targetDeviceID) {
    LoRaWANMesh mesh;
    mesh.MeshSend(data, dataSize, targetDeviceID);
}

void LoRaMeshReceive() {
    LoRaWANMesh mesh;
    mesh.MeshIdleReceive();
}

void LoRaMeshGet(char* objname) {
    LoRaWANMesh mesh;
    mesh.MeshGet(objname);
}

// solenoid control functions

void SolenoidOpen(int solenoidPin, int solenoidState) {
    if (EEPROM.read(solenoidState) == 0) {
        digitalWrite(solenoidPin, HIGH);
        EEPROM.write(solenoidState, 1);
    }
    else{
        return 1;
    }
}

void SolenoidClose(int solenoidPin, int solenoidState) {
    if (EEPROM.read(solenoidState) == 1) {
        digitalWrite(solenoidPin, LOW);
        EEPROM.write(solenoidState, 0);
    }
    else{
        return 1;
    }
}



