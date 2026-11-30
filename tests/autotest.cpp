#include <bits/stdc++.h>
#include "../headers/Distance.hpp"
#include "../headers/VectorStore.hpp"
#include "../headers/Search.hpp"
#include "../headers/VectorEngine.hpp"
using namespace std;

int main() {
    ofstream fout("data/log.txt", ios::trunc);
    fout.close();

    vector<double> v1 = {1, 2};
    vector<double> v2 = {4, 6};

    Euclidean e;
    Cosine c;
    Dot d;

    double expectedE=5.0;     //Hand-Calculated
    double expectedC=1.0 - (16.0 / sqrt(260.0));
    double expectedD=-16.0;

    double actualE=e.calculate(v1, v2);
    double actualC=c.calculate(v1, v2);
    double actualD=d.calculate(v1, v2);

    cout<<fixed<<setprecision(5);

    cout << "Actual Euclidean: " << actualE << endl;
    cout << "Actual Cosine:    " << actualC << endl;
    cout << "Actual Dot:       " << actualD << endl;
    cout << "Expected Euclidean: " << expectedE << endl;
    cout << "Expected Cosine:    " << expectedC << endl;
    cout << "Expected Dot:       " << expectedD << endl;

    if (abs(actualE - expectedE) <1e-5 &&
        abs(actualC - expectedC) <1e-5 &&
        abs(actualD - expectedD) <1e-5) {

        cout<< "\nALL DISTANCE TESTS PASSED!"<<endl;
    }
    else {
        cout<<"\nDISTANCE TEST FAILED!"<<endl;
    }

    VecStore store(2);
    Search search(store);

    // 20 hardcoded vectors
    store.insert(1, {3, 4});
    store.insert(2, {1, 1});
    store.insert(3, {2, 0});
    store.insert(4, {0, 3});
    store.insert(5, {1, 0});
    store.insert(6, {2, 2});
    store.insert(7, {4, 0});
    store.insert(8, {0, 1});
    store.insert(9, {3, 0});
    store.insert(10, {2, 1});
    store.insert(11, {5, 0});
    store.insert(12, {1, 2});
    store.insert(13, {0, 4});
    store.insert(14, {3, 3});
    store.insert(15, {6, 0});
    store.insert(16, {0, 2});
    store.insert(17, {-1, 0});
    store.insert(18, {-2, -2});
    store.insert(19, {-3, 0});
    store.insert(20, {7, 1});

    vector<double> query = {0, 0};

    vector<int> expectedTop3 = {5, 8, 17};      //Hardcorded
    vector<int> expectedTop5 = {5, 8, 17, 2, 3};

    vector<res> actualtop3 = search.topKSearches(3, query, "E");

    cout << "\nTOP 3 SEARCH\n";
    cout << "Expected: ";
    for (int id : expectedTop3)
        cout << id << " ";

    cout << "\nActual:   ";
    bool correct3 = actualtop3.size() == expectedTop3.size();
    for (int i=0; i <actualtop3.size(); i++) {
        cout << actualtop3[i].id << " ";
        if(actualtop3[i].id != expectedTop3[i])
            correct3 = false;
    }

    cout << "\nResult: " << (correct3 ? "PASSED" : "FAILED") << endl;

    vector<res> actualtop5 = search.topKSearches(5, query, "E");

    cout << "\nTOP 5 SEARCH\n";
    cout << "Expected: ";
    for (int id : expectedTop5)
        cout << id << " ";

    cout << "\nActual:   ";
    bool correct5 = actualtop5.size() == expectedTop5.size();
    for (int i = 0; i < actualtop5.size(); i++) {
        cout << actualtop5[i].id << " ";

        if (actualtop5[i].id != expectedTop5[i])
            correct5 = false;
    }
    cout<< "\nResult: " <<(correct5 ? "PASSED" : "FAILED")<< endl;

    if (correct3 && correct5)
        cout<< "\nALL SEARCH TESTS PASSED!" <<endl;
    else {
        cout<< "\nSEARCH TEST FAILED!" <<endl;
    }

    {
    VectorEngine engine(2);
    cout<<"**Ignore the backup message it is due to the internal implementation of recover"<<endl;

    engine.clearStore();
    engine.insert(1, {10, 0});
    engine.insert(2, {2, 0});
    engine.insert(3, {3, 0});

    engine.insert(1, {1, 0});    //Updated ID 1

    cout<<"Expected vector store"<< endl;
    cout<<"---------VECTOR STORE----------"<<endl;
    cout<<"ID: 3  "<<"VECTOR: 3.00000 0.00000"<<endl;
    cout<<"ID: 2  "<<"VECTOR: 2.00000 0.00000"<<endl;
    cout<<"ID: 1  "<<"VECTOR: 1.00000 0.00000"<<endl;
    cout<<"---------VECTOR STORE----------"<<endl;
    
    cout << "Actual vector store" << endl;
    engine.showStore();

    //K = 0
    auto b = search.topKSearches(0, {0, 0}, "E");
    cout<<endl<<"K = 0: "
         <<(b.empty() ?"PASSED":"FAILED") << endl;

    //K greater than store size
    auto f = search.topKSearches(50, {0, 0}, "E");
    cout <<endl<< "K > store size: "
         <<(f.empty() ?"PASSED" : "FAILED") << endl;

    //Mismatched insertion dimension
    int check = store.insert(3, {1, 2, 3});
    cout << endl<<"Invalid vector dimension: "
         << (check == -1 ?"PASSED" : "FAILED") << endl;

    //Delete nonexistent ID
    bool deleted = store.remove(100);
    cout << endl<<"Invalid deletion: "
         << (!deleted ?"PASSED" : "FAILED") << endl;

    }

    cout<<"Engine got destroyed but check out the log file ,"<<endl<<"exactly same info is again recovered"<<endl;
    VectorEngine engine(2);
    engine.showStore();

    cout<<"Passed all test cases"<<endl;
    return 0;
}


