#pragma once
#include<bits/stdc++.h>
#include "../models/Playlist.h"
#include "../models/song.h"
using namespace std;

class PlayStrategy{
    public:
    virtual ~PlayStrategy(){}
    virtual void SetPlaylist(Playlist *playlist)=0;
    virtual bool hasNext()=0;
    virtual bool hasPrevious()=0;
    virtual Song *next()=0;
    virtual Song *previous()=0;
    virtual void addToNext(Song *song){};

};