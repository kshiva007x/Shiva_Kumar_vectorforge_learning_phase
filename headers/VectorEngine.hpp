#ifndef VECTORENGINE_HPP
#define VECTORENGINE_HPP

#include<bits/stdc++.h>
#include<VectorStore.hpp>
#include<Logger.hpp>
#include<Search.hpp>
using namespace std;

class VectorEngine{
private:
    VecStore store;
    Logger logger;
    Search search;
public:
    VectorEngine(int dim)
      : store(dim), logger("data/log.txt"), search(store)
    {
        recover();
    }

    void recover(){
       vector<string> backup=logger.logRecovery();

        cout << "Number of log entries in the backUp: " << backup.size() << endl;

       for(const auto &line:backup){
        if (line.empty())
        continue;
        
            cout << "Reading: " << line << endl;

            stringstream ss(line);

            int id;
            string operation;
            vector<double> v;
            double x;

            if(!(ss >> operation))
            continue;

            if(operation=="CLEAR"){
                store.clearStore();
                continue;
            }

            if(!(ss >> id))
            continue;

            while(ss >> x)
            v.push_back(x);

            if(operation=="INSERT" || operation == "UPDATE"){  
                store.insert(id,v);
            }else if(operation=="DELETE"){
                store.remove(id);
            }
        }
    }

        void insert(int id,const vector<double>& v){
           int check= store.insert(id,v);

           if(check==-1)
           return;
           else if(check==1)
           logger.logInsert(id,v);
           else if(check==2)
           logger.logUpdate(id,v);
        }
        
        void remove(int id){
            bool check= store.remove(id);
            if(!check)
            return;
            else
            logger.logRemove(id);
        }

        void topKSearches(int k,const vector<double>& query,string type){
            vector<res> answer= search.topKSearches(k,query,type);

            cout<<"------------TOP_K_SEARCHES-------------"<<endl;
            for(auto it:answer){
                cout<<it.id<<" ";
            }
            cout<<endl;
            cout<<"------------TOP_K_SEARCHES-------------"<<endl;
        }

        void showStore() const{
            const unordered_map<int,vector<double>> &recovery_mp=store.getAll();

            cout<<"------------VECTOR_STORE-------------"<<endl;
            if(recovery_mp.empty()){
                 cout << "Vector store is empty!" << endl;
                  cout<<"------------VECTOR_STORE-------------"<<endl;
                 return;
            }

            for(const auto &p:recovery_mp){
                cout<<"ID: "<<p.first<<"  VECTOR: ";

                for(const auto &ele:p.second){
                    cout<<ele<<" ";
                }
                cout<<endl;
            }
            cout<<"------------VECTOR_STORE-------------"<<endl;
        }

        void clearStore(){
            store.clearStore();
            logger.logClear();
            return;
        }
    };

#endif