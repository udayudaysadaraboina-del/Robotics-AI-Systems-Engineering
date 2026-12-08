#include "vector_memory.hpp"
#include <cmath>

namespace aura {

std::size_t count_reallocations(std::size_t num_elements, bool use_reserve) {
   
    std::vector<ImuSample> samples;
    std::size_t reallocations = 0;

    if (use_reserve) {
        samples.reserve(num_elements);
    }

    const ImuSample* prev_data = samples.data();

    for (std::size_t i = 0; i < num_elements; ++i) {
        samples.push_back(ImuSample{i, 0.0, 0.0, 9.81, 0.0});
        if (prev_data != nullptr && samples.data() != prev_data) {
            ++reallocations;
        }
        prev_data = samples.data();
    }

    return reallocations;

}

std::vector<ImuSample> build_reserved_log(std::size_t count) {
    std::vector<ImuSample>reserved_log;
    reserved_log.reserve(count);
    for(std::size_t i=0;i<count;++i){
        reserved_log.push_back(ImuSample{i,0.0,0.98,9.81,0.0});
    }
    return reserved_log;
}

double mean_accel_z(const std::vector<ImuSample>& samples) {
    if(samples.empty()){
        return 0.0;
    }
    double mean =0.0;
    double sum =0.0;
    for(const auto & data : samples){
        sum+=data.accel_z;
    }
    mean = sum/static_cast<double>(samples.size());
    return mean;
}
    

double max_wheel_speed(const std::array<double, 4>& speeds) {
   double max_speed = 0.0;
   for(auto & data : speeds){
    double abs_speed = std::abs(data);
    if(abs_speed>max_speed){
        max_speed = abs_speed;
    }
   }
   return max_speed;
}
bool try_get_accel_z(const std::vector<ImuSample>& samples, std::size_t index, double& out_accel_z) {
    if (index >= samples.size()) {
        return false;
    }
    out_accel_z = samples[index].accel_z;
    return true;
}
