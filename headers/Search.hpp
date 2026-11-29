#ifndef SEARCH_HPP
#define SEARCH_HPP

#include<bits/stdc++.h>
#include<VectorStore.hpp>
#include<Distance.hpp>
using namespace std;

struct res{
    int id;
    vector<double> v;
    double score;
};

struct Compare{
    bool operator()(const res a,const res b){       //we use operator overloading here to meet the conditions of pq cuz it doesn't know which func to call
        if(a.score!=b.score)
        return a.score < b.score;
        
        return a.id<b.id;
    }
};

class Search{
private:
    VecStore& store;
    public:
    Search(VecStore& s):  store(s) {}       //we use the same store instead of copying everytime

    vector<res> topKSearches(int K,const vector<double> &query,string type){
        if(K<=0 || K>store.size()){
        cout<<"INVALID K VALUE OR K IS GREATER THAN TOTAL NUMBER OF VECTORS IN STORE"<<endl;
        return {};
        }

        const unordered_map<int,vector<double>> &mp=store.getAll();
        priority_queue<res,vector<res>,Compare> pq;     //declared as a local variable cuz member variable declaration creates problem if we use a same object for multiple times with diff Comp methods
        vector<res> ans;
        Distance* e= new Euclidean();
        Distance* c= new Cosine();
        Distance* d= new Dot();

        for(const auto &it: mp){
            res temp;

            if(type=="E"){
                temp.score = e->calculate(it.second,query);
            }else if(type == "C"){
                temp.score = c->calculate(it.second,query);  
            }else if(type == "D"){
                temp.score = d->calculate(it.second,query);
            }else{
                cout<<"INVALID METRIC TYPE"<<endl;
                return {};
            }
                temp.id=it.first;
                temp.v=it.second;
                
            //Filtering of top K
            if(pq.size()< K){
            pq.push(temp);
            }else if(pq.size()==K){
                Compare C;
                if(C(temp,pq.top())){       //due to operator overloading
                    pq.pop();
                    pq.push(temp);
                }
            }
        }
        delete e,c,d;

        while(!pq.empty()){
            ans.push_back(pq.top());
            pq.pop();
        }

        reverse(ans.begin(),ans.end());
        return ans;
    }

};

#endif