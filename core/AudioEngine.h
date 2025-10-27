#pragma once
#include "../models/song.h"
#include "../device/IAudioOutputDevice.h"

class AudioEngine{
    private:
    Song *currsong;
    bool isSongPaused;

    public:
    AudioEngine(){
        currsong=nullptr;
        isSongPaused=false;
    }

    string getSongTitle(){
        if(currsong==nullptr){
            return "";
        }

        return currsong->getSongName();
    }

    bool isPaused(){
        return isSongPaused;
    }

    void Play(IAudioOutputDevice *device, Song *song){
        if(song==nullptr){
            throw runtime_error("Cannot play null song");
        }

        //if song is paused then resume it
        if(isSongPaused && song==currsong){
            isSongPaused=false;
             cout << "Resuming song: " << song->getSongName() << "\n";
            device->playAudio(song);
            return;
        }

        currsong=song;
        isSongPaused=false;
        cout << "Playing song: " << song->getSongName() << "\n";
        device->playAudio(song);
        return;
    }

    void pause(){
        if(currsong==nullptr){
            throw runtime_error("No song is playing right now");
            return;
        }

        if(isSongPaused){
            cout<<"Song is already paused";
            return;
        }

        isSongPaused=true;
        cout<<"Song is paused-" <<currsong->getSongName()<<"\n";
        return;
    }
};