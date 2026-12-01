#include "sensor_memory.hpp"
#include <cmath>

namespace aura {

bool exceeds_g_limit(const ImuSample& sample, double threshold_g) {
    // TODO 1: Check std::abs(sample.accel_x/y/z) > threshold_g
    if(std::abs(sample.accel_x)>threshold_g|| std::abs(sample.accel_y)>threshold_g|| std::abs(sample.accel_z)>threshold_g)
    {
        return true;
    }
    else{
    return false;
    }
}

void apply_accel_bias(ImuSample& sample, double bias_x, double bias_y, double bias_z) {
    // TODO 2: Mutate sample.accel_x, accel_y, accel_z in place
    sample.accel_x -=bias_x;
    sample.accel_y -=bias_y;
    sample.accel_z-=bias_z;


}

bool reset_gyro_if_valid(ImuSample* sample) {
    // TODO 3: Guard against nullptr, then set sample->gyro_z = 0.0
    if(sample == nullptr){
    return false;
    }
    sample->gyro_z = 0.0;
    return true;
    }

std::uintptr_t get_sample_address(const ImuSample& sample) {
    // TODO 4: Return reinterpret_cast<std::uintptr_t>(&sample)
    return reinterpret_cast<std::uintptr_t>(&sample);
    
}

double mean_accel_z(const ImuSample* samples, std::size_t count) {
    // TODO 5: Guard against nullptr or count == 0; sum samples[i].accel_z and divide by count
    if(count  == 0||samples ==nullptr ){
    return 0;
    }
    double sum=0;
    for(std::size_t i=0;i<count;i++){
        sum += samples[i].accel_z;
    }
    return sum/count;
}

}  // namespace aura
