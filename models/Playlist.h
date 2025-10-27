#pragma once
#include<bits/stdc++.h>
#include "song.h"

using namespace std;

 class Playlist{
    private:
    string PlyalistName;
    vector<Song*>songslist;

    public:
    Playlist(string n){
        PlyalistName=n;
    }

    string getPlaylisttName(){
        return PlyalistName;
    }

    vector<Song*>getSongs(){
        return songslist;
    }
    
    void addSongToPlaylist(Song *song){
        if(song==nullptr){
            throw runtime_error("Cannot add null song to playlist.");
        }
        songslist.push_back(song);
    }

    int getSize(){
        return songslist.size();
    }
 };