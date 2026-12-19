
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
    std::string line;
    std::getline(file, line);
    for (int i = 0; i < MAC_SIZE; i++) {
        int end = (i == MAC_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(line, ':', i, end);
        mac[i] = std::stoul(part, nullptr, 16);
    }

    std::getline(file, line);
    for (int i = 0; i < IP_V4_SIZE; i++) {
        int end = (i == IP_V4_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(line, '.', i, end);
        if (i <IP_V4_SIZE-1){
            ip[i] = std::stoul(part);
        }else{
            ip[i] = std::stoul(extract_between_delimiters(part, '/', 0, 0));
            mask = std::stoul(extract_between_delimiters(part, '/', 1));
        }
    }

    while (std::getline(file, line)) {
    
        std::string src_s = extract_between_delimiters(line, ',', 0, 0);
        size_t src_port = std::stoul (extract_between_delimiters(src_s, ':',1));
        std::string dst_s = extract_between_delimiters(line, ',', 1);
        size_t dst_port = std::stoul (extract_between_delimiters(dst_s, ':',1));

        open_port connection(dst_port, src_port);
        open_ports.push_back(connection);
    }


}

void nic_sim::nic_flow(std::string packet_file){
    memory_dest dst;
    std::ifstream file(packet_file);
    std::string line;
    while (std::getline(file, line)) {
        generic_packet* packet = packet_factory(line);
        if (packet == nullptr) return;
        if(packet->validate_packet(open_ports,ip,mask,mac)&&
            packet->proccess_packet(open_ports,ip,mask,dst)){
            if (dst == common::RQ) {
                std::string packet_string;
                packet->as_string(packet_string);
                RQ.push_back(packet_string);
            } else if (dst == common::TQ) {
                std::string packet_string;
                packet->as_string(packet_string);
                TQ.push_back(packet_string);
            }

        }
        delete packet;
    }
}

void nic_sim::nic_print_results(){

    std::cout << "LOCAL DRAM:" << std::endl;
    for (size_t i = 0; i < open_ports.size(); i++) {
        std::cout << open_ports[i].src_prt << " "
          << open_ports[i].dst_prt << ": ";
        for (size_t j = 0; j < DATA_ARR_SIZE; j++)
        {
            open_ports[i].print_hex_byte(j);
            if (j < DATA_ARR_SIZE - 1) std::cout << " ";
        }
        std::cout << std::endl;
    }


    std::cout << "RQ:" << std::endl;
    for (size_t i = 0; i < RQ.size(); i++) {
        std::cout << RQ[i] << std::endl;
    }
    std::cout << std::endl;

    std::cout << "TQ:" << std::endl;
    for (size_t i = 0; i < TQ.size(); i++) {
        std::cout << TQ[i] << std::endl;
    }
    std::cout << std::endl;


}

nic_sim::~nic_sim() {}