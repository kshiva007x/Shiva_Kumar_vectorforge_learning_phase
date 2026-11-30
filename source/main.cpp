#include <bits/stdc++.h>
#include <VectorEngine.hpp>
using namespace std;

int main() {
        ofstream fout("data/log.txt", ios::trunc);
        fout.close();

        string command;
        
        cout<<"ENTER THE DIMENSION OF VECTORS IN VECTORSTORE"<<endl;
        cout<<"NOTE: IF LOG ENTRIES EXISTS GO WITH SAME DIMENSION"<<endl<<"OTHERWISE YOU CAN PROVIDE ANY DIMENSION"<<endl;
        int dimension;
        cin>>dimension;
        
        VectorEngine engine(dimension);
        
        while(getline(cin,command)){
            stringstream ss(command);

            string operation;
            if(!(ss>>operation))
            continue;

            if(operation=="INSERT" || operation == "UPDATE"){ 
                int id;
                vector<double> input_vector;
                double ele; 

                ss>>id;
                while(ss>>ele)
                input_vector.push_back(ele);

                engine.insert(id,input_vector);
            }else if(operation=="DELETE"){
                int id;
                ss>>id;

                engine.remove(id);
            }else if(operation=="SEARCH"){
                int K;
                double ele;
                vector<double> input_vector;
                string metric;

                ss>>K;
                while(ss>>ele)
                input_vector.push_back(ele);

                ss.clear();
                ss >> metric;       //clear() resets the failbit.

                engine.topKSearches(K,input_vector,metric);
            }else if(operation=="CLEAR"){
                engine.clearStore();
            }else if(operation=="SHOW"){
                engine.showStore();
            }else if(operation=="RECOVER"){
                engine.recover();
            }else if(operation=="QUIT"){
                break;
            }else{
                cout<<"INVALID OPERATION"<<endl;
            }
        }

    return 0;
}

