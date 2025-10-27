#pragma once
#include<bits/stdc++.h>
#include "../models/Playlist.h"
#include "../models/song.h"

using namespace std;

//singleton class
class PlaylistManager{
    private:
    static PlaylistManager* instance;
    map<string,Playlist*>playlists;

    PlaylistManager(){};
    public:

    static PlaylistManager *getInstance(){
        if(instance==nullptr){
            instance=new PlaylistManager();
        }

        return instance;
    }

    void createPlaylist(string name){
        if(playlists.count(name)){
            throw runtime_error("Playlist" + name + "already exist");
        }
        playlists[name]=new Playlist(name);
    }

    void addSongToPlaylist(string playlistname, Song *song){
        if(!playlists.count(playlistname)){
            throw runtime_error("Playlist" + playlistname + "does not exist");
        }
        playlists[playlistname]->addSongToPlaylist(song);
    }

    Playlist *getPlaylist(string playlistname){
        if (!playlists.count(playlistname)) {
            throw runtime_error("Playlist \"" + playlistname + "\" not found.");
        }
        return playlists[playlistname];
    }
};

PlaylistManager *PlaylistManager::instance=nullptr;