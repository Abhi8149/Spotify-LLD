#pragma once
#include<bits/stdc++.h>
#include "../models/Playlist.h"
#include "../models/song.h"
#include "./PlayStrategy.h"
using namespace std;

class CustomPlayStrategy:public PlayStrategy{
   private:
   Playlist *currPlaylist;
   int currIndex;
   queue<Song*>nextQueue;
   stack<Song*>prevStack;

   Song *nextSequential(){
    if(currPlaylist->getSize()==0){
      throw runtime_error("No songs to play");
    }
    currIndex++;
    return currPlaylist->getSongs()[currIndex];
   }

   Song *prevSequential(){
        if(currPlaylist->getSize()==0){
      throw runtime_error("No songs to play");
    }
    currIndex--;
    return currPlaylist->getSongs()[currIndex];
   }
   public:

   CustomPlayStrategy(){
    currPlaylist=nullptr;
    currIndex=-1;
   }

   void SetPlaylist(Playlist *playlist){
    currPlaylist=playlist;
    currIndex=-1;
    if(!currPlaylist || currPlaylist->getSize()==0) return;
    while(!nextQueue.empty()){
      nextQueue.pop();
    }

    while(!prevStack.empty()){
      prevStack.pop();
    }
   }
   bool hasNext(){
    return (currIndex+1<currPlaylist->getSize());
   }

   bool hasPrevious(){
    return currIndex-1>0;
   }

   Song *next(){
     if(!currPlaylist || currPlaylist->getSize()==0){
      throw runtime_error("Playlist do not exist or do not contain any song");
     }
     if(!nextQueue.empty()){
      Song *s=nextQueue.front();
      nextQueue.pop();
      prevStack.push(s);

     auto list=currPlaylist->getSongs();

     for(int i=0; i<list.size(); i++){
      if(list[i]==s){
        currIndex=i;
        break;
      }
     }
    return s;
    }

    return nextSequential();
   }

   Song *previous(){
    if(!currPlaylist || currPlaylist->getSize()==0){
      throw runtime_error("Playlist do not exist or do not contain any song");
    }

    if(!prevStack.empty()){
      Song *s=prevStack.top();
      prevStack.pop();

      auto it=currPlaylist->getSongs();
      for(int i=0; i<it.size(); i++){
        if(it[i]==s){
          currIndex=i;
          break;
        }
      }

      return s;
    }


    return prevSequential();

   }
   void addToNext(Song* song) override {
        if (!song) {
            throw runtime_error("Cannot enqueue null song.");
        }
        nextQueue.push(song);
    }
};