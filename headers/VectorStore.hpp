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
    
    void insert(int id,const vector<double>& v){
        if(v.empty() || v.size()!=dimension){
            cout<<"INVALID VECTOR DIMENSION"<<endl;
        }else{
            if(vectors.find(id)==vectors.end())         //sz increases only when new insertion,not for updations
            sz++;
            
            vectors[id]=v;      
        }
    }
    
    void remove(int id){
        if(vectors.find(id)==vectors.end()){
            cout<<"INVALID ID"<<endl;
        }else{
            vectors.erase(id);
            sz--;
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
};

#endif