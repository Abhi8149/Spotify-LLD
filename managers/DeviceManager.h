#pragma once
#include<bits/stdc++.h>
#include "../enum/DeviceType.h"
#include "../device/IAudioOutputDevice.h"
#include "../factory/DeviceFactory.h"
using namespace std;

class DeviceManager{
  private:
  IAudioOutputDevice *currOutputDevice;
  static DeviceManager *instance;

  DeviceManager(){
    currOutputDevice=nullptr;
  }

  public:
  static DeviceManager *getInstance(){
    if(instance==nullptr){
        instance=new DeviceManager();
    }
    return instance;
  }

  void connect(DeviceType type){
     if(currOutputDevice){
         delete currOutputDevice;
     }

     currOutputDevice=DeviceFactory::createDevice(type);

     switch (type)
     {
     case DeviceType::BLUETOOTH:
        cout<<"Bluetooth device is connected";
        break;
     case DeviceType::WIRED:
        cout<<"Wired speakers are connected";
        break;
     case DeviceType::HEADPHONES:
        cout<<"Headphone is connected";
        break;
     
     default:
     cout<<"Not a valid device type";
        break;
     }
  }

  IAudioOutputDevice* getCurrentDevice(){
    if(!currOutputDevice){
        throw runtime_error("No device is connected");
    }
    return currOutputDevice;
  }

  bool hasOutputDevice(){
    return currOutputDevice!=nullptr;
  }
};

DeviceManager *DeviceManager::instance=nullptr;