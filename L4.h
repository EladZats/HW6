#ifndef L4_H
#define L4_H


#include "packets.hpp"


class l4_packet : public generic_packet{

    public:

    l4_packet(const std::string& packet);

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

    uint16_t src_port;
    uint16_t dst_port;
    uint32_t addr;
    uint8_t data[PACKET_DATA_SIZE];
};

#endif