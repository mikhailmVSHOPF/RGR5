#include<iostream>
#include<cmath>
#include<functional>
#include <utility>
#include <map>
#include "/usr/include/nlohmann/json.hpp"
#include"/usr/include/boost/math/tools/minima.hpp"
#include <algorithm>
#include <fstream>

unsigned int MAX_ITER = 100000;
long double epsilon = 0.000001L;

long double function_in_task(long double x, long double a){
    return a*x - cos(x)/sin(x);
}

long double interval_method(std::function<long double(long double)> function, long double start, long double end, long double epsilon){
    long double start_temp = start; long double end_temp = end; long double res;
    for(int i = 0; i < MAX_ITER; i++){
        long double mid_point  = (start_temp+end_temp)/2;
        if(std::abs(function(mid_point)) < epsilon){
            return mid_point;
        }
        else if(function(start_temp)*function(mid_point) > 0){
            start_temp = mid_point;
            res = mid_point;
        }
        else{
            end_temp = mid_point;
            res = mid_point;
        }
    }
    return res;
}

std::map<long double, long double> Interpolation(const std::vector<long double> &a_vec, const std::vector<long double> &root_vec){
    std::map<long double, long double> result;
    if(a_vec.size() != root_vec.size()){return result;}
    for(int index = 1; index < root_vec.size() - 1; index++){
        result[a_vec[index]] = ((root_vec[index] - root_vec[index-1])*(a_vec[index+1] - a_vec[index]))/((a_vec[index] - a_vec[index - 1])*(a_vec[index + 1] - a_vec[index - 1])) + ((root_vec[index+1] - root_vec[index])*(a_vec[index] - a_vec[index-1]))/((a_vec[index+1] - a_vec[index])*(a_vec[index + 1] - a_vec[index - 1]));
    }
    return result;
}


std::map<long double, long double> Runge_Rombert(const std::vector<long double> &a_vec, const std::vector<long double> &root_vec){
    std::map<long double, long double> result;
    if(a_vec.size() != root_vec.size()){return result;}
    long double step = (a_vec[1] - a_vec[0]);
    for(int index = 2; index < root_vec.size() - 2; index++){
        result[a_vec[index]] = (-1*root_vec[index+2] + 8*root_vec[index + 1] - 8*root_vec[index - 1] + root_vec[index-2])/(12*step);
    }
    return result;
}

long double Approximation(const std::vector<long double> &a_vec, const std::vector<long double> &root_vec){
    bool con1 = (a_vec.size() != root_vec.size());
    bool con2 = (a_vec.size() == 0);
    if(con1 || con2) { return 0.0L;}
    int number = a_vec.size();
    long double average_a = 0; 
    for(auto item: a_vec){
        average_a += item; 
    }
    average_a = average_a/number;

    long double average_root = 0; 
    for(auto item: root_vec){
        average_root += item; 
    }
    average_root = average_root/number;

    long double part_1 = 0; 

    for(int index = 0; index < number; index++){
        part_1 += (a_vec[index] - average_a)*(root_vec[index] - average_root);
    }

    long double part_2 = 0; 

    for(int index = 0; index < number; index++){
        part_2 += (a_vec[index] - average_a)*(a_vec[index] - average_a);
    }

    return part_1/part_2; 

}

int main(){
    std::vector<long double> inter_result; 
    std::vector<long double> Runge_result; 
    std::vector<long double> Appr_result; 
    std::vector<long double> number; 
    for(int global_index = 5; global_index <= 500; global_index++){
        long double a = 0.8L;
        long double a_end = 1.2L;
        long double Number = 2*global_index + 1; 
        long double step = (a_end - a)/Number; 
        std::vector<long double> root_vec;
        std::vector<long double> a_vec;

        for (int i = 0; i < Number; i++){
            a = a + step;
            auto funk = [a](long double x){return function_in_task(x,a);};
            root_vec.push_back(interval_method(funk, 0.0L, 2.0L, epsilon));
            a_vec.push_back(a);
        }
        
        auto inter = Interpolation(a_vec, root_vec);
        auto Runge = Runge_Rombert(a_vec, root_vec);
        auto Appr = Approximation(a_vec, root_vec);

        long double a_value = 1.0L;
        
        long double inter_val = 0;
        auto it_inter = inter.lower_bound(a_value);
        if (it_inter != inter.end()) {
            if (it_inter != inter.begin()) {
                auto prev = std::prev(it_inter);
                if (std::abs(prev->first - a_value) < std::abs(it_inter->first - a_value)) {
                    it_inter = prev;
                }
            }
            inter_val = it_inter->second;
        }
        
        long double runge_val = 0;
        auto it_runge = Runge.lower_bound(a_value);
        if (it_runge != Runge.end()) {
            if (it_runge != Runge.begin()) {
                auto prev = std::prev(it_runge);
                if (std::abs(prev->first - a_value) < std::abs(it_runge->first - a_value)) {
                    it_runge = prev;
                }
            }
            runge_val = it_runge->second;
        }
        
        inter_result.push_back(inter_val);
        Runge_result.push_back(runge_val);
        Appr_result.push_back(Appr);
        number.push_back(2.0L*global_index);
        std::cout << 2.0L*global_index << std::endl;
    }

    nlohmann::json output;
    output["inter_result"] = inter_result;
    output["Runge_result"] = Runge_result;
    output["Appr_result"] = Appr_result; 
    output["number"] = number;

    std::ofstream file("data.json");
    if (!file) {
        std::cout << "Ошибка открытия файла для записи!" << std::endl;
        return 1;
    }
    
    file << output.dump(4);
    file.close();
    return 0; 
}