#pragma once
#include<bits/stdc++.h>
#include "../strategy/CustomStrategy.h"
#include "../strategy/PlayStrategy.h"
#include "../strategy/RandomStrategy.h"
#include "../strategy/SequentialStrategy.h"
#include "../enum/PlayStrategyType.h"

using namespace std;

class StrategyManager{
  private:
  CustomPlayStrategy *customStrategy;
  RandomPlayStrategy *randomStrategy;
  SequentialPlayStrategy *sequentialStrategy;
  static StrategyManager *instance;

  StrategyManager(){
    sequentialStrategy=new SequentialPlayStrategy();
    randomStrategy=new RandomPlayStrategy();
    customStrategy=new CustomPlayStrategy();
  }
  public:

  static StrategyManager *getInstance(){
    if(instance==nullptr){
        instance=new StrategyManager();
    }

    return instance;
  }

  PlayStrategy *getStrategy(PlayStrategyType type){
    if(type==PlayStrategyType::SEQUENTIAL){
        return sequentialStrategy;
    }
    else if(type==PlayStrategyType::RANDOM){
        return randomStrategy;
    }
    else return customStrategy;
  }
};

StrategyManager *StrategyManager::instance=nullptr;