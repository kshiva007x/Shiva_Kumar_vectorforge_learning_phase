#ifndef DISTANCE_HPP
#define DISTANCE_HPP

#include<bits/stdc++.h>
using namespace std;

class Distance{
public:
       virtual double calculate(const vector<double>& v1,const vector<double>& v2) = 0;

       virtual ~Distance() = default;
};

class Euclidean : public Distance{
public:
     double calculate(const vector<double>& v1,const vector<double>& v2){
        double sum=0;
        for(int i=0;i<v1.size();i++){
            sum += pow( (v1[i]-v2[i]) ,2);
        }
        return sqrt(sum);
     }
};

class Cosine : public Distance{
public:
     double calculate(const vector<double>& v1,const vector<double>& v2){
        double dot_product=0;
        double norm_v1=0;
        double norm_v2=0;

        for(int i=0;i<v1.size();i++){
            dot_product += v1[i] * v2[i];
            norm_v1 += pow(v1[i],2);
            norm_v2 += pow(v2[i],2);
        }

        norm_v1 = sqrt(norm_v1);
        norm_v2 = sqrt(norm_v2);

        if(norm_v1 == 0 || norm_v2 == 0)
        return 0; 

        double similarity = 1 - (dot_product/(norm_v1*norm_v2));  // cuz we need to maintain shorter first 

        return similarity;
     }
};


class Dot : public Distance{
public:
     double calculate(const vector<double>& v1,const vector<double>& v2){
        double dot_product=0;

        for(int i=0;i<v1.size();i++){
            dot_product += v1[i]*v2[i];
        }

        double similarity = -1*( dot_product );  // cuz we need to maintain shorter first 

        return similarity;
    }
};

#endif