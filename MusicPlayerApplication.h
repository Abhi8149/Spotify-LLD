#pragma once
#include <bits/stdc++.h>
#include "./models/song.h"
#include "./managers/PlaylistManager.h"
#include "./MusicPlayerFacade.h"

using namespace std;

class MusicPlayerApplication{
    private:
    static MusicPlayerApplication *instance;
    vector<Song*>songLib;
    MusicPlayerApplication(){}

    public:
    static MusicPlayerApplication *getInstance(){
        if(instance == nullptr){
            instance = new MusicPlayerApplication();
        }

        return instance;
    }

    void createSongInLibrary(const string&songname, const string& artistname, const string& path){
        Song *newsong=new Song(songname,artistname,path);
        songLib.push_back(newsong);
    }

    Song *findSongByTitle(const string& title){
        for(Song *s: songLib){
            if(s->getSongName()==title){
                return s;
            }
        }

        return nullptr;
    }

    void createPlaylist(const string& playlistname){
        PlaylistManager::getInstance()->createPlaylist(playlistname);
    }

    void addSongToPlaylist(const string&playlistname,  const string& songtitle){
        Song *song=findSongByTitle(songtitle);
        if(!song){
            throw runtime_error("No song with this title name exist");
        }
        PlaylistManager::getInstance()->addSongToPlaylist(playlistname,song);
    }

    void connectAudioDevice(DeviceType type){
        MusicPlayerFacade::getInstance()->connectDevice(type);
    }

    void selectPlayingStrategy(PlayStrategyType type){
        MusicPlayerFacade::getInstance()->setStrategy(type);
    }

    void loadPlaylist(const string& playlistname){
        MusicPlayerFacade::getInstance()->loadPlaylist(playlistname);
    }

    void PlaySingleSong(const string& name){
        Song *song=findSongByTitle(name);
        if(song==nullptr){
            throw runtime_error("No song with this title");
        }

        MusicPlayerFacade::getInstance()->PlaySong(song);
    }

    void PauseCurrentSong(const string &name){
        Song *song=findSongByTitle(name);
        if(song==nullptr){
            throw runtime_error("No song with this title");
        }

        MusicPlayerFacade::getInstance()->pause(song);     
    }

    void PlayAllTracksInPlaylist(){
        MusicPlayerFacade::getInstance()->PlayAllTracks();
    }

    void PlayPreviouseTrackInPlaylist(){
        MusicPlayerFacade::getInstance()->PlayPreviousTrack();
    }

    void queueSongNext(const string &name){
        Song *song=findSongByTitle(name);
        if(song==nullptr){
            throw runtime_error("No song with this name");
        }
        
        MusicPlayerFacade::getInstance()->enquesSong(song);
    }
};

MusicPlayerApplication *MusicPlayerApplication::instance=nullptr;