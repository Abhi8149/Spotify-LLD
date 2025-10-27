#pragma once
#include<bits/stdc++.h>
#include "../models/Playlist.h"
#include "../models/song.h"
#include "./PlayStrategy.h"
using namespace std;

class RandomPlayStrategy:public PlayStrategy{
   private:
   Playlist *currPlaylist;
   vector<Song*>remsongs;
   stack<Song*>history;
   

   public:

   RandomPlayStrategy(){
    currPlaylist=nullptr;
    srand((unsigned)time(nullptr));
   }

   void SetPlaylist(Playlist *playlist){
    currPlaylist=playlist;
    if(!currPlaylist || currPlaylist->getSize()==0) return;
    remsongs=currPlaylist->getSongs();
    history=stack<Song*>();
   }
   bool hasNext(){
    return currPlaylist && !remsongs.empty();
   }

   bool hasPrevious(){
    return history.size()>0;
   }

   Song *next(){
     if(!currPlaylist || currPlaylist->getSize()==0){
      throw runtime_error("Playlist do not exist or do not contain any song");
     }
     if(remsongs.size()==0){
      throw runtime_error("No song to play further");
     }

     int idx=rand() % remsongs.size();
     Song *selectedSong= remsongs[idx];

     swap(remsongs[idx],remsongs.back());
     remsongs.pop_back();

     history.push(selectedSong);

     return selectedSong;
   }

   Song *previous(){
    if(history.size()==0){
        throw runtime_error("No previous song to play yet");
    }

    Song *prev=history.top();
    history.pop();

    return prev;
   }
   
};