#ifndef VECTORENGINE_HPP
#define VECTORENGINE_HPP

#include<bits/stdc++.h>
#include<VectorStore.hpp>
#include<Logger.hpp>
using namespace std;

class VectorEngine{
private:
    VecStore store;
    Logger logger;
public:
    VectorEngine(int dim)
      :  store(dim) ,logger("log.txt") 
    {
        recover();
    }

    void recover(){
       vector<string> backup=logger.logRecovery();

        for(auto line:backup){
            stringstream ss(line);

            int id;
            string operation;
            vector<double> v;
            double x;

            ss >> operation >> id ;

            while(ss >> x)
            v.push_back(x);

            if(operation=="INSERT"){

            }else if(operation=="DELETE"){

            }else if(operation=="UPDATE"){

            }
        }

    }
};

#endif