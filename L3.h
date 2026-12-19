#ifndef L3_H
#define L3_H
#include "L4.h"


#include "packets.hpp"


class l3_packet : public generic_packet{

    public:

    l3_packet(const std::string& packet);

    bool proccess_packet(open_port_vec &open_ports,
                                uint8_t ip[IP_V4_SIZE],
                                uint8_t mask,
                                memory_dest &dst)override;

    bool validate_packet(open_port_vec open_ports,
                                uint8_t ip[IP_V4_SIZE],
                                uint8_t mask,
                                uint8_t mac[MAC_SIZE])override;                            

    bool as_string(std::string &packet)override;

    uint32_t byte_sum(bool for_l3);

    private:

    uint32_t src_ip;
    uint32_t dst_ip;
    uint32_t ttl;
    uint32_t cs;
    l4_packet data;
};

#endif