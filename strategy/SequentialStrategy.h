#pragma once
#include<bits/stdc++.h>
#include "../models/Playlist.h"
#include "../models/song.h"
#include "./PlayStrategy.h"
using namespace std;

class SequentialPlayStrategy:public PlayStrategy{
   private:
   Playlist *currPlaylist;
   int currIndex;

   public:
   SequentialPlayStrategy(){
    currPlaylist=nullptr;
    currIndex=-1;
   }

   void SetPlaylist(Playlist *playlist){
    currPlaylist=playlist;
    currIndex=-1;
   }

   bool hasNext(){
      return (currIndex+1<currPlaylist->getSize());
   }

   bool hasPrevious(){
      return (currIndex-1>0);
   }

   Song *next(){
     if(!currPlaylist || currPlaylist->getSize()==0){
      throw runtime_error("Playlist do not exist or do not contain any song");
     }
     currIndex++;
     return currPlaylist->getSongs()[currIndex];
   }

   Song *previous(){
           if(!currPlaylist || currPlaylist->getSize()==0){
      throw runtime_error("Playlist do not exist or do not contain any song");
     }
     currIndex--;
     return currPlaylist->getSongs()[currIndex];
   }
   
};