#ifndef L2_H
#define L2_H
#include "L3.h"

#include "packets.hpp"


class l2_packet : public generic_packet{

    public:

    l2_packet(const std::string& packet);

    bool proccess_packet(open_port_vec &open_ports,
                                uint8_t ip[IP_V4_SIZE],
                                uint8_t mask,
                                memory_dest &dst)override;

    bool validate_packet(open_port_vec open_ports,
                                uint8_t ip[IP_V4_SIZE],
                                uint8_t mask,
                                uint8_t mac[MAC_SIZE])override;                            

    bool as_string(std::string &packet)override;

    uint32_t byte_sum();

    private:

    uint8_t src_mac[MAC_SIZE];
    uint8_t dst_mac[MAC_SIZE];
    l3_packet data;
    uint32_t cs;
};

#endif