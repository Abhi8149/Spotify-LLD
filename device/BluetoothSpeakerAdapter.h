#pragma once
#include "./IAudioOutputDevice.h"
#include "../externals/BluetoothSpeakerAPI.h"

class BluetoothSpeakerAdapter:public IAudioOutputDevice{
  private:
  BluetoothSpeakerAPI *BluetoothAPI;
  public:
  BluetoothSpeakerAdapter(BluetoothSpeakerAPI *api){
    BluetoothAPI=api;
  }
  void playAudio(Song *song) override{
    string payload=song->getSongName()+ "by"+ song->getSongArtist();
    BluetoothAPI->playSoundViaBluetooth(payload);
  }
};