#pragma once
#include "./models/Playlist.h"
#include "./strategy/PlayStrategy.h"
#include "./core/AudioEngine.h"
#include "./enum/DeviceType.h"
#include "./managers/DeviceManager.h"
#include "./enum/PlayStrategyType.h"
#include "./managers/StrategyManager.h"
#include "./managers/PlaylistManager.h"

class MusicPlayerFacade{
    private:
    static MusicPlayerFacade *instance;
    Playlist *loadedPlaylist;
    PlayStrategy *playingStrategy;
    AudioEngine *audioEngine;

    public:

    static MusicPlayerFacade *getInstance(){
        if(instance==nullptr){
            instance=new MusicPlayerFacade();
        }

        return instance;
    }
    MusicPlayerFacade(){
        loadedPlaylist=nullptr;
        playingStrategy=nullptr;
        audioEngine=new AudioEngine();
    }
   void connectDevice(DeviceType deviceType) {
        DeviceManager::getInstance()->connect(deviceType);
    }

    void setStrategy(PlayStrategyType playstrategy){
        playingStrategy=StrategyManager::getInstance()->getStrategy(playstrategy);
    }

    void loadPlaylist(string name){
         loadedPlaylist=PlaylistManager::getInstance()->getPlaylist(name);
         if(playingStrategy==nullptr){
            throw runtime_error("No playing strategy set yet");
         }
         playingStrategy->SetPlaylist(loadedPlaylist);
    }
    
    void PlaySong(Song *song){
        if(!DeviceManager::getInstance()->hasOutputDevice()){
            throw runtime_error("No device to play song");
        }

        IAudioOutputDevice *device=DeviceManager::getInstance()->getCurrentDevice();
        audioEngine->Play(device,song);
    }

    void pause(Song *song){
        if(audioEngine->getSongTitle()!=song->getSongName()){
            throw runtime_error("Cannot pause \"" + song->getSongName() + "\"; not currently playing.");
        }

        audioEngine->pause();
    }

    void PlayAllTracks(){
        if(!loadedPlaylist){
            throw runtime_error("No playlist loaded");
        }

        while(playingStrategy->hasNext()){
            Song *nextsong=playingStrategy->next();
            IAudioOutputDevice *device=DeviceManager::getInstance()->getCurrentDevice();
            audioEngine->Play(device,nextsong);
        }

        cout << "Completed playlist: " << loadedPlaylist->getPlaylisttName() << "\n";
    }

    void PlayNextTrack(){
        if(!loadedPlaylist){
            throw runtime_error("No playlist loaded");
        }

        if(playingStrategy->hasNext()){
            Song *nextsong=playingStrategy->next();
            IAudioOutputDevice *device=DeviceManager::getInstance()->getCurrentDevice();
            audioEngine->Play(device,nextsong);
        }

        cout<<"Playing next song of:"<<loadedPlaylist->getPlaylisttName()<<"\n";
    }

    void PlayPreviousTrack(){
        if(!loadedPlaylist){
            throw runtime_error("No playlist loaded");
        }

        if(playingStrategy->hasPrevious()){
            Song *nextsong=playingStrategy->previous();
            IAudioOutputDevice *device=DeviceManager::getInstance()->getCurrentDevice();
            audioEngine->Play(device,nextsong);
        }

        cout<<"Playing next song of:"<<loadedPlaylist->getPlaylisttName()<<"\n";
    }
    
    void enquesSong(Song *song){
        playingStrategy->addToNext(song);
        return;
    }
};

MusicPlayerFacade *MusicPlayerFacade::instance=nullptr;