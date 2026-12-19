
#include "NIC_sim.hpp"
#include <fstream>

generic_packet* nic_sim::packet_factory(std::string &packet){
    size_t count =0;
    for (char c : packet) {
        if (c == '|') {
            count++;
        }
    }
    if (count == 3) return new l4_packet(packet);
    if (count == 7) return new l3_packet(packet);
    if (count == 10) return new l2_packet(packet);
    return nullptr;
}

nic_sim::nic_sim(std::string param_file){
    std::ifstream file(param_file);
    

}