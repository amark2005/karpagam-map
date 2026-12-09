#pragma once
#include <cmath>
#include <cstdint>

enum Node:uint32_t{
  E=0u, //entrance  
  B=1u, //B block
  A=2u, // A block
  F=3u, // Food court
  T=4u, // Thermal lab
  M=5u, // Mech
  L=6u, // Library
  R=7u, // ragavendra xerox
  X=8u, // router dummy
  Y=9u, // router dummy
  Z=10u // router dummy
};

class Edges{
    public:
        uint32_t to;
        double dist;
};

class Pathmap{
    public:
        static constexpr uint32_t NUM_NODES=11u;
        static constexpr uint32_t MAX_DEG=11;
        
    private:
        
};

inline const char* node_name(Node id){
    switch(id){
        case E: return "Entrance";
        case B: return "B-Block";
        case A: return "A-Block";
        case F: return "Food Court";
        case T: return "Thermal Lab";
        case M: return "Mechanical Block";
        case L: return "Library";
        case R: return "Ragavendra Xerox";
        case X: return "Router X";
        case Y: return "Router Y";
        case Z: return "Router Z";
        default: return "Unknown";
    }
}

inline void bidir(Edges a[Pathmap::NUM_NODES][Pathmap::MAX_DEG],uint32_t deg[Pathmap::NUM_NODES],uint32_t u,uint32_t v,double dist){
    if(deg[u]<Pathmap::MAX_DEG && (v < Pathmap::NUM_NODES)){
        a[u][deg[u]]=Edges{v,dist};
        deg[u]+=1u;        
    }
    if(deg[v]<Pathmap::MAX_DEG){
        a[v][deg[v]]=Edges{u,dist};
        deg[v]+=1u;
    }
}