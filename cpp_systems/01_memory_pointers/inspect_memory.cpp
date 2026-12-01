#include "sensor_memory.hpp"
#include <iostream>
#include <memory>

int main() {
    aura::ImuSample stack_sample{1000, 0.1, -0.2, 9.81, 0.05};
    auto heap_sample = std::make_unique<aura::ImuSample>(aura::ImuSample{2000, 0.0, 0.0, 9.81, 0.0});

    std::cout << "sizeof(ImuSample):  " << sizeof(aura::ImuSample) << " bytes\n";
    std::cout << "Stack address:      " << static_cast<const void*>(&stack_sample) << "\n";
    std::cout << "Heap address:       " << static_cast<const void*>(heap_sample.get()) << "\n";
    std::cout << "Zero-copy ref addr: 0x" << std::hex << aura::get_sample_address(stack_sample) << std::dec << "\n";
    return 0;
}
