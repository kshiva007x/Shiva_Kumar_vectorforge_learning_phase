#ifndef VECSTORE_HPP
#define VECSTORE_HPP

#include<bits/stdc++.h>
using namespace std;

class VecStore{
    private:
    unordered_map<int,vector<double>> vectors;
    int dimension;
    int sz=0;
    public:
    VecStore(int dim){
        dimension=dim;
    }
    
    int insert(int id,const vector<double>& v){
        if(v.empty() || v.size()!=dimension){
            cout<<"INVALID VECTOR DIMENSION"<<endl;
            return -1;
        }else{
            if(vectors.find(id)==vectors.end()){        //sz increases only when new insertion,not for updations
            vectors[id]=v;     
            sz++;
            return 1;
            }else{
            vectors[id]=v;
            return 2; 
            }
        }
    }
    
    bool remove(int id){
        if(vectors.find(id)==vectors.end()){
            cout<<"INVALID ID"<<endl;
            return false;
        }else{
            vectors.erase(id);
            sz--;
            return true;
        }
    }
    
    vector<double> get(int id){
        if(vectors.find(id)==vectors.end()){
            cout<<"INVALID ID"<<endl;
            return {};
        }else{
            return vectors.at(id);
        }
    } 
    
    bool exists(int id){
        if(vectors.find(id)!=vectors.end())
        return true;
        else
        return false;
    }
    
    int size(){
        return sz;
    }

    const unordered_map<int,vector<double>>& getAll() const{
        return vectors;
    }

    void clearStore(){
        vectors.clear();
        cout<<"CLEARED"<<endl;
        return;
    }
};

#endif