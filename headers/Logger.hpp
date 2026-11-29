#ifndef LOGGER_HPP
#define LOGGER_HPP

#include<bits/stdc++.h>
using namespace std;

class Logger{
private:
    string filePath;
public:
    Logger(string path){
        filePath = path;
    }

    void logInsert(int id,const vector<double> &v){
        ofstream fout;
        fout.open(filePath,ios::app);

        if(!fout.is_open())
        throw runtime_error("Unable to open log file");

        fout <<"INSERT "<<id<<" ";

        for(auto it:v)
        fout<<it<<" ";

        fout<<'\n';     //first used endl and changed it to '\n' because endl flushes stream's buffer which is automatically done while fout.close()
        fout.close();
    }
    
    void logRemove(int id){
        ofstream fout;
        fout.open(filePath,ios::app);
        
        if(!fout.is_open())
        throw runtime_error("Unable to open log file");
        
        fout <<"DELETE "<<id;
        
        fout<<'\n';     //first used endl and changed it to '\n' because endl flushes stream's buffer which is automatically done while fout.close()
        fout.close();
    }

    void logUpdate(int id,const vector<double> &v){
        ofstream fout;
        fout.open(filePath,ios::app);
    
        if(!fout.is_open())
        throw runtime_error("Unable to open log file");
    
        fout <<"UPDATE "<<id<<" ";
    
        for(auto it:v)
        fout<<it<<" ";
    
        fout<<'\n';     //first used endl and changed it to '\n' because endl flushes stream's buffer which is automatically done while fout.close()
        fout.close();
    }

    vector<string> logRecovery(){
        ifstream fin;
        fin.open(filePath);

        if(!fin.is_open())
        throw runtime_error("Unable to open log file"); 

        string line;
        vector<string> v;

        while(getline(fin,line)){
            v.push_back(line);
        }

        return v;
    }

    void logClear(){
        ofstream fout;
        fout.open(filePath,ios::app);
        
        if(!fout.is_open())
        throw runtime_error("Unable to open log file");
        
        fout <<"CLEAR";
        
        fout<<'\n';     //first used endl and changed it to '\n' because endl flushes stream's buffer which is automatically done while fout.close()
        fout.close();
    }
};

#endif
