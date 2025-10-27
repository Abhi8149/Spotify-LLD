#pragma once
#include "./IAudioOutputDevice.h"
#include "../externals/WiredSpeakerAPI.h"

class WiredSpeakerAdapter:public IAudioOutputDevice{
  private:
  WiredSpeakerAPI *WiredAPI;
  public:
  WiredSpeakerAdapter(WiredSpeakerAPI *api){
    WiredAPI=api;
  }
  void playAudio(Song *song) override{
    string payload=song->getSongName()+ "by"+ song->getSongArtist();
    WiredAPI->playSoundViaCable(payload);
  }
};