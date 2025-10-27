#pragma once
#include<bits/stdc++.h>
using namespace std;

class Song{
    private:
    string name;
    string artist;
    string path;

    public:
    Song(string n, string a, string p){
        name=n;
        artist=a;
        path=p;
    }

    string getSongName(){
        return name;
    }

    string getSongArtist(){
        return artist;
    }
    
    string getSongPath(){
        return path;
    }
};