
#include <bits/stdc++.h>
#include <VectorStore.hpp>
#include <Distance.hpp>
#include <VectorEngine.hpp>
using namespace std;

int main() {
    VecStore store(2);

    store.insert(1, {1, 2});
    store.insert(2, {3, 4});

    // Insert ID 1 again with a different vector
    store.insert(1, {5, 6});

    cout << "Store size: " << store.size() << '\n';

    Search s(store);

    vector<double> query = {5, 6};

    auto ans = s.topKSearches(2, query, "C");

    for(auto &x : ans) {
        cout << "ID: " << x.id ;

        double rounded = round(x.score * 100000.0) / 100000.0;
        cout<< " Score: " << rounded ;
        cout << " Vector: " ;
        for(auto it:x.v)
        cout<<it<<" ";
        cout<<endl;
    }
}

