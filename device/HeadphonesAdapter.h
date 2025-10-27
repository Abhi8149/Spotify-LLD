#pragma once
#include "./IAudioOutputDevice.h"
#include "../externals/HeadPhonesAPI.h"

class HeadphonesAdapter:public IAudioOutputDevice{
  private:
  HeadphonesAPI *headphoneAPI;
  public:
  HeadphonesAdapter(HeadphonesAPI *api){
    headphoneAPI=api;
  }
  void playAudio(Song *song) override{
    string payload=song->getSongName()+ "by"+ song->getSongArtist();
    headphoneAPI->playSoundViaJack(payload);
  }
};