#pragma once
#include "../enum/DeviceType.h"
#include "../device/BluetoothSpeakerAdapter.h"
#include "../device/HeadphonesAdapter.h"
#include "../device/IAudioOutputDevice.h"
#include "../device/WiredSpeakerAdapter.h"
#include "../externals/BluetoothSpeakerAPI.h"
#include "../externals/WiredSpeakerAPI.h"
#include "../externals/HeadPhonesAPI.h"

class DeviceFactory{
    public:
    static IAudioOutputDevice *createDevice(DeviceType type){
        if(type==DeviceType::BLUETOOTH){
            return new BluetoothSpeakerAdapter(new BluetoothSpeakerAPI());
        }
        else if(type==DeviceType::WIRED){
            return new WiredSpeakerAdapter(new WiredSpeakerAPI());
        }
        else return new HeadphonesAdapter(new HeadphonesAPI());
    }
};